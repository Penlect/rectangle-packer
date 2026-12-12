"""Check layouts across the skyline and grid search paths."""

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

    def test_exact_bigint_scaling(self):
        sizes = [(950 + 7 * i % 51, 950 + 13 * i % 51) for i in range(256)]
        factor = 1 << 100
        scaled = [(w * factor, h) for w, h in sizes]
        expected = [(x * factor, y) for x, y in rpack.pack(sizes)]
        self.assertEqual(rpack.pack(scaled), expected)
