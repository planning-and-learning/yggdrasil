// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_SEMANTICS_CANONICALIZATION_HPP_
#define YGG_SEMANTICS_CANONICALIZATION_HPP_

#include <algorithm>
#include <ranges>
#include <urd/elements/flat.hpp>

namespace ygg
{

/// A stored list (indices, records, variants of them): sorted, and deduplicated where asked.
template<bool Deduplicate = true, typename E>
bool is_canonical(const urd::flat_vector<E>& list)
{
    if (!std::is_sorted(list.begin(), list.end()))
        return false;
    if constexpr (Deduplicate)
        return std::adjacent_find(list.begin(), list.end()) == list.end();
    return true;
}

template<typename T>
bool is_canonical(const urd::flat_optional<T>&)
{ return true; }

/// Any sequence that sorts and erases (std::vector, a sequence Store): sorted, and deduplicated where asked.
template<bool Deduplicate = true, typename List>
    requires std::ranges::random_access_range<List> && requires(List& list) { list.erase(list.begin(), list.end()); }
void canonicalize(List& list)
{
    if (!std::is_sorted(list.begin(), list.end()))
        std::sort(list.begin(), list.end());

    if constexpr (Deduplicate)
        list.erase(std::unique(list.begin(), list.end()), list.end());
}

/// The list, canonicalized.
template<bool Deduplicate = true, typename List>
    requires std::ranges::random_access_range<List> && requires(List& list) { list.erase(list.begin(), list.end()); }
List canonicalized(List list)
{
    canonicalize<Deduplicate>(list);
    return list;
}

template<typename T>
void canonicalize(urd::flat_optional<T>&)
{
}

}  // namespace ygg

#endif
