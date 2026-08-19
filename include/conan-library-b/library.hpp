#pragma once

#include <nlohmann/json.hpp>

namespace conan_library_b
{

nlohmann::json multiply(const nlohmann::json& a, const nlohmann::json& b);

nlohmann::json multiply_and_accumulate(const nlohmann::json& values);

} // namespace conan_library_b
