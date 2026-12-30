# Synchronization

## Objective

Understand how synchronization mechanisms protect
shared data and provide correctness guarantees
in concurrent C++ programs.

## Concepts

- Critical sections
- Mutual exclusion
- std::mutex
- std::lock_guard
- RAII-based synchronization
- Atomic operations
- Read-modify-write operations
- Thread joining

## Implementations

### Mutex

The mutex-based implementation protects each
counter update using a critical section.

std::lock_guard manages the lifetime of the lock
through RAII.

### Atomic Counter

The atomic implementation uses std::atomic<int>
and fetch_add to perform indivisible updates
to the shared counter.

## Expected Results

Both implementations must produce a final
counter value of 200,000 after both worker
threads have completed.

## Interpretation

Mutexes can protect complex operations involving
multiple shared objects.

Atomic operations provide specific guarantees
for accesses to atomic objects.

These mechanisms address different synchronization
requirements and are not universally interchangeable.

The mutex protects every concurrent modification
of the shared counter.

The final read takes place after both worker
threads have joined, so no additional mutex
acquisition is required at that point.


## Limitations

Correctness does not establish performance.

No conclusions about relative execution speed,
contention, scalability, or latency can be drawn
from this exercise.

## References

- [C++ Concurrency Support Library](https://en.cppreference.com/w/cpp/atomic)
- [C++ Memory Model](https://eel.is/c++draft/intro.races)

## Observed Results

Both implementations were compiled using GCC 15.2
with C++20 and optimization level -O2.

| Implementation | Final counter | Exit status |
|----------------|--------------:|------------:|
| Mutex          | 200000        | 0           |
| Atomic         | 200000        | 0           |

Both executions produced the expected result.

These observations are consistent with the
synchronization guarantees of the respective
implementations.

No performance comparison was conducted.

## Build and Run

Run from the repository root:

    build_dir="$(mktemp -d)"

    for example in mutex atomic; do
        g++ -std=c++20 -Wall -Wextra -Wpedantic \
            -O2 -g -pthread \
            "learning/cpp/12-synchronization/$example.cpp" \
            -o "${build_dir:?}/$example-demo" &&
            "$build_dir/$example-demo"
    done

Both programs are expected to return exit status
zero and print a final counter value of 200,000.