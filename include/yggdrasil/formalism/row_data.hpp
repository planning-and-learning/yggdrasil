// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_ROW_DATA_HPP_
#define YGG_FORMALISM_ROW_DATA_HPP_

#include "yggdrasil/formalism/declarations.hpp"
#include "yggdrasil/formalism/values.hpp"

#include <concepts>
#include <cstddef>
#include <ranges>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/hash.hpp>
#include <urd/elements/packed_row.hpp>
#include <urd/repr/containers/schema_rows.hpp>
#include <urd/repr/sequences/flat_sequence.hpp>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <utility>

namespace ygg
{

/// A row of family F as its pool's slot holds it: urd's packed reader of its values (thread-safe: reading atomically,
/// it serves concurrent and sequential slots alike), and the relation of its slot, which the slot keeps once and hands
/// to each row it hands out. What a lookup of a row hands out, by value (urd::stored_ref<Row<F>>); its slot must outlive
/// it. A random-access view of Values: it owns none.
template<typename F>
class PackedRow : public urd::packed_row<true>, public std::ranges::view_base
{
    urd::index<F> m_relation;

public:
    /// The row a slot of `relation` hands out (urd::packed_row of either thread safety), read from where it lies.
    template<bool ThreadSafe>
    PackedRow(const urd::packed_row<ThreadSafe>& row, urd::index<F> relation) noexcept :
        urd::packed_row<true>(row.data(), row.first_bit(), row.column_widths()),
        m_relation(relation)
    {
    }

    /// The relation of its slot.
    [[nodiscard]] urd::index<F> relation() const noexcept { return m_relation; }
};

}  // namespace ygg

/// Its iterators are its packed row's, which read from the slot: they outlive it.
template<typename F>
inline constexpr bool std::ranges::enable_borrowed_range<ygg::PackedRow<F>> = true;

namespace urd
{

/// A row owned outside its pool: its relation (the pool it is stored in: its key's first part) and its values, one per
/// column (an object as its index's value), unpacked. Identified by its values alone (its content: what its slot packs,
/// PackedRow<F>, and what an insertion or a lookup deduplicates in the slot its relation selects: urd::insert_at,
/// urd::find_at, the slot taking its values): hashed and compared as its packed form is.
template<typename F>
struct data<ygg::Row<F>>
{
    /// Its number in its relation's slot: the local part of its key, written by the slot at insertion (key(): its whole
    /// key, its relation then this).
    urd::key<ygg::Row<F>> index;
    urd::index<F> relation;
    urd::Store<urd::sequence<ygg::Value>, urd::flat> values;

    data() = default;

    data(urd::index<F> relation_, urd::Store<urd::sequence<ygg::Value>, urd::flat> values_) : index(), relation(relation_), values(std::move(values_)) {}

    data(const data& other) = delete;
    data& operator=(const data& other) = delete;
    data(data&& other) = default;
    data& operator=(data&& other) = default;
    ~data() = default;

    /// Its relation is a key part (urd::key_part): its key reads it (its first part), it selects its slot, and a lookup
    /// by identity writes it.
    static constexpr auto fields() noexcept
    { return urd::Fields<urd::field<"relation", &data::relation, urd::key_part>, urd::field<"values", &data::values>> {}; }

    /// Its content alone: the relation selects the slot, the values are what the slot deduplicates.
    static constexpr auto identifying_members() noexcept { return urd::Members<&data::values> {}; }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<data>(); }

    /// Its whole key (urd::key_t<Row<F>>): the relation it lies in, then its number there.
    [[nodiscard]] urd::key<F, ygg::Row<F>> key() const noexcept { return urd::key<F, ygg::Row<F>>(relation, index); }
};

/// A packed row hashes as the range of its values, as an owned row does (urd hashes data<Row<F>> by its one identifying
/// member, its values, as that range): the slot finds a row by its owned form. urd's range hash is opt-in for the
/// ranges it knows, and the packed row is a reader urd does not know.
template<typename F>
struct Hash<ygg::PackedRow<F>>
{
    [[nodiscard]] hash_t operator()(const ygg::PackedRow<F>& row) const { return urd::hash_range(row); }
};

}  // namespace urd

#endif
