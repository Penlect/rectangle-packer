===========================
Performance and limitations
===========================

For 99 workloads with fewer than 100 rectangles, one warm call per
workload totaled **621.18 ms** at baseline revision ``efd967c`` and
**74.22 ms** at revision ``6d3df8b57b65`` on an AMD Ryzen 7 9700X.
Execution time fell by **88.1%** (8.37× speedup).
On the 50 held-out workloads, the speedup was **8.53×**.
Of the 99 small workloads, 92 met the 20% target individually. The two
slower cases took an extra 42–46 ns to reject an impossible width.
All 95 successful small workloads retained their baseline enclosing area.
The :download:`focused per-case measurements <_static/benchmark-data/6d3df8b57b65/small-inputs.csv>`
include the held-out cases, shape constraints and larger-input checks.

Representative results
======================

The standard campaign used the same frozen inputs on both revisions.
Each input contributes its median warm-call time over 7 timed
blocks. Each row gives the median latency for successful inputs in that
group, the median paired speedup (baseline time divided by measured-revision
time on each input), and median density at the measured revision.

.. csv-table::
   :header: "Rectangles","Family","Input pairs","Baseline","6d3df8b57b65","Speedup","Density"
   :class: benchmark-table

   40,Area/aspect mixture,8,20.1 µs,7.76 µs,2.29×,82.55%
   40,Log-uniform sides,8,133 µs,25.3 µs,4.65×,69.99%
   40,Uniform sides,8,12.8 ms,1.38 ms,9.86×,93.73%
   80,Area/aspect mixture,8,456 µs,60.3 µs,7.76×,93.25%
   80,Log-uniform sides,8,3.99 ms,671 µs,6.40×,92.99%
   80,Uniform sides,8,128 ms,16.8 ms,7.45×,95.14%
   200,Area/aspect mixture,8,36.6 ms,5.26 ms,6.75×,96.09%
   200,Log-uniform sides,8,275 ms,38 ms,7.42×,97.86%
   200,Uniform sides,8,3.52 s,181 ms,19.70×,96.20%

Uniform and log-uniform families sample each side from 1 to 1,000.
The area/aspect mixture samples areas and aspect ratios. Density is the
fraction of the enclosing box covered by the rectangles.

.. figure:: _static/benchmark-data/6d3df8b57b65/candidate/benchmark_random_overview.svg
   :alt: Median packing time and density across rectangle counts for three input families.
   :align: center

   Measurements for revision ``6d3df8b57b65``. The bands show the spread
   from the 10th to the 90th percentile across the measured inputs.

Quality and variation
=====================

Both revisions produced 322 valid packings and rejected the same two
infeasible inputs. Eight successful packings used a smaller enclosing
area and the other 314 retained their area. The median speedup across
all 324 inputs was 5.79×. One call was slower. Rejecting an impossible
bound on ten rectangles took 589 ns, up from 547 ns (7.6%).

The random count sweep covers eight inputs per family and rectangle
count. It measures warm-call latency on one CPU. Shape distribution
matters even at a fixed count. For 80 rectangles the optimized build
took a median of 60.3 µs for the area/aspect mixture and 16.8 ms for
uniform sides.

The other measured-revision figures cover the
:download:`dimension-scale sweep <_static/benchmark-data/6d3df8b57b65/candidate/benchmark_scale_sweep.svg>`,
:download:`structured inputs <_static/benchmark-data/6d3df8b57b65/candidate/benchmark_structured_inputs.svg>`
and :download:`thin-rectangle stress case <_static/benchmark-data/6d3df8b57b65/candidate/benchmark_thin_pathology.svg>`.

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

The standard campaign publishes the :download:`paired results <_static/benchmark-data/6d3df8b57b65/comparison/paired-results.jsonl>`,
:download:`baseline timing blocks <_static/benchmark-data/6d3df8b57b65/baseline/results.jsonl.gz>`,
:download:`measured-revision timing blocks <_static/benchmark-data/6d3df8b57b65/candidate/results.jsonl.gz>`
and :download:`frozen inputs <_static/benchmark-data/6d3df8b57b65/candidate/corpus.jsonl.gz>`.
The :download:`revision record <_static/benchmark-data/6d3df8b57b65/revisions.json>` maps the archived
library source and native binary fingerprints to their Git commits.
The :doc:`small-input-performance` report describes the optimization experiments.

.. figure:: _static/img/packing_examples_2_1_1.svg
   :alt: Two 200-rectangle packings from the 2.1.1 release, showing their bounding boxes and unoccupied space.

   Historical examples from the 2.1.1 release. Each diagram shows one
   measured input at its own scale. The full :doc:`2.1.1 release report
   <benchmark-details>` includes the corresponding release measurements.

.. toctree::
   :maxdepth: 1

   Reviewed commit 6d3df8b57b65 <benchmark-6d3df8b57b65>
   2.1.1 release overview <performance-2.1.1>
   2.1.1 release measurements <benchmark-details>
   benchmark-methodology
