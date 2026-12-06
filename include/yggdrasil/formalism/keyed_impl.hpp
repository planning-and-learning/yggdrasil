// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_KEYED_IMPL_HPP_
#define YGG_FORMALISM_KEYED_IMPL_HPP_

// The definitions of a held part's find and insert (keyed.hpp; its key reads: keyed_read_impl.hpp), and of a keyed
// repository's interning of a builder or a view (KeyedRepository's insert and find of one): included only by
// the sources that instantiate a library's repositories (repository_impl.hpp, symbol_context_impl.hpp), so that a
// find or insert runs the prepare_for_insert of its domain that those sources see, and no other source instantiates it with
// another (template rules T2, T11).

#include "yggdrasil/formalism/interning_impl.hpp"
#include "yggdrasil/formalism/keyed_read_impl.hpp"

#include <cassert>
#include <cstddef>
#include <optional>
#include <type_traits>
#include <urd/elements/keyed.hpp>
#include <urd/memory.hpp>

namespace ygg::formalism
{

template<typename O, std::size_t P>
template<typename T>
std::optional<urd::index_view<T, std::remove_const_t<O>, key_t<T>>> HeldPart<O, P>::find(urd::data<T>& record) const
{
    prepare_for_insert(*m_owner, record);
    const auto key = urd::find_at(*m_store, detail::known(record), record);
    if (key.is_none())
        return std::nullopt;
    return urd::index_view<T, std::remove_const_t<O>, key_t<T>>(key, held_owner(key));
}

template<typename O, std::size_t P>
template<typename T>
std::pair<urd::index_view<T, std::remove_const_t<O>, key_t<T>>, bool> HeldPart<O, P>::insert(urd::data<T>& record) const
{
    prepare_for_insert(*m_owner, record);
    const auto [key, inserted] = urd::insert_at(*m_store, detail::known(record), record);
    // A record stored now is this layer's own.
    const auto* owner = inserted ? static_cast<const std::remove_const_t<O>*>(m_owner) : held_owner(key);
    return { urd::index_view<T, std::remove_const_t<O>, key_t<T>>(key, owner), inserted };
}

namespace detail
{
/// What urd::count_at counts of the store that holds the records: their number along the layers; those of one layer
/// (its parents' below its base); their memory in this layer. The last two add up over a layer's own containers.
struct CountRecords
{
    static constexpr bool per_layer = false;

    template<typename S>
    [[nodiscard]] std::size_t records(const S& store) const
    { return store.size(); }
};

struct CountOwnRecords
{
    static constexpr bool per_layer = true;

    template<typename S>
    [[nodiscard]] std::size_t records(const S& store) const
    { return store.size() - store.base(); }
};

struct CountMemory
{
    static constexpr bool per_layer = true;

    template<typename S>
    [[nodiscard]] std::size_t records(const S& store) const
    { return urd::memory_usage(store); }
};
}  // namespace detail

template<typename O, std::size_t P>
template<typename T, typename... Ps>
std::size_t HeldPart<O, P>::size(urd::key<Ps...> prefix) const
{ return urd::count_at<key_t<T>>(*m_store, prefix, detail::CountRecords {}); }

template<typename O, std::size_t P>
template<typename T, typename... Ps>
std::size_t HeldPart<O, P>::own_size(urd::key<Ps...> prefix) const
{ return urd::count_at<key_t<T>>(*m_store, prefix, detail::CountOwnRecords {}); }

template<typename O, std::size_t P>
template<typename T, typename... Ps>
std::size_t HeldPart<O, P>::memory_usage(urd::key<Ps...> prefix) const
{ return urd::count_at<key_t<T>>(*m_store, prefix, detail::CountMemory {}); }

template<typename O, std::size_t P>
template<typename... Ks>
bool HeldPart<O, P>::contains(urd::key<Ks...> key) const
{ return urd::contains_key(*m_store, key); }

template<typename O, std::size_t P>
template<typename... Ks>
const std::remove_const_t<O>* HeldPart<O, P>::owner(urd::key<Ks...> key) const
{
    if (!contains(key))
        return nullptr;
    return held_owner(key);
}

template<typename O, std::size_t P>
template<typename... Ks>
bool HeldPart<O, P>::owns(urd::key<Ks...> key) const
{ return urd::owns_key(*m_store, key); }

/// KeyedRepository's interning of a builder or a view (keyed.hpp), child by child (interning_impl.hpp).
template<typename Derived>
template<ViewThrough<Derived> V, IsBuilderStorage Storage>
std::pair<urd::index_view<typename urd::view_kind<V>::type,
                          typename KeyedRepository<Derived>::template Owner<typename urd::view_kind<V>::type>,
                          key_t<typename urd::view_kind<V>::type>>,
          bool>
KeyedRepository<Derived>::insert(const V& view, Storage& storage)
{ return detail::insert_view(static_cast<Derived&>(*this), storage, view); }

template<typename Derived>
template<AnyBuilder B, IsBuilderStorage Storage, typename... Hints>
    requires InternsBuilder<Derived, built_kind_t<B>, built_context_t<B>, Storage>
std::pair<urd::index_view<built_kind_t<B>, typename KeyedRepository<Derived>::template Owner<built_kind_t<B>>, key_t<built_kind_t<B>>>, bool>
KeyedRepository<Derived>::insert(B& built, Storage& storage, const Hints&... hints)
{
    if constexpr (std::same_as<built_context_t<B>, Derived>)
        return detail::insert_child(static_cast<Derived&>(*this), storage, built, hints...);
    else
        return part_of<key_t<built_kind_t<B>>, true>(self()).insert(built, storage, hints...);
}


template<typename Derived>
template<AnyBuilder B, IsBuilderStorage Storage, typename... Hints>
    requires LooksUpBuilder<Derived, built_kind_t<B>, built_context_t<B>, Storage>
std::optional<urd::index_view<built_kind_t<B>, typename KeyedRepository<Derived>::template Owner<built_kind_t<B>>, key_t<built_kind_t<B>>>>
KeyedRepository<Derived>::find(B& built, Storage& storage, const Hints&... hints)
{
    using T = built_kind_t<B>;
    if constexpr (std::same_as<built_context_t<B>, Derived>)
        return std::optional<urd::index_view<T, Owner<T>, key_t<T>>>(detail::find_child(static_cast<Derived&>(*this), storage, built, hints...));
    else
        return part_of<key_t<T>, true>(self()).find(built, storage, hints...);
}

template<typename Derived>
template<ViewThrough<Derived> V, IsBuilderStorage Storage>
std::optional<urd::index_view<typename urd::view_kind<V>::type,
                              typename KeyedRepository<Derived>::template Owner<typename urd::view_kind<V>::type>,
                              key_t<typename urd::view_kind<V>::type>>>
KeyedRepository<Derived>::find(const V& view, Storage& storage)
{ return detail::find_view(static_cast<Derived&>(*this), storage, view); }

}  // namespace ygg::formalism

#endif
