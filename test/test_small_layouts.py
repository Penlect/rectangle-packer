"""Check compact layouts against independent integer placement enumeration."""

import ctypes
import itertools
import random
import unittest

import rpack


def minimum_area(sizes, max_width, max_height):
    """Enumerate all origins. A bit represents one occupied unit square."""
    choices = []
    for w, h in sizes:
        mask = sum(((1 << w) - 1) << (y * max_width) for y in range(h))
        choices.append([
            (mask << (x + y * max_width), x + w, y + h)
            for x in range(max_width - w + 1)
            for y in range(max_height - h + 1)
        ])
    best = None
    for placement in itertools.product(*choices):
        occupied = 0
        for mask, _, _ in placement:
            if occupied & mask:
                break
            occupied |= mask
        else:
            area = max(x for _, x, _ in placement) * max(y for _, _, y in placement)
            if best is None or area < best:
                best = area
    return best


class TestSmallLayouts(unittest.TestCase):
    def test_pairs_and_triples_are_optimal_within_bounds(self):
        rng = random.Random(74102)
        for count in (2, 3):
            for _ in range(80):
                sizes = [(rng.randint(1, 3), rng.randint(1, 3)) for _ in range(count)]
                width, height = rng.randint(1, 5), rng.randint(1, 5)
                with self.subTest(sizes=sizes, width=width, height=height):
                    best = minimum_area(sizes, width, height)
                    if best is None:
                        with self.assertRaises(rpack.PackingImpossibleError) as caught:
                            rpack.pack(sizes, width, height)
                        positions = caught.exception.args[1]
                        self.assertLess(len(positions), count)
                    else:
                        positions = rpack.pack(sizes, width, height)
                        self.assertEqual(len(positions), count)
                    prefix = sizes[:len(positions)]
                    w, h = rpack.bbox_size(prefix, positions)
                    self.assertLessEqual(w, width)
                    self.assertLessEqual(h, height)
                    self.assertTrue(all(x >= 0 and y >= 0 for x, y in positions))
                    self.assertIsNone(rpack.overlapping(prefix, positions))
                    if best is not None:
                        self.assertEqual(w * h, best)

    def test_pair_compares_areas_larger_than_c_long(self):
        side = (1 << (8 * ctypes.sizeof(ctypes.c_long) - 1)) // 8
        sizes = [(side, 2), (1, side)]
        positions = rpack.pack(sizes)
        self.assertEqual(rpack.bbox_size(sizes, positions), (side + 1, side))
        self.assertIsNone(rpack.overlapping(sizes, positions))

    def test_horizontal_pair_places_taller_rectangle_first(self):
        self.assertEqual(rpack.pack([(30, 10), (20, 12)]), [(20, 0), (0, 0)])

    def test_horizontal_pair_placement_order(self):
        self.assertEqual(rpack.pack([(20, 10), (30, 10)]), [(30, 0), (0, 0)])
        self.assertEqual(rpack.pack([(30, 10), (20, 10)]), [(0, 0), (30, 0)])

    def test_vertical_pair_placement_order(self):
        self.assertEqual(rpack.pack([(1, 1), (1, 2)]), [(0, 2), (0, 0)])
        self.assertEqual(rpack.pack([(1, 2), (1, 1)]), [(0, 0), (0, 2)])

    def test_vertical_pair_breaks_height_tie_by_area(self):
        self.assertEqual(rpack.pack([(1, 2), (3, 2)], max_width=3), [(0, 2), (0, 0)])
        self.assertEqual(rpack.pack([(3, 2), (1, 2)], max_width=3), [(0, 0), (0, 2)])

    def test_nonbinding_strip_reaches_full_density(self):
        sizes = [(7, h) for h in (6, 1, 1, 4)]
        for oriented in (sizes, [(h, w) for w, h in sizes]):
            positions = rpack.pack(oriented)
            self.assertEqual(rpack.packing_density(oriented, positions), 1.0)
            self.assertIsNone(rpack.overlapping(oriented, positions))

    def test_strip_forced_by_opposite_bound(self):
        sizes = [(6, 3), (7, 4), (9, 2), (6, 5)]
        for transpose in (False, True):
            oriented = [(h, w) for w, h in sizes] if transpose else sizes
            limits = (14, 11) if transpose else (11, 14)
            positions = rpack.pack(oriented, *limits)
            self.assertEqual(rpack.bbox_size(oriented, positions),
                             (14, 9) if transpose else (9, 14))
            self.assertIsNone(rpack.overlapping(oriented, positions))

    def test_half_width_can_still_share_a_row(self):
        sizes = [(5, 2), (5, 2), (9, 3), (10, 4)]
        positions = rpack.pack(sizes, max_width=10)
        self.assertEqual(rpack.bbox_size(sizes, positions), (10, 9))
        self.assertIsNone(rpack.overlapping(sizes, positions))

    def test_identical_rectangles_prefer_a_wider_grid(self):
        sizes = [(100, 60)] * 8
        for width, height in ((200, 240), (400, 120)):
            with self.subTest(max_width=width):
                positions = rpack.pack(sizes, max_width=width, max_height=480)
                self.assertEqual(rpack.bbox_size(sizes, positions), (width, height))
                self.assertIsNone(rpack.overlapping(sizes, positions))

    def test_grid_minimizes_empty_cells(self):
        for count in (13, 17, 25):
            sizes = [(3, 5)] * count
            for cols, rows in ((4, 4), (6, 3), (3, 7)):
                width, height = 3 * cols + 2, 5 * rows + 1
                with self.subTest(count=count, cols=cols, rows=rows):
                    if count > cols * rows:
                        with self.assertRaises(rpack.PackingImpossibleError) as caught:
                            rpack.pack(sizes, width, height)
                        positions = caught.exception.args[1]
                        self.assertEqual(len(positions), cols * rows)
                    else:
                        positions = rpack.pack(sizes, width, height)
                        self.assertEqual(len(positions), count)
                        best_cols, best_rows = min(
                            ((c, r) for c in range(1, cols + 1)
                             for r in range(1, rows + 1) if c * r >= count),
                            key=lambda grid: (grid[0] * grid[1], -grid[0]),
                        )
                        self.assertEqual(
                            rpack.bbox_size(sizes, positions), (3 * best_cols, 5 * best_rows),
                        )
                    self.assertIsNone(rpack.overlapping(sizes[:len(positions)], positions))
                    self.assertTrue(all(0 <= x <= width - 3 and 0 <= y <= height - 5
                                        for x, y in positions))

    def test_lossy_scaling_preserves_true_area_of_tied_layouts(self):
        factor = 1 << (8 * ctypes.sizeof(ctypes.c_long))
        sizes = [(factor - 9, factor - 5), (2 * factor - 1, 2 * factor - 2)]
        positions = rpack.pack(sizes, max_height=2 * factor)
        width, height = rpack.bbox_size(sizes, positions)
        self.assertEqual(height, 2 * factor - 2)
        self.assertLessEqual(width, 3 * factor - 9)
        self.assertIsNone(rpack.overlapping(sizes, positions))
