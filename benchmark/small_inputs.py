"""Reproduce the small-input optimization experiment using two in-place builds."""

from __future__ import annotations

import argparse
import csv
import ctypes
import json
import os
import random
import statistics
import sys
from pathlib import Path

from benchmark import corpus, runner, suite


def workloads(split):
    """Freeze tuning, held-out and large-input workloads independently."""
    cases = []

    def add(family, sizes, seed, width=None, height=None, expected="ok"):
        workload = {
            "sizes": [list(s) for s in sizes],
            "max_width": width,
            "max_height": height,
            "expected_status": expected,
        }
        cases.append({
            "job": {"family": family, "n": len(sizes), "seed": seed},
            "input": workload,
            "input_sha256": corpus.input_digest(workload),
        })

    if split == "extended":
        for n in (257, 320, 512, 1024):
            seed = 437821 + n
            rng = random.Random(seed)
            add("uniform", suite.rectangles_uniform_sides(rng, n, 62), seed)
            rng.seed(seed)
            add("square", [(w, w) for w in (rng.randint(8, 39) for _ in range(n))], seed)
            rng.seed(seed)
            strips = [
                (rng.randint(1, 3), rng.randint(12, 74)) if i % 2 else
                (rng.randint(12, 74), rng.randint(1, 3))
                for i in range(n)
            ]
            add("strips", strips, seed)
        return cases

    if split in ("large", "boundary"):
        counts = (100, 160, 256) if split == "large" else (257, 320)
        for n in counts:
            for family, spec in suite.RANDOM_FAMILIES.items():
                seed = suite.stable_seed(split, n, family)
                add(family, spec.generator(random.Random(seed), n, 32), seed)
        return cases

    counts = (1, 2, 4, 8, 16, 32, 48, 64, 80, 99) if split == "tune" else (
        3, 5, 9, 15, 23, 33, 47, 63, 81, 98)
    for i, n in enumerate(counts):
        for family, spec in suite.RANDOM_FAMILIES.items():
            seed = suite.stable_seed(split, n, family)
            scale = (16, 1000, 256)[i % 3]
            add(family, spec.generator(random.Random(seed), n, scale), seed)
    for n in counts[2::2]:
        add("squares", suite.rectangles_squares(n), None)
        add("fixed_perimeter", suite.rectangles_fixed_perimeter(n), None)
    for family in ("width_limited_sprites", "height_limited_sprites", "duplicate_tiles",
                   "bigint_approximate"):
        seed = suite.stable_seed(split, family)
        n = 57 if split == "tune" else 71
        if family == "bigint_approximate":
            n = 20 if split == "tune" else 24
        case = suite.generate_input(suite.Job("scenario", "default", family, n, seed=seed))
        add(family, case["sizes"], seed, case["max_width"], case["max_height"])
    for h in ((1, 32, 512) if split == "tune" else (2, 64, 1024)):
        add("thin_" + str(h), suite.rectangles_thin_pathology(h), None)
    n = 72 if split == "tune" else 85
    add("exact_grid", [(5, 9)] * n, None, 5 * (n // 2), 18 if n % 2 == 0 else 27)
    add("impossible_width", [(5, 9)] * n, None, 4, None, "infeasible")
    add("partial", [(5, 9)] * n, None, 10, 18, "infeasible")
    seed = suite.stable_seed(split, "strips")
    rng = random.Random(seed)
    add("strips", [(rng.randint(80, 200), rng.randint(1, 4)) if i % 2 else
                   (rng.randint(1, 4), rng.randint(80, 200)) for i in range(n)], seed)
    if split == "held":
        # A family unavailable during tuning: shuffled pieces of a guillotine tiling.
        pieces = [(211, 159)]
        for _ in range(54):
            w, h = max(pieces, key=lambda s: s[0] * s[1])
            pieces.remove((w, h))
            if w > h:
                cut = rng.randrange(1, w)
                pieces.extend(((cut, h), (w - cut, h)))
            else:
                cut = rng.randrange(1, h)
                pieces.extend(((w, cut), (w, h - cut)))
        rng.shuffle(pieces)
        add("guillotine", pieces, seed)
    return cases


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path, help="directory containing a built rpack/")
    parser.add_argument("output", type=Path)
    parser.add_argument(
        "--split", choices=("all", "tune", "held", "large", "boundary", "extended"),
        default="all", help="use 'extended' for the optional 257–1024 workload set",
    )
    parser.add_argument("--blocks", type=int, default=5)
    parser.add_argument("--block-ms", type=float, default=5)
    parser.add_argument("--order-seed", type=int, default=1)
    parser.add_argument("--instructions", type=Path,
                        help="count single-step traps using a compiled count_instructions.c")
    args = parser.parse_args()
    if args.blocks < 1 or args.block_ms <= 0:
        parser.error("blocks and block-ms must be positive")
    root = args.build.resolve()
    sys.path.insert(0, str(root))
    import rpack._core

    if Path(rpack._core.__file__).resolve().parent != root / "rpack":
        parser.error("could not load the requested native build")
    if args.instructions:
        probe = ctypes.PyDLL(str(args.instructions.resolve()))
        probe.instructions.argtypes = [ctypes.py_object, ctypes.py_object]
        probe.instructions.restype = ctypes.c_uint64
        with args.output.open("x") as stream:
            for n in (1, 3, 8, 16, 24):
                seed = 93843 + n
                sizes = suite.rectangles_uniform_sides(random.Random(seed), n, 63)
                for _ in range(10):
                    rpack.pack(sizes)
                count = probe.instructions(rpack.pack, (sizes,))
                if not count:
                    raise RuntimeError("could not install instruction counter")
                print(json.dumps(dict(n=n, seed=seed, instructions=count)), file=stream)
        return
    if hasattr(os, "sched_getaffinity"):
        cpus = os.sched_getaffinity(0)
        if len(cpus) == 1:
            runner.WORKER_CPU = next(iter(cpus))
    splits = ("tune", "held", "large", "boundary") if args.split == "all" else (args.split,)
    jobs = [(s, c) for s in splits for c in workloads(s)]
    random.Random(args.order_seed).shuffle(jobs)
    with args.output.open("x") as stream:
        for split, case in jobs:
            record = runner._measure_case(case, int(1e6 * args.block_ms), 65536, args.blocks)
            if record["status"] == "infeasible":
                data = case["input"]
                try:
                    rpack.pack(data["sizes"], data["max_width"], data["max_height"])
                except rpack.PackingImpossibleError as error:
                    prefix = error.args[1]
                    if len(prefix) >= len(data["sizes"]):
                        raise ValueError("invalid partial result")
                    if prefix:
                        runner._validate_positions(data["sizes"][:len(prefix)], prefix, case["job"],
                                                   data["max_width"], data["max_height"])
                    record["prefix_length"] = len(prefix)
                else:
                    raise ValueError("infeasible workload succeeded during prefix validation")
            print(json.dumps(dict(split=split, **record)), file=stream, flush=True)


def compare_runs():
    parser = argparse.ArgumentParser(description="Compare matched small-input timing runs.")
    parser.add_argument("--baseline", type=Path, nargs="+", required=True)
    parser.add_argument("--candidate", type=Path, nargs="+", required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()

    def load(path):
        records = {}
        for line in path.read_text().splitlines():
            record = json.loads(line)
            key = (record["split"], record["family"], record["n"], record["input_sha256"])
            if key in records:
                raise ValueError(f"duplicate case in {path}: {key}")
            records[key] = record
        if not records:
            raise ValueError(f"empty run: {path}")
        return records

    def summarize(records):
        first = records[0]
        fields = ("status", "total_area", "bbox_width", "bbox_height", "prefix_length")
        if any(any(r.get(f) != first.get(f) for f in fields) for r in records[1:]):
            raise ValueError(f"inconsistent outcomes across runs: {first['input_sha256']}")
        blocks = [(r["repeat"], r["timing_blocks_ns"]) for r in records]
        ns = statistics.median(t / repeat for repeat, totals in blocks for t in totals)
        area = first["bbox_width"] * first["bbox_height"] if first["status"] == "ok" else 0
        return first, ns, area, json.dumps(blocks, separators=(",", ":"))

    before = [load(p) for p in args.baseline]
    after = [load(p) for p in args.candidate]
    if any(run.keys() != before[0].keys() for run in before + after):
        raise ValueError("case identities differ across runs")

    rows = []
    for key in sorted(before[0]):
        a, t0, area0, blocks0 = summarize([run[key] for run in before])
        b, t1, area1, blocks1 = summarize([run[key] for run in after])
        if (a["status"] != b["status"] or a["total_area"] != b["total_area"]
                or area1 > area0 or b.get("prefix_length", 0) < a.get("prefix_length", 0)):
            raise ValueError(f"packing regression: {key}")
        rows.append(dict(
            split=a["split"], family=a["family"], n=a["n"], seed=a["seed"],
            input_sha256=a["input_sha256"], status=a["status"], total_area=a["total_area"],
            baseline_width=a["bbox_width"], baseline_height=a["bbox_height"],
            final_width=b["bbox_width"], final_height=b["bbox_height"],
            baseline_density=a["density"], final_density=b["density"],
            baseline_prefix=a.get("prefix_length"), final_prefix=b.get("prefix_length"),
            baseline_ns=t0, final_ns=t1, speedup=t0 / t1,
            baseline_blocks=blocks0, final_blocks=blocks1))
    with args.output.open("x", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)

    print("split        cases  baseline_ms  final_ms    ratio    p10   median    p90   worst")
    groups = {"under 100": [r for r in rows if r["n"] < 100]}
    for split in sorted({r["split"] for r in rows}):
        groups[split] = [r for r in rows if r["split"] == split]
    for group, subset in groups.items():
        if not subset:
            continue
        t0 = sum(r["baseline_ns"] for r in subset)
        t1 = sum(r["final_ns"] for r in subset)
        ratios = [r["speedup"] for r in subset]
        deciles = (statistics.quantiles(ratios, n=10, method="inclusive")
                   if len(ratios) > 1 else ratios * 9)
        print(f"{group:12} {len(subset):5} {t0/1e6:12.3f} {t1/1e6:9.3f} "
              f"{t0/t1:7.2f} {deciles[0]:6.2f} {statistics.median(ratios):8.2f} "
              f"{deciles[-1]:6.2f} {min(ratios):7.2f}")


if __name__ == "__main__":
    if sys.argv[1:2] == ["compare"]:
        del sys.argv[1]
        compare_runs()
    else:
        main()
