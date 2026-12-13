===========================
Performance and limitations
===========================

For the adaptive search and workloads with 256 to one million rectangles,
see :doc:`large-input-performance`.

Upgrading from 2.1.1 to 2.2.0
=============================

On an AMD Ryzen 7 9700X, one warm call to ``rpack.pack()`` for each of
99 inputs with fewer than 100 rectangles took **622.16 ms** on 2.1.1
and **73.63 ms** on 2.2.0. That is **88.2% less time**
or an **8.45× speedup** for this mix of inputs. The **median per-case
speedup was 4.21×**. Version 2.2.0 ran faster on 97 of the 99 inputs.
Both slower calls rejected impossible width limits.

Speedup here means **2.1.1 time divided by 2.2.0 time**. The ratio
of sums gives more weight to expensive calls. The median of the individual
speedups gives every case equal weight. Each time in the sums is the
median of ten block times per call, measured over two passes per build.
The first row combines the tuning and held-out sets.

.. csv-table:: Focused comparison, including expected failures
   :header: "Workloads", "Cases", "2.1.1 sum (ms)", "2.2.0 sum (ms)", "Ratio of sums", "Median speedup"
   :class: benchmark-table

   Under 100 rectangles,99,622.16,73.63,8.45×,4.21×
   Tuning,49,286.28,34.58,8.28×,4.46×
   Held out,50,335.88,39.05,8.60×,4.17×
   Larger (100–320),15,1906.50,403.91,4.72×,4.13×

All 95 successful small cases and all 15 larger cases retained their
enclosing width and height. Both builds rejected the same four infeasible
small cases. The tuning and held-out sets each had one empty prefix and
one four-rectangle prefix. All four passes completed.

Standard comparison
===================

Both builds ran the same **324 jobs on 323 distinct inputs** from the
2.1.1 corpus. The square and fixed-perimeter sequences both start with
a single 1 × 1 square. Combining those two timing ratios by their median
gives each distinct input one vote. The median speedup was **5.84×**.
The comparison files store the inverse runtime ratio, 2.2.0 time
divided by baseline time, so values above one indicate slower calls.

Both builds returned **322 valid complete packings** and **two expected
failures**, with **no timeouts**. Nine jobs used less enclosing area
(0.05% to 2.78% less), including a four-rectangle case that went from
36 to 35 square units. The other 313 successful jobs kept the same area.
No area increased. The two failures returned prefixes of zero and four
rectangles on both builds.

We compared integer width × height and replayed both corpora to check
bounds and non-overlap, including partial positions paired with the
corresponding input prefix. Coordinates changed on 17 standard jobs and
nine focused cases, including exact grids whose dimensions stayed the
same. Equal area alone guarantees neither the coordinates nor the shape
of a box. Specify width and height limits when they matter to your
application.

How input shape affects latency
-------------------------------

Each row summarizes eight distinct inputs. The time columns give the
median of eight warm-call latencies, each based on seven timing blocks.
Speedup is the median of the eight paired speedups. Density is the median
fraction of the enclosing box covered by rectangles in 2.2.0.

.. csv-table::
   :header: "Rectangles","Family","2.1.1","2.2.0","Speedup","Density"
   :class: benchmark-table

   40,Area/aspect mixture,20.9 µs,7.85 µs,2.26×,82.55%
   40,Log-uniform sides,134 µs,25.2 µs,4.82×,69.99%
   40,Uniform sides,12.9 ms,1.38 ms,9.88×,93.73%
   80,Area/aspect mixture,458 µs,60.8 µs,8.06×,93.25%
   80,Log-uniform sides,3.99 ms,672 µs,6.64×,92.99%
   80,Uniform sides,128 ms,16.8 ms,7.54×,95.14%
   200,Area/aspect mixture,36.5 ms,5.28 ms,6.79×,96.09%
   200,Log-uniform sides,275 ms,37.8 ms,7.39×,97.86%
   200,Uniform sides,3.53 s,178 ms,19.88×,96.20%

Uniform and log-uniform families sample each side from 1 to 1,000.
The area/aspect mixture samples areas and aspect ratios. At 200 rectangles
the mixture and uniform inputs both filled about 96% of the box, yet
2.2.0 took 5.28 ms for the mixture and 178 ms for uniform sides.

.. figure:: _static/benchmark-data/2.2.0/candidate/benchmark_random_overview.svg
   :alt: Median 2.2.0 time and density by rectangle count for three input families.
   :align: center

   The bands span the 10th to 90th percentiles across inputs. The
   :doc:`2.2.0 report <benchmark-2.2.0>` also covers coordinate
   scaling, structured inputs, thin rectangles and constrained packings.

Slower calls
============

Version 2.2.0 was slower on three inputs across the two campaigns. Each
failed before the placement search because a rectangle was wider than
the allowed box. Version 2.2.0 takes a tuple snapshot of the input list
before checking bounds. This adds work on this path, though these timings
cannot isolate its cost.

.. csv-table:: Time to reject an impossible width
   :header: "Campaign", "Rectangles", "Width limit", "2.1.1", "2.2.0", "Increase"
   :class: benchmark-table

   Standard,10,31,526 ns,592 ns,12.6%
   Tuning,72,4,912 ns,1004 ns,10.1%
   Held out,85,4,986 ns,1084 ns,10.0%

A separate :download:`four-pass check <_static/benchmark-data/2.2.0/width-check.jsonl.gz>`
repeated just these inputs. The 72- and 85-rectangle cases were slower
in both pairs. For ten rectangles the baseline varied enough to reverse
the result between pairs. The original measurements above include every
case and exclude this follow-up.

.. csv-table:: Follow-up medians in nanoseconds per call, in run order
   :header: "Rectangles", "2.1.1 (A1)", "2.2.0 (B1)", "2.2.0 (B2)", "2.1.1 (A2)"
   :class: benchmark-table

   10,670,605,607,534
   72,924,1039,1019,923
   85,999,1113,1124,999

Measurement conditions
======================

On 11 December 2026 we measured the 2.1.1 release (``fe557eb13569``)
and the 2.2.0 candidate (``f385fcd8fc52``). The library sources in the
2.2.0 release match the measured candidate. The archived results use
``baseline`` for 2.1.1 and ``candidate`` for 2.2.0.

One worker ran at a time on logical CPU 6, with no benchmark on its
SMT sibling, CPU 14. Debian 13 used
CPython 3.13.5, Cython 3.0.11 and GCC 14.2.0 with the distribution's
``-O2`` flags and no architecture-specific options. Frequency scaling
and boost stayed enabled with ``amd-pstate-epp``, the ``powersave``
governor and ``balance_performance`` preference.

These synthetic workloads measure warm calls on one machine. Input
distribution, CPU frequency, background activity and toolchain differences
can all change the results. The standard and focused suites use different
cases and timing settings. See :doc:`benchmark-methodology` to reproduce
each comparison.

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

The :download:`revision record <_static/benchmark-data/2.2.0/revisions.json>`
maps commits to library and binary fingerprints and identifies the
datasets and timing files.

* **Focused comparison** — :download:`per-case CSV <_static/benchmark-data/2.2.0/small-inputs.csv>`,
  :download:`inputs <_static/benchmark-data/2.2.0/focused/corpus.jsonl.gz>`
  and raw blocks in order
  :download:`A1 <_static/benchmark-data/2.2.0/focused/A1.jsonl.gz>`,
  :download:`B1 <_static/benchmark-data/2.2.0/focused/B1.jsonl.gz>`,
  :download:`B2 <_static/benchmark-data/2.2.0/focused/B2.jsonl.gz>`,
  :download:`A2 <_static/benchmark-data/2.2.0/focused/A2.jsonl.gz>`.
* **Standard comparison** — :download:`paired results <_static/benchmark-data/2.2.0/comparison/paired-results.jsonl>`,
  :download:`summary <_static/benchmark-data/2.2.0/comparison/comparison.json>`,
  :download:`inputs <_static/benchmark-data/2.2.0/candidate/corpus.jsonl.gz>`,
  :download:`2.1.1 blocks <_static/benchmark-data/2.2.0/baseline/results.jsonl.gz>`,
  :download:`2.2.0 blocks <_static/benchmark-data/2.2.0/candidate/results.jsonl.gz>`
  and the :download:`2.1.1 build manifest <_static/benchmark-data/2.2.0/baseline/manifest.json>`.
  The :doc:`2.2.0 report <benchmark-2.2.0>` includes its build manifest and figures.

The :doc:`original optimization study <small-input-performance>` compared
two development revisions, ``efd967c6ecfa`` and ``6d3df8b57b65``. The
:doc:`2.1.1 release overview <performance-2.1.1>` shows the original
measurements and example packings from that release.

.. toctree::
   :maxdepth: 1

   2.2.0 measurements <benchmark-2.2.0>
   Development revision 6d3df8b57b65 <benchmark-6d3df8b57b65>
   2.1.1 release overview <performance-2.1.1>
   2.1.1 release measurements <benchmark-details>
   benchmark-methodology
