// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_SCHEMA_DATA_HPP_
#define YGG_FORMALISM_SCHEMA_DATA_HPP_

#include "yggdrasil/formalism/declarations.hpp"
#include "yggdrasil/formalism/values.hpp"

#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <utility>

namespace urd
{
/// Column types: a pool's (every pool has one), and the key of free relations' pools (labels belong to their Columns).
template<>
struct data<ygg::Schema>
{
    urd::key<ygg::Schema> index;
    urd::Store<urd::sequence<ygg::TypeId>, urd::flat> column_types;

    data() = default;

    explicit data(urd::Store<urd::sequence<ygg::TypeId>, urd::flat> column_types_) : index(), column_types(std::move(column_types_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"column_types", &data::column_types>> {}; }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<data>(); }

    [[nodiscard]] urd::key<ygg::Schema> key() const noexcept { return urd::key<ygg::Schema>(index); }
};

}  // namespace urd

#endif
