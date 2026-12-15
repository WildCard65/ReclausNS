set(DAEMON_SOURCES
        src/reclausens.cpp
)

set(COMPILE_OPTIONS)
set(LINK_OPTIONS)

if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    list(APPEND COMPILE_OPTIONS -nostdinc++)
    list(APPEND LINK_OPTIONS -static-libgcc -nostdlib++)
elseif(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
endif()

add_executable(reclausns-daemon ${DAEMON_SOURCES})
target_compile_options(reclausns-daemon PRIVATE ${COMPILE_OPTIONS})
target_link_options(reclausns-daemon PRIVATE ${LINK_OPTIONS})
set_target_properties(reclausns-daemon PROPERTIES
    OUTPUT_NAME reclausns)