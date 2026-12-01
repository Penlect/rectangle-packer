Latency campaign — 2026-12-01
=============================

These measurements describe the source snapshot at library revision ``1481300dda0ccf5f105c9d6be521f250165b0e1b42cde1c1b513852572b61ab6``
(package version string ``2.1.1``). The revision identifies
the measured implementation; the version string alone does not establish a released build.

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Measurement
     - Value
   * - Machine label / processor
     - amd-9700x-01 / AMD Ryzen 7 9700X 8-Core Processor
   * - System
     - Linux-x86_64
   * - Python
     - 3.13.5
   * - Mode / workers
     - latency / 1
   * - Requested CPU affinity
     - 6
   * - CPU governor
     - powersave
   * - Collection dates (UTC)
     - 2026-12-01 to 2026-12-01
   * - Measurement wall time
     - 0.03 hours
   * - Workloads / distinct exact inputs
     - 324 / 323
   * - Timing blocks / target per block
     - 7 / 50 ms
   * - Completed timed packing calls
     - 8,015,665 (warmup and calibration excluded)
   * - Deadline for an entire job
     - 600 s

One worker measured latency with the other physical cores available.
This controls intentional benchmark contention; it does not guarantee the absence
of operating-system noise or predict performance on another machine.

How to read the tables
======================

Each input contributes the median of its timed blocks. Table percentiles describe
variation between inputs, not individual calls. Brackets give a 95% percentile-bootstrap
interval for the input-population median, using 1,000 deterministic resamples.
Repeated calls and duplicate inputs are not extra independent samples.
A fixed fixture has no input-population interval. Intervals do not account for
systematic run-to-run changes in frequency, temperature, or background activity.

The random families are synthetic distributions, not a sample of user applications.
Tail estimates from small input counts, especially below 20, are uncertain.
Dimensions are integer units, and rectangles keep their orientation. Packing density
measures occupied area inside the returned bounding box, not closeness to a known optimum.

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Outcome
     - Jobs
   * - Valid complete packing
     - 322
   * - Expected failure on deliberately infeasible bounds
     - 2
   * - Job deadline exceeded
     - 0

Rectangle count and input shape
===============================

Uniform sides use independent dimensions in [1, 1000]. Log-uniform sides
cover that same range with more small pieces. The area/aspect mixture combines
log-uniform areas with aspect ratios between 1/16 and 16. These distributions
exercise different search costs even at equal rectangle counts.

.. figure:: _static/benchmark-data/6d3df8b57b65/candidate/benchmark_random_overview.svg
   :alt: Median runtime and density; shading spans input p10–p90.
   :align: center

   Median runtime and density; shading spans input p10–p90. Completed packings only; consult outcome counts for timeouts.

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Family
     - Rectangles
     - Inputs
     - Median [95% interval]
     - p90
     - p95
     - Median density
     - Timeouts
   * - Area aspect
     - 10
     - 8
     - 1.2 µs [1.16 µs, 1.31 µs]
     - 1.36 µs
     - 1.41 µs
     - 82.08%
     - 0
   * - Area aspect
     - 20
     - 8
     - 2.55 µs [2.07 µs, 4.72 µs]
     - 5.51 µs
     - 6.34 µs
     - 85.09%
     - 0
   * - Area aspect
     - 40
     - 8
     - 7.76 µs [5.91 µs, 10.5 µs]
     - 10.9 µs
     - 10.9 µs
     - 82.55%
     - 0
   * - Area aspect
     - 80
     - 8
     - 60.3 µs [37.7 µs, 97.3 µs]
     - 103 µs
     - 110 µs
     - 93.25%
     - 0
   * - Area aspect
     - 120
     - 8
     - 543 µs [254 µs, 799 µs]
     - 1.07 ms
     - 1.38 ms
     - 93.91%
     - 0
   * - Area aspect
     - 160
     - 8
     - 1.81 ms [942 µs, 3.3 ms]
     - 3.94 ms
     - 4.68 ms
     - 95.02%
     - 0
   * - Area aspect
     - 200
     - 8
     - 5.26 ms [3.01 ms, 7.93 ms]
     - 8.06 ms
     - 8.15 ms
     - 96.09%
     - 0
   * - Log uniform
     - 10
     - 8
     - 1.38 µs [1.34 µs, 1.57 µs]
     - 1.69 µs
     - 1.72 µs
     - 87.66%
     - 0
   * - Log uniform
     - 20
     - 8
     - 3.89 µs [3.16 µs, 5.44 µs]
     - 5.95 µs
     - 6.55 µs
     - 78.30%
     - 0
   * - Log uniform
     - 40
     - 8
     - 25.3 µs [20 µs, 42.9 µs]
     - 49.7 µs
     - 57.8 µs
     - 69.99%
     - 0
   * - Log uniform
     - 80
     - 8
     - 671 µs [481 µs, 864 µs]
     - 913 µs
     - 971 µs
     - 92.99%
     - 0
   * - Log uniform
     - 120
     - 8
     - 4.1 ms [3.23 ms, 5.78 ms]
     - 6.23 ms
     - 6.71 ms
     - 96.39%
     - 0
   * - Log uniform
     - 160
     - 8
     - 17.2 ms [10.6 ms, 19.1 ms]
     - 21 ms
     - 23.2 ms
     - 97.49%
     - 0
   * - Log uniform
     - 200
     - 8
     - 38 ms [31.1 ms, 49.9 ms]
     - 56.3 ms
     - 63.7 ms
     - 97.86%
     - 0
   * - Uniform
     - 10
     - 8
     - 4.07 µs [3.67 µs, 7.58 µs]
     - 7.59 µs
     - 7.6 µs
     - 91.61%
     - 0
   * - Uniform
     - 20
     - 8
     - 49.3 µs [43.1 µs, 57.2 µs]
     - 59.1 µs
     - 61.2 µs
     - 93.16%
     - 0
   * - Uniform
     - 40
     - 8
     - 1.38 ms [1.06 ms, 1.53 ms]
     - 1.54 ms
     - 1.55 ms
     - 93.73%
     - 0
   * - Uniform
     - 80
     - 8
     - 16.8 ms [16.3 ms, 19.7 ms]
     - 19.9 ms
     - 20.2 ms
     - 95.14%
     - 0
   * - Uniform
     - 120
     - 8
     - 50.6 ms [46.7 ms, 55.1 ms]
     - 57.8 ms
     - 58 ms
     - 95.58%
     - 0
   * - Uniform
     - 160
     - 8
     - 102 ms [85.4 ms, 126 ms]
     - 128 ms
     - 130 ms
     - 95.94%
     - 0
   * - Uniform
     - 200
     - 8
     - 181 ms [172 ms, 185 ms]
     - 188 ms
     - 191 ms
     - 96.20%
     - 0

Coordinate scaling and exact bigint reduction
=============================================

These cases multiply fixed base geometries by powers of two. Their common factors
allow exact GCD reduction after native integer bookkeeping overflows. They do not
represent general huge coprime coordinates; those appear in the scenario table below.

.. figure:: _static/benchmark-data/6d3df8b57b65/candidate/benchmark_scale_sweep.svg
   :alt: Runtime, matched-input slowdown and observed fallback share.
   :align: center

   Runtime, matched-input slowdown and observed fallback share. Completed packings only; consult outcome counts for timeouts.

Structured inputs and the thin-rectangle fixture
================================================

The square sequence and fixed-perimeter sequence are fixed inputs at each length.
The thin-rectangle sweep modifies one height in a known stress fixture. Repeated
timing blocks measure noise on those fixtures, not a population of geometries.

.. figure:: _static/benchmark-data/6d3df8b57b65/candidate/benchmark_structured_inputs.svg
   :alt: Runtime and density of fixed structured sequences.
   :align: center

   Runtime and density of fixed structured sequences. Completed packings only; consult outcome counts for timeouts.

.. figure:: _static/benchmark-data/6d3df8b57b65/candidate/benchmark_thin_pathology.svg
   :alt: Thin-rectangle stress case, compared with a random reference median.
   :align: center

   Thin-rectangle stress case, compared with a random reference median. Completed packings only; consult outcome counts for timeouts.

Constraints, approximation and regression fixtures
==================================================

The approximate-bigint family uses 32 huge rectangles with coprime coordinates.
Sprite-like cases constrain either width or height to 512 units. Duplicate tiles
draw sides from 8, 16, 32 and 64 units. The exact grid is 64 identical tiles inside
a 128-by-128 bound. The two deliberately impossible families measure failure-path
latency and have no complete-packing density. Regression fixtures are small
specific inputs; they are not representative application distributions.

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Family
     - Rectangles
     - Inputs
     - Median [95% interval]
     - p90
     - p95
     - Median density
     - Timeouts
   * - Bigint approximate
     - 32
     - 8
     - 681 µs [514 µs, 778 µs]
     - 789 µs
     - 801 µs
     - 94.15%
     - 0
   * - Bounded exact grid
     - 64
     - 1
     - 1.44 µs
     - 1.44 µs
     - 1.44 µs
     - 100.00%
     - 0
   * - Bounded impossible
     - 10
     - 1
     - 589 ns
     - 589 ns
     - 589 ns
     - —
     - 0
   * - Duplicate tiles
     - 256
     - 8
     - 516 µs [80.7 µs, 1.26 ms]
     - 1.88 ms
     - 1.91 ms
     - 100.00%
     - 0
   * - Height limited sprites
     - 64
     - 8
     - 1.36 ms [1.11 ms, 1.55 ms]
     - 1.61 ms
     - 1.68 ms
     - 94.47%
     - 0
   * - Large height
     - 2
     - 1
     - 191 ns
     - 191 ns
     - 191 ns
     - 100.00%
     - 0
   * - One unit improvement
     - 4
     - 1
     - 717 ns
     - 717 ns
     - 717 ns
     - 57.14%
     - 0
   * - Partial impossible
     - 10
     - 1
     - 714 ns
     - 714 ns
     - 714 ns
     - —
     - 0
   * - Width limited sprites
     - 64
     - 8
     - 2.4 ms [2.23 ms, 2.76 ms]
     - 3.36 ms
     - 4.05 ms
     - 93.66%
     - 0

.. list-table::
   :header-rows: 1
   :class: benchmark-table

   * - Observed warmup route
     - Completed jobs
   * - approximate
     - 8
   * - exact_gcd
     - 17
   * - native
     - 299

Evidence and reuse
==================

All displayed values are generated from the verified campaign. The corpus stores
the exact rectangles, bounds and expected outcomes; the raw records preserve every
timing block and repeat count. Reuse this corpus to evaluate another implementation
without relying on the current random generator.

* :download:`Machine, source and build manifest <_static/benchmark-data/6d3df8b57b65/candidate/manifest.json>`
* :download:`Full numeric summary <_static/benchmark-data/6d3df8b57b65/candidate/summary.json>`
* :download:`Compressed raw measurements <_static/benchmark-data/6d3df8b57b65/candidate/results.jsonl.gz>`
* :download:`Exact input corpus <_static/benchmark-data/6d3df8b57b65/candidate/corpus.jsonl.gz>`
* :download:`Measured source snapshot <_static/benchmark-data/6d3df8b57b65/candidate/source.tar.gz>`
* :download:`Native compiler log <_static/benchmark-data/6d3df8b57b65/candidate/build.log>`
* :download:`Figure and summary bindings <_static/benchmark-data/6d3df8b57b65/candidate/plot_manifest.json>`
* :download:`Plot and report source snapshot <_static/benchmark-data/6d3df8b57b65/candidate/plot-source.tar.gz>`

Corpus fingerprint: ``85521a70d71fad99adc7f3e968c305a7c0cf30eb07b873e83856d59da8828dff``.

Native extension fingerprint: ``dae2180d16b438487708ae155341acf037db4719f2fd3bfb2fb2d34ccdeaeeda``.
