"""Core functions"""

# Built-in
import collections
import math
from typing import Tuple

# Cython
import cython
from libc.stdlib cimport malloc, free, qsort
from libc.limits cimport LONG_MAX, LONG_MIN
from libc.stdint cimport SIZE_MAX
from cpython.mem cimport PyMem_Malloc, PyMem_Free


DEF NO_POSITION = -1

cdef enum:
    SLICE_LIMIT = 4
    SAMPLE_FROM = 256


class PackingImpossibleError(Exception):
    """The packer found no layout within the specified limits.

    This can happen, for example, if `max_width` is strictly less than
    the widest rectangle given to :py:func:`rpack.pack`. The heuristic
    can also miss a feasible layout when the bounds are tight.

    For a ``"Partial result"`` error, the second argument is a list of
    positions corresponding to an initial segment of the input, in
    input order. If that list has length ``n``, use it with
    ``sizes[:n]``. It stops before the first input rectangle missing
    from the attempted packing, so it can be empty even if later
    rectangles were placed. This prefix is not necessarily the
    longest one that could fit within the restrictions.
    """

# Use the input index as the final tie-breaker in each sorting order.

cdef int rectangle_index_cmp(const void *a, const void *b) noexcept nogil:
    cdef size_t index_a, index_b
    index_a = (<Rectangle*>a)[0].index
    index_b = (<Rectangle*>b)[0].index
    if index_a < index_b:
        return -1
    elif index_a == index_b:
        return 0
    else:
        return 1


cdef int rectangle_width_cmp(const void *a, const void *b) noexcept nogil:
    cdef long width_a, width_b
    width_a = (<Rectangle*>a)[0].width
    width_b = (<Rectangle*>b)[0].width
    if width_a < width_b:
        return 1
    elif width_a == width_b:
        return rectangle_area_cmp(a, b)
    else:
        return -1


cdef int rectangle_height_cmp(const void *a, const void *b) noexcept nogil:
    cdef long height_a, height_b
    height_a = (<Rectangle*>a)[0].height
    height_b = (<Rectangle*>b)[0].height
    if height_a < height_b:
        return 1
    elif height_a == height_b:
        return rectangle_area_cmp(a, b)
    else:
        return -1


cdef int width_group_cmp(const void *a, const void *b) noexcept nogil:
    cdef long group_a = (<Rectangle *>a).x
    cdef long group_b = (<Rectangle *>b).x
    if group_a == group_b:
        return rectangle_height_cmp(a, b)
    return -1 if group_a < group_b else 1


cdef int rectangle_area_cmp(const void *a, const void *b) noexcept nogil:
    cdef long area_a, area_b
    area_a = (<Rectangle*>a)[0].area
    area_b = (<Rectangle*>b)[0].area
    if area_a < area_b:
        return 1
    elif area_a == area_b:
        # Width/height plus area ties imply identical sizes. Prefer earlier
        # input copies so partial prefixes do not depend on qsort stability.
        return rectangle_index_cmp(a, b)
    else:
        return -1


cdef inline bint positive_area_overflows_long(long width, long height) noexcept nogil:
    return width > 0 and height > 0 and width > LONG_MAX // height


cdef inline bint long_add_overflows(long a, long b) noexcept nogil:
    if b > 0 and a > LONG_MAX - b:
        return True
    if b < 0 and a < LONG_MIN - b:
        return True
    return False


cdef inline long safe_bbox_area(long width, long height) noexcept nogil:
    if width <= 0 or height <= 0:
        return -1
    if positive_area_overflows_long(width, height):
        return LONG_MAX
    return width * height


cdef class RectangleSet:
    """Container for a set of rectangles to be packed."""

    cdef:
        Rectangle *rectangles
        size_t length
        long sum_width
        long sum_height

        long min_width
        long min_height

        long max_width
        long max_height

        long area


    def __cinit__(self, sizes):
        cdef:
            size_t i
            long w, h, rect_area
            tuple snapshot = tuple(sizes)

        # Allocation and iteration must agree even if __len__ lies or a
        # rectangle's unpacking mutates the caller's container.
        if len(snapshot) == 0:
            raise ValueError("sizes must not be empty")
        self.length = len(snapshot)
        self.min_height = LONG_MAX
        self.min_width = LONG_MAX

        # Prepare input
        self.rectangles = NULL
        if self.length > SIZE_MAX // sizeof(Rectangle):
            raise MemoryError("RectangleSet allocation size overflow")
        self.rectangles = <Rectangle *> PyMem_Malloc(<size_t>self.length * sizeof(Rectangle))
        if not self.rectangles:
            raise MemoryError("Failed to allocate rectangle buffer")
        i = 0
        for width, height in snapshot:
            if not isinstance(width, int):
                raise TypeError("Rectangle width must be an integer")
            if not isinstance(height, int):
                raise TypeError("Rectangle height must be an integer")
            w = <long>width
            h = <long>height
            if w <= 0:
                raise ValueError("Rectangle width must be positive integer")
            elif h <= 0:
                raise ValueError("Rectangle height must be positive integer")

            if self.sum_width > LONG_MAX - w:
                raise OverflowError("Total rectangle width too large")
            if self.sum_height > LONG_MAX - h:
                raise OverflowError("Total rectangle height too large")
            self.sum_width += w
            self.sum_height += h

            if self.max_width < w:
                self.max_width = w
            if self.max_height < h:
                self.max_height = h

            if w < self.min_width:
                self.min_width = w
            if h < self.min_height:
                self.min_height = h

            if positive_area_overflows_long(w, h):
                raise OverflowError("Rectangle area too large")
            rect_area = w*h
            if self.area > LONG_MAX - rect_area:
                raise OverflowError("Total rectangle area too large")
            self.area += rect_area

            self.rectangles[i].width = w
            self.rectangles[i].height = h
            self.rectangles[i].x = NO_POSITION
            self.rectangles[i].y = NO_POSITION
            self.rectangles[i].index = i
            self.rectangles[i].area = rect_area
            self.rectangles[i].wide = (w >= h)
            self.rectangles[i].rotated = False
            i += 1

    def __dealloc__(self):
        # Note: this is called if Exceptions are raised in __cinit__
        if self.rectangles != NULL:
            PyMem_Free(self.rectangles)

    def __iter__(self):
        cdef size_t i
        for i in range(self.length):
            yield self.rectangles[i]

    cdef list positions(self, size_t placed, bint transposed):
        cdef:
            size_t i, prefix = self.length
            Rectangle *r
            list output
        # The first missing input index marks the end of a usable partial
        # result. The grid places consecutive entries in its sorted order.
        for i in range(placed, self.length):
            if self.rectangles[i].index < prefix:
                prefix = self.rectangles[i].index
        output = [None] * <Py_ssize_t>prefix
        for i in range(placed):
            r = &self.rectangles[i]
            if r.index < prefix:
                if transposed:
                    output[r.index] = (r.y, r.x)
                else:
                    output[r.index] = (r.x, r.y)
        if placed != self.length:
            raise PackingImpossibleError("Partial result", output)
        return output

    cdef bbox_size(self):
        cdef:
            long max_width = 0, max_height = 0, width_end, height_end
            Rectangle *r
            size_t i
        for i in range(self.length):
            r = &self.rectangles[i]
            if r.x == NO_POSITION or r.y == NO_POSITION:
                break
            if long_add_overflows(r.width, r.x):
                raise OverflowError("Rectangle x + width overflows C long")
            if long_add_overflows(r.height, r.y):
                raise OverflowError("Rectangle y + height overflows C long")
            width_end = r.width + r.x
            height_end = r.height + r.y
            if width_end > max_width:
                max_width = width_end
            if height_end > max_height:
                max_height = height_end
        return max_width, max_height

    cdef void rotate_all(self) nogil:
        cdef size_t i
        cdef Rectangle *r
        for i in range(self.length):
            r = &self.rectangles[i]
            r.width, r.height = r.height, r.width
            r.rotated = not r.rotated
            r.wide = r.width >= r.height
        self.sum_width, self.sum_height = self.sum_height, self.sum_width
        self.min_width, self.min_height = self.min_height, self.min_width
        self.max_width, self.max_height = self.max_height, self.max_width

    cdef bint exceeds_bounds(self, long width, long height) noexcept:
        cdef:
            long columns[SLICE_LIMIT + 1]
            long rows[SLICE_LIMIT + 1]
            long across, down
            long k, vertical = 0, horizontal = 0
            size_t i
            Rectangle *r
        if self.sum_width <= width or self.sum_height <= height:
            return False
        if (self.area - 1) // width >= height:
            return True
        # Every piece contains a min_width by min_height tile at its
        # origin. Two origins in the same tile cell would overlap.
        # The same limits bound how many pieces a line can cross.
        across = width // self.min_width
        down = height // self.min_height
        if ((<long>self.length - 1) // across >= down or
                (self.sum_height - 1) // across >= height or
                (self.sum_width - 1) // down >= width):
            return True
        if (self.max_width <= width // (SLICE_LIMIT + 1) and
                self.max_height <= height // (SLICE_LIMIT + 1)):
            return False
        # At most k pieces wider than width / (k + 1) can cross the
        # same horizontal line. Their combined heights cannot exceed
        # k times the box height. Check both axes for small k.
        for k in range(1, SLICE_LIMIT + 1):
            columns[k] = rows[k] = 0
        for i in range(self.length):
            r = &self.rectangles[i]
            k = width // r.width
            if k <= SLICE_LIMIT:
                columns[k] += r.height
            k = height // r.height
            if k <= SLICE_LIMIT:
                rows[k] += r.width
        for k in range(1, SLICE_LIMIT + 1):
            vertical += columns[k]
            horizontal += rows[k]
            # Avoid forming k * height or k * width near LONG_MAX.
            if ((vertical - 1) // k >= height or
                    (horizontal - 1) // k >= width):
                return True
        return False

    cdef bint height_order_matches_width(self) noexcept:
        cdef size_t i
        # Height ties already break by descending width (and vice versa).
        for i in range(1, self.length):
            if self.rectangles[i - 1].width < self.rectangles[i].width:
                return False
        return True

    cdef bint transpose_symmetric(self):
        # Called on height-sorted rectangles with symmetric bounds. Entire
        # sorted dimension sequences are equal after transposition precisely
        # when each shape has the same multiplicity as its transpose.
        cdef size_t i = 0, end, j, count
        cdef long w, h
        while i < self.length:
            w = self.rectangles[i].width
            h = self.rectangles[i].height
            end = i + 1
            while (end < self.length and self.rectangles[end].width == w and
                   self.rectangles[end].height == h):
                end += 1
            if w != h:
                count = 0
                for j in range(self.length):
                    if self.rectangles[j].width == h and self.rectangles[j].height == w:
                        count += 1
                if count != end - i:
                    return False
            i = end
        return True

    cdef void sort_by_width(self) nogil:
        qsort(<void*>(self.rectangles), self.length, sizeof(Rectangle), rectangle_width_cmp)

    cdef void sort_by_height(self) nogil:
        qsort(<void*>(self.rectangles), self.length, sizeof(Rectangle), rectangle_height_cmp)

    cdef void retry_order(self, long step) noexcept nogil:
        # Only used when no layout has succeeded. Reuse the unwritten
        # x coordinates for sort keys. A zero step tries narrow pieces
        # first. Otherwise try the widest group first.
        cdef size_t i
        cdef Rectangle *r
        for i in range(self.length):
            r = &self.rectangles[i]
            r.x = (self.max_width - r.width) // step if step else r.width
        qsort(self.rectangles, self.length, sizeof(Rectangle), width_group_cmp)

    cdef void sort_by_area(self) nogil:
        qsort(<void*>(self.rectangles), self.length, sizeof(Rectangle), rectangle_area_cmp)

    cdef void translate(self, long x, long y) nogil:
        cdef size_t i
        cdef Rectangle *r
        for i in range(self.length):
            r = &self.rectangles[i]
            if long_add_overflows(r.x, x) or long_add_overflows(r.y, y):
                with gil:
                    raise OverflowError(
                        f"Rectangle translation overflows C long (dx={x}, dy={y})"
                    )
            r.x += x
            r.y += y


cdef class Grid:

    cdef:
        Py_ssize_t length
        CGrid *cgrid

    def __cinit__(self, size_t size, long width=0, long height=0):
        self.cgrid = packing_grid_alloc(size, width, height)
        if not self.cgrid:
            raise MemoryError("Failed to allocate grid")

    def __dealloc__(self):
        if self.cgrid != NULL:
            grid_free(self.cgrid)

    cdef (long, long) search_bbox(
            self, RectangleSet rset, BBoxRestrictions *bbr,
            bint sampled, bint by_width, long slack):
        cdef long status
        if self.cgrid.size - 1 != rset.length:
            raise PackingImpossibleError(
                (
                    "Rectangle count differs from allocated grid size "
                    f"(grid={self.cgrid.size}, rectangles={rset.length})"
                ),
                [],
            )
        assert bbr.min_width == rset.max_width
        assert bbr.min_height == rset.max_height
        with nogil:
            if sampled:
                status = grid_search_sampled(self.cgrid, rset.rectangles,
                                             bbr, by_width, slack)
            else:
                status = grid_search_bbox(self.cgrid, rset.rectangles, bbr)
        if status == GRID_SEARCH_NO_MEMORY:
            raise MemoryError("Failed to grow gap storage")
        if status >= 0:
            return self.cgrid.width, self.cgrid.height
        # A skipped sweep may leave the previous trial in the grid.
        return 0, 0

    cdef Py_ssize_t pack(self, RectangleSet rset, long width, long height) except -1:
        cdef size_t placed
        if self.cgrid.size <= rset.length:
            raise PackingImpossibleError(
                (
                    "Too many rectangles for allocated grid size "
                    f"(grid={self.cgrid.size}, rectangles={rset.length})"
                ),
                [],
            )
        with nogil:
            self.cgrid.width = width
            self.cgrid.height = height
            placed = grid_pack_positions(self.cgrid, rset.rectangles, rset.length)
        if placed == SIZE_MAX:
            raise MemoryError("Failed to grow gap storage")
        return placed

    cdef list retry_orders(self, RectangleSet rset, long width, long height):
        # Enter in the final, transposed orientation. Try narrow pieces
        # first, then height order within progressively narrower groups.
        cdef long root = math.isqrt(rset.length)
        cdef long step, previous, w, h, area, best = LONG_MAX
        cdef int axis, scale
        cdef list result = None
        for axis in range(2):
            previous = -1
            for scale in range(5):
                step = 1 + (rset.max_width - 1) // (root * scale) if scale else 0
                if step == 1:  # Ordinary width order was already tried.
                    break
                if step == previous:
                    continue
                previous = step
                with nogil:
                    rset.retry_order(step)
                if self.pack(rset, width, height) == <Py_ssize_t>rset.length:
                    w, h = rset.bbox_size()
                    area = safe_bbox_area(w, h)
                    if result is None or area < best:
                        result = rset.positions(rset.length, axis == 0)
                        best = area
                        if area == rset.area:
                            return result
            rset.rotate_all()
            width, height = height, width
        # Restore the order used to recover the partial input prefix.
        if result is None:
            rset.sort_by_width()
        return result


cdef list pack_pair(RectangleSet rset, long max_width, long max_height):
    # A pair must be separated along x or y. Compare the two compact
    # layouts after cancelling max_width_of_pair * max_height_of_pair.
    # Each remaining product is bounded by an individual rectangle's area.
    cdef Rectangle *rectangles = rset.rectangles
    # Place the height-sorted pair, returning coordinates in input order.
    cdef bint second_at_origin = rectangle_height_cmp(&rectangles[0], &rectangles[1]) > 0
    if rset.sum_width <= max_width:
        if (rset.sum_height > max_height or
                rset.min_width * rset.max_height <= rset.max_width * rset.min_height):
            if second_at_origin:
                return [(rectangles[1].width, 0), (0, 0)]
            return [(0, 0), (rectangles[0].width, 0)]
    if rset.sum_height <= max_height:
        if second_at_origin:
            return [(0, rectangles[1].height), (0, 0)]
        return [(0, 0), (0, rectangles[0].height)]
    raise PackingImpossibleError("Partial result", [(0, 0)])


cdef list pack_three(RectangleSet rset, long max_width, long max_height):
    # Of the three pairwise separations, at least two use the same axis.
    # Along that axis the common rectangle is either between the other
    # two (one strip) or to one side of them (a strip or a stacked pair).
    # Enumerate these layouts in both orientations, keeping input indices.
    cdef:
        int axis, i, j, k, best_axis = 0
        long width[3]
        long height[3]
        long x[3]
        long y[3]
        long box_w, box_h, limit_w, limit_h, area, best_area = LONG_MAX
    for axis in range(2):
        limit_w = max_height if axis else max_width
        limit_h = max_width if axis else max_height
        for i in range(3):
            width[i] = rset.rectangles[i].height if axis else rset.rectangles[i].width
            height[i] = rset.rectangles[i].width if axis else rset.rectangles[i].height

        box_w = width[0] + width[1] + width[2]
        box_h = max(height[0], height[1], height[2])
        if box_w <= limit_w and box_h <= limit_h:
            area = safe_bbox_area(box_w, box_h)
            if area < best_area:
                best_area, best_axis = area, axis
                x[0], x[1], x[2] = 0, width[0], width[0] + width[1]
                y[0], y[1], y[2] = 0, 0, 0

        for i in range(3):
            j, k = (i + 1) % 3, (i + 2) % 3
            box_w = width[i] + max(width[j], width[k])
            box_h = max(height[i], height[j] + height[k])
            if box_w <= limit_w and box_h <= limit_h:
                area = safe_bbox_area(box_w, box_h)
                if area < best_area:
                    best_area, best_axis = area, axis
                    x[i], x[j], x[k] = 0, width[i], width[i]
                    y[i], y[j], y[k] = 0, 0, height[j]
    # Keep the ordinary partial-result and overflow handling when no
    # layout has a representable area strictly below LONG_MAX.
    if best_area == LONG_MAX:
        return None
    if best_axis:
        return [(y[i], x[i]) for i in range(3)]
    return [(x[i], y[i]) for i in range(3)]


cdef list pack_strip(RectangleSet rset, bint horizontal):
    cdef size_t i
    cdef long offset = 0
    cdef list output = []
    for i in range(rset.length):
        if horizontal:
            output.append((offset, 0))
            offset += rset.rectangles[i].width
        else:
            output.append((0, offset))
            offset += rset.rectangles[i].height
    return output


@cython.cdivision(True)
cdef list pack_identical(RectangleSet rset, long max_width, long max_height):
    # For equal w*h tiles, binning each origin by (x // w, y // h)
    # gives a distinct cell per tile. A regular grid attains this bound.
    cdef:
        long w = rset.max_width, h = rset.max_height
        long count = <long>rset.length  # <= sum_width, already checked
        long max_cols = min(max_width // w, count)
        long max_rows = min(max_height // h, count)
        long min_cols = 1 + (count - 1) // max_rows
        long columns = max_cols, cols = max_cols, rows, waste, i, placed = count
        long best_waste = count
    if min_cols > max_cols:
        placed = max_cols * max_rows  # strictly less than count
    else:
        while cols >= min_cols:
            # Visit wider grids first to break ties. At a fixed row count,
            # only the fewest feasible columns can minimize empty cells.
            rows = 1 + (count - 1) // cols
            cols = max(min_cols, 1 + (count - 1) // rows)
            # rows * cols can exceed LONG_MAX. Count empty cells without
            # forming that product.
            waste = cols - 1 - ((count - 1) % cols)
            if waste < best_waste:
                columns = cols
                best_waste = waste
                if waste == 0:
                    break
            cols -= 1
    output = [((i % columns) * w, (i // columns) * h) for i in range(placed)]
    if placed < count:
        raise PackingImpossibleError("Partial result", output)
    return output


def pack(sizes, long max_width, long max_height):
    """Pack rectangles using direct layouts, a skyline and a grid.

    The grid considers width and height order along both axes. Larger
    inputs can use a best-fit skyline and a sampled grid search. All
    returned coordinates correspond to the original input orientation.

    If ``max_width`` is negative, it will be ignored.  Same for
    ``max_height``.

    If ``max_width`` or ``max_height`` is too restrictive, a
    ``PackingImpossibleError`` exception might be issued.
    """
    return _pack_impl(sizes, max_width, max_height, False)


def _pack_rounded(sizes, long max_width, long max_height):
    return _pack_impl(sizes, max_width, max_height, True)


cdef list _pack_impl(sizes, long max_width, long max_height, bint rounded):
    cdef:
        long area = LONG_MAX
        long w = 0, h = 0, best_w = 0, best_h = 0
        long slack = 0
        int axis, order
        bint same_order, symmetric
        bint use_skyline = False, sampled = False, impossible = False
        bint many_layers, accept_dense
        bint transposed = False, by_width = False
        bint best_transposed = True, best_by_width = True
        BBoxRestrictions bbr

    # Direct core callers need the same snapshot before the empty-input check.
    sizes = tuple(sizes)
    n = len(sizes)
    if n == 0:
        return list()

    # Ties in rounded area can differ in true area after rescaling.
    # Preserve the small-input search on lossy retries. Large inputs
    # need the same adaptive search even when C long is only 32 bits.
    cdef bint preserve_search = rounded and n < SAMPLE_FROM
    cdef RectangleSet rset = RectangleSet(sizes)

    if max_width < 0:
        max_width = rset.sum_width
    elif max_width == 0:
        raise PackingImpossibleError("max_width zero", list())
    elif max_width < rset.max_width:
        raise PackingImpossibleError("max_width less than widest rectangle", list())

    if max_height < 0:
        max_height = rset.sum_height
    elif max_height == 0:
        raise PackingImpossibleError("max_height zero", list())
    elif max_height < rset.max_height:
        raise PackingImpossibleError("max_height less than highest rectangle", list())

    if not preserve_search:
        if n == 1:
            return [(0, 0)]
        if n == 2:
            return pack_pair(rset, max_width, max_height)
        # If every height exceeds half the limit, no two rectangles
        # can overlap in x. A single row attains the width lower bound.
        if (rset.sum_width <= max_width and
                (rset.min_height == rset.max_height or rset.min_height > max_height // 2)):
            return pack_strip(rset, True)
        if rset.min_width == rset.max_width and rset.min_height == rset.max_height:
            return pack_identical(rset, max_width, max_height)
        if (rset.sum_height <= max_height and
                (rset.min_width == rset.max_width or rset.min_width > max_width // 2)):
            return pack_strip(rset, False)

        if n == 3:
            positions = pack_three(rset, max_width, max_height)
            if positions is not None:
                return positions
        # A skyline works best with room for several layers. Skip it
        # when one or two large pieces dominate the enclosing box.
        many_layers = n >= 100 and rset.area // rset.max_width // rset.max_height >= 2
        sampled = n >= SAMPLE_FROM and (many_layers or n >= 1024)
        # With small integer dimensions there are few box areas close
        # to a perfect fit. Keep looking for one even at high density.
        accept_dense = sampled and (n >= 1024 or rset.area >= 1024 * 1024)
        if accept_dense:
            # Stop the grid at a density of at least 999 / 1000.
            slack = rset.area // 999
        impossible = rset.exceeds_bounds(max_width, max_height)
        if many_layers and not impossible:
            with nogil:
                area = skyline_pack(rset.rectangles, rset.length, rset.area,
                                    max_width, max_height)
            if area < 0:
                raise MemoryError("Failed to allocate skyline")
            if area:
                # Integer form of occupied / area >= 399 / 400.
                if area == rset.area or (accept_dense and area - rset.area <= rset.area // 399):
                    return rset.positions(rset.length, False)
                use_skyline = True
            else:
                area = LONG_MAX

    grid = Grid(rset.length + 1, 0, 0)
    if preserve_search:
        grid.cgrid.exact_events = 0
    else:
        grid.cgrid.min_area = rset.area
        if rset.area // rset.max_width < rset.max_height:
            # The widest and tallest pieces must be distinct. They
            # separate on at least one axis, so extend that dimension
            # by at least the shortest corresponding side. Both sums
            # fit in the validated dimension totals.
            grid.cgrid.min_area = min(
                safe_bbox_area(rset.max_width + rset.min_width, rset.max_height),
                safe_bbox_area(rset.max_width, rset.max_height + rset.min_height),
            )
            # The geometric limit can be much larger than occupied area.
            slack = 0
    bbr = BBoxRestrictions(
        min_width=rset.max_width,
        max_width=max_width,
        min_height=rset.max_height,
        max_height=max_height,
        max_area=area
    )
    # When all trials fail, replay the last (transposed, width-sorted)
    # strategy in the full user box to recover its valid input prefix.
    best_w = max_height
    best_h = max_width
    if impossible:
        # The pieces cannot all fit. Go straight to the same
        # prefix replay as after four failed searches.
        rset.sort_by_height()
        rset.rotate_all()
        placed = grid.pack(rset, best_w, best_h)
        return rset.positions(placed, True)
    if sampled:
        rset.sort_by_width()
        by_width = True
    else:
        rset.sort_by_height()
    same_order = grid.cgrid.exact_events and rset.height_order_matches_width()
    symmetric = (grid.cgrid.exact_events and rset.sum_width == rset.sum_height and
                 rset.max_width == rset.max_height and
                 min(max_width, rset.sum_width) == min(max_height, rset.sum_height) and
                 rset.transpose_symmetric())

    for axis in range(1 if symmetric else 2):
        if axis:
            # The last order becomes the first one on the swapped axes.
            rset.rotate_all()
            transposed = True
            by_width = not by_width
            bbr.min_width, bbr.max_width = rset.max_width, max_height
            bbr.min_height, bbr.max_height = rset.max_height, max_width
        for order in range(1 if same_order else 2):
            if order:
                if by_width:
                    rset.sort_by_height()
                else:
                    rset.sort_by_width()
                by_width = not by_width
            w, h = grid.search_bbox(rset, &bbr, sampled, by_width, slack)
            area = safe_bbox_area(w, h)
            if 0 < area < bbr.max_area:
                use_skyline = False
                bbr.max_area = area
                best_w, best_h = w, h
                best_transposed, best_by_width = transposed, by_width
                if area - grid.cgrid.min_area <= slack:
                    placed = grid.pack(rset, w, h)
                    return rset.positions(placed, transposed)

    if use_skyline:
        # Sorting moved the coordinates with the original input indices.
        return rset.positions(rset.length, False)
    if transposed != best_transposed:
        rset.rotate_all()
        by_width = not by_width
    if by_width != best_by_width and not same_order:
        if best_by_width:
            rset.sort_by_width()
        else:
            rset.sort_by_height()
    if (not preserve_search and bbr.max_area == LONG_MAX and n <= 2048 and
            rset.area // best_w < best_h):
        positions = grid.retry_orders(rset, best_w, best_h)
        if positions is not None:
            return positions
    placed = grid.pack(rset, best_w, best_h)
    if placed < rset.length and not preserve_search:
        # A failed replay still holds the valid input prefix.
        with nogil:
            if join_tiles(rset.rectangles, rset.length, best_w, best_h):
                placed = rset.length
    return rset.positions(placed, best_transposed)



def bbox_size(sizes, positions) -> Tuple[int, int]:
    """Return bounding box size (width, height) of packed rectangles.

    Useful for evaluating the result of :py:func:`rpack.pack`.

    Example::

        >>> import rpack

        >>> sizes = [(58, 206), (231, 176), (35, 113), (46, 109)]
        >>> positions = rpack.pack(sizes)

        >>> bbox_size(sizes, positions)
        (335, 222)

    :param sizes: List of rectangle sizes (width, height).
    :type sizes: List[Tuple[int, int]]

    :param positions: List of rectangle positions (x, y).
    :type positions: List[Tuple[int, int]]

    :return: Size (width, height) of bounding box covering rectangles
             having `sizes` and `positions`.
    :rtype: Tuple[int, int]
    """
    cdef long max_width = 0, max_height = 0, w, h, x, y, width_end, height_end
    for i in range(len(sizes)):
        w, h = sizes[i]
        x, y = positions[i]
        if long_add_overflows(w, x):
            raise OverflowError("Rectangle x + width overflows C long")
        if long_add_overflows(h, y):
            raise OverflowError("Rectangle y + height overflows C long")
        width_end = w + x
        height_end = h + y
        if width_end > max_width:
            max_width = width_end
        if height_end > max_height:
            max_height = height_end
    return max_width, max_height


def packing_density(sizes, positions) -> float:
    """Return packing density of packed rectangles.

    Useful for evaluating the result of :py:func:`rpack.pack`.

    Example::

        >>> import rpack

        >>> sizes = [(58, 206), (231, 176), (35, 113), (46, 109)]
        >>> positions = rpack.pack(sizes)

        >>> packing_density(sizes, positions)
        0.8279279279279279

    :param sizes: List of rectangle sizes (width, height).
    :type sizes: List[Tuple[int, int]]

    :param positions: List of rectangle positions (x, y).
    :type positions: List[Tuple[int, int]]

    :return: Packing density as a fraction in the interval [0, 1],
             where 1 means that the bounding box area equals the sum
             of the areas of the rectangles packed, i.e. perfect
             packing.
    :rtype: float
    """
    w, h = bbox_size(sizes, positions)
    area_bounding_box = w*h
    area_rectangles = sum(w*h for w, h in sizes)
    return area_rectangles/area_bounding_box


def overlapping(sizes, positions):
    """Return indices of overlapping rectangles, else ``None``.

    Mainly used for test cases.

    Example::

        >>> sizes = [(10, 10), (10, 10)]

        >>> positions = [(0, 0), (10, 10)]
        >>> overlapping(sizes, positions) is None
        True

        >>> positions = [(0, 0), (5, 5)]
        >>> overlapping(sizes, positions)
        (0, 1)

    :param sizes: List of rectangle sizes (width, height).
    :type sizes: List[Tuple[int, int]]

    :param positions: List of rectangle positions (x, y).
    :type positions: List[Tuple[int, int]]

    :return: Return indices (i, j) if i-th and j-th rectangle overlap
             (first case found).  Return ``None`` if no rectangles
             overlap.
    :rtype: Union[None, Tuple[int, int]]
    """
    cdef:
        long w1, h1, x1, y1, x1_end, y1_end
        long w2, h2, x2, y2, x2_end, y2_end
        bint disjoint_in_x, disjoint_in_y
        Py_ssize_t n = len(sizes)
    for i in range(n):
        w1, h1 = sizes[i]
        x1, y1 = positions[i]
        if long_add_overflows(x1, w1):
            raise OverflowError("Rectangle x + width overflows C long")
        if long_add_overflows(y1, h1):
            raise OverflowError("Rectangle y + height overflows C long")
        x1_end = x1 + w1
        y1_end = y1 + h1
        for j in range(n):
            if j == i:
                continue
            w2, h2 = sizes[j]
            x2, y2 = positions[j]
            if long_add_overflows(x2, w2):
                raise OverflowError("Rectangle x + width overflows C long")
            if long_add_overflows(y2, h2):
                raise OverflowError("Rectangle y + height overflows C long")
            x2_end = x2 + w2
            y2_end = y2 + h2
            disjoint_in_x = (x1_end <= x2 or x2_end <= x1)
            disjoint_in_y = (y1_end <= y2 or y2_end <= y1)
            if not (disjoint_in_x or disjoint_in_y):
                return (i, j)
    return None
