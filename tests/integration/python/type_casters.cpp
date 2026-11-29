// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "type_casters.hpp"

#include "yggdrasil/core/config.hpp"

#include <nanobind/nanobind.h>
#include <span>
#include <urd/python/flat.hpp>
#include <urd/python/maps/flat_map.hpp>
#include <urd/python/maps/index_map.hpp>
#include <urd/python/maps/ordered_map.hpp>
#include <urd/python/maps/parallel_hash_map.hpp>
#include <urd/python/maps/unordered_flat_map.hpp>
#include <urd/python/ranges.hpp>
#include <urd/python/sequences/segmented.hpp>
#include <urd/python/sequences/sequence.hpp>
#include <urd/python/values/dense_set.hpp>
#include <urd/python/values/flat_set.hpp>
#include <urd/python/values/indexed.hpp>
#include <urd/python/values/parallel_hash_set.hpp>
#include <urd/python/values/sparse_set.hpp>
#include <urd/python/values/unordered_flat_set.hpp>
#include <yggdrasil/python/type_casters/closed_interval.hpp>

void bind_type_casters_test(nanobind::module_& m)
{
    using Interval = ygg::ClosedInterval<ygg::float_t>;

    m.def("empty_interval", [] { return Interval {}; });
    m.def("singleton_interval", [] { return Interval { 2.5, 2.5 }; });
    m.def("bounded_interval", [] { return Interval { 1.25, 3.5 }; });
    m.def("roundtrip_interval", [](Interval interval) { return interval; });
}
