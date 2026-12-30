# Measurement Toolkit

```bash
python3 -B projects/05-measurement-toolkit/measure.py stats experiments/01-timing/data/cpp.csv
python3 -B projects/05-measurement-toolkit/measure.py verify experiments/advanced/results/reference-smoke
```

Use `--column drift_ns` for signed drift measurements. CSV inputs must contain
the requested numeric column, valid integer data and at least one sample.
The toolkit uses the ordinary median and nearest-rank p95/p99. Percentiles of
tiny samples are not robust tail estimates. Its manifest verifies the full
file set, detecting unexpected, missing or changed files. Manifests provide
integrity, not authenticity. Tests include malformed CSV and tampering.
