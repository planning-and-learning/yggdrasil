// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

// ygg::Family: one Store per type, reached by type; read by any member's handle, and layered where its members
// layer.

#include "yggdrasil/core/family.hpp"

#include "urd/elements/data.hpp"
#include "urd/elements/keyed.hpp"
#include "urd/elements/view.hpp"
#include "urd/repr/records/arena.hpp"
#include "urd/repr/records/records.hpp"
#include "urd/repr/wrappers/layered_pool.hpp"

#include <boost/mp11/list.hpp>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <gtest/gtest.h>
#include <type_traits>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace
{
struct Object
{
    using storage = urd::interned;
};

struct Predicate
{
    using storage = urd::interned;
};
}  // namespace

template<>
struct urd::data<Object>
{
    std::uint32_t id = 0;

    data() = default;

    explicit data(std::uint32_t id_) : id(id_) {}

    static constexpr bool copyable() noexcept
    {
        static_assert(std::is_trivially_copyable_v<data>, "a copyable record is trivially copyable");
        return true;
    }

    using fields = urd::Fields<urd::field<"id", &data::id>>;
};

template<typename V>
struct urd::view_mixin<Object, V>
{
    [[nodiscard]] auto id() const noexcept { return member<&record_of<V>::id>(*this); }
};

template<>
struct urd::data<Predicate>
{
    std::uint32_t arity = 0;

    data() = default;

    explicit data(std::uint32_t arity_) : arity(arity_) {}

    static constexpr bool copyable() noexcept
    {
        static_assert(std::is_trivially_copyable_v<data>, "a copyable record is trivially copyable");
        return true;
    }

    using fields = urd::Fields<urd::field<"arity", &data::arity>>;
};

template<typename V>
struct urd::view_mixin<Predicate, V>
{
    [[nodiscard]] auto arity() const noexcept { return member<&record_of<V>::arity>(*this); }
};

namespace
{

/// A repository's symbols: per type, the records of T handing out index<T> (urd::pool<V, H>), layered.
template<typename T>
using Symbols = urd::Store<urd::pool<urd::data<T>, urd::index<T>>, urd::flat, urd::stable_refs, urd::layered>;
using Repository = ygg::Family<Symbols, Object, Predicate>;

}  // namespace

// Read through urd's fold: a family selects the member for the key's type first.
TEST(Family, ReadsEachMemberByItsHandle)
{
    auto root = Repository(nullptr);
    const auto a = root.get<Object>().insert(urd::data<Object> { 1 }).first;
    const auto p = root.get<Predicate>().insert(urd::data<Predicate> { 2 }).first;
    EXPECT_EQ(urd::record_at(root, a)->id, 1U);
    EXPECT_EQ(urd::record_at(root, p)->arity, 2U);
    EXPECT_TRUE(urd::contains_key(root, a) && urd::contains_key(root, p));
    EXPECT_FALSE(urd::contains_key(root, urd::index<Object>(1)));
    auto sizes = urd::Sequence<std::size_t>();
    root.for_each([&](const auto& member) { sizes.push_back(member.size()); });
    EXPECT_EQ(sizes, (urd::Sequence<std::size_t> { 1, 1 }));
}

TEST(Family, LayersEachMemberOverItsParents)
{
    auto root = Repository(nullptr);
    const auto a = root.get<Object>().insert(urd::data<Object> { 1 }).first;
    auto child = Repository(&root);
    EXPECT_EQ(child.layer(), 1U);
    EXPECT_EQ(child.parent(), &root);
    EXPECT_EQ(child.get<Object>().insert(urd::data<Object> { 1 }).first, a);  // found in the parent
    const auto b = child.get<Object>().insert(urd::data<Object> { 3 }).first;
    EXPECT_EQ(b, urd::index<Object>(1));          // after the parent's
    EXPECT_EQ(urd::record_at(child, a)->id, 1U);  // the parent's, through the chain
    EXPECT_EQ(urd::record_at(child, b)->id, 3U);
    EXPECT_FALSE(urd::contains_key(root, b));
    EXPECT_TRUE(urd::contains_key(child, b));
    child.clear();
    EXPECT_FALSE(urd::contains_key(child, b));
    EXPECT_TRUE(urd::contains_key(child, a));
}

namespace
{
struct Red
{
};

struct Blue
{
};

template<typename Tag>
using Numbers = urd::Sequence<int>;
}  // namespace

TEST(TagFamily, IsReachedByTagAndVisitsEachTagWithItsMember)
{
    auto family = ygg::TagFamily<Numbers, boost::mp11::mp_list<Red, Blue>>();
    family.get(Red {}).push_back(1);
    family.for_each_tag([](auto tag, auto& numbers) { numbers.push_back(std::same_as<decltype(tag), Red> ? 2 : 3); });
    EXPECT_EQ(family.get(Red {}), (urd::Sequence<int> { 1, 2 }));
    EXPECT_EQ(family.get(Blue {}), (urd::Sequence<int> { 3 }));

    const auto& constant = family;
    auto visited = std::size_t { 0 };
    constant.for_each_tag(
        [&](auto tag, const auto& numbers)
        {
            EXPECT_EQ(&constant.get(tag), &numbers);
            ++visited;
        });
    EXPECT_EQ(visited, 2U);
}
