cmake_minimum_required(VERSION 3.13)

project(myexe NONE)

# C++ standard requirement
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
enable_language(CXX)
set(MYLIB_BUILD_INTERNAL_DEP OFF CACHE BOOL "" FORCE)

add_subdirectory(dep)
add_subdirectory(mylib)

add_executable(myexe src/main.cpp)
target_link_libraries(myexe PRIVATE mylib dep)
target_include_directories(myexe PRIVATE mylib/src)
