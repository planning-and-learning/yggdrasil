// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGGDRASIL_FORMATTING_WITHOUT_FORMAT_SPEC_HPP_
#define YGGDRASIL_FORMATTING_WITHOUT_FORMAT_SPEC_HPP_

#include <fmt/base.h>

namespace ygg
{

/// The parse of a formatter whose type takes no format spec: a base of its fmt::formatter, declared beside the type,
/// whose format a library defines in a source file.
struct without_format_spec
{
    constexpr fmt::format_parse_context::iterator parse(fmt::format_parse_context& context) const { return context.begin(); }
};

}  // namespace ygg

#endif
