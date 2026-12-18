// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_CORE_CLOSED_INTERVAL_HPP_
#define YGG_CORE_CLOSED_INTERVAL_HPP_

#include <boost/numeric/interval.hpp>
#include <optional>
#include <ostream>
#include <tuple>
#include <type_traits>
#include <urd/elements/concepts.hpp>
#include <urd/memory.hpp>

namespace ygg
{
template<std::floating_point A>
class ClosedInterval
{
private:
    using IntervalPolicies =
        boost::numeric::interval_lib::policies<boost::numeric::interval_lib::save_state<boost::numeric::interval_lib::rounded_transc_std<A>>,  // sound
                                                                                                                                               // rounding
                                               boost::numeric::interval_lib::checking_base<A>  // no throws on empty/∞
                                               >;

    using Interval = boost::numeric::interval<A, IntervalPolicies>;

public:
    /**
     * Constructors
     */

    ClosedInterval() : m_interval(Interval::empty()) {}

    ClosedInterval(A lower, A upper) : m_interval(lower, upper) {}

    explicit ClosedInterval(const Interval& interval) : m_interval(interval) {}

    /**
     * Operators
     */

    friend bool operator==(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept
    {
        if (empty(lhs) && empty(rhs))
            return true;
        if (empty(lhs) ^ empty(rhs))
            return false;
        return lower(lhs) == lower(rhs) && upper(lhs) == upper(rhs);
    }

    friend bool operator!=(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept { return !(lhs == rhs); }

    friend ClosedInterval operator+(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept
    { return ClosedInterval(boost::numeric::operator+(lhs.interval(), rhs.interval())); }

    friend ClosedInterval operator-(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept
    { return ClosedInterval(boost::numeric::operator-(lhs.interval(), rhs.interval())); }

    friend ClosedInterval operator-(const ClosedInterval& el) noexcept { return ClosedInterval(boost::numeric::operator-(el.interval())); }

    friend ClosedInterval operator*(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept
    { return ClosedInterval(boost::numeric::operator*(lhs.interval(), rhs.interval())); }

    friend ClosedInterval operator/(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept
    { return ClosedInterval(boost::numeric::operator/(lhs.interval(), rhs.interval())); }

    friend ClosedInterval intersect(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept
    { return ClosedInterval(boost::numeric::intersect(lhs.m_interval, rhs.m_interval)); }

    friend ClosedInterval hull(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept
    { return ClosedInterval(boost::numeric::hull(lhs.m_interval, rhs.m_interval)); }

    friend bool subset(const ClosedInterval& lhs, const ClosedInterval& rhs) noexcept { return boost::numeric::subset(lhs.m_interval, rhs.m_interval); }

    friend bool contains(const ClosedInterval& interval, A value) noexcept { return boost::numeric::in(value, interval.m_interval); }

    /**
     * Accessors
     */

    friend bool empty(const ClosedInterval& x) noexcept { return boost::numeric::empty(x.m_interval); }

    /// Its one value where it holds only it (equal bounds); none otherwise.
    friend std::optional<A> point(const ClosedInterval& x) noexcept
    {
        if (empty(x) || lower(x) != upper(x))
            return std::nullopt;
        return lower(x);
    }

    /**
     * Getters
     */

    [[nodiscard]] constexpr const Interval& interval() const noexcept { return m_interval; }

    friend A lower(const ClosedInterval& el) noexcept { return lower(el.interval()); }

    friend A upper(const ClosedInterval& el) noexcept { return upper(el.interval()); }

    /// Whether it is empty, and its bounds where it is not: every empty interval alike.
    [[nodiscard]] auto normalized() const noexcept
    {
        const auto is_empty = empty(*this);
        return std::make_tuple(is_empty, is_empty ? A(0) : lower(*this), is_empty ? A(0) : upper(*this));
    }

    static constexpr auto identifying_members() noexcept { return urd::Members<&ClosedInterval::normalized> {}; }

private:
    Interval m_interval;
};

static_assert(sizeof(ClosedInterval<double>) == 2 * sizeof(double));

/**
 * Pretty printing
 */

template<std::floating_point A>
inline std::ostream& operator<<(std::ostream& out, const ClosedInterval<A>& element)
{
    if (empty(element))
        return out << "[]";

    out << "[" << lower(element) << "," << upper(element) << "]";
    return out;
}

}  // namespace ygg

/// An interval holds its two bounds and owns no memory.
template<std::floating_point A>
struct urd::memory_of<ygg::ClosedInterval<A>>
{
    static constexpr std::size_t bytes(const ygg::ClosedInterval<A>& /*held*/) { return 0; }
};

#endif
