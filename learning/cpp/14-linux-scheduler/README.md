# Linux Scheduler and Context Switching

## Objective

Observe thread suspension and context switching
through Linux resource usage statistics.

## Concepts

- Runnable and sleeping tasks
- Context switching
- Voluntary and involuntary context switches
- Linux scheduling policies
- System calls
- Observer effect

## Experiment

The program requests twenty relative delays
of one millisecond.

Elapsed time is measured using steady_clock.

The context switch counters are collected
using getrusage(RUSAGE_THREAD).

## Environment

- OS: Ubuntu 26.04 LTS
- Kernel: 7.0.0-31-generic
- Architecture: x86-64
- Processor: Intel Core i7-8565U
- Physical cores: 4
- Logical CPUs: 8
- Compiler: GCC 15.2.0
- Language standard: C++20
- Optimization level: -O2
- Observed shell scheduling policy: SCHED_OTHER

## Observed Results

| Metric | Normal execution | With strace |
|--------|-----------------:|------------:|
| Requested time (us) | 20000 | 20000 |
| Elapsed time (us) | 22982 | 26158 |
| Voluntary context switches | 20 | 62 |
| Involuntary context switches | 0 | 0 |

## System Call Observation

The traced execution reported twenty successful
calls to clock_nanosleep with a relative
duration of one millisecond.

    clock_nanosleep(CLOCK_REALTIME, 0,
        {tv_sec=0, tv_nsec=1000000}, ...) = 0

## Interpretation

The observed elapsed durations exceeded the
requested cumulative delay.

The traced execution reported additional
voluntary context switches and a longer
elapsed duration.

## Limitations

The observations are based on two individual
executions under uncontrolled conditions.

Context switch counts do not establish the
duration or cause of scheduling delays.

Tracing can influence the behavior of the
observed program.

These results do not quantify scheduler
latency or context switch cost.

The resource usage snapshots are collected
immediately before and after the timed region.

Their observation interval is therefore not
identical to the elapsed-time measurement interval.

Context switch counts must not be interpreted
as a one-to-one mapping to sleep requests.

## References

- [Linux getrusage(2)](https://man7.org/linux/man-pages/man2/getrusage.2.html)
- [Linux clock_nanosleep(2)](https://man7.org/linux/man-pages/man2/clock_nanosleep.2.html)
- [Linux Scheduler Documentation](https://docs.kernel.org/scheduler/)

## Build and Run

Run from the repository root on Linux:

    build_dir="$(mktemp -d)"

    g++ -std=c++20 -Wall -Wextra -Wpedantic \
        -O2 -g -pthread \
        learning/cpp/14-linux-scheduler/main.cpp \
        -o "${build_dir:?}/scheduler-demo" &&
        "$build_dir/scheduler-demo"

Optional system call tracing:

    strace -e trace=nanosleep,clock_nanosleep \
        "$build_dir/scheduler-demo"