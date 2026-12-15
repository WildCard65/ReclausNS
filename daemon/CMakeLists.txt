set(SOURCE_FILES
    src/run.cpp
    src/error_state.cpp
    src/daemon.cpp
)

set(HEADER_FILES
    src/headers/error_state.hpp
    src/headers/daemon.hpp
)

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
target_sources(daemon PRIVATE ${SOURCE_FILES}
    PRIVATE FILE_SET headers TYPE HEADERS BASE_DIRS src/headers "${CMAKE_CURRENT_BINARY_DIR}/headers" FILES ${HEADER_FILES}
)
target_compile_definitions(daemon PRIVATE "$<IF:$<CONFIG:Debug>,DEBUG;_DEBUG,NDEBUG>" "$<$<BOOL:${WIN32}>:UNICODE;_UNICODE>")

if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    target_compile_options(daemon PRIVATE -fno-rtti -fno-exceptions -nostdinc++)
    target_link_options(daemon PRIVATE -static-libgcc -nostdlib++)
elseif(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(daemon PRIVATE /X)
    target_link_options(daemon PRIVATE /NODEFAULTLIB)
endif()
