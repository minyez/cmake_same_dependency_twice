cmake_minimum_required(VERSION 3.13)

project(dep NONE)

# C++ standard requirement
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
enable_language(CXX)

if (BUILD_SHARED_LIBS)
  add_library(dep SHARED utils.cpp)
else()
  add_library(dep STATIC utils.cpp)
endif()

target_include_directories(dep PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
add_library(dep::dep ALIAS dep)
