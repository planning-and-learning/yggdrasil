// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_CORE_UNSIGNED_INTEGER_HPP_
#define YGG_CORE_UNSIGNED_INTEGER_HPP_

#include "yggdrasil/core/config.hpp"

#include <compare>
#include <urd/elements/concepts.hpp>

namespace ygg
{
/// A nonnegative integer of its own type (a parameter's position, an FDR value): no index, so nothing resolves it. It
/// starts at 0, reads as its value (explicitly), and compares, hashes and serializes as it. Derive:
/// `struct ParameterIndex : ygg::UnsignedInteger<ParameterIndex> { using UnsignedInteger::UnsignedInteger; };`.
template<typename Derived>
struct UnsignedInteger
{
    using value_type = uint_t;

    value_type value = 0;

    constexpr UnsignedInteger() = default;

    constexpr explicit UnsignedInteger(value_type value_) noexcept : value(value_) {}

    constexpr explicit operator value_type() const noexcept { return value; }

    friend constexpr auto operator<=>(const UnsignedInteger&, const UnsignedInteger&) = default;

    static constexpr auto identifying_members() noexcept { return urd::Members<&UnsignedInteger::value> {}; }

    static constexpr auto cista_members() noexcept { return urd::Members<&UnsignedInteger::value> {}; }
};
}  // namespace ygg

#endif
