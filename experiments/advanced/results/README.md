# Recorded smoke run

[reference-smoke](reference-smoke/metadata.json) is a real execution of
all six studies with 32 requested samples and three rounds, using GCC
14.2.0 Release (`-O3 -DNDEBUG`, C++20) and Node 24.24.0 in the delivery
validation environment. This is not a measurement on the author's laptop.
It demonstrates the collection procedure, not statistically robust
performance conclusions. Study 05 and 07 have one duration per round.
The source snapshots and all 42 datasets are preserved.

```bash
python3 -B projects/05-measurement-toolkit/measure.py verify experiments/advanced/results/reference-smoke
```

[Summary](reference-smoke/summary.json) contains the observations and
statistics for every condition. The recorded metadata identifies the actual
execution platform and binaries.
