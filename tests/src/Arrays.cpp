#include <gtest/gtest.h>
#include "yml/Yml.h"

// Les listes YAML ne semblent pas être supportées --> TEST FAILED
TEST(Arrays, SimpleList)
{
    yml::Yml yml("../../tests/yml/arrays.yml");
    // yml.dump();
    auto list = yml["simple_list"];
    // list.dump();
    std::cout << "First item: " << list[0].as() << std::endl;
    EXPECT_EQ(list[0].as(), "item3");
}

TEST(Arrays, ListOfIntegers)
{
    yml::Yml yml("../../tests/yml/arrays.yml");
    auto numbers = yml["numbers"];
    EXPECT_EQ(numbers[0].as<int>(), 1);
}

TEST(Arrays, DISABLED_NestedArrays)
{
    yml::Yml yml("../../tests/yml/arrays.yml");
    auto matrix = yml["matrix"];
    EXPECT_EQ(matrix[0][0].as<int>(), 1);
}

TEST(Arrays, ArrayOfObjects)
{
    yml::Yml yml("../../tests/yml/arrays.yml");
    auto users = yml["users"];
    EXPECT_EQ(users[0]["name"].as<std::string>(), "Alice");
}
