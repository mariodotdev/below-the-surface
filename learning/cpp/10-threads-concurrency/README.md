# Threads and Concurrency

## Objective

Understand how C++ threads are created, managed,
and represented by the Linux operating system.

## Concepts

- Processes and threads
- Shared address space
- Concurrency and parallelism
- Thread lifetime and RAII
- std::jthread
- Thread joining
- Linux process and thread identifiers

## Build and Run

Requires Linux and a C++20-compatible compiler.

Run from the repository root:

    build_dir="$(mktemp -d)"

    g++ -std=c++20 -Wall -Wextra -Wpedantic \
        -O0 -g -pthread \
        learning/cpp/10-threads-concurrency/main.cpp \
        -o "${build_dir:?}/thread-demo" &&
        "$build_dir/thread-demo"

## Experiment

The program creates two worker threads.
Each worker reports its Linux thread identifier,
suspends execution for five seconds, and terminates.

The main thread waits for both workers to complete.

## Linux Observation

Run the executable in the background and capture
its process identifier.

    "$build_dir/thread-demo" &
    pid=$!

    sleep 0.3

    ps -T -p "$pid" -o pid,tid,psr,stat,comm

    wait "$pid"

The PSR column reports the logical CPU on which
the thread most recently executed.

This observation provides a process snapshot,
not a complete scheduling trace.


## Observed Results

| PID | TID | CPU | State |
|-----|-----|-----|-------|
| 17457 | 17457 | 1 | Sl |
| 17457 | 17459 | 1 | Sl |
| 17457 | 17460 | 4 | Sl |

The process contained three threads with distinct
thread identifiers and a common process identifier.

The observed ordering of worker messages differed
between executions.

## Limitations

The process snapshot does not establish simultaneous
execution, permanent CPU affinity, or the complete
scheduling history.

## References

- [C++ thread support](https://en.cppreference.com/w/cpp/thread)
- [Linux gettid(2)](https://man7.org/linux/man-pages/man2/gettid.2.html)
- [Linux ps(1)](https://man7.org/linux/man-pages/man1/ps.1.html)