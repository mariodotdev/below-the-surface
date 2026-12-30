
# Experimental Results Archive

This directory preserves the successful experimental
workflows associated with the timing and scheduling
study.

The archived results are distinct from the original
historical datasets stored in `../data/`.

## Recorded Experiments

| Experiment | Observations | Integrity checks |
| --- | ---: | ---: |
| [Initial experimental run](run-20261229T160303Z-pVNDm6/) | 5120 | 12 |
| [Post-review validation](run-20261229T165756Z-9s7HdN/) | 5120 | 12 |
| [Final integrity validation](run-20261229T170641Z-jtOuui/) | 5120 | 12 |
| [Paired C++ and Node.js experiment](paired-20261229T171013Z-plrSlK/) | 12288 | 22 |
| **Total** | **27648** | **58** |

## Archive Contents

Each successful experimental workflow preserves:

- Raw measurement datasets.
- Environmental metadata.
- Source code snapshots.
- Analysis scripts.
- Automated test results.
- Statistical summaries.
- SHA-256 integrity manifests.

The paired experiment additionally preserves
the execution order and per-run comparison metrics.

## Integrity Verification

From an individual result directory:

    sha256sum -c SHA256SUMS

The manifests verify the integrity of the archived
files relative to their recorded checksums.

They do not independently establish authenticity.

## Statistical Reanalysis

From the paired experiment directory:

    python3 -B source/analyze.py data/round-*.csv \
        --target-ns 1000000 \
        --deadline-ns 2000000

The preserved sources support inspection and
statistical reanalysis of the archived observations.

Running the experimental orchestration scripts
requires the original repository structure.

## Archival Policy

- Preserve raw observations without filtering.
- Preserve successful experimental runs separately.
- Retain the source snapshots used for each run.
- Do not overwrite previous experimental results.
- Document changes to the experimental methodology.
- Distinguish integrity verification from authenticity.

Incomplete execution attempts are retained separately
in the local experimental workspace and are not
included in this archive of completed workflows.

## Limitations

The archived observations were collected on a
specific reference hardware and software
configuration.

The results do not establish deterministic
scheduling, worst-case latency bounds, or
general programming language performance rankings.

## Related Documentation

- [Timing and Scheduling](../README.md)
- [Latency, Jitter and Percentiles](../../../learning/cpp/19-latency-jitter-percentiles/README.md)
- [Reproducible Performance Experiments](../../../learning/cpp/20-reproducible-experiments/README.md)
