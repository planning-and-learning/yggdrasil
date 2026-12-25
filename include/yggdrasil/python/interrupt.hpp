// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_PYTHON_INTERRUPT_HPP_
#define YGG_PYTHON_INTERRUPT_HPP_

#include "yggdrasil/execution/interrupt.hpp"

#include <nanobind/nanobind.h>

namespace ygg
{

/// Lets Ctrl-C end the computations that check for an interrupt, with KeyboardInterrupt: for a library's module to call.
inline void interrupt_on_python_signals()
{
    set_interrupt_check(
        []
        {
            const auto gil = nanobind::gil_scoped_acquire();
            if (PyErr_CheckSignals() != 0)
                throw nanobind::python_error();
        });
}

}  // namespace ygg

#endif
