"""Time a single in-place build on reproducible large packing problems."""

import argparse
import json
import math
from pathlib import Path
import random
import statistics
import sys
from time import perf_counter_ns

from benchmark import corpus, runner, suite


FAMILIES = (*suite.RANDOM_FAMILIES, "sprites", "catalog", "thin", "squares",
            "perimeter", "tight")


def problem(family, n, seed):
    """Return sizes, maximum width and maximum height for one trial."""
    rng = random.Random(seed)
    if family in suite.RANDOM_FAMILIES:
        return suite.RANDOM_FAMILIES[family].generator(rng, n, 1000), None, None
    if family == "sprites":
        return [(rng.randint(8, 140), rng.randint(8, 140)) for _ in range(n)], 512, None
    if family == "catalog":
        items = [(rng.randint(12, 160), rng.randint(8, 128)) for _ in range(24)]
        return [rng.choice(items) for _ in range(n)], None, None
    if family == "thin":
        sizes = []
        for _ in range(n):
            w, h = rng.randint(25, 800), rng.randint(1, 8)
            sizes.append((w, h) if rng.random() < 0.5 else (h, w))
        return sizes, None, None
    if family == "squares":
        return [(s, s) for s in (rng.randint(1, 1000) for _ in range(n))], None, None
    if family == "perimeter":
        return suite.rectangles_fixed_perimeter(n), None, None
    if family == "tight":
        sizes = suite.rectangles_uniform_sides(rng, n, 1000)
        side = math.ceil(1.02 * math.sqrt(sum(w * h for w, h in sizes)))
        return sizes, side, side
    raise ValueError(f"unknown family {family!r}")


def measure(rpack, family, n, seed, repeat):
    sizes, width, height = problem(family, n, seed)
    digest = corpus.input_digest(dict(sizes=sizes, max_width=width, max_height=height))
    samples = []
    previous = None
    for _ in range(repeat):
        start = perf_counter_ns()
        try:
            positions = rpack.pack(sizes, width, height)
        except rpack.PackingImpossibleError as error:
            elapsed = perf_counter_ns() - start
            if family != "tight":
                raise
            positions = error.args[1]
            if len(positions) >= n:
                raise runner.InvalidPackingError("failure returned too many positions")
        else:
            elapsed = perf_counter_ns() - start
            if len(positions) != n:
                raise runner.InvalidPackingError("incomplete packing")
        if previous is not None and positions != previous:
            raise runner.InvalidPackingError("positions changed between calls")
        previous = positions
        samples.append(elapsed)

    placed = len(positions)
    w, h, density = 0, 0, None
    if placed:
        w, h, density = runner._validate_positions(
            sizes[:placed], positions, None, width, height
        )
    return dict(family=family, n=n, seed=seed, input_sha256=digest, placed=placed,
                bbox_width=w, bbox_height=h, density=density if placed == n else None,
                median_ns=statistics.median(samples), samples_ns=samples)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path, help="directory containing a built rpack/")
    parser.add_argument("output", type=Path, help="new JSON Lines file")
    parser.add_argument("--counts", type=int, nargs="+", default=[1000])
    parser.add_argument("--families", choices=FAMILIES, nargs="+", default=FAMILIES)
    parser.add_argument("--seed", type=int, default=32781)
    parser.add_argument("--repeat", type=int, default=1)
    args = parser.parse_args()
    if args.repeat < 1 or min(args.counts) < 1:
        parser.error("counts and repeat must be positive")

    root = args.build.resolve()
    sys.path.insert(0, str(root))
    import rpack._core

    if Path(rpack._core.__file__).resolve().parent != root / "rpack":
        parser.error("could not load the requested native build")
    with args.output.open("x") as stream:
        for n in args.counts:
            for family in args.families:
                row = measure(rpack, family, n, args.seed, args.repeat)
                print(json.dumps(row), file=stream, flush=True)


if __name__ == "__main__":
    main()
