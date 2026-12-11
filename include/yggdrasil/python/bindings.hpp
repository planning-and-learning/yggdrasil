// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_PYTHON_BINDINGS_HPP_
#define YGG_PYTHON_BINDINGS_HPP_

#include "yggdrasil/core/unsigned_integer.hpp"
#include "yggdrasil/formalism/interning.hpp"
#include "yggdrasil/formatting/formatter.hpp"

#include <nanobind/nanobind.h>
#include <urd/python/bindings.hpp>
#include <urd/python/owner.hpp>

namespace ygg
{
namespace nb = nanobind;

/// Binds a nonnegative integer of its own type (UnsignedInteger): built from an int (default 0), read by int(),
/// index() and value, compared and hashed as its value.
template<typename T>
void bind_unsigned_integer(nb::module_& m, const std::string& name)
{
    auto cls = nb::class_<T>(m, name.c_str());
    cls.def(nb::init<>()).def(nb::init<typename T::value_type>(), nb::arg("value"));
    urd::python::add_integer(cls, name);
    urd::python::add_comparison(cls);
    cls.def("__hash__", [](const T& i) { return i.value; });
}

/// Binds repository.insert(data) -> (view, created), and repository.view(key) -> the view of the record of T under
/// key (IndexError where no layer holds it: view_at); each view keeps the repository alive. insert takes data by reference, as C++ insert does: no copy, and
/// the caller's object is canonicalized in place.
template<typename T, typename Repository>
void bind_insert(nb::class_<Repository>& repository)
{
    repository.def("insert", [](Repository& self, urd::data<T>& data) { return self.insert(data); }, nb::arg("data"));
    repository.def("view", [](const Repository& self, urd::key_t<T> key) { return self.view_at(key); }, nb::arg("key"), nb::keep_alive<0, 1>());
}

/// Binds repository.insert(builder) -> (view, created): the builder interned with its children, built ones first, through
/// scratch records of a builder storage of its own (Storage); given its record's key (and, where the record was stored
/// already, what does not identify it).
template<typename T, typename Storage, typename Repository>
void bind_insert_builder(nb::class_<Repository>& repository)
{
    repository.def(
        "insert",
        [](Repository& self, urd::builder<T, Repository>& built)
        {
            auto storage = Storage {};
            return self.insert(built, storage);
        },
        nb::arg("builder"));
}

}  // namespace ygg

#endif
