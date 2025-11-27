# main CMake file for LibRPA
cmake_minimum_required(VERSION 3.13)

project(mylib NONE)

option(MYLIB_BUILD_INTERNAL_DEP "Whether to build internal dependency" ON)

# C++ standard requirement
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

enable_language(CXX)

if (BUILD_SHARED_LIBS)
  add_library(mylib SHARED src/mylib.cpp)
else()
  add_library(mylib STATIC src/mylib.cpp)
endif()


if (NOT TARGET dep::dep)
  add_subdirectory(dep)
  # # Error with
  # add_subdirectory("${PATH_EXTERNAL_DEP}")
  # # add_subdirectory not given a binary directory but the given source directory
  # # ... is not a subdirectory of ...
  # # When specifying an out-of-tree source a binary directory must be explicitly
  # # specified.
  # # Error with
  # set(PATH_EXTERNAL_DEP "${CMAKE_CURRENT_SOURCE_DIR}/../dep_external")
  # add_subdirectory(${PATH_EXTERNAL_DEP} ${CMAKE_CURRENT_BINARY_DIR}/dep)
  # # CMake Error at mylib/dep/CMakeLists.txt:3 (add_library):
  # # add_library cannot create target "dep" because another target with the same
  # # name already exists.  The existing target is a shared library created in
  # # source directory "./dep_external".
  # # See documentation for policy CMP0002 for more details.
endif()

target_link_libraries(mylib PRIVATE dep::dep)
target_include_directories(mylib PRIVATE dep::dep)
