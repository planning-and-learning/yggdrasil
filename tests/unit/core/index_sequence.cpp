// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "yggdrasil/core/index_sequence.hpp"

#include <gtest/gtest.h>

namespace
{

TEST(IndexSequence, CopiesDrawFromTheSameNumbers)
{
    auto sequence = ygg::IndexSequence {};
    auto copy = sequence;
    EXPECT_EQ(sequence.next(), 0U);
    EXPECT_EQ(copy.next(), 1U);
    EXPECT_EQ(sequence.next(), 2U);
    EXPECT_EQ(ygg::IndexSequence {}.next(), 0U);
}

}  // namespace
