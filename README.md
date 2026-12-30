
# Below the Surface

**Understanding what lies beneath.**

A practical exploration of programming languages,
operating systems, computer architecture, and
performance-oriented software.

This repository documents my ongoing learning
journey into systems programming, with particular
interest in C++, Linux, and low-latency computing.

## Learning Path

A progressive study of the foundations required
to understand how software interacts with hardware
and operating systems.

| Learning path | Status |
| --- | --- |
| [C++ and Systems Programming](learning/cpp/README.md) | 20 reviewed lessons |

Topics include:

- Compilation and program execution.
- Memory representation and object lifetime.
- Concurrency and synchronization.
- CPU architecture and cache hierarchy.
- Linux scheduling and CPU affinity.
- Performance measurement and reproducibility.

Future learning paths will explore Node.js internals,
Linux systems programming, networking, and related
performance topics.

## Experimental Studies

Practical investigations into system behavior,
supported by measurements, statistical analysis,
and reproducible experimental procedures.

| Study | Description |
| --- | --- |
| [01 — Timing and Scheduling](experiments/01-timing/README.md) | Investigating one-millisecond delays in C++ and Node.js on Linux |

Explore all [experimental studies](experiments/README.md).

## Visual Studies

Interactive visual explanations will be developed
to make complex systems programming concepts and
experimental observations easier to understand.

## Projects

Practical implementations will be introduced
as the relevant foundations are established.

## Principles

- Understand before implementing.
- Measure before drawing conclusions.
- Preserve evidence and document assumptions.
- Distinguish observations from hypotheses.
- Make experimental procedures reproducible.
- Remain curious and intellectually honest.


## Building and Testing

Below the Surface uses CMake and Ninja to provide
a consistent development workflow across its
educational C++ modules and experimental programs.

### Quick Start

From the repository root:

```bash
cmake --preset gcc-debug &&
cmake --build --preset gcc-debug --parallel 4 &&
ctest --preset gcc-debug
```

### Engineering Infrastructure

- Modern target-based CMake
- GCC and Clang build configurations
- Debug and Release presets
- CTest automated testing
- AddressSanitizer and UndefinedBehaviorSanitizer
- ThreadSanitizer
- Strict static analysis with clang-tidy
- Consistent code formatting with clang-format
- Visual Studio Code and GDB integration
- Historical experimental artifact integrity checks

The reference development environment was validated
using 21 ordinary executable targets and 131 test
executions across six configurations.

For installation instructions, compiler requirements,
available presets, testing procedures, runtime
instrumentation, and development tools, see the
[Development Guide](docs/development.md).


## Author

Mario Di Cristofano

[GitHub](https://github.com/mariodotdev) ·
[Portfolio](https://mariodotdev.github.io/mariodotdev/)

## License

Licensing is currently under review.

Please request permission before commercial
use or redistribution.
