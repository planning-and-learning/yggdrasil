yggdrasil
=========

yggdrasil is the base of the planning-and-learning package chain: a header-only C++ library of what the libraries
above it share (diagnostics, execution contexts, formatting, serialization, and the formalism of free relations:
arbitrary-arity tuple sets keyed by their column types), and the Python package ``pyyggdrasil``, which binds part of
it and packages the native dependency prefix the planning projects build against. The
`README <https://github.com/planning-and-learning/yggdrasil#readme>`__ introduces it; these pages document parts of
it in detail.

The rules the planning-and-learning libraries share are documented in
`brokkr <https://planning-and-learning.github.io/brokkr/>`__.

.. toctree::
   :maxdepth: 2
   :caption: Source

   layout
