# Latency, Jitter and Percentiles

## Objective

Understand how latency distributions, variability,
and deadline violations can be analyzed using
reproducible statistical methods.

## Concepts

- Latency and throughput
- Mean and median
- Nearest-rank percentiles
- Tail latency
- Timing variability
- Deadline violations
- Statistical analysis
- Unit testing

## Methodology

Elapsed durations are stored as integer nanoseconds.

Percentiles are calculated using the nearest-rank
method, while the conventional sample median
is reported separately.

A deadline miss is defined as an elapsed duration
strictly greater than the configured threshold.

The difference between P99 and P50 is used as
a measure of distribution spread, not as a
universal definition of jitter.

## Historical Measurements

| Metric | C++ | Node.js |
|--------|----:|--------:|
| Samples | 1024 | 1024 |
| Median (ms) | 1.085554 | 1.088351 |
| P99 (ms) | 2.179739 | 2.972816 |
| Maximum (ms) | 113.427928 | 6.619794 |
| Deadline misses at 2 ms | 14 | 13 |
| Deadline misses at 10 ms | 1 | 0 |

## Additional C++ Measurements

Three additional executions were performed using
the original C++ source and GCC 15.2 with
C++17 and optimization level -O2.

| Metric | Run 1 | Run 2 | Run 3 |
|--------|------:|------:|------:|
| Samples | 1024 | 1024 | 1024 |
| Median (ms) | 1.107514 | 1.099162 | 1.058965 |
| P99 (ms) | 1.414958 | 1.312460 | 1.220695 |
| Maximum (ms) | 3.964984 | 1.474566 | 1.484233 |
| Deadline misses at 2 ms | 4 | 0 | 0 |

## Verification

## Verification

The analysis implementation is covered by 14 automated
unit tests.

The test suite verifies nearest-rank percentiles,
invalid datasets, malformed CSV records, non-negative
integer durations, median semantics, and deadline
boundary conditions.

The historical datasets were reanalyzed after
strengthening input validation. Their numerical
results remained unchanged.

A deadline miss is recorded only when the observed
duration strictly exceeds the configured deadline.

## Interpretation

Execution time distributions may differ between
runs even when the program and compiler
configuration remain unchanged.

Similar median values do not imply similar
tail latency or deadline compliance.

## Limitations

The measurements were collected without a fully
controlled experimental environment.

The datasets do not establish a general
performance comparison between C++ and Node.js.

The original Node.js dataset contains elapsed
durations below the requested timer interval.
Their cause requires further investigation.

## References

- [NIST - Percentiles](https://www.itl.nist.gov/div898/handbook/prc/section2/prc262.htm)
- [Google SRE - Monitoring Distributed Systems](https://sre.google/sre-book/monitoring-distributed-systems/)