// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_COLUMNS_VIEW_HPP_
#define YGG_FORMALISM_COLUMNS_VIEW_HPP_

#include "yggdrasil/formalism/columns_data.hpp"
#include "yggdrasil/formalism/columns_view_concepts.hpp"

#include <urd/elements/view.hpp>

/// A Columns' view: its columns, labeled and typed.
template<typename V>
struct urd::view_mixin<ygg::Columns, V>
{
    [[nodiscard]] decltype(auto) values() const noexcept { return member<&record_of<V>::values>(*this); }
};

#endif
