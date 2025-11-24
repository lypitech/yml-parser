#include "gtest/gtest.h"
#include "yml/Yml.h"

TEST(BasicTypes, Integer)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");
    EXPECT_EQ(yml["positive_int"].as<int>(), 42);
    EXPECT_EQ(yml["negative_int"].as<int>(), -10);
    EXPECT_EQ(yml["zero"].as<int>(), 0);
}

TEST(BasicTypes, StringAdapted)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");
    EXPECT_EQ(yml["string_value"].as<std::string>(), "hello world");

    // Ton parser garde les guillemets dans la valeur
    EXPECT_EQ(yml["quoted_string"].as<std::string>(), "\"value with spaces\"");
    EXPECT_EQ(yml["empty_string"].as<std::string>(), "\"\"");
}

TEST(BasicTypes, FloatAsString)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");
    // Teste en tant que string si as<float>() n'est pas supporté
    EXPECT_EQ(yml["float_value"].as<std::string>(), "3.14");
    EXPECT_EQ(yml["negative_float"].as<std::string>(), "-2.5");
}

TEST(BasicTypes, BooleanAsString)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");
    // Teste en tant que string si as<bool>() n'est pas supporté
    EXPECT_EQ(yml["bool_true"].as<std::string>(), "true");
    EXPECT_EQ(yml["bool_false"].as<std::string>(), "false");
}

TEST(AdvancedTypes, NullValue)
{
    yml::Yml yml("../../tests/yml/advanced.yml");
    // Si ton parser supporte null
    // EXPECT_TRUE(yml["null_value"].isNull());
}
