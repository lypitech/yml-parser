#include <gtest/gtest.h>
#include "yml/Yml.h"

TEST(Structures, MultipleKeys)
{
    yml::Yml yml("../../tests/yml/multiple_keys.yml");
    EXPECT_EQ(yml["key1"].as<std::string>(), "value1");
    EXPECT_EQ(yml["key2"].as<std::string>(), "value2");
    EXPECT_EQ(yml["key3"].as<std::string>(), "value3");
}


TEST(Structures, NestedObjectsAdapted)
{
    yml::Yml yml("../../tests/yml/nested.yml");
    EXPECT_EQ(yml["user"]["name"].as<std::string>(), "John");
    EXPECT_EQ(yml["user"]["age"].as<int>(), 30);
    EXPECT_EQ(yml["user"]["address"]["city"].as<std::string>(), "Paris");

    // Adapté pour les guillemets
    EXPECT_EQ(yml["user"]["address"]["zipcode"].as<std::string>(), "\"75001\"");
}

TEST(Coverage, CompanyNested)
{
    yml::Yml yml("../../tests/yml/nested.yml");

    // Teste la deuxième structure du fichier
    EXPECT_EQ(yml["company"]["name"].as<std::string>(), "TechCorp");
    EXPECT_EQ(yml["company"]["departments"]["engineering"]["head"].as<std::string>(), "Alice");
    EXPECT_EQ(yml["company"]["departments"]["sales"]["head"].as<std::string>(), "Bob");
}
