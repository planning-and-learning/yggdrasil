// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#include "yggdrasil/formalism/repository_instantiations.hpp"

#include "yggdrasil/formalism/free_relations.hpp"
#include "yggdrasil/formalism/relation_repository.hpp"
#include "yggdrasil/formalism/repository_impl.hpp"

#include <array>
#include <gtest/gtest.h>
#include <ranges>

// The declarations of a repository's explicit instantiations, as the header that names it writes them, and their
// definitions, as the one source of the library that holds it writes them.
YGG_FORMALISM_REPOSITORY(extern, ygg::FreeRelationRepository, 2, 1)
YGG_FORMALISM_REPOSITORY(, ygg::FreeRelationRepository, 2, 1)

namespace
{
/// The Schema of these column types, inserted into `repository` as any record.
template<std::ranges::input_range Types>
urd::index<ygg::Schema> insert_schema(ygg::FreeRelationRepository& repository, const Types& types)
{
    auto schema = urd::data<ygg::Schema>();
    schema.column_types.assign(std::ranges::begin(types), std::ranges::end(types));
    return repository.insert(schema).first.index();
}

TEST(RepositoryInstantiations, InstantiateEveryMemberThatTouchesTheStores)
{
    auto repository = ygg::FreeRelationRepository();
    const auto relation = insert_schema(repository, std::array { ygg::type_id<bool> });
    auto row = urd::data<ygg::Row<ygg::Schema>>(relation, urd::Store<urd::sequence<ygg::Value>, urd::flat> { ygg::encode(true, ygg::type_id<bool>) });
    const auto [stored, inserted] = repository.insert(row);
    EXPECT_TRUE(inserted);
    EXPECT_EQ(repository.find(row), stored);
    EXPECT_TRUE(stored.get<bool>(0));
}

}  // namespace
