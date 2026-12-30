
# C++ and Systems Programming

A progressive learning path exploring the relationship
between C++ programs, operating systems, computer
architecture, and performance.

## Learning Objectives

- Understand the compilation and execution process.
- Explore memory representation and object lifetime.
- Develop an understanding of concurrent execution.
- Investigate Linux scheduling and hardware topology.
- Learn how to measure and analyze performance.
- Establish reproducible experimental procedures.

## Learning Path

### Part I — C++ Foundations

| Lesson | Topic |
| --- | --- |
| 01 | [Compilation](01-compilation/README.md) |
| 02 | [Program Execution](02-program-execution/README.md) |
| 03 | [Memory Representation](03-memory-representation/README.md) |
| 04 | [Pointers and References](04-pointers-references/README.md) |
| 05 | [Arrays and Memory Layout](05-arrays-memory-layout/README.md) |
| 06 | [Object Lifetime and RAII](06-object-lifetime-raii/README.md) |
| 07 | [Ownership and Smart Pointers](07-ownership-smart-pointers/README.md) |

### Part II — Concurrency and Time

| Lesson | Topic |
| --- | --- |
| 08 | [Clocks and Chrono](08-clocks-chrono/README.md) |
| 09 | [Clock Resolution and Sleep](09-clock-resolution-sleep/README.md) |
| 10 | [Threads and Concurrency](10-threads-concurrency/README.md) |
| 11 | [Data Races](11-data-races/README.md) |
| 12 | [Synchronization](12-synchronization/README.md) |
| 13 | [Happens-Before](13-happens-before/README.md) |
| 14 | [Linux Scheduler](14-linux-scheduler/README.md) |
| 15 | [Memory Ordering](15-memory-ordering/README.md) |

### Part III — CPU Architecture and Performance

| Lesson | Topic |
| --- | --- |
| 16 | [CPU and Memory Hierarchy](16-cpu-memory-hierarchy/README.md) |
| 17 | [Cache Coherence and False Sharing](17-cache-coherence-false-sharing/README.md) |
| 18 | [CPU Affinity and Scheduling](18-cpu-affinity-scheduling/README.md) |

### Part IV — Performance Analysis and Reproducibility

| Lesson | Topic |
| --- | --- |
| 19 | [Latency, Jitter and Percentiles](19-latency-jitter-percentiles/README.md) |
| 20 | [Reproducible Performance Experiments](20-reproducible-experiments/README.md) |

## Reference Environment

The exercises have been developed and tested
primarily on Linux using:

- Ubuntu 26.04 LTS.
- GCC 15.2.
- C++17 and C++20.
- Python 3.14.
- GDB.
- Linux system inspection and tracing tools.

Some exercises depend on Linux-specific interfaces
or hardware characteristics.

The relevant lesson documentation describes
these requirements and limitations.

## Learning Method

Each lesson combines:

1. Theoretical foundations.
2. Practical source code.
3. Experimental observation.
4. Correctness verification.
5. Interpretation and limitations.

The data race lesson intentionally demonstrates
undefined behavior in an isolated educational
example. It must not be used as production code.

## Related Experimental Study

The concepts developed throughout this learning
path are applied in the following study:

[Timing and Scheduling](../../experiments/01-timing/README.md)

## Status

The twenty introductory lessons have completed
their initial technical review.

The learning path will continue incrementally
as additional systems programming topics are
explored.

[Back to Below the Surface](../../README.md)
