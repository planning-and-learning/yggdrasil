// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_ROW_BUILDER_HPP_
#define YGG_FORMALISM_ROW_BUILDER_HPP_

#include "yggdrasil/formalism/declarations.hpp"
#include "yggdrasil/formalism/row_data.hpp"
#include "yggdrasil/formalism/values.hpp"

#include <urd/elements/pack.hpp>
#include <urd/elements/children.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace urd
{
/// The builder of a row of family F: its record's members, its id in its relation's slot (its key's last part) and its
/// relation (its pool's key) a child.
template<typename F, typename C>
struct builder<ygg::Row<F>, C>
{
    urd::key<ygg::Row<F>> index;
    urd::child<F, C> relation;
    urd::Store<urd::sequence<ygg::Value>> values;

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"relation", &builder::relation>, urd::field<"values", &builder::values>> {}; }
};

}  // namespace urd

#endif
