// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_TESTS_PYTHON_DIAGNOSTICS_HPP_
#define YGG_TESTS_PYTHON_DIAGNOSTICS_HPP_

#include <nanobind/nanobind.h>

/// Defined in diagnostics.cpp, called by diagnostics_module.cpp's module macro.
void bind_diagnostics_test(nanobind::module_& m);

#endif
