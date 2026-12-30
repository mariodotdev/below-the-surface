
find_package(
    Python3 3.9 REQUIRED
    COMPONENTS Interpreter
)

find_program(
    BTS_NODE_EXECUTABLE
    NAMES node
    REQUIRED
)

find_program(
    BTS_SHA256SUM_EXECUTABLE
    NAMES sha256sum
    REQUIRED
)

set(
    CHECK_PROGRAM
    "${CMAKE_CURRENT_SOURCE_DIR}/check_program.py"
)

set(
    TIMING_ROOT
    "${PROJECT_SOURCE_DIR}/experiments/01-timing"
)

set(
    ANALYSIS_ROOT
    "${PROJECT_SOURCE_DIR}/learning/cpp/19-latency-jitter-percentiles"
)

function(bts_check name target)

    add_test(
        NAME ${name}
        COMMAND
            "${Python3_EXECUTABLE}"
            -B
            "${CHECK_PROGRAM}"
            "$<TARGET_FILE:${target}>"
            ${ARGN}
    )

    set_tests_properties(
        ${name}
        PROPERTIES
            TIMEOUT 60
            LABELS functional
    )

endfunction()

# ============================================================
# Group A - C++ Fundamentals
# ============================================================

bts_check(
    cpp.02.program_execution
    cpp_02_program_execution
    --newline
    --line "Samples: 1024"
    --line "Finished: true"
)

bts_check(
    cpp.02.end_of_input
    cpp_02_program_execution
    --exit-code 1
    --contains "Input ended before confirmation."
    --absent "Finished: true"
)

bts_check(
    cpp.03.memory_representation
    cpp_03_memory_representation
    --line "Value: 305419896"
    --line "Size: 4 bytes"
)

bts_check(
    cpp.04.pointers_references
    cpp_04_pointers_references
    --line "Value: 42"
    --line "After pointer modification: 73"
    --line "After reference modification: 99"
)

bts_check(
    cpp.05.arrays
    cpp_05_arrays_memory_layout
    --line "Copy loop:"
    --line "11 21 31"
    --line "Original array:"
    --line "10 20 30"
    --line "Reference loop:"
    --line "11 21 31"
)

bts_check(
    cpp.06.object_lifetime
    cpp_06_object_lifetime_raii
    --line "Construct: outer"
    --line "Construct: inner"
    --line "Construct: dynamic"
    --line "Leaving inner scope"
    --line "Destroy: dynamic"
    --line "Destroy: inner"
    --line "Leaving main"
    --line "Destroy: outer"
)

bts_check(
    cpp.07.unique_ownership
    cpp_07_unique_ownership
    --line "Object value: 42"
    --line "Original owner empty: true"
    --line "New owner value: 42"
    --line "Observer value: 42"
    --line "New owner empty: true"
)

bts_check(
    cpp.07.shared_ownership
    cpp_07_shared_ownership
    --line "Owners: 1"
    --line "Owners: 2"
    --line "Shared value: 42"
    --line "Owners: 1"
    --line "Observer expired: false"
    --line "Observer expired after reset: true"
    --line "Object no longer exists"
)

# ============================================================
# Group B - Concurrency and Time
# ============================================================

bts_check(
    cpp.08.chrono
    cpp_08_clocks_chrono
    --line "Milliseconds: 1"
    --line "Microseconds: 1000"
    --line "Nanoseconds: 1000000"
    --line "1500 us in whole milliseconds: 1"
    --line "Steady clock: true"
)

bts_check(
    cpp.10.threads
    cpp_10_threads_concurrency
    --contains "Worker 1 finished"
    --contains "Worker 2 finished"
    --line "All threads finished"
)

bts_check(
    cpp.12.mutex
    cpp_12_mutex
    --line "Counter: 200000"
)

bts_check(
    cpp.12.atomic
    cpp_12_atomic
    --line "Counter: 200000"
)

bts_check(
    cpp.13.happens_before
    cpp_13_happens_before
    --line "Result: 42"
)

bts_check(
    cpp.15.memory_publication
    cpp_15_memory_publication
    --line "Received payload: 42"
)

bts_check(
    cpp.15.relaxed_ordering
    cpp_15_relaxed_ordering
    --line "Counter: 200000"
)

# ============================================================
# Group C - Hardware, Memory and Scheduling
# ============================================================

bts_check(
    cpp.16.memory_traversal
    cpp_16_memory_traversal
    --line "Matrix size: 256 bytes"
    --line "Row-major transitions: 3"
    --line "Column-major transitions: 63"
)

bts_check(
    cpp.18.invalid_arguments
    cpp_18_cpu_affinity
    --exit-code 1
    --contains "Usage:"
)

# ============================================================
# Group D - Statistical Analysis
# ============================================================

add_test(
    NAME analysis.unit_tests
    COMMAND
        "${Python3_EXECUTABLE}"
        -B
        -m unittest discover
        -s "${ANALYSIS_ROOT}"
        -p "test_*.py"
        -v
)

set_tests_properties(
    analysis.unit_tests
    PROPERTIES
        TIMEOUT 60
        LABELS analysis
)

# ============================================================
# Original Timing Experiment - CSV validation
# ============================================================

bts_check(
    timing.cpp.csv
    timing_cpp
    --csv
)

set_tests_properties(
    timing.cpp.csv
    PROPERTIES LABELS data
)

add_test(
    NAME timing.node.csv
    COMMAND
        "${Python3_EXECUTABLE}"
        -B
        "${CHECK_PROGRAM}"
        "${BTS_NODE_EXECUTABLE}"
        --arg "${TIMING_ROOT}/src/timer.mjs"
        --csv
)

set_tests_properties(
    timing.node.csv
    PROPERTIES
        TIMEOUT 60
        LABELS data
        ENVIRONMENT_MODIFICATION
            "NODE_OPTIONS=unset:;NODE_PATH=unset:"
)

# ============================================================
# Experimental Data Integrity
# ============================================================

function(bts_check_integrity name directory)

    add_test(
        NAME ${name}
        COMMAND
            "${BTS_SHA256SUM_EXECUTABLE}"
            --strict
            -c SHA256SUMS
        WORKING_DIRECTORY "${directory}"
    )

    set_tests_properties(
        ${name}
        PROPERTIES
            TIMEOUT 30
            LABELS integrity
    )

endfunction()

bts_check_integrity(
    integrity.original
    "${TIMING_ROOT}/data"
)

bts_check_integrity(
    integrity.reference_run
    "${TIMING_ROOT}/results/run-20261229T160303Z-pVNDm6"
)

bts_check_integrity(
    integrity.review_run
    "${TIMING_ROOT}/results/run-20261229T165756Z-9s7HdN"
)

bts_check_integrity(
    integrity.final_correction
    "${TIMING_ROOT}/results/run-20261229T170641Z-jtOuui"
)

bts_check_integrity(
    integrity.paired_experiment
    "${TIMING_ROOT}/results/paired-20261229T171013Z-plrSlK"
)

# Groups I–M: functional cases, data shapes and negative controls.
foreach(case elf fd process memory epoll observe
             node-execution node-memory node-event-loop node-io node-workers node-diagnostics
             scheduler monitor executor server toolkit atomic allocation event-timing invalid)
    add_test(
        NAME advanced.${case}
        COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/check_advanced.py"
                --bin-dir "$<TARGET_FILE_DIR:linux_lab>" --node "${BTS_NODE_EXECUTABLE}"
                --case "${case}"
    )
    set_tests_properties(advanced.${case} PROPERTIES TIMEOUT 90 LABELS advanced)
endforeach()
