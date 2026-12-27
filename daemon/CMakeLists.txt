include(CMakePushCheckState)
include(CheckFunctionExists)

set(APP_CONFIG_PATH "${CMAKE_CURRENT_BINARY_DIR}/headers/config.hpp")
set(CXX_CONFIG_PATH "${CMAKE_CURRENT_BINARY_DIR}/headers/cxx/config.hpp")

set(APP_SOURCE_FILES
    run.cpp
    src/error.cpp
    src/daemon.cpp
)

set(APP_HEADER_FILES
    src/headers/error.hpp
    src/headers/daemon.hpp
    "${APP_CONFIG_PATH}"
)

set(CXX_SOURCE_FILES
        src/cxx/alloc.cpp
)

set(CXX_HEADER_FILES
    "${CXX_CONFIG_PATH}"
)

cmake_push_check_state(RESET)
check_function_exists(aligned_alloc HAVE_ALIGNED_ALLOC)
list(APPEND CMAKE_EXTRA_INCLUDE_FILES "malloc.h")
check_function_exists(_aligned_malloc HAVE__ALIGNED_MALLOC)
if(HAVE__ALIGNED_MALLOC)
    check_function_exists(_aligned_free HAVE__ALIGNED_FREE)
    set(HAVE__ALIGNED_MALLOC ${HAVE__ALIGNED_FREE}) # Disables calling _aligned_malloc if its counterpart is missing.
endif()
check_function_exists(posix_memalign HAVE_POSIX_MEMALIGN)
cmake_pop_check_state()

configure_file(src/headers/config.hpp.in "${APP_CONFIG_PATH}")
configure_file(src/headers/cxx/config.hpp.in "${CXX_CONFIG_PATH}")

add_executable(daemon)
set_target_properties(daemon PROPERTIES
    OUTPUT_NAME reclausns
    DEBUG_POSTFIX d
    MINSIZEREL_POSTFIX s
    RELWITHDEBINFO_POSTFIX i
    RELEASE_POSTFIX ""
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN TRUE
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    MSVC_RUNTIME_CHECKS "$<$<CONFIG:Debug>:PossibleDataLoss;StackFrameErrorCheck;UninitializedVariable>"
    MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>"
    RUNTIME_OUTPUT_DIRECTORY bin
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "$<CONFIG>/bin"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "$<CONFIG>/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "$<CONFIG>/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE bin
)
target_sources(daemon PRIVATE ${APP_SOURCE_FILES} ${CXX_SOURCE_FILES}
    PRIVATE FILE_SET headers TYPE HEADERS BASE_DIRS src/headers "${CMAKE_CURRENT_BINARY_DIR}/headers" FILES ${APP_HEADER_FILES} ${CXX_HEADER_FILES}
)
target_compile_definitions(daemon PRIVATE "$<IF:$<CONFIG:Debug>,DEBUG;_DEBUG,NDEBUG>" "$<$<BOOL:${WIN32}>:UNICODE;_UNICODE>")

if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    target_compile_options(daemon PRIVATE -fno-rtti -fno-exceptions -nostdinc++)
    target_link_options(daemon PRIVATE -static-libgcc -nostdlib++ "$<$<BOOL:${WIN32}>:-municode>")
elseif(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(daemon PRIVATE /X)
    target_link_options(daemon PRIVATE /NODEFAULTLIB)
endif()
