===========================
Welcome to rectangle-packer
===========================

|PyPI-Versions| |PyPI-Wheel| |Build-Status| |Read-the-Docs| |GitHub-License|

|PyPI-Downloads|

.. docs:start:landing_intro

Pack rectangles without overlap while keeping their original orientation.
The packer looks for a small bounding box. It uses heuristics, so a
smaller layout may exist.

This project is inspired by Matt Perdeck's blog post `Fast Optimizing
Rectangle Packing Algorithm for Building CSS Sprites`_.

* The latest documentation is available on `Read the Docs`_.
* The source code is available on `GitHub`_.

.. docs:end:landing_intro


.. docs:start:landing_installation

Installation
============

Install from `PyPI`_ with Python 3.11 or later.

.. code:: sh

    $ python3 -m pip install rectangle-packer

Or `clone the repository`_ and install it with:

.. code:: sh

    $ python3 -m pip install .

.. docs:end:landing_installation


.. docs:start:landing_usage

Basic usage
===========

.. code:: python

    # Import the module
    >>> import rpack

    # Create a bunch of rectangles (width, height)
    >>> sizes = [(58, 206), (231, 176), (35, 113), (46, 109)]

    # Pack
    >>> positions = rpack.pack(sizes)

    # The result will be a list of (x, y) positions:
    >>> positions
    [(0, 0), (58, 0), (289, 0), (289, 113)]

Each position gives the lower-left corner of the corresponding input
rectangle. The packer aims to minimize the enclosing area without overlap.
Exact positions and box dimensions can change between versions, even when
the area stays the same.

``rpack.pack`` also accepts optional ``max_width`` and ``max_height``
arguments. Set both limits when the shape matters, since minimizing area
can produce a long, narrow strip. If the search finds no layout within
the limits, it raises ``rpack.PackingImpossibleError``. For example, to
limit the width to 300 units::

    >>> positions = rpack.pack(sizes, max_width=300)
    >>> rpack.bbox_size(sizes, positions)
    (289, 289)

If the error is ``PackingImpossibleError("Partial result", positions)``,
the returned positions correspond to ``sizes[:len(positions)]``. This prefix
can be empty.

.. note::

    * You must use **positive integers** as rectangle width and height.

    * The module name is **rpack** which is an abbreviation of the package
      name at PyPI (rectangle-packer).

    * Each call uses a single thread. For large inputs the packer can
      select pieces as it goes and sample different box sizes. Running
      time depends on the distribution of sizes and the bounds. Tight
      bounds can require extra searches, and the heuristic can miss a fit.

.. docs:end:landing_usage

Working from source
===================

Use Python 3.11 or later with development headers, a C compiler and GNU
Make. In a fresh checkout on Linux or macOS, run the following commands
from the repository root.

.. code:: sh

    python3 -m venv .venv
    . .venv/bin/activate
    python -m pip install "setuptools>=69" wheel build "Cython>=3.3" -r doc/requirements.txt
    make test
    make doc

``make test`` builds the extension in place and runs the native and Python
tests. Use ``make test-native`` for the C tests alone. Open
``doc/_build/html/index.html`` to browse the documentation locally.
``make build`` builds the extension and a source archive in ``dist/``.

For a quick benchmark, install Matplotlib and run ``make benchmark-smoke``.
The results under ``artifacts/`` survive ``make clean``. See the
`performance guide <https://rectangle-packer.readthedocs.io/en/latest/benchmarks.html>`_
for measured results and the benchmark methodology.


Examples
========

**Example A:**

.. figure:: doc/_static/img/packing_best_10.svg
   :alt: pack10
   :align: center

**Example B:**

.. figure:: doc/_static/img/packing_phi.svg
   :alt: packphi
   :align: center


**Example C:** Sometimes the input rectangles simply cannot be packed
very efficiently. Here's an example that demonstrates a low packing
density:

.. figure:: doc/_static/img/packing_worst_10.svg
   :alt: pack10bad
   :align: center


**Example D:** The image below, contributed by Paul Brodersen, illustrates
a solution to a problem discussed at stackoverflow_.

.. image:: doc/_static/img/kLat8.png
    :alt: PaulBrodersenExampleImage
    :align: center
    :width: 450px


.. _Read the Docs: https://rectangle-packer.readthedocs.io/en/latest/
.. _GitHub: https://github.com/Penlect/rectangle-packer
.. _`Fast Optimizing Rectangle Packing Algorithm for Building CSS Sprites`: http://www.codeproject.com/Articles/210979/Fast-optimizing-rectangle-packing-algorithm-for-bu
.. _`clone the repository`: https://github.com/Penlect/rectangle-packer
.. _stackoverflow: https://stackoverflow.com/a/53156709/2912349
.. _PyPI: https://pypi.org/project/rectangle-packer/

.. |PyPI-Versions| image:: https://img.shields.io/pypi/pyversions/rectangle-packer.svg
   :target: https://pypi.org/project/rectangle-packer

.. |PyPI-Wheel| image:: https://img.shields.io/pypi/wheel/rectangle-packer.svg
   :target: https://pypi.org/project/rectangle-packer

.. |Build-Status| image:: https://github.com/Penlect/rectangle-packer/actions/workflows/build_wheels.yml/badge.svg?branch=master
   :target: https://github.com/Penlect/rectangle-packer/actions/workflows/build_wheels.yml

.. |Read-the-Docs| image:: https://img.shields.io/readthedocs/rectangle-packer.svg
   :target: https://rectangle-packer.readthedocs.io/en/latest

.. |GitHub-License| image:: https://img.shields.io/github/license/Penlect/rectangle-packer.svg
   :target: https://github.com/Penlect/rectangle-packer/blob/master/LICENSE.md

.. |PyPI-Downloads| image:: https://img.shields.io/pypi/dm/rectangle-packer.svg
   :target: https://pypi.org/project/rectangle-packer
