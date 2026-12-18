// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "yggdrasil/core/closed_interval.hpp"
#include "yggdrasil/core/interval.hpp"

#include <gtest/gtest.h>
#include <limits>
#include <sstream>

namespace ygg::tests
{

using B = ygg::Bound<double>;
using I = ygg::Interval<double>;

TEST(YggdrasilTests, IntervalExcludesStrictEnds)
{
    const auto open = I { B { 1.0, true }, B { 3.0, true } };
    EXPECT_FALSE(empty(open));
    EXPECT_FALSE(contains(open, 1.0));
    EXPECT_TRUE(contains(open, 2.0));
    EXPECT_FALSE(contains(open, 3.0));
    EXPECT_EQ(lower(open), 1.0);
    EXPECT_EQ(upper(open), 3.0);

    // A single value: a point where both ends are closed, empty where either is open.
    EXPECT_EQ(point(I { B { 2.0, false }, B { 2.0, false } }), 2.0);
    EXPECT_TRUE(empty(I { B { 2.0, true }, B { 2.0, false } }));
    EXPECT_FALSE(point(open).has_value());

    auto out = std::ostringstream();
    out << I { B { 1.0, false }, B { 3.0, true } };
    EXPECT_EQ(out.str(), "[1,3)");
}

TEST(YggdrasilTests, IntervalIntersectsByTighterEnds)
{
    const auto any = I {};
    EXPECT_TRUE(contains(any, -1e300));
    EXPECT_EQ(upper(any), std::numeric_limits<double>::infinity());

    const auto first = I { B { 1.0, false }, B { 3.0, false } };
    const auto second = I { B { 1.0, true }, B { 4.0, false } };
    EXPECT_EQ(intersect(first, second), (I { B { 1.0, true }, B { 3.0, false } }));
    EXPECT_EQ(intersect(first, any), first);
    EXPECT_TRUE(empty(intersect(first, I { B { 3.0, true }, B::unbounded() })));
}

TEST(YggdrasilTests, ClosedIntervalHasAPointWhereItsBoundsMeet)
{
    EXPECT_EQ(point(ygg::ClosedInterval<double>(2.0, 2.0)), 2.0);
    EXPECT_FALSE(point(ygg::ClosedInterval<double>(1.0, 2.0)).has_value());
    EXPECT_FALSE(point(ygg::ClosedInterval<double>()).has_value());
}

}  // namespace ygg::tests
