# System Monitor

```bash
build/presets/gcc-debug/bin/system_monitor
build/presets/gcc-debug/bin/system_monitor "$$"
```

Read selected fields from Linux /proc/PID/status; the default is the monitor
itself. Numeric PID validation prevents path traversal. A process may disappear,
be inaccessible or change while being observed; the output is a snapshot, not
a synchronized system-wide measurement. No privileges or background daemon
are required. The test checks the presence of the thread metric.
