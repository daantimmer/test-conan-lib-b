#include "conan-library-b/library.hpp"

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>
#include <stdexcept>

TEST(MultiplyTest, BasicMultiplication)
{
    nlohmann::json a = 3.0;
    nlohmann::json b = 4.0;
    EXPECT_DOUBLE_EQ(conan_library_b::multiply(a, b).get<double>(), 12.0);
}

TEST(MultiplyTest, NegativeValues)
{
    nlohmann::json a = -2.0;
    nlohmann::json b = 5.0;
    EXPECT_DOUBLE_EQ(conan_library_b::multiply(a, b).get<double>(), -10.0);
}

TEST(MultiplyTest, ZeroMultiplication)
{
    nlohmann::json a = 0.0;
    nlohmann::json b = 42.0;
    EXPECT_DOUBLE_EQ(conan_library_b::multiply(a, b).get<double>(), 0.0);
}

TEST(MultiplyTest, InvalidArguments)
{
    nlohmann::json a = "hello";
    nlohmann::json b = 4.0;
    EXPECT_THROW(conan_library_b::multiply(a, b), std::invalid_argument);
}

TEST(MultiplyAndAccumulateTest, BasicMAC)
{
    // [2, 3, 4, 5] => 2*3 + 4*5 = 6 + 20 = 26
    nlohmann::json values = nlohmann::json::array({2.0, 3.0, 4.0, 5.0});
    EXPECT_DOUBLE_EQ(conan_library_b::multiply_and_accumulate(values).get<double>(), 26.0);
}

TEST(MultiplyAndAccumulateTest, EmptyArray)
{
    nlohmann::json values = nlohmann::json::array();
    EXPECT_EQ(conan_library_b::multiply_and_accumulate(values).get<int>(), 0);
}

TEST(MultiplyAndAccumulateTest, SinglePair)
{
    nlohmann::json values = nlohmann::json::array({3.0, 7.0});
    EXPECT_DOUBLE_EQ(conan_library_b::multiply_and_accumulate(values).get<double>(), 21.0);
}

TEST(MultiplyAndAccumulateTest, InvalidArgument)
{
    nlohmann::json values = 42;
    EXPECT_THROW(conan_library_b::multiply_and_accumulate(values), std::invalid_argument);
}

TEST(MultiplyAndAccumulateTest, InvalidArrayElements)
{
    nlohmann::json values = nlohmann::json::array({"hello", 3.0});
    EXPECT_THROW(conan_library_b::multiply_and_accumulate(values), std::invalid_argument);
}
