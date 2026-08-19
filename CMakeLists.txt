cmake_minimum_required(VERSION 3.15)

project(conan-library-b
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build tests" OFF)

find_package(nlohmann_json REQUIRED)
find_package(test-conan-lib-a REQUIRED)

add_library(conan-library-b
    src/conan-library-b/library.cpp
)

target_include_directories(conan-library-b
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(conan-library-b
    PUBLIC
        nlohmann_json::nlohmann_json
        test-conan-lib-a::test-conan-lib-a
)

set_target_properties(conan-library-b PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

include(GNUInstallDirs)

install(TARGETS conan-library-b
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
