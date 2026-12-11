Small-input packing performance
===============================

This historical study compared two development revisions,
``efd967c6ecfa`` and ``6d3df8b57b65``. See the :doc:`performance guide
<benchmarks>` for the comparison of released 2.1.1 with the 2.2.0 candidate.

Across 99 workloads with fewer than 100 rectangles, one call per workload
took **621.18 ms on the baseline and 74.22 ms on the reviewed build**. That
is an **88.1% time reduction** (8.37× speedup). On the 50 held-out workloads
the reduction was 88.3%. All 110 successful cases across all input sizes
retained their enclosing width and height. All 4 intentionally infeasible
cases retained their outcomes and prefix lengths.

.. csv-table:: Wall-clock time and distribution of per-case speedups
   :header: "Workloads", "Cases", "Baseline sum (ms)", "Reviewed sum (ms)", "Ratio of sums", "P10", "Median", "P90", "Worst"

   All under 100,99,621.18,74.22,8.37×,1.36×,4.03×,16.92×,0.96×
   Development,49,285.91,34.93,8.19×,1.24×,4.75×,16.80×,0.96×
   Held out,50,335.26,39.29,8.53×,1.96×,4.00×,16.87×,0.96×
   Larger (100–320),15,1905.71,406.42,4.69×,3.22×,4.11×,5.23×,3.17×

.. csv-table:: Results by number of rectangles
   :header: "Count", "Cases", "Baseline sum (ms)", "Reviewed sum (ms)", "Ratio of sums", "Median case speedup"

   1–3,9,0.0053,0.0017,3.02×,2.92×
   4–9,16,0.0441,0.0194,2.28×,1.46×
   10–24,21,3.919,0.498,7.86×,5.03×
   25–49,16,26.654,3.726,7.15×,5.31×
   50–99,37,590.557,69.974,8.44×,5.99×
   100–256,9,654.209,144.934,4.51×,4.11×
   257–320,6,1251.505,261.483,4.79×,4.01×

Of the 99 small cases, 92 met the 20% target individually and 97 ran faster.
The largest slowdown was on the 85-rectangle infeasible-width case (1,051 ns
to 1,097 ns). The other slowdown was on the 72-rectangle infeasible-width
case (972 ns to 1,014 ns). Among successful small packings the lowest
speedup was 1.12× on the 4-rectangle log-uniform case. The highest
small-case speedup was 77.15× on the 10-rectangle thin pathology at height
512 (319.23 µs to 4.14 µs).

The slowest original small case was the 81-rectangle uniform case (106.43 ms
to 13.04 ms). The slowest reviewed small case was the 80-rectangle uniform
case (102.85 ms to 13.66 ms). The two passes separately gave 621.08 and
621.18 ms for the baseline, and 74.36 and 74.16 ms for the reviewed build.

Packing densities across the 95 successful small cases had a mean of 89.045%
and a minimum of 17.462% on both builds. The minimum on the reviewed build
occurred on the 16-rectangle log-uniform case. The 15 successful larger
cases had a mean of 99.206% and a minimum of 96.916% on both builds.

The :download:`per-case CSV
<_static/benchmark-data/6d3df8b57b65/small-inputs.csv>` includes every seed,
input digest, integer area, enclosing dimensions, density, prefix length and
timing block with its repeat count.

During development, a separate larger-input check measured three serial
public calls per case on CPU 6. The table shows median times for uniform
rectangles and speedups for all three families. All 12 bounding boxes
matched. The optional ``extended`` split regenerates these inputs.
The :download:`per-case development results
<_static/benchmark-data/6d3df8b57b65/focused/development-extended.csv>`
include times and both bounding boxes.

.. csv-table:: Development measurements on additional larger inputs
   :header: "Rectangles", "Uniform baseline (ms)", "Uniform final (ms)", "Uniform speedup", "Square speedup", "Strip speedup"

   257,1129.4,162.1,6.97×,4.11×,5.41×
   320,2729.8,340.2,8.02×,4.75×,5.52×
   512,9671.2,901.6,10.73×,5.55×,6.18×
   1024,59655.5,4186.9,14.25×,6.35×,8.53×

How the measurements were made
------------------------------

The baseline was a clean archive of commit
``efd967c6ecfae1cb7ca136c6c16cdd4eff9ca3ed``. An initial five-block run
of all 108 original cases completed before any implementation changes.
Development used the 49 tuning cases. The 50 held-out cases use different
counts and seeds, and include a shuffled guillotine tiling. The nine
original larger cases use 100, 160 and 256 rectangles. Six supplementary
cases at 257 and 320 check the boundary of an experimental size cutoff.
The benchmark records a SHA-256 digest of the actual rectangles and bounds
for every case.

Workloads combine uniform sides, log-uniform sides and mixed area/aspect
ratios across three dimension scales, square sequences, fixed-perimeter
sequences, crossed thin strips, the project's high-coordinate thin
pathology, duplicate tiles, bounded sprites, bigint approximation, exact
grids, impossible bounds and partial packings. Two intentionally infeasible
cases per small-input split exercise error handling.

The focused comparison used reviewed commit ``6d3df8b57b65`` and two passes
per build in baseline, final, final, baseline order. Each pass used a fresh
process pinned to logical CPU 6 on a Ryzen 7 9700X running Debian 13.
No benchmark ran on its SMT sibling during the timing campaign.
Timing runs were serialized with a file lock. Both builds used CPython
3.13.5, Cython 3.0.11, GCC 14.2.0 and the same default distribution flags
(``-O2``, no architecture-specific options). Frequency scaling and boost
remained enabled with the ``amd-pstate-epp`` driver and the
``balance_performance`` preference.

Each case calls the public Python API with a prebuilt list. The existing
benchmark runner warms up, calibrates the iteration count, disables cyclic
GC during timing and takes five wall-clock blocks per pass, targeting 8 ms
per block. Slow calls run once per block. The two build pairs use shared
shuffle seeds 421 and 991. Each case time is the median of its ten per-call
block times. Summed times give each workload one call. Speedup percentiles
give each workload one vote, using linear interpolation. Geometry validation
runs outside the clock and uses Python integers. The comparison rejects an
increased integer enclosing area, an invalid outcome or a shorter benchmark
partial prefix.

Where the time went
-------------------

On a deterministic 72-rectangle irregular workload, a nine-CPU-second
``profil(3)`` sample of the original shared object attributed 840 of 900
samples to ``grid_find_region``, 55 to ``grid_split`` and five to
``grid_try_pack``. The input used independent uniform widths/heights in
1–600, seeded with ``i + 731`` and ``i + 100`` respectively for rectangle
``i``. Rebuilding and probing a linked row/column jump grid for successive
box heights dominated the original implementation.

The new single-threaded kernel stores ordered vertical strips with a
skyline and enclosed free intervals. A trial checks adjacent strips for the
rectangle's full height. A cached maximum hole height makes the common
skyline placement cheap. For small inputs, the next trial starts at the
earliest height where a different placement can fit. Checking horizontal
blockers eliminates height changes that cannot affect the placement.
Scratch storage is allocated once per operation, and the same code emits
the winning coordinates. Small exact solvers, symmetry checks and an
occupied-area stopping condition remove entire searches. Scattering the
coordinates to their original indices also removes a final sort.

Experiments and tradeoffs
-------------------------

These development comparisons used the tuning split and shorter timing
blocks. Each multiplier names its comparator. The authoritative numbers
above measure the complete implementation together.

* Replacing the jump grid with explicit column gap lists gave 3.38×
  aggregate speedup over baseline. Separating the skyline from enclosed
  intervals raised that to 4.92×. Combining exact height events with
  shared trial/replay code reached 5.56×. Filtering horizontally blocked
  events then increased throughput by a further 14%, and caching maximum
  hole heights added another 9%.
* A fixed capacity of eight holes with a fallback, and a growing workspace
  with retries, were slower than reserving the proven bound up front.
  Each hole has a distinct top at the bottom of a rectangle in its strip.
  The same coordinate is the top of an earlier supporting rectangle
  outside that strip. This bounds the number of holes in one strip by
  half the rectangle count, rounded up.
* Eliding equivalent orders and transposes and stopping at perfect density
  gave a further 1.23× on the integrated tuning build. The 80-square
  sequence went from 4.18 to 1.05 ms in that experiment. Caching two
  sorted copies instead added allocation without a measurable return.
* Area and clique bounds from rectangles taller or wider than half a
  candidate box changed aggregate time by about 1% or less. A balanced
  initial bounding box changed it by less than 0.1%. Neither justified
  its extra work on ordinary inputs.
* Replaying individual cached prefix placements gained about 5% on summed
  time but lost about 8% on the geometric mean. Copying halfway or
  quarter-way grid checkpoints was also slower. Each added substantial
  state to manage across candidate boxes.
* An exact pair/triple solver improved exploratory pair timings by
  3.2–3.6× and an independent 256-instance triple benchmark by 4.7×.
  It found the brute-force minimum area in 2,400 constrained cases.
  Applying compact layouts indiscriminately to rounded bigint inputs
  worsened original-unit area in 225 of 2,000 tests. The retained version
  keeps the original ordering and height schedule on lossy retries.

Instruction counts
------------------

The host denied the user-space hardware instruction event
(``perf_event_open`` returned ``EACCES``). The following software counts
come from x86 single-stepping one warmed public API call on unchanged
binaries. They cover Python, the extension and libc. Kernel work and the
signal handler are outside the count. Repeated string instructions can
generate more than one step, so the numbers describe user-mode instruction
steps. The timing campaign ran without the probe.

.. csv-table:: Uniform sides in 1–63, seed 93843 plus the rectangle count
   :header: "Rectangles", "Baseline steps", "Reviewed steps", "Reduction"

   1,7260,2390,67.1%
   3,12286,3721,69.7%
   8,89103,63455,28.8%
   16,1828509,653368,64.3%
   24,5065896,2049360,59.5%

Correctness and remaining opportunities
---------------------------------------

The Python suite ran 157 tests with one existing, intentionally unbounded
stress test skipped. The native tests passed with both GCC and Clang.
New regression tests exercise compact layouts, rounded bigint ties,
scratch-size overflow, cavity updates, and exact height events against
an exhaustive sweep using the cell implementation.

The :doc:`standard campaign <benchmark-6d3df8b57b65>` replayed all 324 jobs
in the published 2.1.1 corpus and produced 322 complete packings and two
matching failures. The median speedup across all 324 jobs was
5.79×. Rejecting an impossible bound on ten rectangles took 589 ns, up
from 547 ns. Eight complete packings used less area, with reductions
from 0.05% to 1.06%. All eight had fewer than 100 rectangles. The other
314 complete packings retained the baseline area.

The :download:`paired results <_static/benchmark-data/6d3df8b57b65/comparison/paired-results.jsonl>`,
:download:`baseline blocks <_static/benchmark-data/6d3df8b57b65/baseline/results.jsonl.gz>`
and :download:`revision record <_static/benchmark-data/6d3df8b57b65/revisions.json>`
belong to this study. The existing benchmark CLI can replay
that frozen input file with its ``run --corpus`` option.

In additional seeded differential checks, all 1,053 complete results among
1,650 workloads retained their true area. The other 597 produced valid
input prefixes, with two longer than before. Another 2,000 rounded
bigint instances retained their areas in original units. AddressSanitizer
and UndefinedBehaviorSanitizer checks compared every placed coordinate,
used width, feasibility and height increment on 100,000 small candidate
boxes and 2,400 larger boxes. An additional 80,000 small searches matched
the minimum found by testing each integer height with the reference grid.

An independent review checked another 1,600 cases near integer limits,
including arbitrary-precision inputs, symmetric sets and tight bounds. The
cases ran against the baseline and reviewed code with native 64-bit geometry
and again in a build that simulated 32-bit C long geometry and fallback
limits. At each width all 688 baseline successes remained successful. Seven
used less area and 681 retained their area. All error categories matched,
all partial prefixes were valid and six prefixes grew. The simulated build
exercised arithmetic limits on the Linux host.

The review also compared strip and cell placements across 1,010,025
candidate boxes from 59,049 ordered sequences. Another 60,000 randomized
small searches checked height events against exhaustive integer-height
sweeps. In 8,000 checks of the adaptive search schedule, the strips
and reference grid returned the same bounding boxes. Of these, 4,828
activated coarse stepping.

Exact height search eliminates dependence on absolute coordinate scale
when there are few placement changes. Its running time still depends on
how many distinct placements the geometry produces. Across 4,000
high-coordinate stress searches, exact stepping needed 437,339 candidate
trials. The original used at least 2,541,647 (147 searches stopped at a
10,000-trial experiment cap). Some individual strategies did more work
with exact stepping, including one increase from 167 to 879 trials.

The main remaining cost on medium and large inputs is visiting strips
where the rectangle exceeds the available height. In a height-ordered
uniform case with 80 rectangles, 802,822 of 948,277 probed columns rejected
the rectangle at their skyline. An index over groups of columns could
skip these probes if it also preserves the earliest viable height event.
On this LP64 build the main strip workspace for 1,024 rectangles uses
8,437,840 bytes, compared with about 8,478,800 bytes of cell and matrix
storage in the baseline. Scratch reservation remains quadratic in
rectangle count. Sparse growth
is worth revisiting for memory-limited large inputs. The error-path timings
and the 4–9 group leave less room to save time in the placement kernel
because validation, allocation and sorting occupy more of each call.

A future ordering experiment could compare descending area and perimeter
with the existing height and width orders under the same time budget.
Lesh and colleagues improved fixed-width strip packings by perturbing
these orders. Here the quantity to measure is the enclosing area with
both dimensions free. `New Heuristic and Interactive Approaches to 2D
Rectangular Strip Packing <https://www.merl.com/publications/docs/TR2005-113.pdf>`_.


Reproduction
------------

The :download:`focused corpus
<_static/benchmark-data/6d3df8b57b65/focused/corpus.jsonl.gz>` contains the
rectangles and constraints. The :download:`development CSV
<_static/benchmark-data/6d3df8b57b65/focused/development.csv>` records the
first study. The reviewed comparison used the two clean extensions built
by the standard campaign. To reuse those builds, follow
:ref:`original-optimization-reproduction` and retain its ``$run`` directory.
From the clean checkout at ``69bc6b6ee266``, run the following in sequence
on the same CPU.

.. code-block:: bash

   baseline="$run/baseline/runtime"
   candidate="$run/candidate/runtime"
   measure() {
       taskset -c 6 python3 -m benchmark.small_inputs "$1" "$run/$2.jsonl" \
           --order-seed "$3" --blocks 5 --block-ms 8
   }
   measure "$baseline" A1 421
   measure "$candidate" B1 421
   measure "$candidate" B2 991
   measure "$baseline" A2 991
   python3 -m benchmark.small_inputs compare \
       --baseline "$run/A1.jsonl" "$run/A2.jsonl" \
       --candidate "$run/B1.jsonl" "$run/B2.jsonl" --output "$run/cases.csv"

For a focused-only reproduction, build each clean checkout with
``python3 setup.py build_ext --inplace``, set ``baseline`` and ``candidate``
to those checkout roots, and set ``run`` to a new output directory.

Pass ``--split extended`` to measure the separate 257–1024 workload set
with the same calibrated runner. For the three-call medians reported
above, generate the same cases with ``workloads("extended")``, time three calls
to ``rpack.pack(sizes)`` per case and take the median, excluding validation
and generation from the timer.

For the optional software instruction counts on Linux/x86-64, use the same
two build directories and run these commands separately from timings.

.. code-block:: bash

   gcc -O2 -Wall -shared -fPIC $(python3-config --includes) \
       benchmark/count_instructions.c -o "$run/count.so"
   taskset -c 6 python3 -m benchmark.small_inputs "$baseline" "$run/base-steps.jsonl" \
       --instructions "$run/count.so"
   taskset -c 6 python3 -m benchmark.small_inputs "$candidate" "$run/final-steps.jsonl" \
       --instructions "$run/count.so"
