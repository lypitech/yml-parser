#include <gtest/gtest.h>
#include "yml/Yml.h"

TEST(Coverage, MultipleAccessSameKey)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Accède plusieurs fois à la même clé
    EXPECT_EQ(yml["positive_int"].as<int>(), 42);
    EXPECT_EQ(yml["positive_int"].as<int>(), 42);
    EXPECT_EQ(yml["positive_int"].as<int>(), 42);
}

TEST(Coverage, DifferentTypes)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Teste tous les types supportés
    EXPECT_NO_THROW(yml["string_value"].as<std::string>());
    EXPECT_NO_THROW(yml["positive_int"].as<int>());

    // Conversions invalides
    EXPECT_THROW(yml["string_value"].as<int>(), yml::exception::InvalidNodeType);
    EXPECT_THROW(yml["positive_int"].as<std::string>(), yml::exception::InvalidNodeType);
}

TEST(Coverage, NestedAccess)
{
    yml::Yml yml("../../tests/yml/nested.yml");

    // Différents niveaux d'accès
    EXPECT_NO_THROW(yml["user"]);
    EXPECT_NO_THROW(yml["user"]["name"]);
    EXPECT_NO_THROW(yml["user"]["address"]);
    EXPECT_NO_THROW(yml["user"]["address"]["city"]);
}

TEST(Coverage, InvalidNestedAccess)
{
    yml::Yml yml("../../tests/yml/nested.yml");

    // Essaie d'accéder à des clés inexistantes à différents niveaux
    EXPECT_THROW(yml["nonexistent"], std::exception);
    EXPECT_THROW(yml["user"]["nonexistent"], std::exception);
    EXPECT_THROW(yml["user"]["address"]["nonexistent"], std::exception);
}

TEST(Coverage, EmptyFile)
{
    // Teste avec un fichier vide
    EXPECT_NO_THROW(yml::Yml yml("../../tests/yml/empty.yml"));
}

TEST(Coverage, CommentsIgnored)
{
    yml::Yml yml("../../tests/yml/comments.yml");

    // Les commentaires doivent être ignorés
    EXPECT_EQ(yml["value_with_comment"].as<std::string>(), "data");
    EXPECT_EQ(yml["another_value"].as<std::string>(), "test");
}

TEST(Coverage, DeepNesting)
{
    yml::Yml yml("../../tests/yml/deep_nesting.yml");

    // Teste l'accès à une valeur très imbriquée
    EXPECT_NO_THROW(
        yml["l1"]["l2"]["l3"]["l4"]["l5"]["l6"]["l7"]["l8"]["l9"]["l10"]["l11"]["l12"]["l13"]["l14"]["l15"].as<std::string>());
}

TEST(Coverage, MultipleFiles)
{
    // Charge plusieurs fichiers dans la même session
    yml::Yml yml1("../../tests/yml/basic_types.yml");
    yml::Yml yml2("../../tests/yml/nested.yml");
    yml::Yml yml3("../../tests/yml/multiple_keys.yml");

    EXPECT_EQ(yml1["positive_int"].as<int>(), 42);
    EXPECT_EQ(yml2["user"]["name"].as<std::string>(), "John");
    EXPECT_EQ(yml3["key1"].as<std::string>(), "value1");
}

TEST(Coverage, StringWithNumbers)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // String contenant des nombres
    EXPECT_EQ(yml["large_int"].as<int>(), 1000000);
}

TEST(Coverage, NegativeNumbers)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Nombres négatifs
    EXPECT_EQ(yml["negative_int"].as<int>(), -10);
    EXPECT_LT(yml["negative_int"].as<int>(), 0);
}

TEST(Coverage, ZeroValue)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Zéro
    EXPECT_EQ(yml["zero"].as<int>(), 0);
    EXPECT_GE(yml["zero"].as<int>(), 0);
    EXPECT_LE(yml["zero"].as<int>(), 0);
}

TEST(Coverage, KeysWithUnderscore)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Clés avec underscore
    EXPECT_NO_THROW(yml["string_value"]);
    EXPECT_NO_THROW(yml["positive_int"]);
    EXPECT_NO_THROW(yml["empty_string"]);
}

TEST(Coverage, MultipleDepthAccess)
{
    yml::Yml yml("../../tests/yml/nested.yml");

    // Accès à différentes profondeurs
    auto user = yml["user"];
    EXPECT_EQ(user["name"].as<std::string>(), "John");

    auto address = user["address"];
    EXPECT_EQ(address["city"].as<std::string>(), "Paris");
}

TEST(Coverage, IndentationLevels)
{
    yml::Yml yml("../../tests/yml/indentation.yml");

    // Teste différents niveaux d'indentation
    EXPECT_NO_THROW(yml["level1"]["level2"]);
    EXPECT_NO_THROW(yml["root"]["items"]);
}

TEST(Coverage, ConfigFile)
{
    yml::Yml yml("../../tests/yml/config.yml");

    // Fichier de configuration réaliste
    EXPECT_EQ(yml["application"]["name"].as<std::string>(), "MyApplication");
    EXPECT_EQ(yml["database"]["port"].as<int>(), 5432);
    EXPECT_EQ(yml["server"]["port"].as<int>(), 8080);
}
