
add_library(bts_warnings INTERFACE)

target_compile_options(
    bts_warnings
    INTERFACE
        "$<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Wconversion;-Wshadow>"
)

function(bts_add_cpp_executable target standard source)

    add_executable(
        ${target}
        "${source}"
    )

    set_target_properties(
        ${target}
        PROPERTIES
            CXX_STANDARD ${standard}
            CXX_STANDARD_REQUIRED ON
            CXX_EXTENSIONS OFF
    )

    target_link_libraries(
        ${target}
        PRIVATE
            bts_warnings
            bts_sanitizers
            ${ARGN}
    )

endfunction()
