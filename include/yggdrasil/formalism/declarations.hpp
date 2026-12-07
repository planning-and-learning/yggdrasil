// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_DECLARATIONS_HPP_
#define YGG_FORMALISM_DECLARATIONS_HPP_

#include <boost/mp11.hpp>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <ranges>
#include <string_view>
#include <type_traits>
#include <urd/elements/concepts.hpp>
#include <urd/elements/index.hpp>
#include <urd/store_decl.hpp>

namespace ygg
{
/// A column's value as the unsigned bits its row stores (urd rows know no types): an unsigned integer, a bool or an
/// object index as is, a signed integer as its two's complement in its own width, a float as its bits (NaN and -0.0
/// normalized). What rows are read, hashed, compared and built as, one per column, whatever the column's type.
using Value = std::uint64_t;

/// The relation model (records in relation_data.hpp): a relation of family F is its pool (an index<F>: the layer's pool
/// of F's rows that holds its rows), its Columns (its labels with the pool's types, interned by the layer) and its
/// rows (their sorted ids there). A Schema is a list of column types, e.g. (object, object), interned once in the
/// layer's relation repository. It has two roles: every pool is declared with one (its rows' column types: the pool of
/// predicate `at` with (object, object)), and for free relations, which no symbol names, a Schema is the pool's key itself
/// (all free relations of types (object, object) share the pool keyed by that Schema).
struct Schema
{
    static constexpr std::string_view name = "Schema";
    using storage = urd::interned;
};

/// Column labels, distinct from tuple values and positions.
struct Column
{
    static constexpr std::string_view name = "Column";
};
struct ColumnLayout;

struct Columns
{
    static constexpr std::string_view name = "Columns";
    using storage = urd::interned;
};

template<typename F>
struct Relation
{
    static constexpr std::string_view name = urd::joined_name<"Relation", F::name>;
    using storage = urd::interned;
};

/// A row of family F (predicates, actions, ..., Schema): its values, stored once per pool, its relation's (its key's
/// first part), its id there an index<Row<F>>. Held three ways (row_data.hpp): packed in its pool's slot (PackedRow<F>,
/// what a lookup hands out), owned outside it (data<Row<F>>: its values), and built (builder<Row<F>, C>: its relation
/// and its values).
template<typename F>
struct Row
{
    static constexpr std::string_view name = urd::joined_name<"Row", F::name>;
    using storage = urd::interned;
};

/// A row as its pool's slot holds it, read on demand (row_data.hpp).
template<typename F>
class PackedRow;
}  // namespace ygg

/// A row is numbered within its relation's pool: its key is its relation's index, then its own there.
template<typename F>
struct urd::key_of<ygg::Row<F>>
{
    using type = urd::key<F, ygg::Row<F>>;
};

/// A row is stored compressed, packed in its pool's slot: a lookup of it (urd::record_at, a repository's operator[] and
/// at()) hands out its packed reader, by value (PackedRow<F>); its values are the packed row itself, its relation its
/// slot's. Its key is numbered (urd::key_of: its relation's index, then its own there).
template<typename F>
struct urd::compressed_form<ygg::Row<F>>
{
    using ref = ygg::PackedRow<F>;

    template<auto Member>
    [[nodiscard]] static auto read(const ygg::PackedRow<F>& row) noexcept
    {
        if constexpr (std::same_as<urd::member_type_t<Member>, urd::Store<urd::sequence<ygg::Value>, urd::flat>>)
            return row;
        else if constexpr (std::same_as<urd::member_type_t<Member>, urd::index<F>>)
            return row.relation();
        else
            static_assert(false, "a stored row's fields are its relation and its values");
    }
};

namespace ygg
{

/// The view of a stored row through its context C (a layer, or a relation builder): an indexed record under its key
/// (urd::key_of: urd::key<F, Row<F>>, its relation's index, then its row's there).
template<typename F, typename C>
using RowView = urd::index_view<Row<F>, C>;

namespace formalism
{
/// The key a repository interns a record of T under (urd::key_of): its index, urd::index<T>; a row's, urd::key<F, Row<F>>.
template<typename T>
using key_t = urd::key_t<T>;
}  // namespace formalism

/// A relation builder of family F read through a context C: its borrowed view, with the relation mixin
/// (relation_view.hpp).
template<typename F, typename C>
using RelationBuilderView = urd::borrowed_view<Relation<F>, C, urd::builder<Relation<F>, C>>;
/// A row builder of family F read through a context C: its borrowed view, with the row mixin (row_view.hpp).
template<typename F, typename C>
using RowBuilderView = urd::borrowed_view<Row<F>, C, urd::builder<Row<F>, C>>;

/// What the ids of one pool's rows give through their context C: each id as its row's view.
template<typename F, typename C>
struct RowOfId
{
    urd::index<F> relation;
    const C* context;

    auto operator()(urd::index<Row<F>> row) const { return context->view(urd::key<F, Row<F>> { relation, row }); }
};

/// The rows of one pool, given by their ids, read through their context C: each id transformed into its row's view
/// (urd::transformed_range: it traverses as the ids do, and is a borrowed range). Ids that are not a borrowed view and
/// the context must outlive it; its iterators may outlive it.
template<typename F, typename Ids, typename C>
using RowsView = urd::transformed_range<Ids, RowOfId<F, C>>;

/// The rows of `relation` whose ids are `ids`, read through `context`.
template<typename F, std::ranges::forward_range Ids, typename C>
    requires std::same_as<std::remove_cvref_t<std::ranges::range_reference_t<const Ids>>, urd::index<Row<F>>>
RowsView<F, Ids, C> rows_view(urd::index<F> relation, const Ids& ids, const C& context)
{ return { ids, { relation, &context } }; }

}  // namespace ygg

namespace ygg::formalism
{

template<bool ThreadSafe, typename... Ts>
class SymbolStores;
template<typename... Ts>
class RelationRepository;
template<typename... Ts>
class ConcurrentRelationRepository;

/// What a Repository holds, named by what it holds rather than by the stores that hold it: its symbol types
/// (Symbols<Ts...>; ConcurrentSymbols<Ts...> for concurrent interning) and its relation families (Relations<Ts...>;
/// ConcurrentRelations<Ts...>). Empty: a Repository named by them is completed
/// with nothing else, so that a call with a Repository argument, looked up by argument (ADL, which completes the class
/// templates among its argument's template arguments), never instantiates its stores. The stores are the symbol and
/// relation repositories these map to (repository_impl.hpp).
template<typename... Ts>
struct Symbols
{
    using List = Symbols;
};

template<typename... Ts>
struct ConcurrentSymbols
{
    using List = ConcurrentSymbols;
};

template<typename... Ts>
struct Relations
{
    using List = Relations;
};

template<typename... Ts>
struct ConcurrentRelations
{
    using List = ConcurrentRelations;
};

/// Whether Held names a list it is not: a library's class deriving from Symbols<...>, ConcurrentSymbols<...>,
/// Relations<...> or ConcurrentRelations<...>, so that a Repository named by it, and everything that names that Repository,
/// spells its short name instead of every type of the list (the list's types, spelled out, are most of the names of its
/// symbols and of their debug info). Its traits are its list's.
template<typename Held>
concept NamesList = requires { typename Held::List; } && !std::same_as<Held, typename Held::List>;

/// A repository of the symbols SymbolRepo and the relations RelationRepo: each a class of its own deriving from
/// Symbols<...> or ConcurrentSymbols<...>, Relations<...> or ConcurrentRelations<...> (NamesList), so that the names of
/// everything over it spell their names, not every one of its types (brokkr's template rule T20).
template<NamesList SymbolRepo, NamesList RelationRepo>
class Repository;

namespace detail
{
/// The slot of the rows of relation symbol F in one layer (relation_repository.hpp): what a Repository's relations are
/// written through.
template<typename F, typename Rows>
class RowSlot;

/// What a Repository knows of what it holds from its template arguments alone (Symbols<...>, Relations<...>, or the
/// symbol and relation repositories themselves), so that naming a Repository instantiates no store (repository.hpp
/// declares; repository_impl.hpp defines); Store is the repository that holds them.
template<typename Held>
struct symbol_repository_traits;

/// Of the symbols Ts, held thread safe or not.
template<bool ThreadSafe, typename... Ts>
struct symbol_traits
{
    static_assert(boost::mp11::mp_is_set<boost::mp11::mp_list<Ts...>>::value,
                  "ygg::formalism: each symbol kind once (membership is a set lookup: mp_set_contains)");
    using SymbolTypes = boost::mp11::mp_list<Ts...>;
    /// The keys it resolves (repository[key]): each symbol's index.
    using KeyTypes = boost::mp11::mp_list<urd::index<Ts>...>;
    static constexpr bool thread_safe = ThreadSafe;
    /// The store that holds them (symbol_repository.hpp): one layered pool per kind.
    using Store = SymbolStores<ThreadSafe, Ts...>;
};

template<typename... Ts>
struct symbol_repository_traits<Symbols<Ts...>> : symbol_traits<false, Ts...>
{
};

template<typename... Ts>
struct symbol_repository_traits<ConcurrentSymbols<Ts...>> : symbol_traits<true, Ts...>
{
};

template<NamesList Held>
struct symbol_repository_traits<Held> : symbol_repository_traits<typename Held::List>
{
};

template<typename Held>
struct relation_repository_traits;

template<NamesList Held>
struct relation_repository_traits<Held> : relation_repository_traits<typename Held::List>
{
};

/// Of the row families Ts, held by Store, thread safe or not.
template<bool ThreadSafe, template<typename...> typename Held, typename... Ts>
struct relation_traits
{
    static_assert(boost::mp11::mp_is_set<boost::mp11::mp_list<Ts...>>::value,
                  "ygg::formalism: each row family once (membership is a set lookup: mp_set_contains)");
    using RelationTypes = boost::mp11::mp_list<Ts...>;
    /// The keys it resolves (repository[key]): a Schema's index, and each family's rows' keys.
    using KeyTypes = boost::mp11::mp_list<urd::index<Schema>, urd::key<Ts, Row<Ts>>...>;
    static constexpr bool thread_safe = ThreadSafe;
    using Store = Held<Ts...>;
};

template<typename... Ts>
struct relation_repository_traits<Relations<Ts...>> : relation_traits<false, RelationRepository, Ts...>
{
};

template<typename... Ts>
struct relation_repository_traits<ConcurrentRelations<Ts...>> : relation_traits<true, ConcurrentRelationRepository, Ts...>
{
};

}  // namespace detail

/// Whether a repository's symbol inventory contains T.
template<typename Repository, typename T>
concept SupportsSymbol = boost::mp11::mp_set_contains<typename std::remove_cvref_t<Repository>::SymbolTypes, T>::value;

/// Whether a repository has pools of family F's rows.
template<typename Repository, typename F>
concept HasRows = boost::mp11::mp_set_contains<typename std::remove_cvref_t<Repository>::RelationTypes, F>::value;

/// Whether a repository names the keys it resolves (KeyTypes: repository[key] is the record of the key's last tag).
template<typename R>
concept DeclaresKeys = requires { typename std::remove_cvref_t<R>::KeyTypes; };

/// Whether a repository resolves keys of type K itself (repository[key]: one of its KeyTypes).
template<typename R, typename K>
concept HoldsKey = DeclaresKeys<R> && boost::mp11::mp_set_contains<typename std::remove_cvref_t<R>::KeyTypes, K>::value;

/// Whether a repository holds records of T itself: it resolves their key (HoldsKey of key_t<T>), whatever their kind (a
/// symbol, a Schema, a row).
template<typename Repository, typename T>
concept HoldsRecords = HoldsKey<Repository, key_t<T>>;

/// The kind a key names: its last tag (urd::key<..., T>::element_type).
template<typename K>
using kind_of_key = typename K::element_type;

/// What a repository's one insert and find run on a record first (prepare_for_insert, found by ADL): its canonical form
/// (urd::canonicalize, or its kind's own, found by ADL through its namespace). A domain whose preparation does more says
/// so by an overload of its own (more specialized, so it takes precedence).
template<typename Repository, typename T>
void prepare_for_insert(const Repository& /*repository*/, urd::data<T>& record)
{ canonicalize(record); }

/// Whether a repository nests others (Nests, nested.hpp): it names its NestedRepositories.
template<typename R>
concept NestsRepositories = requires { typename R::NestedRepositories; };

/// An object: what the object columns of rows hold (an urd::index<Object>), the same type in every library that stores
/// objects (tyr's records of objects are urd::data<ygg::formalism::Object>).
struct Object
{
    static constexpr std::string_view name = "Object";
    using storage = urd::interned;
};

}  // namespace ygg::formalism

#endif
