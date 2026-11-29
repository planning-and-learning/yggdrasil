// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "module.hpp"

#include "pyyggdrasil/diagnostics/module.hpp"
#include "pyyggdrasil/execution/module.hpp"
#include "pyyggdrasil/formalism/module.hpp"
#include "pyyggdrasil/serialization/module.hpp"

namespace yggdrasil
{

void bind_module_definitions(nb::module_& m)
{
    m.doc() = "Python bindings for Yggdrasil native utilities.";

    auto formalism = m.def_submodule("formalism", "Free relations: columns, rows, relations and their repository.");
    bind_formalism_module_definitions(formalism);

    auto diagnostics = m.def_submodule("diagnostics", "Structured source diagnostics.");
    bind_diagnostics_module_definitions(diagnostics);
    m.attr("diagnostics") = diagnostics;

    auto execution = m.def_submodule("execution", "Execution utilities.");
    bind_execution_module_definitions(execution);
    m.attr("execution") = execution;

    auto serialization = m.def_submodule("serialization", "Shared reference dictionaries and table rendering.");
    bind_serialization_module_definitions(serialization);
}

}  // namespace yggdrasil
