// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

// Only nanobind's module macro, which clang-tidy does not check (peachycheck.yml).
#include "diagnostics.hpp"

NB_MODULE(yggdrasil_diagnostics_test, m) { bind_diagnostics_test(m); }
