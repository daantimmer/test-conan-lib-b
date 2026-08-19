#include "conan-library-b/library.hpp"

#include <stdexcept>

namespace conan_library_b
{

nlohmann::json multiply(const nlohmann::json& a, const nlohmann::json& b)
{
    if (!a.is_number() || !b.is_number())
    {
        throw std::invalid_argument("multiply: both arguments must be numbers");
    }
    return a.get<double>() * b.get<double>();
}

nlohmann::json multiply_and_accumulate(const nlohmann::json& values)
{
    if (!values.is_array())
    {
        throw std::invalid_argument("multiply_and_accumulate: argument must be an array");
    }
    if (values.empty())
    {
        return 0;
    }

    double result = 0.0;
    for (std::size_t i = 0; i + 1 < values.size(); i += 2)
    {
        if (!values[i].is_number() || !values[i + 1].is_number())
        {
            throw std::invalid_argument("multiply_and_accumulate: array elements must be numbers");
        }
        result += values[i].get<double>() * values[i + 1].get<double>();
    }
    return result;
}

} // namespace conan_library_b
