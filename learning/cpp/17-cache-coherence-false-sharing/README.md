# Cache Coherence and False Sharing

## Objective

Investigate how the memory layout of independent
atomic counters can influence concurrent execution.

## Concepts

- Cache coherence
- MESI conceptual model
- Cache line ownership
- True sharing and false sharing
- Memory alignment and padding
- Atomic read-modify-write operations
- Thread barriers

## Experimental Design

Two worker threads independently increment
two atomic counters.

Each worker performs 2,000,000 increments
using relaxed memory ordering.

Two memory layouts are compared:

- Adjacent: counters occupy the same cache line.
- Separated: counters occupy different cache lines.

Each execution contains five rounds with
alternating layout order.

## Environment

- Processor: Intel Core i7-8565U
- Architecture: x86-64
- OS: Ubuntu 26.04 LTS
- Kernel: 7.0.0-31-generic
- Compiler: GCC 15.2.0
- Language standard: C++20
- Optimization level: -O2
- Cache line size: 64 bytes

## Verified Layout

| Property | Adjacent | Separated |
|----------|---------:|----------:|
| Structure size | 64 B | 128 B |
| Second counter offset | 8 B | 64 B |

## Recorded Measurements

Elapsed time in nanoseconds.

| Round | Run 1 adjacent | Run 1 separated | Run 2 adjacent | Run 2 separated |
|------:|---------------:|----------------:|---------------:|----------------:|
| 1 | 67017903 | 9250821 | 88898925 | 9047713 |
| 2 | 60925698 | 9510396 | 48615799 | 9216853 |
| 3 | 63206125 | 48214380 | 48253869 | 9370507 |
| 4 | 20748033 | 13820809 | 49345995 | 9195917 |
| 5 | 24394256 | 21904622 | 49221095 | 9124397 |

## Summary

| Measurement | Run 1 | Run 2 |
|-------------|------:|------:|
| Adjacent median | 60.926 ms | 49.221 ms |
| Separated median | 13.821 ms | 9.196 ms |
| Ratio of medians | 4.41 | 5.35 |

## Correctness Verification

All recorded counters reached their expected
final value of 2,000,000.

The instrumented ThreadSanitizer execution
reported no data race diagnostics.

Sanitizer timings are excluded from the
performance analysis.

## Interpretation

The observed results are consistent with
the performance effects of false sharing.

However, CPU placement, migration, frequency,
and system load were not controlled.

The timing results alone do not establish the
amount of cache coherence traffic generated.

## Limitations

This is an exploratory experiment.

No hardware performance counters were collected.
The sample size is small, and CPU affinity
was not explicitly configured.

Further investigation is required before
drawing general performance conclusions.

## Thread Initialization and Failure Handling

A one-shot latch prevents worker threads from entering
the measurement barrier before both workers have been
successfully created.

If thread creation fails, the launch is cancelled and
already-created workers are released, avoiding a
deadlock caused by an incomplete barrier.

The measurement interval starts at barrier completion
and ends after both worker threads have been joined.

The recorded measurements were collected before the
launch synchronization was introduced. They are
preserved as historical observations.

## References

- [Linux Kernel - False Sharing](https://docs.kernel.org/kernel-hacking/false-sharing.html)
- [Intel Software Developer Manuals](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)