// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMATTING_FORMATTER_HPP_
#define YGG_FORMATTING_FORMATTER_HPP_

#include "yggdrasil/core/config.hpp"
#include "yggdrasil/core/unsigned_integer.hpp"

#include <concepts>
#include <fmt/format.h>
#include <memory>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>
#include <variant>
#include <vector>

namespace ygg
{

template<typename T>
std::string to_string(const T& element)
{ return fmt::format("{}", element); }

}  // namespace ygg

#if YGG_ENABLE_FMT_FORMATTERS
#include <urd/format.hpp>  // urd's own types: an index, a bitset span

namespace fmt
{

template<typename T>
struct formatter<std::optional<T>, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const std::optional<T>& value, FormatContext& ctx) const
    {
        if (value.has_value())
            return fmt::format_to(ctx.out(), "{}", value.value());
        return fmt::format_to(ctx.out(), "<nullopt>");
    }
};

template<typename T>
struct formatter<std::shared_ptr<T>, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const std::shared_ptr<T>& value, FormatContext& ctx) const
    {
        if (value)
            return fmt::format_to(ctx.out(), "{}", *value);
        return fmt::format_to(ctx.out(), "<nullptr>");
    }
};

template<typename T, typename Deleter>
struct formatter<std::unique_ptr<T, Deleter>, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const std::unique_ptr<T, Deleter>& value, FormatContext& ctx) const
    {
        if (value)
            return fmt::format_to(ctx.out(), "{}", *value);
        return fmt::format_to(ctx.out(), "<nullptr>");
    }
};

/// An enum that names its values (to_string, found by its namespace): its name.
template<typename E>
    requires std::is_enum_v<E> && requires(E value) { std::string_view(to_string(value)); }
struct formatter<E, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    auto format(E value, format_context& ctx) const { return fmt::format_to(ctx.out(), "{}", std::string_view(to_string(value))); }
};

/// An unsigned integer of its own type (ygg::UnsignedInteger): its value.
template<typename T>
    requires std::derived_from<T, ygg::UnsignedInteger<T>>
struct formatter<T, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    auto format(const T& value, format_context& ctx) const { return fmt::format_to(ctx.out(), "{}", value.value); }
};

template<>
struct formatter<std::monostate, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const std::monostate&, FormatContext& ctx) const
    { return fmt::format_to(ctx.out(), "monostate"); }
};

}  // namespace fmt
#endif

namespace ygg
{

template<std::ranges::input_range Range>
urd::Store<urd::sequence<std::string>> to_strings(Range&& range)
{
    auto result = urd::Store<urd::sequence<std::string>> {};
    if constexpr (std::ranges::sized_range<Range>)
        result.reserve(std::ranges::size(range));
    for (const auto& element : std::forward<Range>(range))
        result.push_back(to_string(element));
    return result;
}

}  // namespace ygg

#endif
