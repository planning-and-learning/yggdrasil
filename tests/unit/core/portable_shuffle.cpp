// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "yggdrasil/core/portable_shuffle.hpp"

#include <array>
#include <cstdint>
#include <gtest/gtest.h>
#include <span>

namespace ygg::tests
{
namespace
{
class FixedGenerator
{
public:
    using result_type = std::uint32_t;

    static constexpr result_type min() { return 0; }

    static constexpr result_type max() { return 9; }

    result_type operator()() { return values[index++]; }

private:
    std::array<result_type, 5> values { 7, 1, 8, 4, 9 };
    std::size_t index = 0;
};
}

TEST(CorePortableShuffleTest, UsesStableFisherYatesOrder)
{
    auto values = std::array<int, 5> { 0, 1, 2, 3, 4 };
    auto generator = FixedGenerator {};

    const auto range = std::span(values);
    portable_shuffle(range.begin(), range.end(), generator);

    EXPECT_EQ(values, (std::array<int, 5> { 3, 4, 1, 0, 2 }));
}

}
