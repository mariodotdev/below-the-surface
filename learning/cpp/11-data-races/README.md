# Data Races

> [!WARNING]
> This example intentionally contains a data race
> and demonstrates undefined behavior.
> Run it only as a dedicated sanitizer exercise.
> Do not use it as a normal correctness test
> or a performance benchmark.

## Objective

Understand the consequences of accessing shared
mutable data from multiple threads without
appropriate synchronization.

## Concepts

- Shared mutable state
- Conflicting memory accesses
- Race conditions
- Data races
- Undefined behavior
- ThreadSanitizer

## Experiment

Two worker threads increment the same non-atomic
integer without synchronization.

Each worker attempts to perform 100,000 increments.

The program intentionally contains a data race
and is not a valid implementation of a concurrent
counter.

## Detection

Build from the repository root:

    build_dir="$(mktemp -d)"

    g++ -std=c++20 -O1 -g -pthread \
        -fsanitize=thread \
        learning/cpp/11-data-races/race.cpp \
        -o "${build_dir:?}/race-demo"

Run the instrumented executable:

    "$build_dir/race-demo"

A successful demonstration requires a data race
diagnostic from ThreadSanitizer, not a particular
final counter value.

## Interpretation

A data race results in undefined behavior under
the C++ memory model.

An apparently correct counter value does not
establish that the program is correct.

## Limitations

ThreadSanitizer is a dynamic analysis tool.

The absence of a diagnostic does not establish
the absence of all possible concurrency defects.

This example is intentionally incorrect and must
not be used as a performance benchmark.

## References

- [C++ Memory Model](https://eel.is/c++draft/intro.races)
- [GCC Instrumentation Options](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html)

## Independent Verification

Environment: Debian, GCC 14.2, C++20.

The ThreadSanitizer execution reported:

    WARNING: ThreadSanitizer: data race

The instrumented program printed a final counter
value of 200,000 and returned exit status 66.

Despite the apparently correct counter value,
the program contains undefined behavior.