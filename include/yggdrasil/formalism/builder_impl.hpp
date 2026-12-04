// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_BUILDER_IMPL_HPP_
#define YGG_FORMALISM_BUILDER_IMPL_HPP_

// The definitions of BuilderStorage (builder.hpp): its pools (Impl, a Family of urd slots) and its members. Included
// by the source that instantiates a library's storages (builder_instantiations.hpp), and by code whose storages are
// not a library's (yggdrasil's tests).

#include "yggdrasil/core/family.hpp"
#include "yggdrasil/formalism/builder.hpp"

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <urd/elements/builder_pools_impl.hpp>
#include <urd/elements/concepts.hpp>
#include <urd/elements/flat_containers.hpp>
#include <urd/repr/slots/slots.hpp>
#include <urd/store.hpp>

namespace ygg::formalism
{
namespace detail
{
template<typename T>
using RecordSlot = urd::Store<urd::slots<urd::data<T>>>;

/// Whether T has a record (urd::RecordFields): a scratch record is pooled for it.
template<typename T>
using HasRecord = std::bool_constant<urd::RecordFields<T>>;

/// The scratch records of the types of the list that have one.
template<typename List>
struct RecordFamily;

template<typename... Ts>
struct RecordFamily<boost::mp11::mp_list<Ts...>>
{
    using type = Family<RecordSlot, Ts...>;
};
}  // namespace detail

template<typename C, typename... Ts>
struct BasicBuilderStorage<C, boost::mp11::mp_list<Ts...>>::Impl
{
    urd::BuilderPools<C, boost::mp11::mp_list<Ts...>> builders;
    typename detail::RecordFamily<boost::mp11::mp_copy_if<boost::mp11::mp_list<Ts...>, detail::HasRecord>>::type records;
};

template<typename C, typename... Ts>
BasicBuilderStorage<C, boost::mp11::mp_list<Ts...>>::BasicBuilderStorage() : m_impl(std::make_unique<Impl>())
{
}

template<typename C, typename... Ts>
BasicBuilderStorage<C, boost::mp11::mp_list<Ts...>>::~BasicBuilderStorage()  // NOLINT(modernize-use-equals-default): GCC rejects an explicit instantiation
                                                                             // of an out-of-line = default
{
}

template<typename C, typename... Ts>
template<typename T>
urd::handle<PooledBuilder<T, C>> BasicBuilderStorage<C, boost::mp11::mp_list<Ts...>>::do_checkout()
{
    // Emptied, its own key none too: interning and finding write it (KeyedRepository::insert, find), and a builder reused
    // is a new one.
    return m_impl->builders.template checkout<T>();
}

template<typename C, typename... Ts>
template<typename T>
urd::handle<urd::data<T>> BasicBuilderStorage<C, boost::mp11::mp_list<Ts...>>::do_scratch()
{
    // Every type's is instantiated (builder_instantiations.hpp); scratch<T>() asks only that of a type that has a record.
    if constexpr (urd::RecordFields<T>)
    {
        auto record = m_impl->records.template get<T>().make_handle();
        urd::clear_fields(*record);
        return record;
    }
    else
        throw std::logic_error("ygg::formalism::BasicBuilderStorage::scratch: a type of no record has no scratch record");
}

}  // namespace ygg::formalism

#endif
