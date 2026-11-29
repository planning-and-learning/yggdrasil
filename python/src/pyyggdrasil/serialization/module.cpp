// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "module.hpp"

#include "pyyggdrasil/module.hpp"
#include "yggdrasil/python/serialization.hpp"

namespace yggdrasil
{

void bind_serialization_module_definitions(nanobind::module_& module)
{
    namespace nb = nanobind;
    using ygg::serialization::Dictionaries;

    auto dictionaries = nb::class_<Dictionaries>(module, "Dictionaries", nb::dynamic_attr());
    dictionaries.def(nb::init<>())
        .def(
            "tables",
            [](const Dictionaries& self) { return ygg::python::to_python(self.tables()); },
            nb::sig("def tables(self) -> dict[str, pyyggdrasil.serialization.table.Table]"));
    ygg::python::bind_serialization_methods(dictionaries);
}

}  // namespace yggdrasil
