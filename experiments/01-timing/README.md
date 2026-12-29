# Timing and Scheduling

**Status: Exploratory study — under technical review**

## Research question

What determines when a program can resume
execution after requesting a delay?

## Overview

This study investigates elapsed time after
requesting a 1 ms delay in C++ and Node.js
on Linux.

The two programs use different execution
models. Their measurements should not be
interpreted as a direct comparison of
language performance.

## Repository structure

| Directory | Purpose |
| --- | --- |
| `src/` | Original measurement programs |
| `data/` | Original recorded samples |
| `analysis/` | Statistical analysis |
| `figures/` | Original visualizations |

## Original measurements

| Metric | C++ | Node.js |
| --- | ---: | ---: |
| Samples | 1,024 | 1,024 |
| Median | 1.086 ms | 1.088 ms |
| P99 | 2.180 ms | 2.973 ms |
| Maximum | 113.428 ms | 6.620 ms |

## Prerequisites

Before drawing further conclusions, this study
requires an understanding of:

- Clock semantics and time measurement
- C++ threads and the standard library
- Linux process and thread scheduling
- Node.js timers, libuv, and the event loop
- Statistical analysis and measurement limitations

## Limitations

The original measurements were collected in
an uncontrolled Linux environment.

The available data cannot establish the cause
of individual delays, predict worst-case latency,
or determine which programming language is faster.

## Provenance

The original source files, datasets, and
visualizations were migrated from the
mariodotdev profile repository.

[Original laboratory](https://github.com/mariodotdev/mariodotdev/tree/20ceb0a6ac3c93f360e4cc64db8378ae4c704217/lab)

The original CSV files have been preserved
without modification.

## Next steps

- Review both measurement implementations.
- Document the underlying runtime mechanisms.
- Define a controlled measurement methodology.
- Improve reproducibility and automated validation.
- Develop an interactive presentation of the results.