// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_TESTS_FORMALISM_SYMBOL_CONTEXT_NAMES_HPP_
#define YGG_TESTS_FORMALISM_SYMBOL_CONTEXT_NAMES_HPP_

// The repository the symbol-context test instantiates with YGG_FORMALISM_SYMBOL_CONTEXT, declared in a header as a
// library declares its repositories: explicit instantiations are written for other sources to link to, so the types
// they name have external linkage (of internal linkage, every member a source does not call is defined but unused).

#include "yggdrasil/formalism/symbol_context.hpp"

#include <boost/mp11.hpp>
#include <cstddef>
#include <type_traits>
#include <urd/elements/flat_containers.hpp>
#include <urd/elements/view.hpp>

namespace ygg::tests::symbol_context
{
struct Name
{
    using storage = urd::interned;
};
}  // namespace ygg::tests::symbol_context

template<>
struct urd::data<ygg::tests::symbol_context::Name>
{
    urd::key<ygg::tests::symbol_context::Name> index;
    int value = 0;

    data() = default;

    explicit data(int value_) : index(), value(value_) {}

    static constexpr bool copyable() noexcept
    {
        static_assert(std::is_trivially_copyable_v<data>, "a copyable record is trivially copyable");
        return true;
    }

    static constexpr auto fields() noexcept { return urd::Fields<urd::field<"value", &data::value>> {}; }

    static constexpr auto cista_members() noexcept { return urd::cista_members_of<data>(); }

    [[nodiscard]] urd::key<ygg::tests::symbol_context::Name> key() const noexcept { return urd::key<ygg::tests::symbol_context::Name>(index); }
};

template<typename V>
struct urd::view_mixin<ygg::tests::symbol_context::Name, V>
{
private:
    [[nodiscard]] const V& self() const noexcept { return static_cast<const V&>(*this); }

public:
    [[nodiscard]] decltype(auto) value() const { return self().template member<&urd::record_of<V>::value>(); }
};

namespace ygg::tests::symbol_context
{
class Names : public ygg::formalism::SymbolContext<Names, boost::mp11::mp_list<Name>>
{
    using Base = ygg::formalism::SymbolContext<Names, boost::mp11::mp_list<Name>>;

public:
    Names() = default;

    explicit Names(const Names* parent) : Base(parent) {}

    [[nodiscard]] std::size_t layer() const noexcept { return 0; }
};
}  // namespace ygg::tests::symbol_context

#endif
