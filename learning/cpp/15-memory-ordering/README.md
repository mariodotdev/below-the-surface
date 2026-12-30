# Memory Ordering and Visibility

## Objective

Understand how atomic operations establish memory
ordering and synchronization guarantees between
threads.

## Concepts

- Atomicity
- Memory ordering
- Memory visibility
- Release-acquire synchronization
- Relaxed memory ordering
- Sequential consistency
- Atomic waiting and notification

## Experiments

### Message Publication

A release operation synchronizes with an acquire
operation that observes a value from the release
sequence headed by that release operation.

In this example, the consumer observes the value
true published by the producer.

This establishes the happens-before relationship
required to read the non-atomic payload safely.

The notification allows the waiting thread to
resume, but does not independently establish
the release-acquire synchronization.

### Relaxed Atomic Counter

Two worker threads increment a shared atomic counter
using relaxed memory ordering.

The counter does not publish additional shared data.
Thread joining establishes the synchronization
required before the final observation.

## Reported Results

Both implementations executed successfully and
completed their ThreadSanitizer runs without
reported data race diagnostics.

## Interpretation

Atomicity and synchronization are distinct concepts.

Relaxed atomic operations can be sufficient for
independent counters, but they do not establish
release-acquire synchronization for other shared data.

The correctness of a concurrent algorithm depends
on its complete synchronization protocol.

## Limitations

Successful execution and the absence of sanitizer
diagnostics do not constitute a formal proof
of correctness.

No performance comparison between memory ordering
strategies was conducted.

## References

- [C++ Atomic Ordering](https://eel.is/c++draft/atomics.order)
- [C++ Memory Model](https://eel.is/c++draft/intro.races)
- [C++ Atomic Operations](https://en.cppreference.com/w/cpp/atomic)

## Build and Run

Run from the repository root:

    build_dir="$(mktemp -d)"

    for example in publication relaxed; do
        g++ -std=c++20 -Wall -Wextra -Wpedantic \
            -O2 -g -pthread \
            "learning/cpp/15-memory-ordering/$example.cpp" \
            -o "${build_dir:?}/$example-demo" &&
            "$build_dir/$example-demo"
    done