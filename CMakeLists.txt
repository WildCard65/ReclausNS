cmake_minimum_required(VERSION 4.0...4.5)

project(ReclausNS VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23) # C++ 26 doesn't have any new language features for the compiler.
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS FALSE)
set(CMAKE_CXX_MODULE_STD FALSE)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_BUILD_RPATH_USE_ORIGIN TRUE)

add_subdirectory(daemon)