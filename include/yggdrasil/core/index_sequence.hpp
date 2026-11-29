// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_CORE_INDEX_SEQUENCE_HPP_
#define YGG_CORE_INDEX_SEQUENCE_HPP_

#include <cstddef>
#include <memory>

namespace ygg
{

/// The numbers a factory gives the objects it makes (their identity, such as a repository's layer). Copies of a
/// sequence draw from the same numbers, so objects made by copies of one factory stay distinct. Not thread-safe.
class IndexSequence
{
    std::shared_ptr<std::size_t> m_next = std::make_shared<std::size_t>(0);

public:
    // ponytail: no overflow check, 2^64 objects are never made.
    std::size_t next() noexcept { return (*m_next)++; }
};

}  // namespace ygg

#endif
