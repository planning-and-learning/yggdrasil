// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef PYYGGDRASIL_SERIALIZATION_MODULE_HPP_
#define PYYGGDRASIL_SERIALIZATION_MODULE_HPP_

#include <nanobind/nanobind.h>

namespace yggdrasil
{
void bind_serialization_module_definitions(nanobind::module_& module);
}

#endif
