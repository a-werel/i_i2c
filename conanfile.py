from conan import ConanFile
from conan.tools.files import copy
from conan.tools.cmake import cmake_layout, CMake
from conan.tools.build import check_min_cppstd

class packageRecipe(ConanFile):
    name = "i_i2c"
    version = "1.1.2"

    license = "Software only for internal use @ noEmbedded"
    author = "Adrian Werel, adrian.werel@noembedded.com"
    description = "Interface I2C."
    topics = ("i2c", "interface")
   
    package_type = "header-library"
    settings = "os", "compiler", "build_type", "arch"
    no_copy_source = True
    generators = "CMakeToolchain", "CMakeDeps"
    exports_sources = "CMakeLists.txt", "include/*", "test/*"

    def validate(self):
        check_min_cppstd(self, 14)
    
    def requirements(self):
        if not self.conf.get("tools.build:skip_test", default=False):
            self.test_requires("gtest/1.16.0")

    def layout(self):
        cmake_layout(self)

    def build(self):
        cmake = CMake(self)
        cmake.configure(variables={"PACKAGE_NAME" : self.name})
        cmake.build()
        if not self.conf.get("tools.build:skip_test", default=False):
            cmake.ctest(cli_args=["--test-dir test"])

    def package(self):
        copy(self, "*.h", self.source_folder, self.package_folder)

    def package_info(self): 
        self.cpp_info.bindirs = []
        self.cpp_info.libdirs = []

    def package_id(self):
        self.info.clear()