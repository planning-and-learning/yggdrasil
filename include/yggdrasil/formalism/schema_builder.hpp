// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_SCHEMA_BUILDER_HPP_
#define YGG_FORMALISM_SCHEMA_BUILDER_HPP_

#include "yggdrasil/formalism/schema_data.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{
/// The builder of Schema: its record's members.
template<typename C>
struct builder<ygg::Schema, C>
{
    urd::key<ygg::Schema> index;
    urd::Store<urd::sequence<ygg::TypeId>> column_types;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"column_types", &builder::column_types>> {}; }
};

}  // namespace urd

#endif
