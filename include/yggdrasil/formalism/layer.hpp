// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_LAYER_HPP_
#define YGG_FORMALISM_LAYER_HPP_

#include <atomic>
#include <cstddef>

namespace ygg
{
/// The next number of a context of views (a repository layer, a relation builder): drawn once per context, process-wide,
/// never reused.
[[nodiscard]] inline std::size_t next_layer() noexcept
{
    static constinit std::atomic<std::size_t> next { 0 };
    return next.fetch_add(1, std::memory_order_relaxed);
}
}  // namespace ygg

#endif
