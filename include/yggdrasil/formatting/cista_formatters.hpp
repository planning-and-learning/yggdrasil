// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMATTING_CISTA_FORMATTERS_HPP_
#define YGG_FORMATTING_CISTA_FORMATTERS_HPP_

#include "yggdrasil/core/config.hpp"
#include "yggdrasil/formatting/formatter.hpp"

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <string_view>
#include <type_traits>
#include <urd/elements/flat_containers.hpp>
#include <variant>

#if YGG_ENABLE_FMT_FORMATTERS
namespace fmt
{

// cista defines this exact specialization itself when CISTA_FMT is set
// (cista/containers/string.h), e.g. when linking the cista::cista target.
#if !defined(CISTA_FMT)
template<typename Ptr, typename Char>
struct range_format_kind<::cista::basic_string<Ptr>, Char, void> : std::false_type
{
};
#endif

template<typename Ptr>
struct formatter<::cista::basic_string<Ptr>, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const ::cista::basic_string<Ptr>& value, FormatContext& ctx) const
    { return fmt::format_to(ctx.out(), "{}", std::string_view(value.data(), value.size())); }
};

template<typename T>
struct formatter<urd::flat_optional<T>, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const urd::flat_optional<T>& value, FormatContext& ctx) const
    {
        if (value.has_value())
            return fmt::format_to(ctx.out(), "{}", value.value());
        return fmt::format_to(ctx.out(), "<nullopt>");
    }
};

template<typename T, typename... Ts>
struct formatter<urd::flat_variant<T, Ts...>, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const urd::flat_variant<T, Ts...>& value, FormatContext& ctx) const
    {
        if (!value.valid())
            return fmt::format_to(ctx.out(), "<invalid>");

        return std::visit([&](auto&& arg) { return fmt::format_to(ctx.out(), "{}", arg); }, value);
    }
};

// Variants read through a context (urd::resolve) print as the stored ones: the alternative held.
template<typename... Ts>
struct formatter<std::variant<Ts...>, char>
{
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    template<typename FormatContext>
    auto format(const std::variant<Ts...>& value, FormatContext& ctx) const
    {
        return std::visit([&](const auto& arg) { return fmt::format_to(ctx.out(), "{}", arg); }, value);
    }
};

}  // namespace fmt
#endif

#endif
