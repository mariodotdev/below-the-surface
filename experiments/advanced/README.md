# Advanced Experimental Studies (Group K)

These studies extend the original [timing experiment](../01-timing/README.md).
They measure observable behavior without treating timing differences as
universal properties or CI pass/fail criteria.

| Study | Conditions | Main observation |
| --- | --- | --- |
| K1 / 02 — Periodic latency | relative vs absolute | Inter-arrival interval distribution |
| K2 / 03 — Deadline drift | relative vs absolute | Cumulative deviation from ideal deadlines |
| K3 / 04 — CPU contention | idle vs same-CPU load | Effect of a competing runnable process |
| K4 / 05 — Atomic contention | shared vs separate counters | Duration of a fixed two-thread workload |
| K5 / 06 — Event-loop delay | idle vs synchronous work | Node timer interval distribution |
| K6 / 07 — Allocation and locality | allocate/reuse; row/column | Separate contrasts for allocation and traversal |

## Reproduce

```bash
cmake --preset gcc-release
cmake --build --preset gcc-release --parallel 4
cpu=$(python3 -c 'import os; print(min(os.sched_getaffinity(0)))')
python3 -B experiments/advanced/run.py --study all --cpu "$cpu" --samples 128 --rounds 5
```

Each invocation writes to a unique directory under
`~/Experiments/below-the-surface/advanced/` unless overridden with `--output`.
Alternating condition order reduces order bias but does not eliminate warmup
or background activity. Only study 04 pins the measurement and load processes
to the selected logical CPU. The runner restores its affinity and terminates
the load process even on failure. Studies 05 and 07 have one duration per
condition per round; compare across rounds, not within-run p99. Study 07's
row/column iterations are capped at 16 per run. Metadata records platform,
CPU affinity, runtime versions and binary hashes. Record compiler version,
flags, CPU topology, power policy and workload separately for research-grade
comparisons. The exact compiled binaries are not included.

Each successful run contains raw CSVs, source snapshots, metadata, summary and
a SHA-256 manifest. The runner validates sample counts and generates a manifest
only after successful collection. Failed runs are explicitly incomplete.
Use the [measurement toolkit](../../projects/05-measurement-toolkit/README.md)
to check a run. Repeated observations on one machine do not establish causal
or cross-platform conclusions. Do not compare sanitizer-instrumented timing
against regular Release measurements.

## Recorded smoke validation

The [results directory](results/README.md) contains a completed 42-dataset
smoke run with verified hashes. It is an executable example of the protocol,
not a performance ranking or a replacement for the author's original evidence.
