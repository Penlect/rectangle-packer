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
to the next height at which a placement can change. On larger inputs a
best-fit skyline can find a dense layout before the grid search starts.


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
If every height exceeds half the allowed height, no two rectangles
can overlap horizontally. A single row is then optimal whenever it
fits. The same argument applies to widths and a single column.
For identical rectangles under two constraints, the solver selects the
feasible grid with the fewest empty cells. Binning origins by tile width
and height proves the capacity bound since two origins in one bin imply
overlap. For fewer than 256 pieces, a lossy bigint retry retains its
established layout choices because equally dense rounded layouts can
have different original areas.


Best-fit skyline
----------------

The skyline tries to fill a strip of fixed width from the bottom up.
It chooses the next rectangle from the remaining pieces as it goes.
The method draws on the best-fit heuristic described by
`Imahori and Yagiura <https://www.keisu.t.u-tokyo.ac.jp/data/2007/METR07-53.pdf>`_.

At the lowest, leftmost open step, try the widest piece that fits.
Another pass favors pieces that also level a neighboring step, keeping
an exact width fit when one is available. Place a piece against a
matching step, an outer wall or the closer step height, in that order.
If nothing fits, raise the step to its lower neighbor. This seals the
gap permanently. The grid search can do better when many such gaps form.

A heap finds the next step. Adjacent steps at the same height merge
when they reach the front of the heap. Two sorted indexes support
width and height lookups. Each used entry links to its successor, and
shortening these links during lookups skips previously placed pieces.
Each live step occupies at least one unit of width. Recycling the steps
removed in a merge bounds the number of slots by the smaller of the
widest trial strip and the rectangle count plus one. Total workspace
grows at most linearly with the number of rectangles.

The strip widths range from the smallest allowed by the widest piece
and total area up to three times that value, subject to the given
bounds. One additional width pairs the widest and narrowest pieces,
then the second widest and second narrowest, and so on. The maximum
pair sum makes room for each such pair side by side. Swapping the
axes lets the same search try horizontal strips.

The solver considers this approach from 100 rectangles when the
occupied area is at least twice the product of the widest and tallest
dimensions. A successful layout gives the grid an area bound to beat.
For a sampled search, a skyline with at least 99.75% density can skip
the grid altogether. With occupied area ``S`` and bounding area
``A``, this test is ``A - S <= S // 399``, avoiding large products.
The threshold limits the possible gain from continuing that call.
It does not promise a particular density for all inputs.
For fewer than 1,024 pieces occupying less than 1,048,576 square units,
the solver keeps searching until a perfect fit or the end of the sweep.


Strategy sweep (ordering and global transpose)
----------------------------------------------

The grid search considers up to four combinations of order and orientation.

1. original orientation, sorted by height,
2. original orientation, sorted by width,
3. globally transposed instance, sorted by height,
4. globally transposed instance, sorted by width.

Here, "globally transposed" means all rectangles are solved in swapped
axes (width/height exchanged), and the final coordinates are transposed
back before returning. This explores a different search geometry without
changing the user-visible rectangle sizes.

For the sampled search the two orders are reversed in each orientation.
On tall boxes, width order often stacks pieces of similar width with
few gaps. Height order can leave many enclosed intervals to search.


An exact height sweep can omit a repeated dimension order. With symmetric
bounds and equal multiplicities for each shape and its transpose, it can
also omit the second orientation. A packing that reaches the total
rectangle area already has the smallest possible bounding box.

There is a stronger lower bound when the total area is less than the
widest side times the tallest side. These sides must belong to different
pieces. Either the box must accommodate both widths side by side or it
must accommodate both heights stacked. Add the minimum width in the
first case and the minimum height in the second. The smaller of the two
resulting areas is a lower bound. Reaching it proves optimality even
when the box has empty space. The solver disables density shortcuts
when using this bound.


Feasibility test for one candidate
----------------------------------

For a given width and height, the solver tries to place each rectangle
in order. If a rectangle has no available placement, that trial ends.
Another order may still succeed in the same box. If the trial places all
rectangles, the search scores the occupied width times the trial height.
The public bounding box is measured from the final coordinates and
original rectangle sizes.


Internal grid model
-------------------

The packing driver partitions the plane into vertical strips. Each strip
records its left edge, the highest occupied edge (its skyline), and the
free intervals below that edge. Caching the largest such interval lets
the search rule out all enclosed holes with one comparison.

For up to 99 rectangles, the grid reserves enough intervals for every
strip at allocation time. Larger grids start with three intervals per strip
in a shared block. A strip that needs more space moves to a separate
buffer, doubling its capacity as needed. When a strip splits, the new
strip copies the inherited intervals into its own buffer. The grid
retains these buffers between trials and frees them at the end of the
call. The initial reservation for large inputs is linear, but many
strips can inherit many intervals, so peak space can still be quadratic.

For each rectangle, scan strips from left to right. In a strip, try its
lowest vertically fitting interval and check the full height of the
rectangle across adjoining strips. If they fit, split the last strip
at the right edge when necessary and subtract the occupied interval
from each covered strip. Consecutive copies of a rectangle resume at
the previous start strip. Earlier strips still propose the same heights
and their neighbors have only gained obstacles.

The same routine replays the winning dimensions
to generate coordinates in input order.
If the whole user box has less area than the rectangles, the solver
can go directly to the final partial-result trial.

The minimum width and height give another capacity check. If at most
``a`` minimum widths fit across and ``b`` minimum heights fit vertically,
there are at most ``a * b`` cells for the origins. Two origins in one
cell would imply an overlap. No horizontal line can cross more than
``a`` pieces, so their total height cannot exceed ``a`` times the
height of the box. The analogous rule holds for widths.

For a box of width ``W`` and height ``H``, consider just the pieces
wider than ``W / (k + 1)``.
At most ``k`` of them can cross any horizontal line, so the sum of
their heights cannot exceed ``k * H``. The solver checks both axes for
``k`` from 1 to 4 before running the general search.


Retries for tight boxes
-----------------------

If no strategy finds a fit and the bounds leave some unused area, try
the full box with the narrowest pieces first. Also try groups of
similar widths. Process the widest group first and place the tallest
pieces first within each group. Start with about the square root of
the piece count in groups and try up to four group sizes in each
orientation. Keep the densest result. These retries run only for
inputs with at most 2,048 rectangles.

When the ordinary search fails despite having enough area, the solver
can try to reverse a series of straight cuts. Two pieces of equal width
can form one taller block. Two of equal height can form one wider block.
The solver prefers pieces with few possible partners and joins that
create a side matching another block or a box boundary. Ties favor the
larger combined area.

The solver records each join as an offset from one block to its parent.
It writes coordinates only if the pieces form a single rectangle within
the bounds. Otherwise the grid's partial result remains intact. This
greedy retry is limited to 128 pieces because the set of possible pairs
can be large and changes after every join.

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

A successful trial tightens the area bound. The search advances the
height and limits the next width to the largest value that could improve
on the bound. Once even the widest input rectangle exceeds that width,
the sweep is finished.


Search-step acceleration
========================

Height events for small inputs
------------------------------

For fewer than 100 rectangles, the height sweep can start at the larger
of the tallest rectangle and the area lower bound divided by the
maximum width, rounded up. Each trial identifies the earliest box
height at which a rejected placement could fit above a strip's skyline.
A proposed rise can be ignored if the rectangle would still intersect a
higher neighboring skyline. The enclosing width only shrinks during the
sweep. It can eliminate positions to the right, but cannot create an
earlier fitting position. Until the first height event, the same placements
therefore remain feasible or the trial fails earlier. A successful layout
with the same used width cannot improve its area at a greater height.

This gives an exact height sweep **for the selected placement order**.
Other layouts for the same rectangles can still be denser.

Sampling heights for large inputs
---------------------------------

At 256 rectangles or more, inputs with enough area for the skyline also
use a sampled grid search. From 1,024 rectangles the grid uses sampling
even if a few large pieces dominate. These rules also apply after
bigint approximation. Any density thresholds then refer to the
rounded dimensions.

Start at the same area lower bound as for small inputs. If the range
is narrow, try the full height first in width order. Once a fit is
known, a short range can afford a scan of all placement changes.
For wider searches increase height by a fraction of its current value,
or by the placement increment if larger. This keeps the number of
trials per doubling roughly constant.
Use fewer samples as the number of rectangles grows and more for sets
with many repeated sizes. Refine the most promising height with smaller
steps until reaching individual units.

When the current integer width limit leaves too little area, every
later width limit is at least as restrictive. Jump to the first height
that could reach the lower bound at this width. This is especially
useful when only a few integer box areas can beat the current result.

Once a complete layout is available, the solver limits the search in
very tall boxes where each strip can contain many holes. In width order
it explores up to 32 times the starting height. Sets with at least four
copies per distinct size on average keep the full range in this order.
In height order the search stops at eight times the starting height,
or sixteen times for repeated sizes. The solver can omit this order
for very large sets or deep stacks.

With at least 1,024 pieces and a known layout at 99.5% density or
better, the solver can restrict both orders to four times the starting
height and use fewer samples. Tight height ranges and repeated sizes
retain their finer search.

A sampled grid result with at least 99.9% density can end the search
early under the same input conditions as the skyline shortcut. Sampling
can miss a denser layout. If a sweep skips potential placement changes
and finds no fit, the solver retries that order with the previous
coarse schedule unless a complete layout is already available.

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

When no placement can change until beyond the largest coarse step,
the sweep jumps directly to the next possible change. This prevents
a short rectangle from forcing tiny increments in a box with very
tall pieces. The rule also applies on the rounded bigint path.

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
On small inputs, the number of placement changes determines how many
heights the exact sweep tests. Larger inputs can finish with the linear
skyline workspace before allocating a grid. If the solver needs to try
the grid, sampling or coarse stepping and local refinement limit
repeated trials. Each call uses one thread. The grid's strip workspace
can grow quadratically with rectangle count.


Implementation map
==================

For maintainers who want to correlate this description with the source:

* Public API and large integer fallback in ``rpack/__init__.py`` and
  ``rpack/_bigint_fallback.py``
* Strategy selection and result assembly in ``rpack/_core.pyx``
* Grid placement, bounding box search and tile joins in
  ``src/rpackcore.c``
* Best-fit skyline and strip width selection in
  ``src/skyline.c``
* C data structure declarations in
  ``include/rpackcore.h``
