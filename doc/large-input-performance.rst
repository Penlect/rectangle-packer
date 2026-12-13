Large-input packing performance
===============================

This development study started with adaptive gap storage already in
place. See :doc:`benchmarks` for fresh measurements against 2.2.0.

The adaptive search was faster on all **29 inputs packed by both
builds**, with a median speedup of **30.17×**. Density increased on 21,
held steady on four and decreased on four. The median change was
+0.113 percentage points. The largest drop was 0.067 percentage points.

On the remaining input, 256 rectangles in a tight square, the baseline
raised ``PackingImpossibleError`` after 4.26 ms. The new search found a
complete packing at 96.67% density in 12.25 ms. This case is excluded
from both the speedup and density comparisons.

Examples from the 30 inputs
---------------------------

.. csv-table:: Public calls to rpack.pack()
   :header: "Family", "Count", "Base (ms)", "New (ms)", "Base density", "New density"
   :class: benchmark-table

   Area and aspect ratio,256,14.820,14.026,97.270%,97.270%
   Thin strips,256,2.365,2.311,72.985%,72.985%
   Fixed perimeter,256,432.772,42.267,94.244%,97.184%
   Uniform,1000,5827.535,176.349,98.288%,99.372%
   Tight square,1000,298.257,104.441,97.655%,97.728%
   Log-uniform,2500,16198.483,378.792,99.793%,99.726%
   Sprites,5000,81857.828,8.228,99.807%,99.906%
   Thin strips,5000,404622.776,252.826,99.849%,99.822%
   Uniform,5000,712382.046,35.648,99.353%,99.802%

The :download:`full results <_static/benchmark-data/24979ab11204/large-inputs.csv>`
include input hashes, bounds, occupied areas, box dimensions, numbers
placed and all timing samples in nanoseconds. Speedup divides the
baseline time by the new time for each input. Density divides the sum
of rectangle areas by the area of their enclosing box.

What matters for your workload
------------------------------

The :doc:`algorithm` can accept a dense skyline packing before allocating
a grid. This makes some large inputs much faster than smaller ones.
On inputs with many gaps the grid can improve the result, at the cost
of more time and memory. Sampling can miss a better box. The skyline
uses linear space, while grid storage can still grow quadratically.

On the 5,000 uniform rectangles, peak live allocations made directly by
the C packing kernels fell from 41,896,488 to 520,000 bytes. On the thin
strips they fell from 21,208,872 to 2,243,976 bytes. These separate
instrumented runs exclude Python objects, Cython arrays, allocator
overhead and temporary storage internal to the C library.

For a whole-process comparison, fresh Python processes packed the same
inputs. Peak resident memory on Linux fell from 57.4 to 13.9 MiB for
the uniform rectangles and from 35.1 to 15.9 MiB for the thin strips.
These figures include the interpreter, inputs and returned positions.
They use ``VmHWM`` from ``/proc/self/status`` before validating the layout.

Minimizing area can produce long, narrow layouts. In a separate test of
the new build alone, one million uniform rectangles took 415 ms at
99.92% density. The result was **1,002 × 250,485,397**.

Limiting both dimensions to 510,803 gave a **503,794 × 498,406** box at
99.88% density for the same rectangles. Two runs took 11.39 and 11.54
seconds. Specifying both limits can constrain the shape at the cost of
a longer search. It does not enforce an exact aspect ratio.

For example, to fit sprites on a texture, specify its usable dimensions.

.. doctest::

   >>> import rpack
   >>> sizes = [(8 + i % 31, 16 + 17 * i % 23) for i in range(1000)]
   >>> positions = rpack.pack(sizes, max_width=1024, max_height=1024)
   >>> w, h = rpack.bbox_size(sizes, positions)
   >>> w <= 1024 and h <= 1024
   True

Reproducing the timings
-----------------------

The comparison used revisions ``f5d249280853`` and ``24979ab11204`` on
Linux x86-64 with an AMD Ryzen 7 9700X, CPython 3.13.5, Cython 3.0.11
and GCC 14.2. The comparisons ran serially on logical CPU 6 on a shared
machine. The separate square-bound example used logical CPU 2.
These are illustrative timings for one seed. Small differences can fall
within run-to-run variation. For 256 and 1,000 rectangles the times are
medians of three calls. The larger comparisons use one call per input.
The unconstrained million-piece example uses the median of three calls.
Input generation, hashing and validation are outside the timer.

Build each revision in a separate directory with
``python3 setup.py build_ext --inplace``. From the newer checkout set
``baseline`` and ``candidate`` to the two build directories and run
the following commands. Use an available CPU in place of 6. The runner
uses seed 32781 by default and creates new files. The baseline can
take tens of minutes to finish.

.. code-block:: bash

   for name in base new; do
       build="$baseline"
       if [ "$name" = new ]; then build="$candidate"; fi
       taskset -c 6 python3 -m benchmark.large_inputs "$build" "$name-brief.jsonl" \
           --counts 256 1000 --repeat 3
       taskset -c 6 python3 -m benchmark.large_inputs "$build" "$name-mid.jsonl" \
           --counts 2500
       taskset -c 6 python3 -m benchmark.large_inputs "$build" "$name-scaling.jsonl" \
           --counts 5000 --families sprites thin uniform
   done
   taskset -c 6 python3 -m benchmark.large_inputs "$candidate" million.jsonl \
       --counts 1000000 --families sprites uniform thin --repeat 3
   taskset -c 2 python3 -m benchmark.large_inputs "$candidate" square.jsonl \
       --counts 1000000 --families tight
