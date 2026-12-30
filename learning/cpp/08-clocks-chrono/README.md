# 08 — Clocks and Time Measurement

## Objective

Understand clocks, time points, durations,
unit conversions, and monotonic time.

## Source code

[main.cpp](main.cpp)

## Build and run

```bash
build_dir="$(mktemp -d)"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/08-clocks-chrono/main.cpp \
  -o "$build_dir/chrono-demo"

"$build_dir/chrono-demo"
```

## Expected results

| Operation | Expected result |
| --- | ---: |
| 1 millisecond | 1 ms |
| Conversion to microseconds | 1,000 us |
| Conversion to nanoseconds | 1,000,000 ns |
| 1,500 us converted to whole milliseconds | 1 ms |
| steady_clock::is_steady | true |

The measured interval between clock readings
depends on the execution environment.

## Key takeaways

- A time point represents a position on
  a clock's timeline.
- A duration represents a time interval.
- duration_cast converts between duration types.
- Integer duration conversions may truncate
  fractional values.
- steady_clock is suitable for measuring
  elapsed time.

## Limitations

Expressing a duration in nanoseconds does
not guarantee nanosecond measurement accuracy.

## References

- [std::chrono](https://en.cppreference.com/w/cpp/chrono)
- [std::chrono::steady_clock](https://en.cppreference.com/w/cpp/chrono/steady_clock)