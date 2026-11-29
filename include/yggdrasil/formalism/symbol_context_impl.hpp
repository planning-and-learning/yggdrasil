// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_SYMBOL_CONTEXT_IMPL_HPP_
#define YGG_FORMALISM_SYMBOL_CONTEXT_IMPL_HPP_

// The definitions of SymbolContext (symbol_context.hpp): its stores (Impl, a plain symbol repository) and every member.
// Included by the source that instantiates a library's repositories (symbol_context_instantiations.hpp), and by code
// whose repositories are not a library's (yggdrasil's tests).

#include "yggdrasil/formalism/keyed_impl.hpp"
#include "yggdrasil/formalism/symbol_context.hpp"
#include "yggdrasil/formalism/symbol_repository.hpp"

#include <memory>
#include <optional>
#include <type_traits>
#include <utility>

namespace ygg::formalism
{

template<typename Derived, bool ThreadSafe, typename... Ts>
struct SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::Impl
{
    using Symbols = SymbolStores<ThreadSafe, Ts...>;

    Symbols symbols;

    explicit Impl(const Impl* parent) : symbols(parent == nullptr ? nullptr : &parent->symbols) {}
};

template<typename Derived, bool ThreadSafe, typename... Ts>
SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::SymbolContext() : m_impl(std::make_unique<Impl>(nullptr))
{
}

template<typename Derived, bool ThreadSafe, typename... Ts>
SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::SymbolContext(const Derived* parent) :
    m_parent(parent),
    m_impl(std::make_unique<Impl>(parent == nullptr ? nullptr : static_cast<const SymbolContext*>(parent)->m_impl.get()))
{
}

template<typename Derived, bool ThreadSafe, typename... Ts>
SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::~SymbolContext()  // NOLINT(modernize-use-equals-default): GCC rejects an explicit
                                                                                   // instantiation of an out-of-line = default
{
}

template<typename Derived, bool ThreadSafe, typename... Ts>
void SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::clear()
{ m_impl->symbols.clear(); }

template<typename Derived, bool ThreadSafe, typename... Ts>
typename SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::template OwnParts<false>
SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::own_parts() const
{ return OwnParts<false>(std::tuple_element_t<0, OwnParts<false>>(static_cast<const Derived&>(*this), m_impl->symbols)); }

template<typename Derived, bool ThreadSafe, typename... Ts>
typename SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::template OwnParts<true>
SymbolContext<Derived, boost::mp11::mp_list<Ts...>, ThreadSafe>::own_parts()
{ return OwnParts<true>(std::tuple_element_t<0, OwnParts<true>>(static_cast<Derived&>(*this), m_impl->symbols)); }

}  // namespace ygg::formalism

#endif
