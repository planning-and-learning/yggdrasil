// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_CORE_INTERVAL_HPP_
#define YGG_CORE_INTERVAL_HPP_

#include "yggdrasil/formatting/without_format_spec.hpp"

#include <compare>
#include <concepts>
#include <fmt/format.h>
#include <limits>
#include <optional>
#include <string_view>
#include <urd/elements/concepts.hpp>

namespace ygg
{

/// A bound on a value: at most `value` (less than it where `strict`) as an upper bound, at least it (more than it) as a
/// lower bound. Bounds add as their values do, strict if either is. Compared (<=>) by value, then strictness: an order
/// for canonical sorting, not tightness (tighter).
template<std::floating_point A>
struct Bound
{
    A value = 0;
    bool strict = false;

    /// No upper bound.
    [[nodiscard]] static constexpr Bound unbounded() noexcept { return Bound { std::numeric_limits<A>::infinity(), false }; }

    friend constexpr Bound operator+(Bound lhs, Bound rhs) noexcept { return Bound { lhs.value + rhs.value, lhs.strict || rhs.strict }; }

    friend constexpr bool operator==(const Bound&, const Bound&) = default;
    friend constexpr auto operator<=>(const Bound&, const Bound&) = default;

    /// Whether `lhs`, as an upper bound, is tighter than `rhs`: a smaller value, or the same value, strict where `rhs` is
    /// not.
    [[nodiscard]] static constexpr bool tighter(Bound lhs, Bound rhs) noexcept
    { return lhs.value < rhs.value || (lhs.value == rhs.value && lhs.strict && !rhs.strict); }

    /// The tighter of two upper bounds (tighter), and of two lower bounds (the greater value; at equal values the strict
    /// one).
    [[nodiscard]] static constexpr Bound tighter_upper(Bound lhs, Bound rhs) noexcept { return tighter(lhs, rhs) ? lhs : rhs; }

    [[nodiscard]] static constexpr Bound tighter_lower(Bound lhs, Bound rhs) noexcept
    { return lhs.value > rhs.value || (lhs.value == rhs.value && lhs.strict && !rhs.strict) ? lhs : rhs; }

    static constexpr std::string_view name = "Bound";

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"value", &Bound::value>, urd::field<"strict", &Bound::strict>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::members_of(fields()); }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<Bound>(); }
};

/// The values at least `min` and at most `max`, each end excluded where its bound is strict; every value by default.
/// The interval of ClosedInterval's free functions (empty, intersect, contains, point, lower, upper) whose ends may be
/// open, without arithmetic. Compared (<=>) by `min`, then `max`: an order for canonical sorting.
template<std::floating_point A>
struct Interval
{
    Bound<A> min = Bound<A> { -std::numeric_limits<A>::infinity(), false };
    Bound<A> max = Bound<A>::unbounded();

    friend constexpr bool operator==(const Interval&, const Interval&) = default;
    friend constexpr auto operator<=>(const Interval&, const Interval&) = default;

    friend constexpr bool empty(const Interval& x) noexcept
    { return !(x.min.value < x.max.value || (x.min.value == x.max.value && !x.min.strict && !x.max.strict)); }

    friend constexpr Interval intersect(const Interval& lhs, const Interval& rhs) noexcept
    { return Interval { Bound<A>::tighter_lower(lhs.min, rhs.min), Bound<A>::tighter_upper(lhs.max, rhs.max) }; }

    friend constexpr bool contains(const Interval& x, A value) noexcept
    { return (x.min.strict ? x.min.value < value : x.min.value <= value) && (x.max.strict ? value < x.max.value : value <= x.max.value); }

    /// Its one value where it admits only it (equal ends, neither strict); none otherwise.
    friend constexpr std::optional<A> point(const Interval& x) noexcept
    {
        if (!x.min.strict && !x.max.strict && x.min.value == x.max.value)
            return x.min.value;
        return std::nullopt;
    }

    friend constexpr A lower(const Interval& x) noexcept { return x.min.value; }

    friend constexpr A upper(const Interval& x) noexcept { return x.max.value; }

    static constexpr std::string_view name = "Interval";

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"min", &Interval::min>, urd::field<"max", &Interval::max>> {}; }

    static constexpr auto identifying_members() noexcept { return urd::members_of(fields()); }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<Interval>(); }
};

}  // namespace ygg

/// [min,max], each end ( or ) where its bound is strict.
template<std::floating_point A>
struct fmt::formatter<ygg::Interval<A>, char> : ygg::without_format_spec
{
    fmt::format_context::iterator format(const ygg::Interval<A>& value, fmt::format_context& ctx) const
    { return fmt::format_to(ctx.out(), "{}{},{}{}", value.min.strict ? '(' : '[', value.min.value, value.max.value, value.max.strict ? ')' : ']'); }
};

#endif
