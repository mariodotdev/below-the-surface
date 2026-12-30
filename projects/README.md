# Practical Projects (Group M)

Five small, independent systems-oriented projects. These are educational
implementations, not production services or hard-real-time guarantees.

| Project | Core ideas |
| --- | --- |
| [01 — Periodic scheduler](01-periodic-scheduler/README.md) | Monotonic time, periodic deadlines, drift |
| [02 — System monitor](02-system-monitor/README.md) | Linux procfs and process inspection |
| [03 — Task executor](03-task-executor/README.md) | Work queues, synchronization, thread lifetime |
| [04 — Epoll server](04-epoll-server/README.md) | Nonblocking sockets and readiness |
| [05 — Measurement toolkit](05-measurement-toolkit/README.md) | Strict CSV, percentiles and reproducibility |

Build using the root presets. Tests are registered under the `advanced.`
namespace. Benchmark with Release binaries without sanitizer instrumentation.
