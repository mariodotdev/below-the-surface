
cmake_minimum_required(VERSION 3.25)

project(
    BelowTheSurface
    LANGUAGES CXX
)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR
        "Below the Surface currently targets Linux."
    )
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(
    CMAKE_RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/bin"
)

option(
    BTS_BUILD_UNSAFE_EXAMPLES
    "Build educational examples with intentional undefined behavior"
    OFF
)

set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)

include(CTest)
include(cmake/Sanitizers.cmake)
include(cmake/ProjectTargets.cmake)

add_subdirectory(learning/cpp)
add_subdirectory(experiments/01-timing)


# Groups I, K and M: active sources only.
add_subdirectory(learning/linux)
add_subdirectory(experiments/advanced)
add_subdirectory(projects)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
