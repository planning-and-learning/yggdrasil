// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include <gtest/gtest.h>
#include <stdexcept>
#include <thread>
#include <yggdrasil/execution/interrupt.hpp>

namespace ygg::tests
{

TEST(YggdrasilExecution, InterruptCheckIsCalledOncePerInterval)
{
    static auto calls = 0;
    calls = 0;
    check_interrupt();  // none set
    set_interrupt_check(
        []
        {
            ++calls;
            throw std::runtime_error("interrupted");
        });
    EXPECT_THROW(check_interrupt(), std::runtime_error);
    EXPECT_NO_THROW(check_interrupt());
    std::this_thread::sleep_for(interrupt_interval);
    EXPECT_THROW(check_interrupt(), std::runtime_error);
    set_interrupt_check(nullptr);
    std::this_thread::sleep_for(interrupt_interval);
    EXPECT_NO_THROW(check_interrupt());
    EXPECT_EQ(calls, 2);
}

}  // namespace ygg::tests
