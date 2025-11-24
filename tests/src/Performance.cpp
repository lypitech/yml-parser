#include <gtest/gtest.h>
#include "yml/Yml.h"

TEST(Performance, LargeFile)
{
    EXPECT_NO_THROW(yml::Yml yml("../../tests/yml/large.yml"));
}