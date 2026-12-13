================
rectangle-packer
================

Fast rectangle packing for Python.

Given a set of rectangles with fixed orientations, ``rectangle-packer`` finds
an enclosing bounding box with small area and no overlaps.

Installation
============

Requires Python 3.11 or later.

.. code:: sh

    python3 -m pip install rectangle-packer

Quick start
===========

.. code:: python

    import rpack

    sizes = [(58, 206), (231, 176), (35, 113), (46, 109)]
    positions = rpack.pack(sizes)
    print(positions)
    print(rpack.bbox_size(sizes, positions))

The output contains ``(x, y)`` coordinates for each rectangle's lower-left
corner, in input order. Use positive integers for widths and heights.

To pack within a fixed space, pass both limits to ``pack``.

.. code:: python

    try:
        positions = rpack.pack(sizes, max_width=300, max_height=300)
    except rpack.PackingImpossibleError:
        print("No layout found within the limits")

The search is heuristic. It can miss a feasible layout or return a box
larger than the smallest possible one. Exact positions may change between
versions.

Documentation and source
========================

* Documentation: https://rectangle-packer.readthedocs.io/en/latest/
* Source code: https://github.com/Penlect/rectangle-packer

