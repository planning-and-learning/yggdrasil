// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_EXECUTION_INTERRUPT_HPP_
#define YGG_EXECUTION_INTERRUPT_HPP_

#include <atomic>
#include <chrono>

namespace ygg
{

namespace detail
{
/// Exported, or a Python module, whose symbols are hidden, would set its own copy and not the one a library reads.
// NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables): the program sets it, once for all its libraries.
[[gnu::visibility("default")]] inline std::atomic<void (*)()> interrupt_check = nullptr;
}

/// Sets the function through which the running program interrupts a long computation (none by default). It is called on
/// the thread the computation was called from, at most every interrupt_interval; an exception it throws ends it.
inline void set_interrupt_check(void (*check)()) { detail::interrupt_check = check; }

inline constexpr auto interrupt_interval = std::chrono::milliseconds(100);

/// Calls the function set, unless this thread did within the last interrupt_interval.
inline void check_interrupt()
{
    const auto check = detail::interrupt_check.load(std::memory_order_relaxed);
    if (!check)
        return;
    thread_local auto next = std::chrono::steady_clock::time_point {};
    const auto now = std::chrono::steady_clock::now();
    if (now < next)
        return;
    next = now + interrupt_interval;
    check();
}

}  // namespace ygg

#endif
