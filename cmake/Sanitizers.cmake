
set(
    BTS_SANITIZER
    "none"
    CACHE STRING
    "Runtime instrumentation: none, address-undefined, or thread"
)

set_property(
    CACHE BTS_SANITIZER
    PROPERTY STRINGS
        none
        address-undefined
        thread
)

add_library(bts_sanitizers INTERFACE)

if(BTS_SANITIZER STREQUAL "none")
    return()
endif()

if(NOT CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang)$")
    message(FATAL_ERROR
        "The selected compiler is not supported by the sanitizer configuration."
    )
endif()

target_compile_options(
    bts_sanitizers
    INTERFACE
        -O1
        -g
        -fno-omit-frame-pointer
)

if(BTS_SANITIZER STREQUAL "address-undefined")

    target_compile_options(
        bts_sanitizers
        INTERFACE
            -fsanitize=address,undefined
            -fno-sanitize-recover=all
    )

    target_link_options(
        bts_sanitizers
        INTERFACE
            -fsanitize=address,undefined
    )

elseif(BTS_SANITIZER STREQUAL "thread")

    target_compile_options(
        bts_sanitizers
        INTERFACE
            -fsanitize=thread
    )

    target_link_options(
        bts_sanitizers
        INTERFACE
            -fsanitize=thread
    )

else()

    message(FATAL_ERROR
        "Unknown sanitizer configuration: ${BTS_SANITIZER}"
    )

endif()

message(STATUS "Runtime instrumentation: ${BTS_SANITIZER}")
