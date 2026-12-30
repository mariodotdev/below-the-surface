
# ============================================================
# Group A - C++ Fundamentals
# ============================================================

# Lesson 01 uses the original timing experiment target.

bts_add_cpp_executable(
    cpp_02_program_execution
    20
    02-program-execution/main.cpp
)

bts_add_cpp_executable(
    cpp_03_memory_representation
    20
    03-memory-representation/main.cpp
)

bts_add_cpp_executable(
    cpp_04_pointers_references
    20
    04-pointers-references/main.cpp
)

bts_add_cpp_executable(
    cpp_05_arrays_memory_layout
    20
    05-arrays-memory-layout/main.cpp
)

bts_add_cpp_executable(
    cpp_06_object_lifetime_raii
    20
    06-object-lifetime-raii/main.cpp
)

bts_add_cpp_executable(
    cpp_07_unique_ownership
    20
    07-ownership-smart-pointers/main.cpp
)

bts_add_cpp_executable(
    cpp_07_shared_ownership
    20
    07-ownership-smart-pointers/shared.cpp
)

# ============================================================
# Group B - Concurrency and Time
# ============================================================

bts_add_cpp_executable(
    cpp_08_clocks_chrono
    20
    08-clocks-chrono/main.cpp
)

bts_add_cpp_executable(
    cpp_09_clock_resolution_sleep
    20
    09-clock-resolution-sleep/main.cpp
    Threads::Threads
)

bts_add_cpp_executable(
    cpp_10_threads_concurrency
    20
    10-threads-concurrency/main.cpp
    Threads::Threads
)

# Intentional undefined behavior.
# Excluded unless explicitly enabled.

if(BTS_BUILD_UNSAFE_EXAMPLES)

    bts_add_cpp_executable(
        cpp_11_data_race
        20
        11-data-races/race.cpp
        Threads::Threads
    )

endif()

bts_add_cpp_executable(
    cpp_12_mutex
    20
    12-synchronization/mutex.cpp
    Threads::Threads
)

bts_add_cpp_executable(
    cpp_12_atomic
    20
    12-synchronization/atomic.cpp
    Threads::Threads
)

bts_add_cpp_executable(
    cpp_13_happens_before
    20
    13-happens-before/main.cpp
    Threads::Threads
)

bts_add_cpp_executable(
    cpp_14_linux_scheduler
    20
    14-linux-scheduler/main.cpp
    Threads::Threads
)

bts_add_cpp_executable(
    cpp_15_memory_publication
    20
    15-memory-ordering/publication.cpp
    Threads::Threads
)

bts_add_cpp_executable(
    cpp_15_relaxed_ordering
    20
    15-memory-ordering/relaxed.cpp
    Threads::Threads
)

# ============================================================
# Group C - Hardware, Memory and Scheduling
# ============================================================

bts_add_cpp_executable(
    cpp_16_memory_hierarchy
    20
    16-cpu-memory-hierarchy/main.cpp
)

bts_add_cpp_executable(
    cpp_16_memory_traversal
    20
    16-cpu-memory-hierarchy/traversal.cpp
)

bts_add_cpp_executable(
    cpp_17_false_sharing
    20
    17-cache-coherence-false-sharing/main.cpp
    Threads::Threads
)

bts_add_cpp_executable(
    cpp_18_cpu_affinity
    20
    18-cpu-affinity-scheduling/main.cpp
    Threads::Threads
)

# ============================================================
# Group D - Performance Analysis and Reproducibility
# ============================================================

# Lesson 19 uses Python for statistical analysis.
# Lesson 20 uses Bash to orchestrate reproducible experiments.
#
# Their automated verification will be integrated through CTest.
