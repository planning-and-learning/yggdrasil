// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "module.hpp"

#include "pyyggdrasil/module.hpp"
#include "yggdrasil/formalism/builder_instantiations.hpp"
#include "yggdrasil/formalism/formatter.hpp"
#include "yggdrasil/formalism/free_relations.hpp"
#include "yggdrasil/formalism/interning.hpp"
#include "yggdrasil/formalism/relation_builder.hpp"
#include "yggdrasil/formalism/relation_view.hpp"
#include "yggdrasil/formalism/repository_impl.hpp"
#include "yggdrasil/python/bindings.hpp"

#include <cstddef>
#include <cstdint>
#include <nanobind/stl/optional.h>
#include <nanobind/stl/pair.h>
#include <nanobind/stl/shared_ptr.h>
#include <nanobind/stl/variant.h>
#include <span>
#include <string>
#include <urd/python/bindings.hpp>
#include <urd/python/owner.hpp>

namespace yggdrasil
{

void bind_formalism_module_definitions(nb::module_& m)
{
    // A row's values as its columns store them, and back: Python composes them with RowData and Row.values().
    // bool before the integers: a Python bool is an int too.
    m.def("encode", nb::overload_cast<bool, ygg::TypeId>(&ygg::encode), nb::arg("value"), nb::arg("type"))
        .def("encode", nb::overload_cast<std::int64_t, ygg::TypeId>(&ygg::encode), nb::arg("value"), nb::arg("type"))
        .def("encode", nb::overload_cast<std::uint64_t, ygg::TypeId>(&ygg::encode), nb::arg("value"), nb::arg("type"))
        .def("encode", nb::overload_cast<double, ygg::TypeId>(&ygg::encode), nb::arg("value"), nb::arg("type"))
        .def("encode", nb::overload_cast<urd::index<ygg::formalism::Object>, ygg::TypeId>(&ygg::encode), nb::arg("value"), nb::arg("type"));
    m.def("decode", &ygg::decode, nb::arg("bits"), nb::arg("type"));

    using RelationTag = ygg::Relation<ygg::Schema>;
    using RelationRepository = ygg::FreeRelationRepository;
    using RowBuilder = urd::builder<ygg::Row<ygg::Schema>, RelationRepository>;
    using RelationBuilderView = ygg::FreeRelationBuilderView;
    using Relation = ygg::FreeRelationBuilder;

    urd::python::bind_index<ygg::Column>(m);
    urd::python::bind_index<ygg::formalism::Object>(m);
    nb::enum_<ygg::TypeId>(m, "ColumnType")
        .value("UINT32", ygg::type_id<std::uint32_t>)
        .value("INT32", ygg::type_id<std::int32_t>)
        .value("UINT64", ygg::type_id<std::uint64_t>)
        .value("INT64", ygg::type_id<std::int64_t>)
        .value("FLOAT32", ygg::type_id<float>)
        .value("FLOAT64", ygg::type_id<double>)
        .value("BOOL", ygg::type_id<bool>)
        .value("OBJECT", ygg::type_id<urd::index<ygg::formalism::Object>>);
    // A column's label and type, a plain value (no store holds it).
    auto column_layout = nb::class_<ygg::ColumnLayout>(m, "ColumnLayout", "A column: its label and type, a plain value.")
                             .def(nb::init<urd::index<ygg::Column>, ygg::TypeId>(), nb::arg("label"), nb::arg("type"))
                             .def_rw("label", &ygg::ColumnLayout::label)
                             .def_rw("type", &ygg::ColumnLayout::type);
    urd::python::add_comparison(column_layout);
    urd::python::add_hash(column_layout);
    urd::python::add_print(column_layout);
    urd::python::bind_index<urd::key<ygg::Schema, ygg::Row<ygg::Schema>>>(m);

    // The records: <Name>Index, <Name>Data, <Name>Builder and <Name>, the view.
    urd::python::bind_record<ygg::Schema, RelationRepository>(m);
    urd::python::bind_record<ygg::Columns, RelationRepository>(m);
    urd::python::bind_record<ygg::Row<ygg::Schema>, RelationRepository>(m);
    // A relation builder's rows are drawn from row builders (its insert's): RowSchemaRecords, created once, reused.
    nb::class_<ygg::RowRecords<ygg::Schema, RelationRepository>>(m, "RowSchemaRecords", "The row builders a relation builder's rows are drawn from.")
        .def(nb::init<>());
    urd::python::bind_record<RelationTag, RelationRepository>(m);

    // The views of a builder's children as a record not interned yet (<Name>DataView); their builders' views
    // (<Name>BuilderView, a relation builder's too: RelationRepository.view(builder)) are bind_record's.
    urd::python::bind_data_views<ygg::Schema, RelationRepository>(m);
    urd::python::bind_data_views<ygg::Columns, RelationRepository>(m);
    urd::python::bind_view<urd::borrowed_view<ygg::Row<ygg::Schema>, RelationRepository>>(m);

    nb::class_<ygg::FreeRelationStorage>(m, "FreeRelationStorage", "The builders and scratch records free relations are interned through; create once, reuse.")
        .def(nb::init<>());

    nb::class_<RelationRepository>(m, "RelationRepository", "Canonical relation storage; clear invalidates all borrowed views.")
        .def(nb::init<>())
        .def("__len__", [](const RelationRepository& repository) { return repository.size<RelationTag>(); })
        .def("clear", &RelationRepository::clear)
        .def("insert",
             &RelationRepository::template insert<ygg::Schema>,
             nb::arg("schema"),
             "Interns a Schema: the pool of free relations of its column types.")
        .def(
            "insert",
            &RelationRepository::template insert<RowBuilder, ygg::FreeRelationStorage>,
            nb::arg("row"),
            nb::arg("storage"),
            "Stores a row builder's row in its relation's pool where no layer holds it: its view, and whether it was stored now.")
        .def(
            "insert",
            &RelationRepository::template insert<ygg::Row<ygg::Schema>>,
            nb::arg("row"),
            "Stores a row record in its relation's pool where no layer holds it: its view, and whether it was stored now.")
        .def("insert",
             &RelationRepository::template insert<ygg::Columns>,
             nb::arg("columns"))
        .def(
            "insert",
            &RelationRepository::template insert<RelationTag>,
            nb::arg("relation"),
            "Interns a relation record, canonicalized first (its rows in tuple order, unique).")
        .def(
            "insert",
            &RelationRepository::template insert<Relation, ygg::FreeRelationStorage>,
            nb::arg("relation"),
            nb::arg("storage"),
            "Interns a relation builder through a builder storage (FreeRelationStorage, reused across calls): its record, its "
            "rows in tuple order.")
        .def("view",
             static_cast<RelationBuilderView (RelationRepository::*)(const Relation&) const>(&RelationRepository::view),
             nb::arg("relation"),
             nb::keep_alive<0, 1>(),
             nb::keep_alive<0, 2>(),
             "The relation builder read through this repository.");
}

}  // namespace yggdrasil

// The free relations' builder storage the module hands out (FreeRelationStorage), instantiated here.
YGG_FORMALISM_BUILDER(, ygg::FreeRelationStorage, 4)
