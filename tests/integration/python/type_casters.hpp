// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_TESTS_PYTHON_TYPE_CASTERS_HPP_
#define YGG_TESTS_PYTHON_TYPE_CASTERS_HPP_

#include <nanobind/nanobind.h>

/// Defined in type_casters.cpp, called by type_casters_module.cpp's module macro.
void bind_type_casters_test(nanobind::module_& m);

#endif
