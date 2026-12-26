// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_FORMALISM_KEYED_INSTANTIATIONS_HPP_
#define YGG_FORMALISM_KEYED_INSTANTIATIONS_HPP_

// Explicit instantiations of a keyed repository's interning (KeyedRepository's insert and find of a builder, and of a
// view of one: keyed.hpp; rule T1 of the template rules,
// https://planning-and-learning.github.io/brokkr/template_rules.html): their definitions are in keyed_impl.hpp, which
// only the sources that instantiate a library's repositories include, so one of them instantiates them, and the
// library's other sources call these (rule T2). Interning a builder, per builder type,
//
//     YGG_FORMALISM_INTERNING(, Builder, First, Last)
//
// split over those sources as its builder types are; finding one, or interning or finding a view of one, per type a
// caller uses
// (YGG_FORMALISM_FINDING_OF, YGG_FORMALISM_VIEW_INTERNING_OF, YGG_FORMALISM_VIEW_FINDING_OF): each form instantiates the interning of every child type
// below it once more, so a library instantiates only the forms it calls (a missing one is a link error naming it).
// A library that splits a repository's interning over sources declares an entry point per builder type there
// (YGG_FORMALISM_INTERNING_ENTRIES) and defines each where its type's interning is instantiated
// (YGG_FORMALISM_INTERNING_ENTRY_DEFINITIONS): a source then compiles its own types' interning, not that of every type
// below them once more (rule T21).

#include "yggdrasil/formalism/keyed.hpp"

#include <boost/mp11.hpp>
#include <boost/preprocessor/repetition/repeat_from_to.hpp>
#include <boost/preprocessor/tuple/elem.hpp>
#include <cstddef>
#include <optional>
#include <utility>

namespace ygg::formalism::detail
{
/// The I-th type of a builder storage's types, its builder in repository Repo, and what interning it gives (the view of
/// its record through its owner, under its key).
template<typename Builder, std::size_t I>
using InternedType = boost::mp11::mp_at_c<typename Builder::Types, I>;

template<typename Repo, typename Builder, std::size_t I>
using InternedBuilder = urd::builder<InternedType<Builder, I>, Repo>;

template<typename Repo, typename Builder, std::size_t I>
using InternedView = urd::index_view<InternedType<Builder, I>, typename Repo::template Owner<InternedType<Builder, I>>, key_t<InternedType<Builder, I>>>;

/// The view of a record of T through repository Repo's owner of T, under its key.
template<typename Repo, typename T>
using OwnedView = urd::index_view<T, typename Repo::template Owner<T>, key_t<T>>;
}  // namespace ygg::formalism::detail

// NOLINTBEGIN(cppcoreguidelines-macro-usage,bugprone-macro-parentheses): the macros expand to explicit instantiations,
// declarations, which no function gives; their arguments are types and a prefix, which no parentheses may enclose. They
// expand at global scope: the functions are named from ygg (a leading :: would read as a member of the return type).
#define YGG_FORMALISM_INTERNING_AT(z, I, ARGS)                                                                                            \
    BOOST_PP_TUPLE_ELEM(3, 0, ARGS)                                                                                                       \
    template std::pair<::ygg::formalism::detail::InternedView<BOOST_PP_TUPLE_ELEM(3, 1, ARGS), BOOST_PP_TUPLE_ELEM(3, 2, ARGS), I>, bool> \
    ygg::formalism::KeyedRepository<BOOST_PP_TUPLE_ELEM(3, 1, ARGS)>::insert(                                                             \
        ::ygg::formalism::detail::InternedBuilder<BOOST_PP_TUPLE_ELEM(3, 1, ARGS), BOOST_PP_TUPLE_ELEM(3, 2, ARGS), I>&,                  \
        BOOST_PP_TUPLE_ELEM(3, 2, ARGS) &);

/// Explicit instantiations (PREFIX extern: declarations) of interning a builder (insert, the builder written into) of
/// each of builder storage Builder's types First to Last (Builder::Types) into repository Repo, with Builder's scratch
/// records and no hints: YGG_FORMALISM_INTERNING into the storage's own repository (Builder::Context),
/// YGG_FORMALISM_INTERNING_IN into one it nests, whose builders a builder of Builder::Context holds.
#define YGG_FORMALISM_INTERNING_IN(PREFIX, Repo, Builder, First, Last) BOOST_PP_REPEAT_FROM_TO(First, Last, YGG_FORMALISM_INTERNING_AT, (PREFIX, Repo, Builder))
#define YGG_FORMALISM_INTERNING(PREFIX, Builder, First, Last) YGG_FORMALISM_INTERNING_IN(PREFIX, Builder::Context, Builder, First, Last)

#define YGG_FORMALISM_INTERNING_ENTRY_AT(z, I, ARGS)                                                                                      \
    std::pair<::ygg::formalism::key_t<::ygg::formalism::detail::InternedType<BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>>, bool> interning_entry( \
        BOOST_PP_TUPLE_ELEM(2, 0, ARGS) &,                                                                                                \
        ::ygg::formalism::detail::InternedBuilder<BOOST_PP_TUPLE_ELEM(2, 0, ARGS), BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>&,                  \
        BOOST_PP_TUPLE_ELEM(2, 1, ARGS) &);

#define YGG_FORMALISM_INTERNING_ENTRY_DEFINITION_AT(z, I, ARGS)                                                                           \
    std::pair<::ygg::formalism::key_t<::ygg::formalism::detail::InternedType<BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I>>, bool> interning_entry( \
        BOOST_PP_TUPLE_ELEM(2, 0, ARGS) & repository,                                                                                     \
        ::ygg::formalism::detail::InternedBuilder<BOOST_PP_TUPLE_ELEM(2, 0, ARGS), BOOST_PP_TUPLE_ELEM(2, 1, ARGS), I> & built,           \
        BOOST_PP_TUPLE_ELEM(2, 1, ARGS) & storage)                                                                                        \
    {                                                                                                                                     \
        const auto inserted = ::ygg::formalism::detail::insert_child(repository, storage, built);                                         \
        return { urd::inserted_index(inserted.first), inserted.second };                                                                  \
    }

/// The entry points interning a builder of each of builder storage Builder's types First to Last into repository Repo
/// goes through, with Builder's scratch records and no hints (interning_impl.hpp, InternsThroughEntry): declared by
/// YGG_FORMALISM_INTERNING_ENTRIES in every source that instantiates the repository's interning (from a header of the
/// library's, before its explicit instantiations), defined by YGG_FORMALISM_INTERNING_ENTRY_DEFINITIONS once, in the
/// source that instantiates those types' interning (YGG_FORMALISM_INTERNING). A source interning a builder then compiles
/// the interning of its own types and calls its children's entry points, instead of compiling the interning of every
/// type below it once more. Plain functions, not templates: declaring one completes no type, so a source declares every
/// type's at almost no cost. The _IN forms take the repository; the others Builder::Context.
#define YGG_FORMALISM_INTERNING_ENTRIES_IN(Repo, Builder, First, Last)                      \
    namespace ygg::formalism                                                                \
    {                                                                                       \
    BOOST_PP_REPEAT_FROM_TO(First, Last, YGG_FORMALISM_INTERNING_ENTRY_AT, (Repo, Builder)) \
    }
#define YGG_FORMALISM_INTERNING_ENTRIES(Builder, First, Last) YGG_FORMALISM_INTERNING_ENTRIES_IN(Builder::Context, Builder, First, Last)
#define YGG_FORMALISM_INTERNING_ENTRY_DEFINITIONS_IN(Repo, Builder, First, Last)                       \
    namespace ygg::formalism                                                                           \
    {                                                                                                  \
    BOOST_PP_REPEAT_FROM_TO(First, Last, YGG_FORMALISM_INTERNING_ENTRY_DEFINITION_AT, (Repo, Builder)) \
    }
#define YGG_FORMALISM_INTERNING_ENTRY_DEFINITIONS(Builder, First, Last) YGG_FORMALISM_INTERNING_ENTRY_DEFINITIONS_IN(Builder::Context, Builder, First, Last)

/// The same for one type (the last argument, which may hold commas), of finding the record a builder of it writes
/// (find, the builder written into), and of interning (insert) and finding (find) a view of a builder of it.
#define YGG_FORMALISM_FINDING_OF(PREFIX, Builder, ...)                                                                                                         \
    PREFIX template std::optional<::ygg::formalism::detail::OwnedView<Builder::Context, __VA_ARGS__>> ygg::formalism::KeyedRepository<Builder::Context>::find( \
        urd::builder<__VA_ARGS__, Builder::Context>&,                                                                                                          \
        Builder&);
// Interning and finding a view of either form a child resolves to: a builder's (as that builder) and an interned record's
// (its own, checked to be this repository's).
#define YGG_FORMALISM_VIEW_INTERNING_OF(PREFIX, Builder, ...)                                                                                              \
    PREFIX template std::pair<::ygg::formalism::detail::OwnedView<Builder::Context, __VA_ARGS__>, bool>                                                    \
    ygg::formalism::KeyedRepository<Builder::Context>::insert(                                                                                             \
        const urd::borrowed_view<__VA_ARGS__, Builder::Context, urd::builder<__VA_ARGS__, Builder::Context>>&,                                             \
        Builder&);                                                                                                                                         \
    PREFIX template std::pair<::ygg::formalism::detail::OwnedView<Builder::Context, __VA_ARGS__>, bool>                                                    \
    ygg::formalism::KeyedRepository<Builder::Context>::insert(const urd::index_view<__VA_ARGS__, Builder::Context, ::ygg::formalism::key_t<__VA_ARGS__>>&, \
                                                              Builder&);
#define YGG_FORMALISM_VIEW_FINDING_OF(PREFIX, Builder, ...)                                                                                                    \
    PREFIX template std::optional<::ygg::formalism::detail::OwnedView<Builder::Context, __VA_ARGS__>> ygg::formalism::KeyedRepository<Builder::Context>::find( \
        const urd::borrowed_view<__VA_ARGS__, Builder::Context, urd::builder<__VA_ARGS__, Builder::Context>>&,                                                 \
        Builder&);                                                                                                                                             \
    PREFIX template std::optional<::ygg::formalism::detail::OwnedView<Builder::Context, __VA_ARGS__>> ygg::formalism::KeyedRepository<Builder::Context>::find( \
        const urd::index_view<__VA_ARGS__, Builder::Context, ::ygg::formalism::key_t<__VA_ARGS__>>&,                                                           \
        Builder&);
// NOLINTEND(cppcoreguidelines-macro-usage,bugprone-macro-parentheses)

#endif
