# Periodic Scheduler

```bash
build/presets/gcc-release/bin/periodic_scheduler relative 128 1000
build/presets/gcc-release/bin/periodic_scheduler absolute 128 1000
```

Arguments: mode, sample count, period in microseconds. The relative mode waits
a fresh period each iteration; the absolute mode sleeps until recurring
deadlines on a monotonic clock. CSV records sample index, interval, lateness
relative to the scheduled wait deadline, and cumulative drift relative to the
ideal schedule, in nanoseconds. Negative drift/lateness is representable.
The implementation bounds input and duration. It does not busy-spin, skip
missed deadlines or promise real-time execution. Test the drift identity rather
than requiring a particular latency.
