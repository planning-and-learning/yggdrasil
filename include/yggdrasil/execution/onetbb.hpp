// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_EXECUTION_ONETBB_HPP_
#define YGG_EXECUTION_ONETBB_HPP_

#include "yggdrasil/execution/declarations.hpp"

#include <cstddef>
#include <oneapi/tbb/info.h>
#include <oneapi/tbb/task_arena.h>
#include <stdexcept>
#include <string>

namespace ygg
{

struct ExecutionContext
{
    explicit ExecutionContext(std::size_t num_threads) : m_arena()
    {
        if (num_threads == 0)
        {
            throw std::invalid_argument("num_threads must be at least 1.");
        }

        const auto available_threads = get_max_num_threads();

        if (num_threads > available_threads)
        {
            throw std::invalid_argument("Requested " + std::to_string(num_threads) + " threads, but only " + std::to_string(available_threads)
                                        + " are available by default.");
        }

        m_arena.initialize(static_cast<int>(num_threads));
    }

    static std::shared_ptr<ExecutionContext> create(std::size_t num_threads) { return std::make_shared<ExecutionContext>(num_threads); }

    static std::size_t get_max_num_threads() noexcept { return static_cast<std::size_t>(oneapi::tbb::info::default_concurrency()); }

    [[nodiscard]] std::size_t get_num_threads() const noexcept { return static_cast<std::size_t>(m_arena.max_concurrency()); }

    oneapi::tbb::task_arena& arena() noexcept { return m_arena; }

    [[nodiscard]] const oneapi::tbb::task_arena& arena() const noexcept { return m_arena; }

private:
    oneapi::tbb::task_arena m_arena;
};

}  // namespace ygg

#endif
