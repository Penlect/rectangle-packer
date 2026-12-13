"""Check layouts across the skyline and grid search paths."""

import ctypes
import math
import random
import unittest

import rpack


class TestAdaptivePacking(unittest.TestCase):
    def check_layout(self, sizes, width=None, height=None):
        snapshot = list(sizes)
        positions = rpack.pack(sizes, max_width=width, max_height=height)
        self.assertEqual(sizes, snapshot)
        self.assertEqual(len(positions), len(sizes))
        self.assertEqual(positions, rpack.pack(iter(sizes), width, height))
        right = top = area = 0
        boxes = []
        for (w, h), (x, y) in zip(sizes, positions):
            self.assertGreaterEqual(x, 0)
            self.assertGreaterEqual(y, 0)
            for x0, y0, x1, y1 in boxes:
                self.assertTrue(x + w <= x0 or y + h <= y0 or x1 <= x or y1 <= y)
            boxes.append((x, y, x + w, y + h))
            right = max(right, x + w)
            top = max(top, y + h)
            area += w * h
        if width is not None:
            self.assertLessEqual(right, width)
        if height is not None:
            self.assertLessEqual(top, height)
        return area / (right * top)

    def test_complementary_widths(self):
        sizes = [(950 + 7 * i % 51, 950 + 13 * i % 51) for i in range(256)]
        for oriented in (sizes, [(h, w) for w, h in sizes]):
            self.assertGreaterEqual(self.check_layout(oriented), 0.9975)

    def test_strip_bounds_on_either_axis(self):
        sizes = [(8 + 37 * i % 133, 8 + (89 * i + i // 7) % 133)
                 for i in range(256)]
        self.assertGreater(self.check_layout(sizes, width=512), 0.98)
        swapped = [(h, w) for w, h in sizes]
        self.assertGreater(self.check_layout(swapped, height=512), 0.98)

    def test_fixed_perimeter(self):
        sizes = [(i, 101 - i) for i in range(1, 101)]
        self.assertGreater(self.check_layout(sizes), 0.95)

    def test_widest_and_tallest_pieces_need_separate_space(self):
        sizes = [(200, 3), (2, 195)] + [(2, 3)] * 1022
        # The two long pieces need at least 202 x 195 or 200 x 198.
        # All other pieces fit in the empty corner of the smaller box.
        for oriented in (sizes, [(h, w) for w, h in sizes]):
            positions = rpack.pack(oriented, 202, 202)
            self.assertEqual(sorted(rpack.bbox_size(oriented, positions)), [195, 202])
            self.assertIsNone(rpack.overlapping(oriented, positions))

    def test_tallest_first_within_a_width_group(self):
        sizes = [(5, 4), (9, 5), (3, 8), (10, 5)]
        self.check_layout(sizes, 14, 12)
        self.check_layout([(h, w) for w, h in sizes], 12, 14)

    def test_narrowest_first_in_a_tight_box(self):
        sizes = [(8, 7), (1, 8), (4, 6), (10, 1), (8, 3), (2, 9), (5, 6)]
        self.check_layout(sizes, 22, 9)

    def test_join_matching_edges_in_a_tight_box(self):
        # A 16-wide strip above two columns of widths 7 and 9.
        # The four grid orders all leave a piece out.
        sizes = [(3, 9), (7, 4), (6, 9), (9, 5), (7, 10), (16, 5)]
        for scale in (1, 256):  # also exercise colliding edge lengths
            tiles = [(w * scale, h * scale) for w, h in sizes]
            self.assertEqual(self.check_layout(tiles, 16 * scale, 19 * scale), 1)
            swapped = [(h, w) for w, h in reversed(tiles)]
            self.assertEqual(self.check_layout(swapped, 19 * scale, 16 * scale), 1)

    def test_incomplete_joins_leave_the_prefix_unchanged(self):
        sizes = [(5, 5), (5, 5), (6, 4), (6, 4)]
        with self.assertRaises(rpack.PackingImpossibleError) as caught:
            rpack.pack(sizes, 10, 10)
        self.assertEqual(caught.exception.args,
                         ("Partial result", [(0, 0), (5, 0), (0, 5)]))

    def test_grid_can_improve_on_the_skyline(self):
        rng = random.Random(18172)
        sizes = []
        for _ in range(768):
            length, thickness = rng.randint(25, 800), rng.randint(1, 8)
            sizes.append((length, thickness) if rng.random() < 0.5
                         else (thickness, length))
        self.assertGreater(self.check_layout(sizes), 0.98)

    def test_retry_after_sampled_heights_miss_a_tight_box(self):
        rng = random.Random(4186)

        def side():
            return round(math.exp(rng.uniform(0, math.log(1000))))

        sizes = [(side(), side()) for _ in range(850)]
        self.check_layout(sizes, 4177, 4177)

    def test_refine_a_tight_box_after_finding_a_fit(self):
        # A coarse scan fits all pieces but misses the better height.
        rng = random.Random(6023)
        sizes = [(rng.randint(1, 1000), rng.randint(1, 1000))
                 for _ in range(256)]
        self.assertGreater(self.check_layout(sizes, 8192, 8192), 0.967)

    def test_repeated_sizes_can_benefit_from_finer_steps(self):
        rng = random.Random(32781)
        catalog = [(rng.randint(12, 160), rng.randint(8, 128))
                   for _ in range(24)]
        sizes = [rng.choice(catalog) for _ in range(256)]
        self.assertGreater(self.check_layout(sizes), 0.987)

    def test_too_many_wide_pieces(self):
        # There is enough area, but two six-wide pieces cannot share
        # a row. The original transposed replay fits 130 of them.
        sizes = [(6, 2)] * 200 + [(1, 1)] * 100
        with self.assertRaises(rpack.PackingImpossibleError) as caught:
            rpack.pack(sizes, 10, 260)
        self.assertEqual(caught.exception.args,
                         ("Partial result", [(0, 2 * i) for i in range(130)]))

    def test_two_pieces_across(self):
        # Nine 4 x 2 pieces cannot fit in 11 x 8, even with area to
        # spare. At width 12 they can be placed three across.
        sizes = [(4, 2)] * 9 + [(1, 1)] * 6
        swapped = [(h, w) for w, h in sizes]
        for pieces, tight, loose in ((sizes, (11, 8), (12, 8)),
                                     (swapped, (8, 11), (8, 12))):
            with self.assertRaises(rpack.PackingImpossibleError) as caught:
                rpack.pack(pieces, *tight)
            self.assertEqual(len(caught.exception.args[1]), 8)
            self.check_layout(pieces, *loose)

    def test_capacity_from_minimum_dimensions(self):
        # Enough area for all 257 pieces, but only 16 by 16 origins.
        sizes = [(1000, 1000)] * 256 + [(1001, 1001)]
        with self.assertRaises(rpack.PackingImpossibleError) as caught:
            rpack.pack(sizes, 16999, 16999)
        prefix = caught.exception.args[1]
        self.assertEqual(len(prefix), 255)
        self.assertIsNone(rpack.overlapping(sizes[:len(prefix)], prefix))

        # A horizontal line can cross at most seven pieces. Their
        # combined height exceeds seven times the available height.
        sizes = [(8, 10)] * 35 + [(9, 3)]
        with self.assertRaises(rpack.PackingImpossibleError) as caught:
            rpack.pack(sizes, 63, 50)
        self.assertEqual(caught.exception.args[1],
                         [(8 * (i % 7), 10 * (i // 7)) for i in range(35)])

    def test_partial_prefix_after_sampled_search(self):
        sizes = [(5, 5)] * 200 + [(6, 4)] * 100
        with self.assertRaises(rpack.PackingImpossibleError) as caught:
            rpack.pack(sizes, 10, 740)
        expected = [(5 * (i % 2), 5 * (i // 2)) for i in range(200)]
        expected.extend((0, 500 + 4 * i) for i in range(60))
        self.assertEqual(caught.exception.args, ("Partial result", expected))

    def test_refine_large_heights(self):
        limit = (1 << (8 * ctypes.sizeof(ctypes.c_long) - 1)) - 1
        side = limit // 5
        sizes = [(1, side), (2, side)] + [(1, 1)] * 1022
        for oriented, bounds in ((sizes, (2, limit)),
                                 ([(h, w) for w, h in sizes], (limit, 2))):
            positions = rpack.pack(oriented, *bounds)
            self.assertEqual(len(positions), len(oriented))
            self.assertIsNone(rpack.overlapping(oriented, positions))
            self.assertEqual(sorted(rpack.bbox_size(oriented, positions)), [2, 2 * side])

    def test_exact_bigint_scaling(self):
        sizes = [(950 + 7 * i % 51, 950 + 13 * i % 51) for i in range(256)]
        factor = 1 << 100
        scaled = [(w * factor, h) for w, h in sizes]
        expected = [(x * factor, y) for x, y in rpack.pack(sizes)]
        self.assertEqual(rpack.pack(scaled), expected)

    def test_lossy_bigint_scaling(self):
        # The small offsets prevent exact axis-wise GCD reduction.
        factor = 1 << 100
        sizes = [((950 + 7 * i % 51) * factor + i % 3,
                  (950 + 13 * i % 51) * factor + i % 7)
                 for i in range(512)]
        self.assertGreater(self.check_layout(sizes, width=2100 * factor), 0.99)
