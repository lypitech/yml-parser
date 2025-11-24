#include "gtest/gtest.h"
#include "yml/Yml.h"

TEST(ErrorHandling, InvalidTypeConversion)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");
    EXPECT_THROW(
        yml["string_value"].as<int>(),
        yml::exception::InvalidNodeType);
}

TEST(ErrorHandling, AccessNonExistentKey)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");
    EXPECT_THROW(
        yml["non_existent_key"].as<std::string>(),
        std::exception);
}

// Certains fichiers causent des crash
TEST(ErrorHandling, InvalidYaml)
{
    EXPECT_THROW(
        yml::Yml yml("../../tests/yml/invalid.yml"),
        std::exception);
}
