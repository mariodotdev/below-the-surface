# Clock Resolution and Thread Sleeping

## Objective

Understand the relationship between clock representation, clock resolution, observed timing intervals, and thread suspension on Linux.

## Concepts

- Clock period and duration representation
- Monotonic clocks
- POSIX clock resolution
- Observed intervals between consecutive clock readings
- Thread suspension using `std::this_thread::sleep_for`
- Scheduling delays

## Build and Run

Run from the repository root using a
C++20-compatible compiler on Linux.

    build_dir="$(mktemp -d)"

    g++ -std=c++20 -Wall -Wextra -Wpedantic \
        -O2 -g -pthread \
        learning/cpp/09-clock-resolution-sleep/main.cpp \
        -o "${build_dir:?}/clock-demo" &&
        "$build_dir/clock-demo"

## Experiment

The program examines three different aspects of time measurement:

1. The nominal period of `std::chrono::steady_clock`.
2. The resolution reported by Linux for `CLOCK_MONOTONIC`.
3. The smallest positive interval observed between consecutive clock readings.

It then requests five successive delays of one
millisecond and measures their elapsed durations.

Statistical independence between these measurements
is not assumed.

## Interpretation

A clock period expressed in nanoseconds does not guarantee nanosecond measurement accuracy.

The resolution reported by the operating system and the smallest observed interval between clock readings describe different properties.

Furthermore, requesting a one-millisecond sleep does not guarantee that the thread will resume execution exactly one millisecond later.

The elapsed duration may include additional delays associated with timer handling, scheduling, and execution overhead.

## Observed Results

Environment:

- Operating system: Ubuntu 26.04 LTS
- Architecture: x86-64
- Compiler: GCC 15.2.0
- Language standard: C++20
- Optimization level: -O2

| Measurement | Result |
|-------------|--------|
| Nominal C++ clock period | 1 ns |
| Linux monotonic clock resolution | 1 ns |
| Minimum observed positive interval | 20 ns |
| Zero intervals | 0 |

### Sleep measurements

Requested duration: 1 ms.

| Sample | Elapsed time (ns) |
|--------|------------------:|
| 1 | 1222015 |
| 2 | 1191056 |
| 3 | 1092277 |
| 4 | 1058598 |
| 5 | 1088578 |

The minimum elapsed duration was 1.058598 ms,
the median was 1.092277 ms, and the maximum
was 1.222015 ms.

All five measured durations exceeded the requested
delay.

These observations illustrate the distinction
between clock resolution and thread resumption time.
They do not establish the underlying cause of
the additional delay or characterize the system's
overall timing performance.

## Limitations

- Timing measurements depend on hardware, operating system behavior, and system load.
- Consecutive clock readings do not independently establish clock accuracy.
- The relationship between `std::chrono::steady_clock` and a particular operating system clock is implementation-dependent.
- Elapsed-time measurements alone cannot identify the cause of an unexpectedly long wait.

## Connection to the Timing Experiment

This lesson establishes the conceptual foundations required to interpret the original timing experiment in `experiments/01-timing`.

Understanding why a thread may resume later than requested requires further investigation of thread execution, synchronization, and operating system scheduling.

## References

- [C++ — std::this_thread::sleep_for](https://en.cppreference.com/w/cpp/thread/sleep_for)
- [Linux — clock_getres(2)](https://man7.org/linux/man-pages/man2/clock_getres.2.html)