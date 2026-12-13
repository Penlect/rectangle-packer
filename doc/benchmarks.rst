===========================
Performance and limitations
===========================

Upgrading from 2.2.0 to the 2.3.0 candidate
===========================================

On a Ryzen 7 9700X, the candidate ran faster on **all 29 large inputs
that both builds packed**, with a median speedup of **29.73×**. It also
packed the one tight square that 2.2.0 missed. Four large layouts used
more area. Below 100 rectangles the gains were smaller. One call on each
of 99 inputs took **72.91 ms on 2.2.0 and 70.44 ms on the candidate**.
That gives a **1.035× ratio of sums** and a **1.029× median per-case
speedup**. Of those calls, 25 were slower.

Speedup means **2.2.0 time divided by candidate time**. A value below
one means a slowdown. The results measure the combined changes to gap
storage and the packing search. The :doc:`earlier large-input study
<large-input-performance>` started after the storage changes and used
a different baseline.

Large inputs and tight boxes
============================

We tested nine families at 256, 1,000 and 2,500 rectangles, then three
at 5,000. Each row below represents one input from seed 32781.
Times are medians of three calls at 256 and 1,000 rectangles and
**one call per build** at 2,500 and 5,000. Those single calls give no
measure of timing variability. The very large speedups depend on the
particular sizes and bounds.

.. csv-table:: Selected complete packings
   :header: "Family", "Count", "2.2.0 (ms)", "Candidate (ms)", "Speedup", "Density change (pp)"
   :class: benchmark-table

   Thin strips,256,2.362,2.295,1.03×,0.000
   Fixed perimeter,256,463.220,41.947,11.04×,+2.940
   Uniform,1000,5776.468,175.281,32.96×,+1.085
   Tight square,1000,308.092,102.834,3.00×,+0.073
   Log-uniform,2500,16560.636,383.931,43.13×,−0.067
   Tight square,2500,1616.653,365.539,4.42×,+0.009
   Sprites,5000,80036.552,8.152,9818.58×,+0.099
   Thin strips,5000,389883.532,245.615,1587.38×,−0.027
   Uniform,5000,689815.214,35.416,19477.49×,+0.449

**New fit.** With width and height limited to 8,008, 2.2.0 raised
``PackingImpossibleError`` after 4.35 ms with an empty prefix. The
candidate placed all 256 rectangles in an 8,008 × 7,962 box in 12.27 ms
at 96.67% density. Both builds fit the 1,000- and 2,500-piece squares
with side limits of 16,030 and 25,691. No fits were lost. The new fit
is excluded from speedups and density differences.

**Area trade-offs.** Density is occupied area divided by enclosing
width × height. Across complete pairs it rose on 21 inputs, stayed
constant on four and fell on four. The median change was **+0.113
percentage points**. These are all four increases in integer box area.

.. csv-table::
   :header: "Family", "Count", "2.2.0 area", "Candidate area", "Density change (pp)"
   :class: benchmark-table

   Thin strips,1000,1887853,1888032,−0.0094
   Log-uniform,2500,55444118,55481504,−0.0672
   Thin strips,2500,4661330,4663984,−0.0567
   Thin strips,5000,9330438,9332966,−0.0270

The largest loss was on 2,500 log-uniform rectangles, from 99.793%
to 99.726%. In an untimed check, the candidate's grid improved on its
initial skyline area in all four cases. The sampled search can still
miss a better box. For the 5,000-piece sprite and uniform inputs,
the skyline alone met the 99.75% threshold for skipping the grid. The
uniform layout was **1,750 × 719,115**. Set both limits when the shape
matters. See :doc:`algorithm` for the search rules and the
:download:`30 paired results <_static/benchmark-data/2.3.0/large-inputs.csv>`
for bounds, boxes, counts and individual calls.

Small and medium inputs
=======================

For each focused case we took the median of ten per-call block times
per build. The **ratio of sums** measures one call per input, giving
more weight to expensive calls. The **median speedup** gives each case
one vote. The first row combines tuning and held-out cases.

.. csv-table:: Focused comparison, including expected failures
   :header: "Workloads", "Cases", "2.2.0 sum (ms)", "Candidate sum (ms)", "Ratio of sums", "Median speedup", "Slower"
   :class: benchmark-table

   Under 100 rectangles,99,72.915,70.438,1.035×,1.029×,25
   Tuning,49,34.287,33.290,1.030×,1.029×,12
   Held out,50,38.628,37.148,1.040×,1.029×,13
   Larger (100–320),15,401.153,141.746,2.830×,1.109×,5

All 95 successful small cases kept their dimensions. Both builds
rejected the same four infeasible inputs. The tuning and held-out splits each
had an empty prefix for an impossible width and a four-rectangle prefix for a
partial packing. All 15 larger cases succeeded. Uniform inputs at
100, 256 and 257 rectangles used 0.19% to 0.67% less area. The other
12 kept their dimensions.

**How repeatable were the slowdowns?** A separate four-pass rerun of
all 114 cases gave small-input sums of 73.53 and 70.63 ms (1.041×)
and a median speedup of 1.021×. The number of slower small cases
rose from 25 to 36, with 20 slower in both comparisons. Two small
cases took over 5% longer in both. The three-rectangle uniform case
went from 222 to 240 ns in the original run and the eight-rectangle
area/aspect case went from 891 to 941 ns.

All five slower larger cases were slower again. The two largest
slowdowns were the 160-piece area/aspect input (1.98 to 3.03 ms,
53.5% longer) and the 100-piece log-uniform input (1.96 to 2.57 ms,
31.4% longer). Both retained their original boxes. Follow-up timings
are separate from all primary results.

Standard comparison
===================

The standard campaign replayed **324 jobs on 323 distinct inputs**.
The square and fixed-perimeter sequences share a single 1 × 1 square.
Combining the two runtime ratios for that input by their median gives
each distinct input one vote. The median speedup was **1.032×**.
The comparison files store the inverse ratio, candidate time divided
by baseline time.

Both builds produced **322 complete packings and two expected failures**
with **no timeouts**. The failures returned prefixes of zero and four
pieces on each build. Enclosing area decreased by 0.70% to 4.17%
on 26 jobs and stayed the same on 296. All 24 uniform inputs at 120,
160 and 200 rectangles improved, as did the 100-piece square and
fixed-perimeter sequences.

.. csv-table:: Eight inputs per row, median latency and median paired speedup
   :header: "Family", "Count", "2.2.0 (ms)", "Candidate (ms)", "Speedup", "Slower"
   :class: benchmark-table

   Log-uniform,120,4.024,4.515,0.84×,6
   Uniform,120,49.552,36.191,1.40×,0
   Area/aspect,200,5.222,5.016,1.05×,2
   Log-uniform,200,37.643,36.813,1.03×,0
   Uniform,200,177.061,137.761,1.29×,0

Of **51 slower jobs**, 15 took over 5% longer. The largest increase
was 30.2% on a 120-piece log-uniform input (2.36 to 3.08 ms).
We repeated all 51 in four interleaved passes. Of those, 22 remained
slower and 12 still took over 5% longer. None of the 34 slower jobs
below 100 rectangles exceeded 5% on the rerun.

The 12 persistent increases above 5% involved seven log-uniform
inputs, four area/aspect inputs and one set of duplicate tiles.
All 12 and the two largest focused slowdowns met the conditions for
trying the skyline. An untimed check of the candidate's skyline
routine found a larger box than the final result in every case.
These calls incurred both skyline and grid work and finished with
the same area as 2.2.0. The comparison cannot isolate the time
spent on each change.

.. figure:: _static/benchmark-data/2.3.0/candidate/benchmark_random_overview.svg
   :alt: Candidate latency and density by rectangle count for three random families.
   :align: center

   Bands show the 10th to 90th percentiles across inputs. The
   :doc:`candidate report <benchmark-2.3.0>` includes the other families.

Measurement conditions
======================

On 13 December 2026 we measured 2.2.0 (``c0c307adfab4``) and the
2.3.0 candidate (``c477f7afa979``) with the candidate harness.
One worker at a time ran on logical CPU 6 with its SMT sibling 14
left idle. Debian 13 used CPython 3.13.5, Cython 3.0.11 and GCC 14.2.0
with the distribution's ``-O2`` flags and no architecture-specific options.
Scaling and boost stayed enabled with ``amd-pstate-epp``, the
``powersave`` governor and ``balance_performance`` preference.
These synthetic workloads describe one machine. Input distribution,
frequency changes, toolchain and background load can affect the results.

We checked integer coordinates, bounds and non-overlap, including each
partial result against the corresponding input prefix. Replaying all
standard and focused cases showed changed coordinates on 31 standard
jobs and three focused cases. Equal area does not guarantee identical
dimensions or positions. See :doc:`benchmark-methodology` to reproduce
the measurements.


Try your own rectangle sizes
============================

With rectangle-packer installed, save a non-empty JSON list of positive integer
``[width, height]`` pairs as ``sizes.json``. Run this in Python using the version
you intend to deploy::

   import json
   import statistics
   import time
   import rpack

   with open("sizes.json") as stream:
       sizes = [tuple(size) for size in json.load(stream)]
   rpack.pack(sizes)  # Warm up before measuring.
   times = []
   for _ in range(7):
       start = time.perf_counter()
       positions = rpack.pack(sizes)
       times.append(time.perf_counter() - start)
   density = rpack.packing_density(sizes, positions)
   print("Version:", rpack.__version__)
   print("Median call:", statistics.median(times), "seconds")
   print("Occupied area:", format(density, ".1%"))

Supply your application's width and height limits in both calls. For very
fast calls, use the calibrated runner in :doc:`benchmark-methodology`.

Data and earlier measurements
=============================

The :download:`revision record <_static/benchmark-data/2.3.0/revisions.json>`
maps commits to library and binary fingerprints and identifies the
datasets and timing files.

* **Large inputs** — :download:`paired CSV <_static/benchmark-data/2.3.0/large-inputs.csv>`,
  with the three raw files per build in order of increasing count.
  For 2.2.0 download
  :download:`brief <_static/benchmark-data/2.3.0/large/baseline-brief.jsonl>`,
  :download:`mid <_static/benchmark-data/2.3.0/large/baseline-mid.jsonl>`,
  :download:`scaling <_static/benchmark-data/2.3.0/large/baseline-scaling.jsonl>`.
  For the candidate download
  :download:`brief <_static/benchmark-data/2.3.0/large/candidate-brief.jsonl>`,
  :download:`mid <_static/benchmark-data/2.3.0/large/candidate-mid.jsonl>`,
  :download:`scaling <_static/benchmark-data/2.3.0/large/candidate-scaling.jsonl>`.
* **Focused comparison** — :download:`per-case CSV <_static/benchmark-data/2.3.0/small-inputs.csv>`,
  :download:`inputs <_static/benchmark-data/2.3.0/focused/corpus.jsonl.gz>`
  and raw blocks in order
  :download:`A1 <_static/benchmark-data/2.3.0/focused/A1.jsonl.gz>`,
  :download:`B1 <_static/benchmark-data/2.3.0/focused/B1.jsonl.gz>`,
  :download:`B2 <_static/benchmark-data/2.3.0/focused/B2.jsonl.gz>`,
  :download:`A2 <_static/benchmark-data/2.3.0/focused/A2.jsonl.gz>`.
* **Standard comparison** — :download:`paired results <_static/benchmark-data/2.3.0/comparison/paired-results.jsonl>`,
  :download:`summary <_static/benchmark-data/2.3.0/comparison/comparison.json>`,
  :download:`inputs <_static/benchmark-data/2.3.0/candidate/corpus.jsonl.gz>`,
  :download:`2.2.0 blocks <_static/benchmark-data/2.3.0/baseline/results.jsonl.gz>`,
  :download:`2.3.0 blocks <_static/benchmark-data/2.3.0/candidate/results.jsonl.gz>`
  and the :download:`2.2.0 build manifest <_static/benchmark-data/2.3.0/baseline/manifest.json>`.
  The :doc:`2.3.0 report <benchmark-2.3.0>` includes its build manifest and figures.
* **Focused rerun** — :download:`per-case CSV <_static/benchmark-data/2.3.0/repeat/small-inputs.csv>`,
  :download:`A1 <_static/benchmark-data/2.3.0/repeat/A1.jsonl.gz>`,
  :download:`B1 <_static/benchmark-data/2.3.0/repeat/B1.jsonl.gz>`,
  :download:`B2 <_static/benchmark-data/2.3.0/repeat/B2.jsonl.gz>`,
  :download:`A2 <_static/benchmark-data/2.3.0/repeat/A2.jsonl.gz>`.
* **Standard slowdown check** —
  :download:`A1 <_static/benchmark-data/2.3.0/repeat/standard-A1.jsonl.gz>`,
  :download:`B1 <_static/benchmark-data/2.3.0/repeat/standard-B1.jsonl.gz>`,
  :download:`B2 <_static/benchmark-data/2.3.0/repeat/standard-B2.jsonl.gz>`,
  :download:`A2 <_static/benchmark-data/2.3.0/repeat/standard-A2.jsonl.gz>`.

.. toctree::
   :maxdepth: 1

   2.3.0 candidate measurements <benchmark-2.3.0>
   2.1.1 to 2.2.0 comparison <performance-2.2.0>
   2.2.0 measurements <benchmark-2.2.0>
   Development revision 6d3df8b57b65 <benchmark-6d3df8b57b65>
   2.1.1 release overview <performance-2.1.1>
   2.1.1 release measurements <benchmark-details>
   benchmark-methodology
