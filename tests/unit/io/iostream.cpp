// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include <gtest/gtest.h>
#include <sstream>
#include <type_traits>
#include <yggdrasil/io/iostream.hpp>

namespace ygg::tests
{

TEST(YggdrasilTests, CommonUmbrellaHeaderCompiles) { SUCCEED(); }

TEST(YggdrasilTests, CommonIostreamIndentationTracksPerStreamScope)
{
    static_assert(!std::is_copy_constructible_v<ygg::IndentScope>);
    static_assert(!std::is_move_constructible_v<ygg::IndentScope>);

    auto out = std::ostringstream();
    auto other = std::ostringstream();

    ygg::print_indent(out) << "root";
    {
        const auto scope = ygg::IndentScope(out);
        ygg::print_indent(out) << "child";
        ygg::print_indent(other) << "other";
    }
    ygg::print_indent(out) << "root";

    EXPECT_EQ(out.str(), "root    childroot");
    EXPECT_EQ(other.str(), "other");
}

TEST(YggdrasilTests, CommonIostreamIndentationClampsNegativeLevels)
{
    auto out = std::ostringstream();

    out << ygg::indent_down;
    ygg::print_indent(out) << "text";
    out << ygg::indent_up;
    ygg::print_indent(out) << "child";

    EXPECT_EQ(out.str(), "text    child");
}

}  // namespace ygg::tests
