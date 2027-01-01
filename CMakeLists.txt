cmake_minimum_required(VERSION 4.0...4.5)

project(ReclausNS VERSION 0.0.1 LANGUAGES CXX)

include(FetchContent)

option(RECLAUSNS_USE_SYSTEM_MIMALLOC "Do not download and compile mimalloc separately." OFF)

set(MIMALLOC_TAG b6d7aea7fb5715860553ed358d8beccab6de7902)
set(MIMALLOC_VERSION 3.7.3)
set(MIMALLOC_FETCH_CONTENT_ARGS OVERRIDE_FIND_PACKAGE)
if (RECLAUSNS_USE_SYSTEM_MIMALLOC)
    set(MIMALLOC_FETCH_CONTENT_ARGS FIND_PACKAGE_ARGS CONFIG REQUIRED VERSION 3.7.0-3.7.3)
endif()

set(CMAKE_CXX_STANDARD 23) # C++ 26 doesn't have any new language features for the compiler.
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS FALSE)
set(CMAKE_CXX_MODULE_STD FALSE)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_BUILD_RPATH_USE_ORIGIN TRUE)

if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    add_compile_options(-fno-rtti -fno-exceptions)
endif()

# Mimalloc options
set(MI_SECURE FULL)
set(MI_SECURE_ENV ON)
set(MI_OVERRIDE_CXX OFF)
set(MI_USE_CXX ON)
set(MI_ENV_PREFIX RNS)
set(MI_BUILD_SHARED OFF)
set(MI_BUILD_OBJECT OFF)
set(MI_BUILD_TESTS OFF)

FetchContent_Declare(mimalloc
    GIT_REPOSITORY "https://github.com/microsoft/mimalloc.git"
    GIT_TAG ${MIMALLOC_TAG}
    GIT_PROGRESS TRUE
    GIT_REMOTE_UPDATE_STRATEGY REBASE_CHECKOUT
    ${MIMALLOC_FETCH_CONTENT_ARGS}
)
FetchContent_MakeAvailable(mimalloc)

if(NOT TARGET mimalloc-static)
    message(FATAL_ERROR "Missing static library version of mimalloc")
endif()

add_subdirectory(daemon)
