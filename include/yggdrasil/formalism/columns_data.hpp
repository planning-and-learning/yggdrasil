// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_COLUMNS_DATA_HPP_
#define YGG_FORMALISM_COLUMNS_DATA_HPP_

#include "yggdrasil/formalism/column_layout.hpp"
#include "yggdrasil/formalism/declarations.hpp"

#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <utility>

namespace urd
{
/// The columns of a relation, labeled and typed.
template<>
struct data<ygg::Columns>
{
    urd::key<ygg::Columns> index;
    urd::Store<urd::sequence<ygg::ColumnLayout>, urd::flat> values;

    data() = default;

    explicit data(urd::Store<urd::sequence<ygg::ColumnLayout>, urd::flat> values_) : index(), values(std::move(values_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"values", &data::values>> {}; }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<data>(); }

    [[nodiscard]] urd::key<ygg::Columns> key() const noexcept { return urd::key<ygg::Columns>(index); }
};

}  // namespace urd

#endif
