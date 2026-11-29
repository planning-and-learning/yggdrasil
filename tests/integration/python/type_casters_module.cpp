// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

// Only nanobind's module macro, which clang-tidy does not check (peachycheck.yml).
#include "type_casters.hpp"

NB_MODULE(yggdrasil_type_casters_test, m) { bind_type_casters_test(m); }
