cmake_minimum_required(VERSION 3.15)

find_package(GTest REQUIRED)

add_executable(conan-library-b-tests
    test_library.cpp
)

target_link_libraries(conan-library-b-tests
    PRIVATE
        conan-library-b
        GTest::gtest
        GTest::gtest_main
)

set_target_properties(conan-library-b-tests PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

include(GoogleTest)
gtest_discover_tests(conan-library-b-tests)
