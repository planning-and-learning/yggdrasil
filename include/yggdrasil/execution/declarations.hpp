// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_EXECUTION_DECLARATIONS_HPP_
#define YGG_EXECUTION_DECLARATIONS_HPP_

#include <memory>

namespace ygg
{

struct ExecutionContext;
using ExecutionContextPtr = std::shared_ptr<ExecutionContext>;

}  // namespace ygg

#endif
