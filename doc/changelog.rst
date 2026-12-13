=========
Changelog
=========

Version 2.3.0 (2026-12-13)
==========================

**Performance**

* Speed up large calls to ``rpack.pack()`` with a best-fit skyline and
  an adaptive search for the enclosing box. Large grids also reserve
  less memory up front.
* On a Ryzen 7 9700X, 2.3.0 ran faster on all 29 large inputs packed by
  both versions, with a median speedup of 29.73× over 2.2.0. It also
  packed a 256-piece square that 2.2.0 missed. Four large layouts used
  more area. See :doc:`benchmarks` for the workloads and trade-offs.
* Find more layouts under tight bounds by trying additional orders
  and joining pieces along matching edges when the usual search fails.
* Skip box sizes that cannot hold the pieces. Reuse earlier placement
  checks for consecutive identical rectangles and grow gap storage on demand.

**Upgrading**

* The API and input order are unchanged. Coordinates, box shape and
  density can change. Set both ``max_width`` and ``max_height`` when both
  dimensions matter. A failed search can still miss a feasible layout.

Version 2.2.0 (2026-12-12)
==========================

**Performance**

* ``rpack.pack()`` now computes layouts directly for common cases such as
  pairs, triples and grids of identical rectangles. The general search
  tracks occupied edges and gaps in vertical strips. For fewer than 100
  rectangles, it can skip directly to heights where a placement can change.
* Across 99 workloads with fewer than 100 rectangles on a Ryzen 7 9700X,
  total packing time fell from 622.16 ms in 2.1.1 to 73.63 ms in 2.2.0
  (8.45× faster overall). The median per-case speedup was 4.21×. See the
  :doc:`performance guide <performance-2.2.0>` for the inputs, timings and trade-offs.

**Upgrading**

* Python 3.11 or later is required. Users of Python 3.9 and 3.10 can
  continue to install the 2.1 series with ``rectangle-packer<2.2``.
* Positions still follow input order. Exact coordinates and the shape of
  the enclosing box can change even when its area stays the same. Use
  ``max_width`` and ``max_height`` to specify limits your application needs.

**Bugfixes**

* Use the previous height-first placement order for two-rectangle layouts.
  For identical rectangles, prefer the wider grid when layouts tie
  on area, so callers can use width limits to try different aspect ratios.
* Fix a hang in ``rpack.pack()`` when bounding-box refinement reaches the
  largest height representable by C ``long``.
* Partial positions in ``PackingImpossibleError("Partial result", positions)``
  now correspond to ``sizes[:len(positions)]`` in input order, including after
  bigint rescaling. Positions stop before the first missing input rectangle;
  the prefix can be empty even if later rectangles were placed. Previously,
  internal sorting could return positions for an unidentified subset, causing
  overlaps or bound violations when interpreted as an input prefix.
* Break packing-sort ties by original input index, so partial results retain
  earlier copies of identical rectangles even on platforms with an unstable
  ``qsort``. The core packing geometry is preserved, but coordinates can be
  reassigned among identical or conservatively rounded rectangles. For bigint
  approximation, this can change the final bounding box within rounding gaps.
* Preserve successful bounding-box improvements of exactly one square unit
  in ``rpack.pack()``. Apply the strict area limit consistently to the first
  search candidate as well as subsequent candidates.
* Snapshot packing inputs before allocating native rectangle storage, avoiding
  crashes, uninitialized entries, and dropped rectangles when a container
  reports an inaccurate length or is mutated while its rectangles are unpacked.
  Input order and ordinary iterable support are preserved.

**Benchmarking**

* Contributors can reproduce the published measurements and compare releases
  on identical inputs with ``python3 -m benchmark``. See the
  :doc:`benchmark-methodology` for commands and datasets.

**Packaging**

* Include the benchmark test fixtures in the source distribution. CI now
  runs the tests shipped in the archive against the installed package on
  Python 3.11.
* Update cibuildwheel to 4.4.0, setup-python to 7.1.0 and the PyPI
  publishing action to 1.14.3.

Version 2.1.1 (2026-10-13)
==========================

**Added:**

* Binary wheels and packaging metadata for Python 3.15, including Windows
  x64 and x86, Linux x86-64 and AArch64, and macOS Intel and Apple Silicon.

**Other changes:**

* Updated cibuildwheel to 4.3.1 and pinned release actions to verified commits.
* Require Cython 3.3 or later when building on Python 3.15 or later.
* Made Windows wheel architectures explicit and restricted publication
  credentials to the PyPI upload job. Free-threaded builds remain excluded.

Version 2.1.0 (2026-03-12)
==========================

**Changed:**

* Improved ``rpack.pack()`` search behavior for thin-rectangle pathological
  inputs by adding staged coarse candidate stepping with bounded local
  refinement.
* Documented the thin-rectangle performance benchmark results in the
  documentation.
* ``rpack.pack()`` now retries overflowing inputs via bigint preprocessing:
  exact axis-wise ``gcd`` normalization first, then conservative power-of-two
  scaling when needed so very large Python integers can still be packed.
  The conservative fallback can still return false negatives
  (``PackingImpossibleError`` for feasible inputs), including some cases where
  explicit bounds are mathematically non-binding, due to quantization and final
  bound revalidation.
* Public helpers ``rpack.bbox_size()``, ``rpack.overlapping()`` and
  ``rpack.packing_density()`` now transparently handle bigint packings by
  falling back to Python integer arithmetic when C ``long`` conversion overflows.

**Bugfixes:**

* Restored the public helper docstrings after wrapping
  ``rpack.bbox_size()``, ``rpack.overlapping()`` and
  ``rpack.packing_density()`` for bigint fallback support, so ``help()`` and
  the generated API reference stay populated.

Version 2.0.6 (2026-02-14)
==========================

**Removed:**

* Extension module ``rpack._rpack`` along with the legacy ``rpack.group``
  implementation and deprecated ``rpack._rpack.pack`` entry point.

**Bugfixes:**

* Guarded area and total-area arithmetic against ``long`` overflow in the core
  packing path.
* Hardened jump-matrix allocation math and split-index bounds checks to prevent
  overflow and out-of-bounds access.
* Updated overflow-focused tests to behave consistently across platforms.

**Other changes:**

* Improved packaging/release tooling by tightening sdist inputs and hardening
  release workflow checks.
* Added a benchmark CLI and refreshed documentation/build metadata.


Version 2.0.5 (2025-11-07)
==========================

**Added:**

* Binary wheels and packaging metadata for Python 3.14.

**Bugfixes:**

* ``rpack.pack()`` now preserves ``max_width``/``max_height`` values of zero so
  that impossible packings raise ``PackingImpossibleError`` correctly instead of
  being treated as unbounded.


Version 2.0.4 (2025-03-30)
==========================

**Other changes:**

* Publishing a release on GitHub now uploads the built distribution to PyPI
  automatically.


Version 2.0.3 (2025-03-30)
==========================

**Changed:**

* Documentation builds target HTML only, removing the LaTeX toolchain and
  updating the Read the Docs configuration accordingly.
* Reformatted the Python sources and documentation helpers with ``black`` to
  standardize code style across the project.
* Improved the release workflow to handle PyPI uploads reliably, including
  fixing the long description metadata and skipping artefacts that were already
  published.

**Bugfixes:**

* Removed unused bookkeeping in ``taskpack.c`` to silence compiler warnings.


Version 2.0.2 (2023-10-10)
==========================

**Added:**

* Declared support for Python 3.12 in the package metadata.

**Changed:**

* Adopted GitHub Actions (cibuildwheel) for building release artefacts across
  supported platforms.
* Updated hosted documentation assets and build configuration.
* Relaxed the Cython build configuration to stay compatible with newer Cython
  releases while silencing future ``nogil`` signature warnings.

**Bugfixes:**

* Restored compatibility with Cython 3 when compiling the extension module.


Version 2.0.1 (2021-05-13)
==========================

**Bugfixes:**

* ``rpack.pack()`` behaved incorrectly when the arguments ``max_width`` and/or ``max_height`` were used. For instance, it could return incorrect rectangle positions which made the rectangles overlap.

Version 2.0.0 (2020-12-29)
==========================

**Added:**

* Two new keyword arguments to ``rpack.pack()`` named ``max_width``
  and ``max_height`` used to optionally set restrictions on the
  resulting bounding box.
* Exception ``PackingImpossibleError``.
* Function ``rpack.bbox_size``.
* Function ``rpack.packing_density``.
* Function ``rpack.overlapping``.
* Build dependency to Cython.

**Changed:**

* Improved ``rpack.pack()`` algorithm to yield higher packing density.
* Improved ``rpack.pack()`` time complexity; ~x100 faster compared to
  version 1.1.0.
* The rectangles are sorted internally in ``rpack.pack()`` so the
  input ordering does no longer matter.
* Renamed ``rpack.enclosing_size`` to ``rpack.bbox_size``.

**Removed/deprecated:**

* Function ``rpack.group()``. It is still available at
  ``rpack._rpack.group()`` but will be removed completely in the
  future.
* Old implementation of ``rpack.pack()``. It is still available at
  ``rpack._rpack.pack()`` but will be removed in the future.

**Other changes:**

* Updated Sphinx documentation.


Version 1.1.0 (2019-01-26)
==========================

**Added:**

* New function ``rpack.group()``.
* Sphinx docs.

**Changed:**

* Improved test cases.
* Improved error handling.

Version 1.0.0 (2017-07-23)
==========================

**Added:**

* First implementation.
