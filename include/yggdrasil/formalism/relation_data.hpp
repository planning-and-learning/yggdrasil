// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_RELATION_DATA_HPP_
#define YGG_FORMALISM_RELATION_DATA_HPP_

#include "yggdrasil/formalism/columns_data.hpp"
#include "yggdrasil/formalism/declarations.hpp"
#include "yggdrasil/formalism/row_data.hpp"
#include "yggdrasil/formalism/schema_data.hpp"
#include "yggdrasil/formalism/values.hpp"

#include <urd/elements/flat_containers.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/store.hpp>
#include <utility>

namespace urd
{
/// A relation of family F: its pool (the key of the layer's pool of its rows), its layout (its Columns: its labeled, typed columns) and the keys of its rows,
/// each in that pool, sorted and unique. Renaming keeps the pool and the rows.
template<typename F>
struct data<ygg::Relation<F>>
{
    urd::key<ygg::Relation<F>> index;
    urd::index<F> pool;
    urd::index<ygg::Columns> layout;
    urd::Store<urd::sequence<urd::key<F, ygg::Row<F>>>, urd::flat> rows;

    data() = default;

    data(urd::index<F> pool_, urd::index<ygg::Columns> layout_, urd::Store<urd::sequence<urd::key<F, ygg::Row<F>>>, urd::flat> rows_) :
        index(),
        pool(pool_),
        layout(layout_),
        rows(std::move(rows_))
    {
    }

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"pool", &data::pool>, urd::field<"layout", &data::layout>, urd::field<"rows", &data::rows>> {}; }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<data>(); }

    [[nodiscard]] urd::key<ygg::Relation<F>> key() const noexcept { return urd::key<ygg::Relation<F>>(index); }
};
}  // namespace urd

#endif
