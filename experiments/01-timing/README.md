
# Timing and Scheduling

**Status: Exploratory experimental study — paired measurement protocol validated**

## Research Question

What determines when a program resumes execution
after requesting a one-millisecond delay?

This study investigates the relationship between
timer semantics, runtime execution models, Linux
scheduling, and observed timing variability.

It examines the elapsed durations of a blocking
C++ sleep operation and an asynchronous Node.js
timer under documented experimental conditions.

It is not a general benchmark of programming
language performance.

## Concepts

- Monotonic clocks
- High-resolution time measurement
- Blocking thread operations
- Asynchronous timers
- Linux scheduling
- Node.js event loop
- V8 and libuv
- Timing variability
- Tail latency
- Deadline compliance
- Experimental reproducibility

## Repository Structure

| Directory | Purpose |
| --- | --- |
| `src/` | Original measurement implementations |
| `data/` | Original historical datasets |
| `analysis/` | Statistical tools and experimental orchestration |
| `figures/` | Original experimental visualizations |
| [`results/`](results/README.md) | Archived experimental workflows and verified results |

The original measurement programs and datasets
are preserved without modification.

The original `analysis/summary.py` implementation
is retained as a historical reference.

The current statistical analysis implementation
is maintained in [lesson 19](../../learning/cpp/19-latency-jitter-percentiles/README.md)
of the C++ learning path.

## Measurement Semantics

### C++

The C++ implementation measures elapsed time around
a blocking `std::this_thread::sleep_for` operation
using `std::chrono::steady_clock`.

Each iteration requests a delay of one millisecond.

The measured duration includes the requested sleep
interval and any additional time before the calling
thread resumes execution and reads the clock again.

### Node.js

The Node.js implementation registers successive
asynchronous timers using `setTimeout`.

Elapsed time is measured using
`process.hrtime.bigint()`.

Each observation represents the interval between
the initial clock reading immediately before timer
registration and the clock reading inside the
corresponding callback.

### Execution Model Differences

| Property | C++ | Node.js |
| --- | --- | --- |
| Waiting mechanism | Blocking thread sleep | Asynchronous timer |
| Timing API | `sleep_for` | `setTimeout` |
| Measurement clock | `steady_clock` | `hrtime.bigint()` |
| Event loop | Not used | Used |
| Linux scheduling dependency | Yes | Yes |

The two implementations have different semantics
and must not be interpreted as interchangeable
benchmarks of programming language performance.

---

## Historical Measurements

The original exploratory datasets contain 1024
observations for each implementation.

| Metric | C++ | Node.js |
| --- | ---: | ---: |
| Observations | 1024 | 1024 |
| Median (ms) | 1.085554 | 1.088351 |
| P99 (ms) | 2.179739 | 2.972816 |
| Maximum (ms) | 113.427928 | 6.619794 |
| Deadline misses at 2 ms | 14 | 13 |
| Deadline misses at 10 ms | 1 | 0 |
| Observations below 1 ms | 0 | 2 |

### Historical Outliers

The largest C++ observation occurred at sample 405,
with an elapsed duration of 113.427928 ms.

The original Node.js dataset contains two measured
intervals below the requested one-millisecond delay.

| Sample | Elapsed duration |
| ---: | ---: |
| 353 | 56.652 us |
| 408 | 61.537 us |

The causes of these individual observations have
not been established.

All observations remain preserved without filtering.

The original measurements were collected without
the controls introduced by the subsequent paired
measurement protocol.

### Historical Datasets

- [C++ observations](data/cpp.csv)
- [Node.js observations](data/node.csv)
- [SHA-256 integrity manifest](data/SHA256SUMS)

---

## Runtime and System Call Investigation

Date: 2026-12-29

### Reference Environment

- Processor: Intel Core i7-8565U
- Architecture: x86-64
- OS: Ubuntu 26.04 LTS
- Kernel: 7.0.0-31-generic
- Compiler: GCC 15.2.0
- C++ standard: C++17
- Node.js: 22.22.1
- V8: 12.4.254.21-node.35
- libuv: 1.51.0

### Observed System Calls

The original implementations were inspected
using `strace`.

| Implementation | System call | Calls |
| --- | --- | ---: |
| C++ | `clock_nanosleep` | 1024 |
| Node.js | `epoll_pwait` | 1905 |

The C++ implementation uses a blocking thread sleep.

The Node.js implementation registers asynchronous
timers processed through its event loop. The
observed Linux polling mechanism uses `epoll_pwait`.

The system call counts are limited to the selected
trace filters and the observed executions.

They do not represent total runtime overhead,
relative efficiency, or individual timer latency.

System call tracing was performed for behavioral
inspection rather than performance measurement.

The tracing instrumentation may alter execution
timing.

---

## Paired Measurement Protocol

The experimental protocol consists of six paired
rounds, with alternating execution order between
the C++ and Node.js implementations.

Each execution requests a one-millisecond delay
and collects 1024 elapsed-time observations.

### Experimental Configuration

| Parameter | Value |
| --- | --- |
| Paired rounds | 6 |
| Executions per implementation | 6 |
| Total executions | 12 |
| Observations per execution | 1024 |
| Observations per implementation | 6144 |
| Total observations | 12288 |
| Requested delay | 1 ms |
| Deadline | 2 ms |
| Selected logical CPU | 1 |
| C++ standard | C++17 |
| Optimization level | -O2 |
| Measurement instrumentation | None |

Both implementations are launched with the same
selected logical CPU affinity.

Each execution starts a separate process.

The protocol does not apply additional warm-up
iterations or discard initial observations.

Alternating execution order balances which
implementation is executed first.

### Execution Order

| Round | First | Second |
| ---: | --- | --- |
| 1 | C++ | Node.js |
| 2 | Node.js | C++ |
| 3 | C++ | Node.js |
| 4 | Node.js | C++ |
| 5 | C++ | Node.js |
| 6 | Node.js | C++ |

### Requirements

- Linux
- GCC with C++17 support
- Node.js
- Python 3
- Bash
- Git
- Linux CPU affinity and system inspection tools
- SHA-256 checksum utilities

### Usage

From the repository root:

    bash experiments/01-timing/analysis/run-paired.sh 1

The selected logical CPU must belong to the current
process affinity mask.

Available logical CPUs can be inspected with:

    taskset -pc $$

CPU topology can be inspected with:

    lscpu -e=CPU,CORE,SOCKET,NODE

The script validates its arguments, preserves
source snapshots, records environmental metadata,
executes the analysis unit tests, compiles the
C++ program, and validates every measurement
dataset.

Results are stored in a unique directory under:

    ~/Experiments/below-the-surface/

Historical datasets and previous experimental
results are not overwritten.

See the [experimental orchestration script](analysis/run-paired.sh)
for the complete implementation.

---

## Statistical Methodology

All raw observations are stored as integer
nanoseconds.

The median is calculated using the conventional
sample median.

Percentiles are calculated using the nearest-rank
method.

A deadline miss is an observation strictly greater
than the configured two-millisecond threshold.

A below-target observation is an elapsed duration
strictly less than the requested one-millisecond
interval.

Run-level statistics are reported separately
for each execution.

The median of run medians is a descriptive summary
of the individual run medians. It is not the median
of the pooled raw observations.

Similarly, the reported P99 ranges describe the
individual run percentiles rather than a pooled
P99 value.

---

## Recorded Paired Experiment

Date: 2026-12-29

Run identifier:

    paired-20261229T171013Z-plrSlK

### Recorded Environment

- Processor: Intel Core i7-8565U
- Physical cores: 4
- Logical CPUs: 8
- Architecture: x86-64
- OS: Ubuntu 26.04 LTS
- Kernel: 7.0.0-31-generic
- Compiler: GCC 15.2.0
- Language standard: C++17
- Optimization level: -O2
- Node.js: 22.22.1
- V8: 12.4.254.21-node.35
- libuv: 1.51.0
- Python: 3.14.4
- Selected logical CPU: 1
- Observed launcher scheduling policy: SCHED_OTHER
- Observed launcher scheduling priority: 0

Logical CPUs 1 and 5 belong to the same physical
core on the reference machine.

The selected affinity does not reserve the
physical core or its shared resources.

### Verification Results

| Verification | Result |
| --- | ---: |
| Analysis unit tests | 14/14 passed |
| Paired rounds | 6/6 completed |
| Measurement executions | 12/12 completed |
| Dataset validation | Passed |
| Samples per dataset | 1024 |
| Total observations | 12288 |
| SHA-256 file checks | 22/22 passed |
| Manifest finalization | Successful |
| Process exit status | 0 |
| Statistical summary reproduction | Passed |

### Recorded C++ Results

All durations are expressed in milliseconds.

| Round | Median | P99 | Maximum | Below target | Deadline misses |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 1.0945995 | 2.331833 | 3.960683 | 0 | 16 |
| 2 | 1.1412815 | 1.450737 | 4.206167 | 0 | 5 |
| 3 | 1.0630460 | 1.611304 | 4.413798 | 0 | 6 |
| 4 | 1.1367435 | 1.416344 | 2.828986 | 0 | 3 |
| 5 | 1.1459125 | 1.415014 | 4.827985 | 0 | 3 |
| 6 | 1.0960495 | 1.476196 | 3.673689 | 0 | 5 |

### Recorded Node.js Results

All durations are expressed in milliseconds.

| Round | Median | P99 | Maximum | Below target | Deadline misses |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 1.1380290 | 1.996424 | 4.507983 | 16 | 10 |
| 2 | 1.1064310 | 1.556541 | 4.239546 | 26 | 3 |
| 3 | 1.1988700 | 1.572071 | 4.650171 | 25 | 4 |
| 4 | 1.2701725 | 1.584113 | 4.393316 | 31 | 1 |
| 5 | 1.2769765 | 1.586563 | 4.513186 | 37 | 2 |
| 6 | 1.2770305 | 1.597717 | 4.448939 | 34 | 1 |

### Aggregate Observations

| Metric | C++ | Node.js |
| --- | ---: | ---: |
| Observations | 6144 | 6144 |
| Median of run medians (ms) | 1.116397 | 1.234521 |
| Minimum run median (ms) | 1.063046 | 1.106431 |
| Maximum run median (ms) | 1.145913 | 1.277031 |
| Minimum run P99 (ms) | 1.415014 | 1.556541 |
| Maximum run P99 (ms) | 2.331833 | 1.996424 |
| Maximum observed duration (ms) | 4.827985 | 4.650171 |
| Below-target observations | 0 | 169 |
| Below-target rate | 0.0000% | 2.7507% |
| Deadline misses | 38 | 21 |
| Observed deadline miss rate | 0.6185% | 0.3418% |

All aggregate values are descriptive statistics
derived from the recorded measurement summaries.

### Recorded Artifacts

The complete paired experiment is available in
the [archived result directory](results/paired-20261229T171013Z-plrSlK/).

- [Environmental metadata](results/paired-20261229T171013Z-plrSlK/metadata.txt)
- [Unit test results](results/paired-20261229T171013Z-plrSlK/tests.txt)
- [Execution order](results/paired-20261229T171013Z-plrSlK/order.csv)
- [Run-level comparison](results/paired-20261229T171013Z-plrSlK/comparison.csv)
- [Statistical summary](results/paired-20261229T171013Z-plrSlK/summary.txt)
- [Source snapshots](results/paired-20261229T171013Z-plrSlK/source/)
- [Raw measurement datasets](results/paired-20261229T171013Z-plrSlK/data/)
- [SHA-256 integrity manifest](results/paired-20261229T171013Z-plrSlK/SHA256SUMS)

---

## Findings

### Typical Latency

The C++ implementation exhibited a lower median
in five of the six paired rounds.

The median of the six paired differences between
Node.js and C++ run medians was approximately
132.247 microseconds.

This observation applies to the recorded
experimental configuration.

It does not establish a general performance
advantage for either programming language.

### Tail Latency

The relative ordering of P99 values varied
between rounds.

Although the C++ implementation exhibited lower
P99 values in four of the six rounds, it also
recorded the largest run P99 and the largest
individual observation of the paired experiment.

Typical latency and tail latency must therefore
be evaluated separately.

### Deadline Compliance

The C++ implementation recorded 38 observations
above the two-millisecond deadline.

The Node.js implementation recorded 21 such
observations.

Node.js recorded fewer deadline misses in each
of the six paired rounds.

Lower median latency did not imply fewer
deadline violations in this experiment.

### Below-Target Observations

The C++ implementation recorded no observations
below the requested one-millisecond duration.

The Node.js implementation recorded 169 such
observations, distributed across all six rounds.

The phenomenon previously observed in the
historical Node.js dataset was therefore also
observed in the paired measurement protocol.

Timer granularity, runtime clock handling,
and event loop behavior are possible subjects
for further investigation.

The underlying cause of individual below-target
observations has not been established.

### Execution Order

Both implementations were executed first in
three of the six measurement rounds.

The available observations do not isolate
the effect of execution order from other
environmental variables.

---

## Experimental Results Archive

The completed experimental workflows are indexed
in the [Experimental Results Archive](results/README.md).

The archive preserves four successful experimental
workflows alongside their corresponding source
snapshots, metadata, analysis results, raw
measurements, and integrity manifests.

| Experimental workflow | Observations | SHA-256 checks |
| --- | ---: | ---: |
| [Initial experimental run](results/run-20261229T160303Z-pVNDm6/) | 5120 | 12 |
| [Post-review validation](results/run-20261229T165756Z-9s7HdN/) | 5120 | 12 |
| [Final integrity validation](results/run-20261229T170641Z-jtOuui/) | 5120 | 12 |
| [Paired C++ and Node.js experiment](results/paired-20261229T171013Z-plrSlK/) | 12288 | 22 |
| **Total** | **27648** | **58** |

The 2048 original historical observations remain
stored separately in `data/`.

### Archive Verification

All four completed experimental workflows were
copied from the local experimental workspace
into the repository archive.

File integrity was verified both before and
after archival.

All 58 files listed in the four integrity
manifests passed verification.

The original experimental directories remain
preserved in the local experimental workspace.

The archive contains completed workflows only.

Incomplete attempts are retained separately in
the local experimental workspace.

---

## Reproducibility and Data Integrity

The workflow preserves the following artifacts:

| Artifact | Purpose |
| --- | --- |
| `metadata.txt` | Recorded experimental environment |
| `tests.txt` | Analysis unit test results |
| `order.csv` | Actual execution order |
| `comparison.csv` | Run-level statistical summaries |
| `summary.txt` | Detailed statistical analysis |
| `source/` | Preserved source and analysis scripts |
| `data/` | Raw measurement datasets |
| `SHA256SUMS` | File integrity manifest |

The execution order and comparison artifacts
are specific to the paired measurement protocol.

The revised workflow generates its manifest
as `SHA256SUMS.tmp`.

After successful verification, it is finalized
as `SHA256SUMS`.

Earlier archived workflows preserve the manifest
generation procedure used at the time of execution.

### Integrity Verification

From an archived result directory:

    sha256sum -c SHA256SUMS

Checksums verify file integrity against the
manifest. They do not independently establish
file authenticity.

### Statistical Reanalysis

From the root of the repository:

    cd experiments/01-timing/results/paired-20261229T171013Z-plrSlK

Reproduce the statistical analysis:

    python3 -B source/analyze.py data/round-*.csv \
        --target-ns 1000000 \
        --deadline-ns 2000000

Compare the reproduced output with the preserved
statistical summary:

    python3 -B source/analyze.py data/round-*.csv \
        --target-ns 1000000 \
        --deadline-ns 2000000 |
        diff -u summary.txt -

### Reanalysis Verification

The statistical analysis was successfully repeated
using the archived source snapshots and raw
measurement datasets.

The reproduced output matched the preserved
`summary.txt` without differences.

This establishes successful reproduction of the
recorded statistical analysis on the reference
environment.

It does not establish identical timing behavior
when repeating the measurement procedure.

### Source Provenance

The recorded Git HEAD for the paired experiment
was:

    26e489dfa6ed3ee84c747d5dec39451b4f5de046

The working tree contained uncommitted changes
and untracked files during the experiment.

The Git commit identifier alone therefore does
not identify every file used during execution.

The preserved source snapshots and their
checksums provide the corresponding source
evidence for this experimental run.

The temporary compiled executable is not
retained. Its SHA-256 fingerprint is recorded
in the environmental metadata.

The source snapshot supports inspection and
reanalysis of the archived results. Re-executing
the orchestration script requires the documented
repository structure.

---

## Limitations

- The study evaluates two specific waiting mechanisms,
  not general programming language performance.

- CPU affinity does not provide exclusive CPU access.

- Node.js process affinity may also constrain
  runtime-managed worker threads.

- CPU frequency, thermal conditions, interrupts,
  and background activity are not fully controlled.

- The alternating execution order does not eliminate
  time-dependent environmental effects.

- Consecutive observations are not assumed to be
  statistically independent.

- Initial observations are retained. Runtime warm-up
  effects are not independently controlled.

- Only one reference hardware and software
  configuration has been investigated.

- Independent measurement reproduction on other
  machines has not yet been performed.

- The causes of individual historical outliers
  and below-target observations remain unresolved.

- Observed maxima do not establish worst-case
  latency bounds.

- The results do not establish deterministic
  scheduling or real-time execution guarantees.

---

## Conclusion

Requesting a one-millisecond delay does not
necessarily result in an observed elapsed time
of exactly one millisecond.

The observed timing distributions reflect
different waiting mechanisms, runtime behavior,
operating system scheduling, and environmental
conditions.

The paired experiment demonstrates that
typical latency, tail latency, and deadline
compliance are distinct properties.

The principal outcome of this study is a
documented and repeatable experimental procedure,
together with an explicit interpretation of
its observations and limitations.

The preserved experimental archives support
inspection, integrity verification, and
statistical reanalysis of the recorded data.

Further conclusions require additional
experiments and independent reproduction.

## Historical Provenance

The original source files, datasets, and
visualizations were migrated from the
mariodotdev profile repository.

[Original laboratory](https://github.com/mariodotdev/mariodotdev/tree/20ceb0a6ac3c93f360e4cc64db8378ae4c704217/lab)

The original CSV files remain preserved without
modification.

## Related Learning Material

- [C++ and Systems Programming](../../learning/cpp/README.md)
- [Clock Resolution and Sleep](../../learning/cpp/09-clock-resolution-sleep/README.md)
- [Threads and Concurrency](../../learning/cpp/10-threads-concurrency/README.md)
- [Linux Scheduler](../../learning/cpp/14-linux-scheduler/README.md)
- [CPU Affinity and Scheduling](../../learning/cpp/18-cpu-affinity-scheduling/README.md)
- [Latency, Jitter and Percentiles](../../learning/cpp/19-latency-jitter-percentiles/README.md)
- [Reproducible Performance Experiments](../../learning/cpp/20-reproducible-experiments/README.md)

## References

- [C++ — std::this_thread::sleep_for](https://en.cppreference.com/w/cpp/thread/sleep_for)
- [C++ — std::chrono::steady_clock](https://en.cppreference.com/w/cpp/chrono/steady_clock)
- [Node.js — Timers](https://nodejs.org/api/timers.html)
- [Node.js — Process](https://nodejs.org/api/process.html)
- [Node.js — Event Loop](https://nodejs.org/en/learn/asynchronous-work/event-loop-timers-and-nexttick)
- [libuv — Timer Handle](https://docs.libuv.org/en/v1.x/timer.html)
- [Linux — clock_nanosleep(2)](https://man7.org/linux/man-pages/man2/clock_nanosleep.2.html)
- [Linux — epoll_wait(2)](https://man7.org/linux/man-pages/man2/epoll_wait.2.html)
- [Linux — sched(7)](https://man7.org/linux/man-pages/man7/sched.7.html)
- [NIST — Engineering Statistics Handbook](https://www.itl.nist.gov/div898/handbook/)

---

[Experimental Studies](../README.md) |
[Experimental Results Archive](results/README.md) |
[Back to Below the Surface](../../README.md)
