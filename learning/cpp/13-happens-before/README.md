# Happens-before

## Objective

Understand how synchronization establishes
ordering guarantees between operations
performed by different threads.

## Concepts

- Sequenced-before
- Synchronizes-with
- Happens-before
- Thread completion
- Memory visibility
- Lambda expressions and reference capture

## Experiment

A worker thread modifies a non-atomic integer.

The main thread invokes join() before reading
the resulting value.

The successful return from join() establishes
the synchronization required to make the
subsequent read well-defined.

## Observed Results

Standard execution:

    Result: 42

Exit status: 0.

ThreadSanitizer execution:

    Result: 42

No data race diagnostic was reported in this run.

## Interpretation

Shared data does not always require atomic types
or mutexes.

Correctly established happens-before relationships
can make non-atomic memory accesses safe.

## Limitations

The absence of a ThreadSanitizer diagnostic
does not constitute a formal proof of correctness.

The correctness of this example follows from
the synchronization guarantees of thread joining.

## References

- [C++ Memory Model](https://eel.is/c++draft/intro.races)
- [std::jthread::join](https://en.cppreference.com/w/cpp/thread/jthread/join)

## Build and Run

Run from the repository root:

    build_dir="$(mktemp -d)"

    g++ -std=c++20 -Wall -Wextra -Wpedantic \
        -O2 -g -pthread \
        learning/cpp/13-happens-before/main.cpp \
        -o "${build_dir:?}/happens-before-demo" &&
        "$build_dir/happens-before-demo"

Expected result:

    Result: 42