// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_INTERNING_HPP_
#define YGG_FORMALISM_INTERNING_HPP_

#include "yggdrasil/formalism/builder.hpp"
#include "yggdrasil/formalism/canonicalization.hpp"
#include "yggdrasil/formalism/column_layout.hpp"
#include "yggdrasil/formalism/declarations.hpp"
#include "yggdrasil/formalism/relation_data.hpp"

#include <algorithm>
#include <boost/mp11.hpp>
#include <cassert>
#include <concepts>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <urd/elements/children.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/pack.hpp>
#include <urd/elements/view.hpp>
#include <utility>

namespace ygg
{
/// A Columns record checked before it is inserted (by the repository's one insert): its columns' types valid, their
/// labels distinct (validate_columns: std::invalid_argument otherwise).
template<typename Repository>
void prepare_for_insert(const Repository& /*repository*/, urd::data<Columns>& columns)
{ ygg::validate_columns(std::span<const ColumnLayout>(columns.values.data(), columns.values.size())); }

/// A relation record made canonical and checked before it is inserted (by the repository's one insert): its rows in tuple order,
/// unique; its columns' types its pool's (its relation symbol's: std::out_of_range where no layer holds it; its
/// columns were checked as they were inserted).
template<typename Repository, typename F>
    requires formalism::SupportsSymbol<Repository, Relation<F>>
void prepare_for_insert(const Repository& repository, urd::data<Relation<F>>& relation)
{
    ygg::canonicalize(relation, repository);
    const auto& values = repository[relation.layout]->values;
    const auto columns = std::span<const ColumnLayout>(values.data(), values.size());
    if (!std::ranges::equal(repository.view_at(relation.pool).column_types(), columns, {}, {}, &ColumnLayout::type))
        throw std::invalid_argument("Repository: the columns' types are not the pool's.");
    // ponytail: an assert, not a throw: O(rows) per insert (user). Catches ids beyond the pool (e.g. of another
    // repository), not an id that happens to exist in both.
    assert(std::ranges::all_of(relation.rows, [&](urd::key<F, Row<F>> key) { return urd::get<F>(key) == relation.pool && repository.owner(key) != nullptr; })
           && "Repository: a relation's rows must be rows of its pool here.");
}

// A Schema and a row are canonical as they are written (their order is their meaning): inserted as they are, by the
// default (declarations.hpp).
}  // namespace ygg

namespace ygg::formalism
{

/// Whether a repository interns a data<T>: its one insert (KeyedRepository: preparing it first, where its domain does,
/// prepare_for_insert), of a kind it holds or a repository nested in it holds.
template<typename Repository, typename T>
concept InsertsRecord = requires(Repository& repository, urd::data<T>& data) { repository.insert(data); };

/// Whether a repository finds a data<T>: its one find, likewise.
template<typename Repository, typename T>
concept FindsRecord = requires(const Repository& repository, urd::data<T>& data) { repository.find(data); };

/// Whether B is a builder, read (const: a view's) or written into: what a repository's insert and find take, one template
/// over its constness; its kind and its repository.
template<typename B>
concept AnyBuilder = urd::Builder<std::remove_const_t<B>>;

template<typename B>
using built_kind_t = urd::kind_of_t<std::remove_const_t<B>>;

template<typename B>
using built_context_t = urd::builder_context_t<std::remove_const_t<B>>;

/// Whether P (a repository, or a part of one) interns a builder B through a builder storage (insert(built, storage));
/// whether it finds the record B writes (find(built, storage)). Each gives the builder the stored record's key and what
/// a lookup does not write of it (urd::build_found_from), so the builder is written into.
template<typename P, typename B, typename Storage>
concept InsertsBuilder = requires(P& held, B& built, Storage& storage) { held.insert(built, storage); };

template<typename P, typename B, typename Storage>
concept FindsBuilder = requires(P& held, B& built, Storage& storage) { held.find(built, storage); };

/// Whether P (a store, a part, a repository) interns a builder B itself, with the hints `Hints`
/// (insert_built(built, hints...)); finds the record it writes (find_built(built, hints...)); reads the record of a key
/// K into it (unpack_built(key, built)).
template<typename P, typename B, typename... Hints>
concept InsertsBuilt = requires(P& held, const B& built, const Hints&... hints) { held.insert_built(built, hints...); };

template<typename P, typename B, typename... Hints>
concept FindsBuilt = requires(const P& held, const B& built, const Hints&... hints) { held.find_built(built, hints...); };

template<typename P, typename K, typename B>
concept UnpacksBuilt = requires(const P& held, K key, B& built) { held.unpack_built(key, built); };

}  // namespace ygg::formalism

namespace ygg::formalism
{
/// What a repository's find gives for a record of T (KeyedRepository::find): the optional of its view through the
/// repository that owns its kind (Owner<T>: this one, or one nested in it), under its key.
template<typename Repository, typename T>
using found_t = std::optional<urd::index_view<T, typename Repository::template Owner<T>, key_t<T>>>;

/// Whether V is a view read through C (in any form: interned, or holding a builder or a record): what a child of C's
/// kinds resolves to, and what a repository interns as it interns that child.
template<typename V, typename C>
concept ViewThrough = urd::View<V> && std::same_as<urd::view_context_t<V>, C>;

}  // namespace ygg::formalism

#endif
