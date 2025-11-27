Quick example to build a project with one of its dependencies being the dependency of another using CMake.
That is, one component is included twice as dependency in the project.

## Problem

Suppose we have the following code structure:
```
.
├── dep1/
├── dep2/
│   ├── dep21/ = dep1/
│   └── dep22/
└── src/
```
Here, the main project (root) has its own source codes in `src`, and depends on two other projects, namely `dep1` and `dep2`.
`dep2` itself has two dependencies, `dep21` and `dep22`. Particularly, `dep21` is exactly `dep1`.
This situation can happen when `dep2` is developed independently from `dep1` and shipped with `dep1` bundled,
while the main project with `dep1` included previously wants to incorporate `dep2`.

## Folder structure

```
.
├── CMakeLists.txt
├── dep
│   ├── CMakeLists.txt
│   ├── utils.cpp
│   └── utils.h
├── mylib
│   ├── CMakeLists.txt
│   ├── dep
│   │   ├── CMakeLists.txt
│   │   ├── utils.cpp
│   │   └── utils.h
│   └── src
│       ├── mylib.cpp
│       └── mylib.h
├── README.md
└── src
    └── main.cpp
```

`dep` and `mylib` correspond to `dep1` and `dep2` in the problem description, respectively.

## Build

To build the main project, issue at the root
```
cmake -B build && cmake --build build
```
By default the static libraries are created. To create dynamic library, switch on `BUILD_SHARED_LIBS`
```
cmake -B build -DBUILD_SHARED_LIBS=ON && cmake --build build
```
In this case, `dep` under the root project will be compiled.
If the build is successful, you will find `myexe`, `mylib/libmylib.(a|so|dylib)` and `dep/libdep.(a|so|dylib)`
under the `build` folder.

To build independently the `mylib` library, just enter the folder `mylib` and run the same command.
