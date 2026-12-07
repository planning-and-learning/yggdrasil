// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_COLUMNS_BUILDER_HPP_
#define YGG_FORMALISM_COLUMNS_BUILDER_HPP_

#include "yggdrasil/formalism/columns_data.hpp"

#include <urd/elements/children.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/pack.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{
/// The builder of Columns: its record's members.
template<typename C>
struct builder<ygg::Columns, C>
{
    urd::key<ygg::Columns> index;
    urd::Store<urd::sequence<ygg::ColumnLayout>, urd::contiguous> values;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"values", &builder::values>> {}; }
};

}  // namespace urd

#endif
