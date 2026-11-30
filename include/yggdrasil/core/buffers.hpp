// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_CORE_BUFFERS_HPP_
#define YGG_CORE_BUFFERS_HPP_

#include "yggdrasil/core/family.hpp"

#include <boost/mp11.hpp>
#include <urd/elements/handle.hpp>
#include <urd/kinds.hpp>
#include <urd/repr/slots/slots.hpp>
#include <urd/store.hpp>

namespace ygg
{

namespace detail
{
/// The pool of buffers of one type: a urd Store of slots (a buffer goes back to its slot when its handle goes).
template<typename T>
using BufferPool = urd::Store<urd::slots<T>>;
}  // namespace detail

/// Pools of buffers of the types Bs, one urd Store of slots per type (Family): what a worker reuses where it would
/// otherwise keep a buffer member per use (a list, a copy of a network, a value it works on). Its types are the ones its
/// user declares where they are visible (a source's own types too), each found at compile time. A buffer drawn is empty
/// (its clear(), its fields emptied, or else its default: urd::detail::empty_member), keeps the capacity it grew to,
/// and goes back to its pool with its handle: once each type has had as many buffers drawn at once as the worker needs,
/// drawing allocates nothing. One Buffers serves one thread and must outlive the buffers drawn from it.
template<typename... Bs>
class Buffers
{
public:
    /// A buffer of T, one of Bs, from its pool: empty, its capacity kept.
    template<typename T>
        requires boost::mp11::mp_contains<boost::mp11::mp_list<Bs...>, T>::value
    [[nodiscard]] urd::handle<T> draw()
    {
        auto drawn = m_pools.template get<T>().make_handle();
        urd::detail::empty_member(*drawn);
        return drawn;
    }

private:
    Family<detail::BufferPool, Bs...> m_pools;
};

}

#endif
