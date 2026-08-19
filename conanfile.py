from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout, CMakeDeps
import os


class ConanLibraryBConan(ConanFile):
    name = "conan-library-b"
    license = "MIT"
    description = "A simple library with multiply and multiply_and_accumulate functions"
    topics = ("json", "math")

    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False], "fPIC": [True, False]}
    default_options = {"shared": False, "fPIC": True}

    exports_sources = "CMakeLists.txt", "src/*", "include/*", "cmake/*"

    def set_version(self):
        tag = os.environ.get("CONAN_VERSION")
        if tag:
            self.version = tag.lstrip("v")
        else:
            self.version = "0.1.0"

    def requirements(self):
        self.requires("nlohmann_json/3.11.3")
        self.requires("conan-library-a/0.1.0")

    def build_requirements(self):
        if not self.conf.get("tools.build:skip_test", default=False):
            self.test_requires("gtest/1.14.0")

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def layout(self):
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.variables["BUILD_TESTING"] = not self.conf.get(
            "tools.build:skip_test", default=False
        )
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        if not self.conf.get("tools.build:skip_test", default=False):
            cmake.test()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["conan-library-b"]
        self.cpp_info.set_property("cmake_find_mode", "both")
        self.cpp_info.set_property("cmake_file_name", "conan-library-b")
        self.cpp_info.set_property("cmake_target_name", "conan-library-b::conan-library-b")
