// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_BUILDER_DECL_HPP_
#define YGG_FORMALISM_BUILDER_DECL_HPP_

// A builder storage declared, and the list of its builder types: what a declarations header names a library's storage
// with (an alias of BasicBuilderStorage over a class deriving from Builders) without its pools (builder.hpp).

namespace ygg::formalism
{

/// The builder types of a storage, as a list: a library derives a class of its own from one (NamesList), so that the
/// names of everything that takes its storage spell that class's name instead of every one of its types.
template<typename... Ts>
struct Builders
{
    using List = Builders;
};

/// One pool of reusable builders per type, and one of reusable records per type that has one (builder.hpp).
template<typename C, typename Types>
class BasicBuilderStorage;

}  // namespace ygg::formalism

#endif
