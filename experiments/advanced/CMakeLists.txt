bts_add_cpp_executable(performance_probe 20 performance_probe.cpp Threads::Threads)
target_include_directories(performance_probe PRIVATE "${PROJECT_SOURCE_DIR}/include")
