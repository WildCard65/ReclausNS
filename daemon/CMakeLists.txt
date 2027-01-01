set(APP_CONFIG_PATH "${CMAKE_CURRENT_BINARY_DIR}/headers/config.hpp")
set(CXX_CONFIG_PATH "${CMAKE_CURRENT_BINARY_DIR}/headers/cxx/config.hpp")

set(APP_SOURCE_FILES
    src/error.cpp
    src/daemon.cpp
    run.cpp
)

set(APP_HEADER_FILES
    "${APP_CONFIG_PATH}"
    src/headers/error.hpp
        src/headers/daemon.hpp
)

set(CXX_SOURCE_FILES
    src/cxx/op_new.cpp
)

set(CXX_HEADER_FILES
    "${CXX_CONFIG_PATH}"
    src/headers/cxx/string_literal.hpp
)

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
target_link_libraries(daemon PRIVATE mimalloc-static)

if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    target_compile_options(daemon PRIVATE -fno-rtti)
endif()
