Layout
======

yggdrasil has the layout every library of the chain has
(`brokkr: Layout <https://planning-and-learning.github.io/brokkr/directory_layout.html>`__): its public headers are
under ``include/yggdrasil/``, one directory per component, and ``tests/unit/``, ``benchmarks/`` and
``python/src/pyyggdrasil/`` follow them. yggdrasil is header-only, so it has no ``src/``. This page names yggdrasil's
components and shows the directories of its headers and of its Python bindings.

Components
----------

A component is a directory of ``include/yggdrasil/`` and, where it is bound, the directory of the same name in
``python/src/pyyggdrasil/``, which is its Python module.

.. list-table::
   :header-rows: 1
   :widths: 14 26 22 38

   * - Component
     - Headers
     - Python module
     - What it holds
   * - core
     - ``include/yggdrasil/core/``
     - not bound
     - The basic types and utilities: the configured integer and float types, closed intervals, a ``Family`` (one
       Store per type), index sequences, unsigned integers of their own type, stopwatches, peak memory, a portable
       shuffle.
   * - diagnostics
     - ``include/yggdrasil/diagnostics/``
     - ``pyyggdrasil.diagnostics``
     - Diagnostics with source locations, the errors a parser throws, collected warnings, and the error handler of
       Boost Spirit X3 parsers.
   * - execution
     - ``include/yggdrasil/execution/``
     - ``pyyggdrasil.execution``
     - The execution context, which limits oneTBB to a fixed number of worker threads.
   * - formalism
     - ``include/yggdrasil/formalism/``
     - ``pyyggdrasil.formalism``
     - Free relations (columns, schemas, relations, rows) and what the formalisms of the libraries above build on:
       repository layers, symbol contexts, builder storages, the key lookup of a repository, canonicalization.
   * - formatting
     - ``include/yggdrasil/formatting/``
     - not bound
     - The generic fmt formatters: of named enums, unsigned integers, optionals, pointers, variants and cista's types.
   * - io
     - ``include/yggdrasil/io/``
     - not bound
     - Indentation of output streams, and the paths of a project's files.
   * - python
     - ``include/yggdrasil/python/``
     - not bound
     - What the libraries' bindings share: binders of unsigned integers and of a repository's insert and view,
       errors and warnings translated to Python, relation values, serialization, and nanobind type casters.
   * - semantics
     - ``include/yggdrasil/semantics/``
     - not bound
     - Canonicalization of stored lists: sorted, and deduplicated where asked.
   * - serialization
     - ``include/yggdrasil/serialization/``
     - ``pyyggdrasil.serialization``
     - JSON: reading files and suites, records by their fields, and the reference dictionaries that serialize records
       as tables.

``include/yggdrasil/`` has no header beside the components: no header includes everything.

Two rules hold in every component.

**A record is three files side by side.** A record ``<name>`` is ``<name>_data.hpp``, ``<name>_builder.hpp`` and
``<name>_view.hpp``, and ``<name>_view_concepts.hpp`` says what a view of it is (``formalism/row_*.hpp``).

**A header-only library instantiates nothing itself.** Where a class template is defined apart from its declaration,
``<name>.hpp`` declares it, ``<name>_impl.hpp`` defines it, and ``<name>_instantiations.hpp`` is what the one source
of a library above includes to instantiate it for its types
(`brokkr: Template rules <https://planning-and-learning.github.io/brokkr/template_rules.html>`__): ``repository``,
``symbol_context``, ``builder`` in ``formalism/``. Only that source and yggdrasil's own tests include their
``_impl.hpp``; ``keyed_read_impl.hpp``, the key reads that inline, is included where a store is complete.

Headers
-------

.. code-block:: text

   include/yggdrasil/
   ├── core/                   basic types and utilities
   ├── diagnostics/            diagnostics, parse and semantic errors, warnings, the X3 error handler
   ├── execution/              the oneTBB execution context
   ├── formalism/              free relations, repositories, symbol contexts, builder storages
   ├── formatting/             the generic fmt formatters
   ├── io/                     stream indentation, project paths
   ├── python/                 what the bindings of every library share
   │   └── type_casters/       nanobind type casters: the closed interval
   ├── semantics/              canonicalization of stored lists
   └── serialization/          JSON, fields, reference dictionaries

The components do not nest, but for ``python/type_casters/``.

Python
------

A directory with an ``__init__.py`` is the module of its path: ``python/src/pyyggdrasil/formalism/`` is
``pyyggdrasil.formalism``. Each directory of the package is a module directory: its ``module.cpp`` binds the module's
names and its ``module.hpp`` declares the function that does, and ``python/src/pyyggdrasil/module.cpp`` defines the
submodules and calls them. There is no binder template per header directory; what a library's bindings share is in
``include/yggdrasil/python/``, so that the libraries above use it too. A module's stubs are generated at install;
only ``pyyggdrasil/__init__.pyi`` is written by hand.

.. code-block:: text

   python/src/pyyggdrasil/     pyyggdrasil: the native prefix's paths, and the submodules
   ├── diagnostics/            pyyggdrasil.diagnostics: sources, spans, diagnostics, parse and semantic errors
   ├── execution/              pyyggdrasil.execution: the execution context
   ├── formalism/              pyyggdrasil.formalism: free relations, their records, and their repository
   └── serialization/          pyyggdrasil.serialization: reference dictionaries, and table.py, tables in Python

Sources, tests and benchmarks
-----------------------------

``tests/unit/`` and ``benchmarks/`` have the directories of ``include/yggdrasil/``: a test and a benchmark are in the
directory of the header they belong to (``tests/unit/formalism/symbol_context.cpp``,
``benchmarks/formalism/repository.cpp``).

- ``tests/unit/`` has the directories of ``core/``, ``diagnostics/``, ``formalism/``, ``formatting/``, ``io/``,
  ``semantics/`` and ``serialization/``; ``tests/unit/extensions.cpp`` is beside them.
- ``tests/integration/python/`` has the nanobind test modules (``<name>_module.cpp``) and the scripts that drive them:
  the type casters, the diagnostics, and an import of the package.
- ``tests/support/`` has the tests' ``main.cpp``.
- ``python/tests/`` has the Python tests, one file per module, not in directories.

Checks
------

brokkr's layout rules decide part of this page (``python -m pybrokkr.rules L1``): a directory under ``tests/unit/``
and ``benchmarks/`` names a component that exists under ``include/yggdrasil/``, and so does a directory of
``python/src/pyyggdrasil/`` that binds; a module directory, with an ``__init__.py`` and no binding source but
``module.cpp`` and ``module.hpp``, is exempt (L1.3). A unit test includes a header of its component (L1.5), and no
header includes itself through others (I4). No check decides which directory a header belongs to.
