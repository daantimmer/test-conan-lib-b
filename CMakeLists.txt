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
find_package(conan-library-a REQUIRED)

add_library(conan-library-b
    src/conan-library-b/library.cpp
)

add_library(conan-library-b::conan-library-b ALIAS conan-library-b)

target_include_directories(conan-library-b
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(conan-library-b
    PUBLIC
        nlohmann_json::nlohmann_json
        conan-library-a::conan-library-a
)

set_target_properties(conan-library-b PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS conan-library-b
    EXPORT conan-library-b-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT conan-library-b-targets
    FILE conan-library-b-targets.cmake
    NAMESPACE conan-library-b::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/conan-library-b
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/conan-library-b-config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/conan-library-b-config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/conan-library-b
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/conan-library-b-config-version.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/conan-library-b-config.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/conan-library-b-config-version.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/conan-library-b
)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
