// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_SYMBOL_CONTEXT_HPP_
#define YGG_FORMALISM_SYMBOL_CONTEXT_HPP_

#include "yggdrasil/formalism/builder.hpp"
#include "yggdrasil/formalism/declarations.hpp"
#include "yggdrasil/formalism/interning.hpp"
#include "yggdrasil/formalism/keyed.hpp"

#include <boost/mp11.hpp>
#include <cstddef>
#include <memory>
#include <optional>
#include <tuple>
#include <type_traits>
#include <urd/elements/view.hpp>
#include <utility>

namespace ygg::formalism
{

/// The base of a repository that is the context of its records' views (urd::index_view<T, Derived>), with its symbols
/// behind a pointer: Derived (CRTP) adds what it holds besides, a view of each index resolves through it. This header
/// declares the members that touch the symbols; symbol_context_impl.hpp defines them and the stores (a plain symbol
/// repository), and a library instantiates them for each of its repositories in one source
/// (symbol_context_instantiations.hpp), so that its other sources complete no store.
/// Named by its record types and Derived, never by a store, so that no lookup completes one (rule T17).
///
/// Over a parent (its stores layered over the parent's), lookups and reads find the parent's records too.
template<typename Derived, typename Types, bool ThreadSafe = false>
class SymbolContext;

template<typename Derived, bool ThreadSafe, typename... Ts>
class SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe> : public KeyedRepository<Derived>
{
public:
    static constexpr bool thread_safe = ThreadSafe;
    static_assert(boost::mp11::mp_is_set<boost::mp11::mp_list<Ts...>>::value,
                  "ygg::formalism::SymbolContext: each symbol kind once (membership is a set lookup: mp_set_contains)");
    using SymbolTypes = boost::mp11::mp_list<Ts...>;
    /// The keys it resolves itself (operator[]): its symbols' indices.
    using KeyTypes = boost::mp11::mp_list<urd::index<Ts>...>;
    /// Its own part's store and the keys it resolves (HeldPart<Derived, 0>): its symbols, behind its Impl.
    using PartStores = boost::mp11::mp_list<SymbolStores<ThreadSafe, Ts...>>;
    using PartKeys = boost::mp11::mp_list<KeyTypes>;
    /// Its own part, as read (Writable false) or written into (key_parts).
    template<bool Writable>
    using OwnParts = std::tuple<HeldPart<detail::access_t<Writable, Derived>, 0>>;

    /// The stores: defined in symbol_context_impl.hpp.
    struct Impl;

    // Its records are viewed (view(key), view(record)), stored and found (insert, find: of a record, a builder, a view)
    // by KeyedRepository's members, through its symbols: a view's context is the layer that owns its record.

    /// Forgets this layer's records; the parent's stay.
    void clear();

    /// The layer this one lies over, or nullptr.
    [[nodiscard]] const Derived* parent() const noexcept { return m_parent; }

    SymbolContext();
    /// Parent layers must remain frozen and outlive this one.
    explicit SymbolContext(const Derived* parent);
    ~SymbolContext();
    SymbolContext(const SymbolContext&) = delete;
    SymbolContext& operator=(const SymbolContext&) = delete;
    SymbolContext(SymbolContext&&) = delete;
    SymbolContext& operator=(SymbolContext&&) = delete;

private:
    friend class KeyedRepository<Derived>;

    /// Its own parts as read (OwnParts<false>: its symbols); KeyedRepository adds the repositories Derived nests.
    [[nodiscard]] OwnParts<false> own_parts() const;

    /// Its own parts as written into: its symbols.
    [[nodiscard]] OwnParts<true> own_parts();

    const Derived* m_parent = nullptr;
    std::unique_ptr<Impl> m_impl;
};

}  // namespace ygg::formalism

#endif
