// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_DIAGNOSTICS_DECLARATIONS_HPP_
#define YGG_DIAGNOSTICS_DECLARATIONS_HPP_

#include <string>

namespace ygg::diagnostics
{

template<typename It>
class ErrorHandler;

/// Parsers read a std::string: its iterator and the error handler over it.
using StringIterator = std::string::const_iterator;
using StringErrorHandler = ErrorHandler<StringIterator>;

struct DiagnosticContext;

}  // namespace ygg::diagnostics

#endif
