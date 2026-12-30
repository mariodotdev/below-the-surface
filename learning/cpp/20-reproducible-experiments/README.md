
# Reproducible Performance Experiments

## Objective

Establish a repeatable, traceable, and verifiable
workflow for collecting and analyzing performance data.

## Concepts

- Experimental design
- Repeatability and reproducibility
- Environmental metadata
- Source provenance
- CPU affinity
- Automated correctness verification
- Raw data preservation
- Statistical analysis
- Data integrity

## Protocol

1. Select an available logical CPU.
2. Preserve the measurement source and analysis scripts.
3. Record the experimental environment.
4. Execute the analysis unit tests.
5. Compile the reference timing program.
6. Collect five separate measurement runs.
7. Validate dataset structure and sample counts.
8. Analyze latency distributions.
9. Generate and verify a SHA-256 integrity manifest.
10. Finalize the manifest after successful verification.

## Usage

Run the following command from the repository root:

    bash learning/cpp/20-reproducible-experiments/run.sh CPU_ID

Example:

    bash learning/cpp/20-reproducible-experiments/run.sh 1

The selected logical CPU must belong to the current
process affinity mask.

Available CPU identifiers can be inspected with:

    taskset -pc $$

Results are stored in a unique directory under:

    ~/Experiments/below-the-surface/

Previous experimental results are not overwritten.

## Output Artifacts

| Artifact | Purpose |
| --- | --- |
| `metadata.txt` | Experimental environment and execution configuration |
| `tests.txt` | Automated unit test results |
| `summary.txt` | Statistical analysis |
| `source/` | Snapshots of the source and analysis scripts |
| `data/` | Raw measurement datasets |
| `SHA256SUMS` | File integrity manifest |

## Interpretation

A reproducible procedure enables independent
inspection, verification, and repetition of an
experiment.

It does not guarantee identical execution times
across different runs or hardware configurations.

The experimental procedure and its measured
outcomes must be evaluated separately.

## Input Validation and Integrity

The selected logical CPU must belong to the current
process affinity mask.

The statistical analysis rejects malformed datasets
rather than silently ignoring invalid records.

The integrity manifest is initially generated as
`SHA256SUMS.tmp` and finalized as `SHA256SUMS` only
after successful verification.

Checksums verify file integrity against the manifest
but do not independently establish authenticity.

## Source Provenance

The workflow preserves copies of the source files
and analysis scripts used during the experiment.

The recorded Git commit and working tree status
provide additional context for source provenance.

The preserved executable hash identifies the binary
used during that run. The temporary executable
itself is not retained.

The source snapshot supports inspection and
reanalysis. Running the experimental orchestration
script requires the original repository structure.

Historical measurements and verification results
are retained separately from subsequent runs.

---

## Initial Experimental Run

Date: 2026-12-29

Run identifier: `run-20261229T160303Z-pVNDm6`

### Execution Configuration

- OS: Ubuntu 26.04 LTS
- Architecture: x86-64
- Processor: Intel Core i7-8565U
- Compiler: GCC 15.2.0
- Language standard: C++17
- Optimization level: -O2
- Selected logical CPU: 1
- Requested delay: 1 ms
- Deadline: 2 ms

### Verification Results

| Verification | Result |
| --- | ---: |
| Measurement runs | 5/5 completed |
| Samples per run | 1024 |
| Total recorded samples | 5120 |
| Analysis unit tests | 6/6 passed |
| SHA-256 file checks | 12/12 passed |
| Dataset validation | Passed |
| Compilation | Successful |

### Recorded Results

All durations are expressed in milliseconds.

| Run | Median | P99 | Maximum | Deadline misses |
| ---: | ---: | ---: | ---: | ---: |
| 1 | 1.088494 | 1.376879 | 5.526036 | 7 |
| 2 | 1.089501 | 1.329754 | 4.221980 | 4 |
| 3 | 1.090419 | 1.137781 | 3.611772 | 2 |
| 4 | 1.090815 | 1.236307 | 3.976179 | 4 |
| 5 | 1.093249 | 1.434483 | 4.312831 | 5 |

### Aggregate Observations

- Total observations: 5120
- Deadline: 2 ms
- Deadline misses: 22
- Observed deadline miss rate: 0.4297%
- Maximum observed latency: 5.526036 ms
- Difference between the smallest and largest
  run medians: approximately 4.755 microseconds.

The independently repeated analysis produced
the same numerical results.

All twelve files listed in the integrity
manifest passed verification.

CPU affinity alone did not eliminate timing
variability or deadline violations.

---

## Post-Review Validation

Date: 2026-12-29

Run identifier: `run-20261229T165756Z-9s7HdN`

Following the technical review, the experimental
workflow was executed successfully using the
system-provided Python 3.14.4 interpreter.

### Execution Configuration

- OS: Ubuntu 26.04 LTS
- Kernel: 7.0.0-31-generic
- Architecture: x86-64
- Processor: Intel Core i7-8565U
- Compiler: GCC 15.2.0
- Language standard: C++17
- Optimization level: -O2
- Python: 3.14.4
- Selected logical CPU: 1
- Requested delay: 1 ms
- Deadline: 2 ms

### Verification Results

| Verification | Result |
| --- | ---: |
| Measurement runs | 5/5 completed |
| Samples per run | 1024 |
| Total recorded samples | 5120 |
| Analysis unit tests | 14/14 passed |
| SHA-256 file checks | 12/12 passed |
| Dataset validation | Passed |
| Compilation | Successful |
| Process exit status | 0 |

### Recorded Results

All durations are expressed in milliseconds.

| Run | Median | P99 | Maximum | Deadline misses |
| ---: | ---: | ---: | ---: | ---: |
| 1 | 1.099965 | 1.603387 | 4.131633 | 8 |
| 2 | 1.078380 | 1.749798 | 4.425664 | 5 |
| 3 | 1.081774 | 1.618075 | 4.137350 | 7 |
| 4 | 1.132975 | 1.654184 | 3.763627 | 7 |
| 5 | 1.147471 | 1.464803 | 4.581110 | 7 |

### Aggregate Observations

- Total observations: 5120
- Deadline: 2 ms
- Deadline misses: 34
- Observed deadline miss rate: 0.6641%
- Maximum observed latency: 4.581110 ms
- Difference between the smallest and largest
  run medians: approximately 69.091 microseconds.

All five runs exhibited P99 values below 2 ms.
However, every run contained deadline violations.

A percentile below a deadline does not guarantee
that all observations satisfy that deadline.

Input validation, dataset analysis, source
preservation, and integrity verification completed
successfully.

The revised checksum manifest finalization
procedure was introduced after this recorded run.

---

## Final Integrity Validation

Date: 2026-12-29

Run identifier: `run-20261229T170641Z-jtOuui`

The experimental workflow was executed again after
introducing the revised checksum manifest
finalization procedure and explicitly configuring
the target delay for statistical analysis.

### Verification Results

| Verification | Result |
| --- | ---: |
| Bash syntax validation | Passed |
| Analysis unit test stage | Passed |
| Measurement runs | 5/5 completed |
| Samples per run | 1024 |
| Total recorded samples | 5120 |
| Dataset validation | Passed |
| SHA-256 file checks | 12/12 passed |
| Manifest finalization | Successful |
| Process exit status | 0 |

The final execution confirmed that the revised
workflow completed successfully.

This run was performed to verify the experimental
infrastructure. Its statistical results are not
included in the historical comparison reported above.

---

## Findings

The experimental workflow successfully preserved
source files, environmental metadata, raw
measurements, test results, and statistical summaries.

The strengthened input validation improves dataset
reliability without changing the historical
observations.

Latency distributions varied between executions,
despite using the same reference machine and
nominal experimental configuration.

CPU affinity did not eliminate timing variability
or deadline violations.

Successful execution of the workflow does not
establish deterministic scheduling or real-time
execution guarantees.

## Reproducibility Status

The procedure has been successfully executed
multiple times on the reference machine.

The measurement process, statistical analysis,
dataset validation, and integrity verification
have been tested successfully.

Independent reproduction on additional hardware
and software configurations has not yet been
performed.

## Limitations

- CPU affinity does not provide exclusive CPU access.
- CPU frequency and thermal conditions are not fully controlled.
- Interrupts and background activity may influence execution times.
- Consecutive observations are not assumed to be statistically independent.
- Observed maxima do not establish worst-case latency bounds.
- Checksums do not independently establish file authenticity.
- The procedure does not establish bit-for-bit reproducibility of compiled executables.

The experimental results must be interpreted
within the documented environment.

## References

- [Reproducible Builds — Definition](https://reproducible-builds.org/docs/definition/)
- [Linux sched(7)](https://man7.org/linux/man-pages/man7/sched.7.html)
- [Linux sched_setaffinity(2)](https://man7.org/linux/man-pages/man2/sched_setaffinity.2.html)
- [Linux taskset(1)](https://man7.org/linux/man-pages/man1/taskset.1.html)
- [NIST — Engineering Statistics Handbook](https://www.itl.nist.gov/div898/handbook/)
