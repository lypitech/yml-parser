#include <gtest/gtest.h>
#include "yml/Yml.h"

TEST(Limits, VeryLongKey)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Teste l'accès avec une clé très longue (qui n'existe pas)
    EXPECT_THROW(
        yml["this_is_a_very_long_key_name_that_does_not_exist_in_the_file"].as<std::string>(),
        std::exception);
}

TEST(Limits, AccessAfterException)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Après une exception, le parser doit toujours fonctionner
    try
    {
        yml["nonexistent"].as<std::string>();
    }
    catch (...)
    {
        // Ignore l'exception
    }

    // Doit toujours fonctionner
    EXPECT_EQ(yml["positive_int"].as<int>(), 42);
}

TEST(Limits, MultipleExceptions)
{
    yml::Yml yml("../../tests/yml/basic_types.yml");

    // Génère plusieurs exceptions
    for (int i = 0; i < 10; i++)
    {
        EXPECT_THROW(yml["nonexistent"].as<std::string>(), std::exception);
    }

    // Le parser doit toujours fonctionner
    EXPECT_EQ(yml["positive_int"].as<int>(), 42);
}
