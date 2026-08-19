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

    exports_sources = "CMakeLists.txt", "src/*", "include/*"

    def set_version(self):
        version = os.environ.get("CONAN_PACKAGE_VERSION") or os.environ.get("CONAN_VERSION")
        if version:
            self.version = version.lstrip("v")
        else:
            self.version = "0.1.0"

    def requirements(self):
        self.requires("nlohmann_json/3.11.3")
        self.requires("test-conan-lib-a/0.1.0")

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
