=============
The Algorithm
=============

Overview
========

The goal of :py:func:`rpack.pack` is to place all input rectangles
without overlap inside a bounding box with as small area as possible
(best effort). The implementation is a fast heuristic with strong
practical results, not a formal proof-of-optimality solver.

At a high level, the algorithm repeatedly asks two questions:

1. For this candidate bounding box, can all rectangles be packed?
2. If yes, can we make the box area even smaller and still succeed?

For general inputs the core partitions space at rectangle edges. It reuses
the same storage while trying candidate boxes. For small inputs it advances
to the next height at which a placement can change.


Terminology
===========

The terms below are used throughout this page:

* bounding box:
  the outer rectangle that contains the whole packing.
* candidate bounding box:
  one width/height pair currently being tested.
* feasible candidate:
  a candidate where all rectangles can be placed.
* area bound:
  the best feasible area found so far; future candidates must beat it.
* grid cell:
  one rectangular free/occupied region in the internal partitioned grid.
* ``delta``:
  a suggested height increment from one candidate to the next.
* non-improving iteration:
  a candidate test that does not reduce the best area bound.
* coarse step:
  a larger height jump used after repeated non-improving low-``delta``
  iterations.
* local refinement:
  a bounded neighborhood scan near the best coarse result.


End-to-End Flow
===============

Input preparation and safety checks
-----------------------------------

Before searching starts, the Cython layer validates and summarizes
input rectangles:

* widths and heights must be positive integers,
* each rectangle area must fit in the internal integer range,
* the total area must also fit in range.

It also computes aggregate values such as max width, max height, total
width, and total height. These are used to derive hard lower/upper
bounds for legal bounding boxes.


Bigint fallback path
--------------------

The C core stores geometry in C ``long``. When an input or intermediate
value does not fit that range, the Python wrapper retries via a bigint
fallback pipeline.

The fallback has two stages:

1. exact reduction:
   divide widths and heights by axis-wise ``gcd`` when possible. This
   preserves exact geometry and can often bring values back into C-long
   range.
2. conservative approximation:
   if values still do not fit, apply power-of-two scaling where sizes
   are rounded up (ceiling) and explicit bounds are rounded down
   (floor).

After packing the reduced/scaled instance, positions are rescaled back
to original units and explicit bounds are checked again.

Guarantees and trade-offs:

* no false positives:
  returned packings are overlap-safe when mapped back to original units.
* accepted false negatives:
  the conservative scaling can reject feasible instances by raising
  ``PackingImpossibleError``.
* this can also happen with bounds that are mathematically non-binding
  in original units (for example ``max_width >= sum(widths)``), because
  quantization can introduce small gaps before final bound revalidation.

This behavior is intentional in the current design: correctness and
overflow safety are prioritized over completeness for extreme bigint
inputs.


Direct layouts
--------------

A singleton fits at the origin. A pair must separate along at least one
axis, so the solver compares the horizontal and vertical arrangements.
For three rectangles it tests a strip and each choice of a singleton
beside a stacked pair, in both axes. If the area cannot be represented
or no arrangement fits, the grid path handles the triple.

Rectangles with a common height can fill one row at full density when
the width bound permits it. The analogous rule applies to a column.
For identical rectangles under two constraints, the solver selects the
feasible grid with the fewest empty cells. Binning origins by tile width
and height proves the capacity bound since two origins in one bin imply
overlap. A lossy bigint retry retains its established layout choices
because equally dense rounded layouts can have different original areas.


Strategy sweep (ordering and global transpose)
----------------------------------------------

The general search considers four combinations of order and orientation.

1. original orientation, sorted by height,
2. original orientation, sorted by width,
3. globally transposed instance, sorted by height,
4. globally transposed instance, sorted by width.

Here, "globally transposed" means all rectangles are solved in swapped
axes (width/height exchanged), and the final coordinates are transposed
back before returning. This explores a different search geometry without
changing the user-visible rectangle sizes.


An exact height sweep can omit a repeated dimension order. With symmetric
bounds and equal multiplicities for each shape and its transpose, it can
also omit the second orientation. A packing that reaches the total
rectangle area already has the smallest possible bounding box.


Feasibility test for one candidate
----------------------------------

For one specific candidate width and height, feasibility is tested by
placing rectangles one by one into an initially empty internal grid.

Each placement performs:

1. region search:
   find the first free region that can hold the rectangle,
2. split/update:
   cut row/column boundaries where needed and mark the occupied region.

If any rectangle cannot be placed, the candidate is infeasible.
If all are placed, the search scores the candidate using the occupied
width and the trial height. The output bounding box is measured from the
final coordinates and original rectangle sizes.


Internal grid model
-------------------

The packing driver partitions the plane into vertical strips. Each strip
records its left edge, the highest occupied edge (its skyline), and the
free intervals below that edge. Caching the largest such interval lets
the search rule out all enclosed holes with one comparison.

For each rectangle, scan strips from left to right. In a strip, try its
lowest vertically fitting interval and check the full height of the
rectangle across adjoining strips. If they fit, split the last strip
at the right edge when necessary and subtract the occupied interval
from each covered strip. The same routine replays the winning dimensions
to generate coordinates in input order.

The cell-level C interface retains its linked row and column lists and
jump matrix. It also supplies an independent reference for tests of the
strip representation.

Extra grid lines have been added to the image below to demonstrate how
cells are created.

.. figure:: _static/img/example_grid.gif
   :alt: partitioned packing grid example
   :align: center


Bounding-box search loop
------------------------

For one strategy variant, the core searches candidate boxes by
increasing height and tightening width from the current area bound.

The loop maintains:

* current candidate ``(width, height)``,
* best feasible area and dimensions found so far,
* bounds from user constraints and rectangle minima.

After each candidate test:

* on success:
  the best area bound is reduced,
* on failure (or no improvement):
  height is increased by an adaptive step and width is recomputed so the
  next candidate stays below the current best area.

This "increase height, decrease width" pattern explores candidates of
strictly smaller area than the current best feasible result.


Search-step acceleration
========================

Height events for small inputs
------------------------------

For fewer than 100 rectangles, each trial identifies the earliest box
height at which a rejected placement could fit above a strip's skyline.
A proposed rise can be ignored if the rectangle would still intersect a
higher neighboring skyline. The enclosing width only shrinks during the
sweep. It can eliminate positions to the right, but cannot create an
earlier fitting position. Until the first height event, the same placements
therefore remain feasible or the trial fails earlier. A successful layout
with the same used width cannot improve its area at a greater height.

This gives an exact height sweep **for the selected placement order**.
Other layouts for the same rectangles can still be denser. Larger inputs
and lossy bigint retries retain the adaptive schedule described below.

Why acceleration is needed
--------------------------

In some thin-rectangle edge cases, the raw ``delta`` signal can stay
very small for a long run of non-improving candidates. A naive loop then
checks too many near-identical heights and spends most time in repeated
failed feasibility checks.


Coarse phase (stall escape)
---------------------------

To avoid that stall pattern, the search monitors repeated
non-improving low-``delta`` iterations. When the streak crosses a
threshold, it activates coarse stepping:

* the coarse step grows geometrically (doubling),
* growth is capped by a maximum coarse-step limit,
* larger raw ``delta`` values require longer streaks before activation.

In practice, this means:

* very low ``delta`` stalls are escaped quickly,
* moderate ``delta`` regions are treated more conservatively.


Local refine phase (quality recovery)
-------------------------------------

If coarse stepping was used, the solver performs a bounded local sweep
around the best coarse height found. This recovers candidate quality
near the coarse optimum while keeping runtime bounded.

The refine radius is limited, and refinement only runs when coarse
stepping actually occurred.

In simple terms: jump faster through obviously bad territory, then scan
locally around the best jump result before finalizing.


What the algorithm optimizes
============================

Primary objective:

* minimize bounding-box area for the tested strategy.

Secondary behavior:

* maintain high packing density,
* avoid pathological runtime spikes caused by excessive tiny-step scans.

Because rectangle packing is combinatorial and this implementation is
heuristic, the best practical result is pursued rather than guaranteed
global optimality.


Complexity and practical behavior
=================================

Runtime depends on both:

* rectangle count,
* rectangle size scale and shape distribution.

The dominant cost is repeated feasibility testing of candidate boxes.
The adaptive coarse/refine logic primarily improves worst-tail behavior
for thin-rectangle pathologies while preserving strong behavior on
typical random-style inputs.


Implementation map
==================

For maintainers who want to correlate this description with the source:

* public orchestration and strategy sweep:
  ``rpack/_core.pyx``
* grid structures and placement/search core:
  ``src/rpackcore.c``
* C data structure declarations:
  ``include/rpackcore.h``
