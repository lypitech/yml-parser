#include <gtest/gtest.h>
#include "yml/Yml.h"

// Multilignes non supportées
TEST(EdgeCases, MultilineStrings)
{
    yml::Yml yml("../../tests/yml/multiline.yml");
    std::string expected = "This is a\nmultiline\nstring";
    EXPECT_EQ(yml["multiline"].as<std::string>(), expected);
}

TEST(EdgeCases, SpecialCharacters)
{
    yml::Yml yml("../../tests/yml/special_chars.yml");
    EXPECT_EQ(yml["colon_value"].as<std::string>(), "value:with:colons");
}
