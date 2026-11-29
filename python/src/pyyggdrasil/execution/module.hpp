// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef PYYGGDRASIL_EXECUTION_MODULE_HPP_
#define PYYGGDRASIL_EXECUTION_MODULE_HPP_

#include <nanobind/nanobind.h>

namespace yggdrasil
{
namespace nb = nanobind;

void bind_execution_module_definitions(nb::module_& m);

}  // namespace yggdrasil

#endif
