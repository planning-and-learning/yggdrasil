// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_BUILT_INSERT_INSTANTIATIONS_HPP_
#define YGG_FORMALISM_BUILT_INSERT_INSTANTIATIONS_HPP_

// Explicit instantiations of interning a builder (KeyedRepository::insert(builder, storage), rule T1 of the template
// rules, https://planning-and-learning.github.io/brokkr/template_rules.html): interning a builder instantiates the
// interning of every child type it can hold, at any depth, so one source of a library instantiates it per builder type,
//
//     YGG_FORMALISM_BUILT_INSERTS(, Builder, First, Last)
//
// split over its sources as its builder types are, and the sources that intern builders declare them extern (an opt-in
// list, rule T3): YGG_FORMALISM_BUILT_INSERTS(extern, Builder, First, Last).

#include "yggdrasil/formalism/interning.hpp"
#include "yggdrasil/formalism/keyed.hpp"

#include <boost/mp11.hpp>
#include <boost/preprocessor/repetition/repeat_from_to.hpp>
#include <boost/preprocessor/tuple/elem.hpp>
#include <utility>

namespace ygg::formalism::detail
{
/// The I-th type of a builder storage's types.
template<typename Builder, std::size_t I>
using BuiltInsertType = boost::mp11::mp_at_c<typename Builder::Types, I>;
}  // namespace ygg::formalism::detail

// NOLINTBEGIN(cppcoreguidelines-macro-usage,bugprone-macro-parentheses): the macro expands to explicit instantiations,
// declarations, which no function gives; its arguments are types and a prefix, which no parentheses may enclose. It
// expands at global scope: the function is named from ygg (a leading :: would read as a member of the return type).
#define YGG_FORMALISM_BUILT_INSERT_AT(z, I, ARGS)                                                                                              \
    BOOST_PP_TUPLE_ELEM(2, 0, ARGS)                                                                                                            \
    template std::pair<urd::index_view<::ygg::formalism::detail::BuiltInsertType<BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>,                          \
                                       BOOST_PP_TUPLE_ELEM(2, 1, ARGS)::Context::Owner<                                                        \
                                           ::ygg::formalism::detail::BuiltInsertType<BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>>,                     \
                                       ::ygg::formalism::key_t<::ygg::formalism::detail::BuiltInsertType<BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>>>, \
                       bool>                                                                                                                   \
    ygg::formalism::KeyedRepository<BOOST_PP_TUPLE_ELEM(2, 1, ARGS)::Context>::insert<                                                         \
        urd::builder<::ygg::formalism::detail::BuiltInsertType<BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>, BOOST_PP_TUPLE_ELEM(2, 1, ARGS)::Context>,  \
        BOOST_PP_TUPLE_ELEM(2, 1, ARGS)>(                                                                                                      \
        urd::builder<::ygg::formalism::detail::BuiltInsertType<BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>, BOOST_PP_TUPLE_ELEM(2, 1, ARGS)::Context>&, \
        BOOST_PP_TUPLE_ELEM(2, 1, ARGS)&);

/// Explicit instantiations (PREFIX extern: declarations) of interning a builder of each of builder storage Builder's
/// types First to Last (Builder::Types) into its context (Builder::Context), with Builder's scratch records and no hints.
#define YGG_FORMALISM_BUILT_INSERTS(PREFIX, Builder, First, Last) \
    BOOST_PP_REPEAT_FROM_TO(First, Last, YGG_FORMALISM_BUILT_INSERT_AT, (PREFIX, Builder))
// NOLINTEND(cppcoreguidelines-macro-usage,bugprone-macro-parentheses)

#endif
