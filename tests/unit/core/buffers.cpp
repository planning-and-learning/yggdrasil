// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "yggdrasil/core/buffers.hpp"

#include <gtest/gtest.h>
#include <string>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace
{
struct Record
{
    int depth = 0;
    urd::Store<urd::sequence<int>> rest;
};
}

// A buffer drawn is empty and keeps the capacity it grew to; buffers drawn at once are distinct; a type has a pool of
// its own; a value without clear() is reset to its default.
TEST(Buffers, DrawsEmptyBuffersThatKeepTheirCapacity)
{
    auto buffers = ygg::Buffers<urd::Store<urd::sequence<int>>, std::string, Record>();
    const auto* first = static_cast<const urd::Store<urd::sequence<int>>*>(nullptr);
    {
        auto list = buffers.draw<urd::Store<urd::sequence<int>>>();
        list->assign(64, 1);
        first = list.get();
    }
    {
        auto list = buffers.draw<urd::Store<urd::sequence<int>>>();
        EXPECT_EQ(list.get(), first);
        EXPECT_TRUE(list->empty());
        EXPECT_GE(list->capacity(), 64U);
        auto other = buffers.draw<urd::Store<urd::sequence<int>>>();
        EXPECT_NE(other.get(), list.get());
    }
    auto text = buffers.draw<std::string>();
    EXPECT_TRUE(text->empty());
    auto record = buffers.draw<Record>();
    record->depth = 3;
    record->rest.push_back(1);
    record.reset();
    record = buffers.draw<Record>();
    EXPECT_EQ(record->depth, 0);
    EXPECT_TRUE(record->rest.empty());
}
