Latency campaign — 2026-12-13
=============================

These measurements describe the source snapshot at library revision ``e94dccca128c035d8e7ffbf05f60d704959b278c9740350b3ab8a547cc67737c``
(package version string ``2.3.0``). The revision identifies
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
     - 2026-12-13 to 2026-12-13
   * - Measurement wall time
     - 0.03 hours
   * - Workloads / distinct exact inputs
     - 324 / 323
   * - Timing blocks / target per block
     - 7 / 50 ms
   * - Completed timed packing calls
     - 7,847,742 (warmup and calibration excluded)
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

.. figure:: _static/benchmark-data/2.3.0/candidate/benchmark_random_overview.svg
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
     - 1.24 µs [1.18 µs, 1.31 µs]
     - 1.37 µs
     - 1.44 µs
     - 82.08%
     - 0
   * - Area aspect
     - 20
     - 8
     - 2.53 µs [2.09 µs, 4.5 µs]
     - 5.22 µs
     - 5.95 µs
     - 85.09%
     - 0
   * - Area aspect
     - 40
     - 8
     - 7.64 µs [5.91 µs, 10.3 µs]
     - 10.6 µs
     - 10.6 µs
     - 82.55%
     - 0
   * - Area aspect
     - 80
     - 8
     - 56.7 µs [34.1 µs, 91.4 µs]
     - 95.9 µs
     - 101 µs
     - 93.25%
     - 0
   * - Area aspect
     - 120
     - 8
     - 532 µs [248 µs, 761 µs]
     - 1.16 ms
     - 1.62 ms
     - 93.91%
     - 0
   * - Area aspect
     - 160
     - 8
     - 1.72 ms [906 µs, 4.1 ms]
     - 4.4 ms
     - 4.75 ms
     - 95.02%
     - 0
   * - Area aspect
     - 200
     - 8
     - 5.02 ms [2.84 ms, 8.16 ms]
     - 8.89 ms
     - 9.2 ms
     - 96.09%
     - 0
   * - Log uniform
     - 10
     - 8
     - 1.41 µs [1.31 µs, 1.6 µs]
     - 1.72 µs
     - 1.75 µs
     - 87.66%
     - 0
   * - Log uniform
     - 20
     - 8
     - 3.72 µs [3.16 µs, 5.51 µs]
     - 5.79 µs
     - 6.11 µs
     - 78.30%
     - 0
   * - Log uniform
     - 40
     - 8
     - 23.7 µs [18.7 µs, 39.1 µs]
     - 47.1 µs
     - 56.4 µs
     - 69.99%
     - 0
   * - Log uniform
     - 80
     - 8
     - 666 µs [484 µs, 842 µs]
     - 889 µs
     - 943 µs
     - 92.99%
     - 0
   * - Log uniform
     - 120
     - 8
     - 4.51 ms [3.84 ms, 5.43 ms]
     - 6.16 ms
     - 7.01 ms
     - 96.39%
     - 0
   * - Log uniform
     - 160
     - 8
     - 15.8 ms [11.4 ms, 18.8 ms]
     - 20.2 ms
     - 21.8 ms
     - 97.49%
     - 0
   * - Log uniform
     - 200
     - 8
     - 36.8 ms [29.1 ms, 48.3 ms]
     - 53.7 ms
     - 60 ms
     - 97.86%
     - 0
   * - Uniform
     - 10
     - 8
     - 3.88 µs [3.52 µs, 7.27 µs]
     - 7.27 µs
     - 7.28 µs
     - 91.61%
     - 0
   * - Uniform
     - 20
     - 8
     - 45.2 µs [40.2 µs, 53.3 µs]
     - 55.2 µs
     - 57.3 µs
     - 93.16%
     - 0
   * - Uniform
     - 40
     - 8
     - 1.34 ms [1.03 ms, 1.48 ms]
     - 1.49 ms
     - 1.5 ms
     - 93.73%
     - 0
   * - Uniform
     - 80
     - 8
     - 16.1 ms [15.6 ms, 18.9 ms]
     - 19.1 ms
     - 19.3 ms
     - 95.14%
     - 0
   * - Uniform
     - 120
     - 8
     - 36.2 ms [34.1 ms, 38.1 ms]
     - 39.8 ms
     - 40 ms
     - 97.00%
     - 0
   * - Uniform
     - 160
     - 8
     - 74 ms [68 ms, 83.9 ms]
     - 84.5 ms
     - 85 ms
     - 97.42%
     - 0
   * - Uniform
     - 200
     - 8
     - 138 ms [125 ms, 139 ms]
     - 140 ms
     - 141 ms
     - 97.54%
     - 0

Coordinate scaling and exact bigint reduction
=============================================

These cases multiply fixed base geometries by powers of two. Their common factors
allow exact GCD reduction after native integer bookkeeping overflows. They do not
represent general huge coprime coordinates; those appear in the scenario table below.

.. figure:: _static/benchmark-data/2.3.0/candidate/benchmark_scale_sweep.svg
   :alt: Runtime, matched-input slowdown and observed fallback share.
   :align: center

   Runtime, matched-input slowdown and observed fallback share. Completed packings only; consult outcome counts for timeouts.

Structured inputs and the thin-rectangle fixture
================================================

The square sequence and fixed-perimeter sequence are fixed inputs at each length.
The thin-rectangle sweep modifies one height in a known stress fixture. Repeated
timing blocks measure noise on those fixtures, not a population of geometries.

.. figure:: _static/benchmark-data/2.3.0/candidate/benchmark_structured_inputs.svg
   :alt: Runtime and density of fixed structured sequences.
   :align: center

   Runtime and density of fixed structured sequences. Completed packings only; consult outcome counts for timeouts.

.. figure:: _static/benchmark-data/2.3.0/candidate/benchmark_thin_pathology.svg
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
     - 638 µs [492 µs, 720 µs]
     - 737 µs
     - 756 µs
     - 94.15%
     - 0
   * - Bounded exact grid
     - 64
     - 1
     - 1.41 µs
     - 1.41 µs
     - 1.41 µs
     - 100.00%
     - 0
   * - Bounded impossible
     - 10
     - 1
     - 591 ns
     - 591 ns
     - 591 ns
     - —
     - 0
   * - Duplicate tiles
     - 256
     - 8
     - 115 µs [56.9 µs, 348 µs]
     - 716 µs
     - 984 µs
     - 100.00%
     - 0
   * - Height limited sprites
     - 64
     - 8
     - 1.14 ms [953 µs, 1.34 ms]
     - 1.39 ms
     - 1.46 ms
     - 94.47%
     - 0
   * - Large height
     - 2
     - 1
     - 171 ns
     - 171 ns
     - 171 ns
     - 100.00%
     - 0
   * - One unit improvement
     - 4
     - 1
     - 772 ns
     - 772 ns
     - 772 ns
     - 57.14%
     - 0
   * - Partial impossible
     - 10
     - 1
     - 704 ns
     - 704 ns
     - 704 ns
     - —
     - 0
   * - Width limited sprites
     - 64
     - 8
     - 2.2 ms [1.99 ms, 2.5 ms]
     - 3.04 ms
     - 3.68 ms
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

* :download:`Machine, source and build manifest <_static/benchmark-data/2.3.0/candidate/manifest.json>`
* :download:`Full numeric summary <_static/benchmark-data/2.3.0/candidate/summary.json>`
* :download:`Compressed raw measurements <_static/benchmark-data/2.3.0/candidate/results.jsonl.gz>`
* :download:`Exact input corpus <_static/benchmark-data/2.3.0/candidate/corpus.jsonl.gz>`
* :download:`Measured source snapshot <_static/benchmark-data/2.3.0/candidate/source.tar.gz>`
* :download:`Native compiler log <_static/benchmark-data/2.3.0/candidate/build.log>`
* :download:`Figure and summary bindings <_static/benchmark-data/2.3.0/candidate/plot_manifest.json>`
* :download:`Plot and report source snapshot <_static/benchmark-data/2.3.0/candidate/plot-source.tar.gz>`

Corpus fingerprint: ``85521a70d71fad99adc7f3e968c305a7c0cf30eb07b873e83856d59da8828dff``.

Native extension fingerprint: ``3528a539ecd9f67308957128bc2d333b4aaef3dbad8afa996485a2ebd5f7368f``.
