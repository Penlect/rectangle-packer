/* Best-fit strip packing. At the lowest open step of a skyline, choose
   the widest remaining piece that fits, optionally matching a neighbor's
   height. Unlike the grid this never goes back to fill enclosed holes. */
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

#include "rpackcore.h"

typedef struct {
    long width, height;
    size_t index, transpose, next;
} Piece;

typedef struct step {
    long x, y;
    struct step *left, *right;
} Step;

typedef struct {
    Step *steps;
    Step **heap;
    size_t length;
    long best_waste;
} Skyline;

/* A heap orders steps by height, then from left to right. The linked
   list in x order gives both neighbors without a second search. */
static int lower(const Step *a, const Step *b)
{
    return a->y < b->y || (a->y == b->y && a->x < b->x);
}

static void push(Skyline *line, Step *step)
{
    size_t i = line->length++;
    while (i && lower(step, line->heap[(i - 1) / 2])) {
        line->heap[i] = line->heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    line->heap[i] = step;
}

static Step *pop(Skyline *line)
{
    Step **heap = line->heap;
    Step *first = heap[0], *last = heap[--line->length];
    size_t i = 0;
    while (2 * i + 1 < line->length) {
        size_t child = 2 * i + 1;
        if (child + 1 < line->length && lower(heap[child + 1], heap[child]))
            ++child;
        if (!lower(heap[child], last))
            break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return first;
}

static int wider(const void *p, const void *q)
{
    const Piece *a = p, *b = q;
    if (a->width != b->width)
        return a->width > b->width ? -1 : 1;
    if (a->height != b->height)
        return a->height > b->height ? -1 : 1;
    return (a->index > b->index) - (a->index < b->index);
}

/* Find the first unused entry at or after the descending lower bound
   (width, height). An unused piece points to itself. Path compression
   skips runs of used pieces, with n marking the end of the array. */
static Piece *lookup(Piece *pieces, size_t n, long width, long height)
{
    size_t i = 0, end = n;
    while (i < end) {
        size_t mid = i + (end - i) / 2;
        if (pieces[mid].width > width ||
            (pieces[mid].width == width && pieces[mid].height > height))
            i = mid + 1;
        else
            end = mid;
    }
    while (i < n && pieces[i].next != i) {
        size_t next = pieces[i].next;
        if (next < n)
            pieces[i].next = pieces[next].next;
        i = pieces[i].next;
    }
    return i == n ? NULL : pieces + i;
}

static Piece *choose(Piece *wide, Piece *tall, size_t n,
                     long gap, long left, long right)
{
    Piece *best = lookup(wide, n, gap, LONG_MAX);
    if (!best || !tall || best->height == left || best->height == right)
        return best;

    /* Try to level a step without giving up an exact width fit. The
       second index is the first with the two dimensions swapped. */
    long sides[] = { left, right };
    Piece *match = NULL;
    for (int i = 0; i < 2; ++i) {
        if (!sides[i] || (i && left == right))
            continue;
        Piece *p = lookup(tall, n, sides[i], gap);
        if (p && p->width == sides[i]) {
            Piece *q = wide + p->transpose;
            if (!match || wider(q, match) < 0)
                match = q;
        }
    }
    if (match && (best->width < gap || match->width == gap))
        return match;
    return best;
}

/* Return the occupied bounding area or zero for a failed trial. Write
   positions only on the final replay. */
static long trial(Skyline *line, Piece *wide, Piece *tall, size_t n,
                  long width, long limit, Rectangle *out, int transposed)
{
    long used_w = 0, used_h = 0;
    long budget = line->best_waste;
    size_t used = 0, count = 1;
    Step *spare = NULL;
    for (size_t i = 0; i < n; ++i) {
        wide[i].next = i;
        if (tall)
            tall[i].next = i;
    }
    line->length = 0;
    line->steps[0] = (Step){0};
    push(line, line->steps);

    while (used < n) {
        Step *step = pop(line);
        /* Defer merging until this level is lowest. An equal neighbor
           on the right is now necessarily next in the heap. */
        while (step->right && step->right->y == step->y) {
            Step *same = pop(line);
            assert(same == step->right);
            step->right = same->right;
            if (step->right)
                step->right->left = step;
            /* The removed step has left both lists. Reuse its storage
               for the next split without moving any live neighbor. */
            same->right = spare;
            spare = same;
        }

        long x = step->x, y = step->y;
        long end = step->right ? step->right->x : width;
        long left = step->left ? step->left->y - y : 0;
        long right = step->right ? step->right->y - y : 0;
        Piece *piece = choose(wide, tall, n, end - x, left, right);
        if (!piece) {
            /* The full strip fits every piece. Here we have at least
               one neighbor. Raising to the nearer one closes a gap. */
            assert(left || right);
            long rise = !right || (left && left < right) ? left : right;
            /* Once both walls are occupied, closed gaps are strictly
               inside the final box. Discard a trial that cannot beat
               the incumbent, without multiplying past LONG_MAX. */
            if (used_w == width && budget != LONG_MAX) {
                if (rise > (budget - 1) / (end - x))
                    return 0;
                budget -= rise * (end - x);
            }
            step->y += rise;
            push(line, step);
            continue;
        }

        long w = piece->width, h = piece->height;
        if (h > limit - y)
            return 0;
        ++piece->next;
        if (tall)
            ++tall[piece->transpose].next;
        if (w < end - x) {
            /* Prefer an exact step match, then an outer wall. */
            int align_right = left && (!right ||
                                labs(left - h) > labs(right - h));
            if (left == h || right == h)
                align_right = right == h && left != h;
            Step *split;
            if (spare) {
                split = spare;
                spare = spare->right;
            } else {
                split = line->steps + count++;
            }
            *split = (Step){align_right ? end - w : x + w, y,
                            step, step->right};
            if (split->right)
                split->right->left = split;
            step->right = split;
            push(line, align_right ? step : split);
            if (align_right) {
                step = split;
                x = step->x;
            }
        }
        step->y = y + h;
        push(line, step);
        if (x + w > used_w)
            used_w = x + w;
        if (y + h > used_h)
            used_h = y + h;
        if (out) {
            out[piece->index].x = transposed ? y : x;
            out[piece->index].y = transposed ? x : y;
        }
        ++used;
    }
    if (!used_h || used_w > LONG_MAX / used_h)
        return 0;
    return used_w * used_h;
}

/* Probe the narrowest admissible strip through three times that
   width, clipped to the actual bound. Also try the width that pairs
   widest with narrowest, second widest with second narrowest, etc.
   This is especially useful for almost equal sizes. */
#define WIDTH_INTERVALS 16
static size_t strip_widths(const Piece *wide, size_t n, long low, long high,
                           long *widths)
{
    size_t count = 0;
    long paired = 0;
    for (size_t i = 0; i < n / 2; ++i) {
        /* Distinct indices, so the sum fits the validated total. */
        long sum = wide[i].width + wide[n - 1 - i].width;
        if (sum > paired)
            paired = sum;
    }
    if (low <= paired && paired <= high)
        widths[count++] = paired;

    long span = high - low;
    if (span / 2 >= low)
        span = 2 * low;
    long steps = span < WIDTH_INTERVALS ? span : WIDTH_INTERVALS;
    for (long i = 0; i <= steps; ++i) {
        /* Compute floor(i * span / steps) without forming i * span. */
        long width = low;
        if (steps)
            width += i * (span / steps) + i * (span % steps) / steps;
        if (width != paired)
            widths[count++] = width;
    }
    return count;
}

long skyline_pack(Rectangle *sizes, size_t n, long occupied,
                  long max_width, long max_height)
{
    Piece *orders[2];
    Skyline line = {0};
    long best = 0, best_width = 0;
    long widths[2][WIDTH_INTERVALS + 2], widest = 0;
    size_t counts[2] = {0, 0};
    int best_axis = 0, best_match = 0;
    int symmetric = max_width == max_height;
    const long limits[] = {max_width, max_height};

    /* The initial step and at most one split per placement. */
    if (!n || max_width <= 0 || max_height <= 0)
        return 0;
    if (n >= SIZE_MAX / sizeof(Step) || n > SIZE_MAX / sizeof(Piece) / 2)
        return -1;
    line.best_waste = LONG_MAX;
    orders[0] = malloc(2 * n * sizeof(Piece));
    if (!orders[0])
        return -1;
    orders[1] = orders[0] + n;
    for (size_t i = 0; i < n; ++i) {
        long w = sizes[i].width, h = sizes[i].height;
        orders[0][i] = (Piece){w, h, i, 0, 0};
        orders[1][i] = (Piece){h, w, i, 0, 0};
    }
    for (int axis = 0; axis < 2; ++axis)
        qsort(orders[axis], n, sizeof(Piece), wider);
    /* Temporarily use next for the inverse permutation. */
    for (size_t i = 0; i < n; ++i)
        orders[0][orders[1][i].index].next = i;
    for (size_t i = 0; i < n; ++i) {
        size_t j = orders[0][orders[0][i].index].next;
        orders[0][i].transpose = j;
        orders[1][j].transpose = i;
        if (orders[0][i].width != orders[1][i].width ||
            orders[0][i].height != orders[1][i].height)
            symmetric = 0;
    }

    for (int axis = 0; axis < (symmetric ? 1 : 2); ++axis) {
        Piece *wide = orders[axis], *tall = orders[1 - axis];
        long high = limits[axis], limit = limits[1 - axis];
        long low = 1 + (occupied - 1) / limit;
        if (low < wide[0].width)
            low = wide[0].width;
        if (low > high)
            continue;
        /* When only one dimension is tightly constrained, prefer the
           narrow strip. A very wide skyline leaves a ragged top edge. */
        long other_low = 1 + (occupied - 1) / high;
        if (low / wide[0].width >= 4 && other_low / tall[0].width < 2)
            continue;

        counts[axis] = strip_widths(wide, n, low, high, widths[axis]);
        for (size_t i = 0; i < counts[axis]; ++i)
            if (widths[axis][i] > widest)
                widest = widths[axis][i];
    }

    /* Each live step spans at least one integer unit. Narrow strips
       can use much less space than the general bound of n + 1. */
    if (!widest)
        goto done;
    size_t capacity = (unsigned long)widest < n + 1 ? (size_t)widest : n + 1;
    line.steps = malloc(capacity * sizeof(Step));
    line.heap = malloc(capacity * sizeof(Step *));
    if (!line.steps || !line.heap) {
        best = -1;
        goto done;
    }
    for (int axis = 0; axis < 2; ++axis) {
        Piece *wide = orders[axis], *tall = orders[1 - axis];
        long limit = limits[1 - axis];
        for (size_t i = 0; i < counts[axis]; ++i) {
            for (int match = 0; match <= 1; ++match) {
                long area = trial(&line, wide, match ? tall : NULL, n,
                                  widths[axis][i], limit, NULL, axis);
                if (area && (!best || area < best)) {
                    best = area;
                    best_width = widths[axis][i];
                    best_axis = axis;
                    best_match = match;
                    line.best_waste = area - occupied;
                    /* At 99.9% density the remaining potential is small. */
                    if (area - occupied <= occupied / 999)
                        goto replay;
                }
            }
        }
    }
  replay:
    if (best) {
        line.best_waste = LONG_MAX;
        long area = trial(&line, orders[best_axis],
                          best_match ? orders[1 - best_axis] : NULL,
                          n, best_width, limits[1 - best_axis], sizes, best_axis);
        assert(area == best);
        (void)area;
    }
  done:
    free(line.steps);
    free(line.heap);
    free(orders[0]);
    return best;
}
