bts_add_cpp_executable(linux_lab 20 linux_lab.cpp Threads::Threads)
target_include_directories(linux_lab PRIVATE "${PROJECT_SOURCE_DIR}/include")
