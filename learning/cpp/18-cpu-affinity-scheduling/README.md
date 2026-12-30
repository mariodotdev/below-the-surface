# CPU Affinity and Scheduling Policies

## Objective

Investigate how CPU placement and hardware topology
influence the execution of concurrent workloads.

## Concepts

- CPU affinity
- Logical CPUs and physical cores
- Simultaneous multithreading
- Linux scheduling policies
- Thread migration
- Cache coherence
- False sharing

## Experimental Design

Two worker threads independently perform
2,000,000 atomic increments each.

Two memory layouts are evaluated across three
CPU placement configurations.

| Placement | Worker A | Worker B |
|-----------|---------:|---------:|
| Same logical CPU | 0 | 0 |
| SMT siblings | 0 | 4 |
| Distinct physical cores | 0 | 1 |

CPU affinity is configured using sched_setaffinity.

The selected CPU is verified using sched_getcpu.

Each execution contains five rounds per placement
and layout combination.

## Environment

- OS: Ubuntu 26.04 LTS
- Kernel: 7.0.0-31-generic
- Architecture: x86-64
- Processor: Intel Core i7-8565U
- Physical cores: 4
- Logical CPUs: 8
- Cache line size: 64 bytes
- Compiler: GCC 15.2.0
- Language standard: C++20
- Optimization level: -O2
- Observed shell scheduling policy: SCHED_OTHER
- Observed shell scheduling priority: 0

## Observed Results

Median elapsed times in milliseconds.

| Placement | Layout | Run 1 | Run 2 |
|-----------|--------|------:|------:|
| Same CPU | Adjacent | 18.196 | 17.970 |
| Same CPU | Separated | 18.075 | 18.220 |
| SMT siblings | Adjacent | 19.585 | 19.680 |
| SMT siblings | Separated | 19.208 | 19.370 |
| Distinct cores | Adjacent | 46.436 | 60.420 |
| Distinct cores | Separated | 9.301 | 9.084 |

All 60 measured workloads produced the expected
final counter values.

## Interpretation

The impact of memory layout differed substantially
depending on CPU placement.

The largest differences were observed when the
workers executed on distinct physical cores.

These results are consistent with the performance
effects of false sharing.

## Limitations

CPU frequency, thermal conditions, background
activity, and hardware coherence events were
not independently measured or controlled.

The timing results do not directly quantify
cache coherence traffic.

The CPU identifiers are specific to the
reference machine.

No real-time scheduling policies were activated.

## CPU Selection and Execution

Inspect the available CPU topology and affinity mask:

```bash
lscpu -e=CPU,CORE,SOCKET,NODE
taskset -pc $$
```

The executable accepts three logical CPU identifiers:

- A reference CPU.
- An SMT sibling of the reference CPU.
- A CPU belonging to a different physical core.

Example for the reference machine:

```bash
./affinity-demo 0 4 1
```

The program validates the identifiers and checks
whether the selected CPUs belong to the allowed
affinity mask.

The physical topology must be verified by the user
before execution.

The experiment assumes 64-byte cache lines and
lock-free 64-bit atomic counters.

## Thread Initialization and Failure Handling

Worker initialization is coordinated using a one-shot
latch to prevent deadlock if thread creation fails.

The recorded measurements predate this change and
are retained as historical observations.

## References

- [Linux sched_setaffinity(2)](https://man7.org/linux/man-pages/man2/sched_setaffinity.2.html)
- [Linux sched(7)](https://man7.org/linux/man-pages/man7/sched.7.html)
- [Linux Kernel - False Sharing](https://docs.kernel.org/kernel-hacking/false-sharing.html)