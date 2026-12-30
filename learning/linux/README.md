# Linux Systems Programming (Group I)

Build with the repository's GCC Debug preset. Run the following from the root:

```bash
cmake --preset gcc-debug
cmake --build --preset gcc-debug --parallel 4
lab=build/presets/gcc-debug/bin/linux_lab
"$lab" elf
"$lab" fd
"$lab" process
"$lab" memory
"$lab" epoll
"$lab" observe
```

| Lesson | Exercise | What to observe |
| --- | --- | --- |
| I1 — ELF and linking | `elf`; `readelf -h -l -S "$lab"`; `nm -C "$lab"` | ELF class, segments versus sections, symbols; use `objdump -d "$lab"` to inspect instructions. |
| I2 — System calls and descriptors | `fd` | A pipe transfers a byte; both descriptors have a lifetime and are released by RAII. |
| I3 — Processes and signals | `process` | fork creates a child, exec replaces its image, wait reaps it; signal 0 checks existence/permission rather than delivering a signal. |
| I4 — Virtual memory | `memory` | mmap, page-sized writes, minor faults and munmap; fault counts are observations, not fixed expectations. |
| I5 — Nonblocking I/O | `epoll` | Readiness notification on a pipe does not promise that arbitrary future operations will complete without blocking. |
| I6 — Observability | `observe` | Inspect process metrics with procfs; compare `strace -c "$lab" fd` and `perf stat "$lab" memory` if installed and permitted. |

Process address spaces, descriptor tables and scheduling are distinct concepts.
Threads share the process address space. A syscall crosses the user/kernel
boundary; a library call need not. Inspect dynamic dependencies using
`readelf -d "$lab"`. Use tracing only for programs you control; tracing
introduces overhead and perf events may be restricted by host policy.

The [source](linux_lab.cpp) uses the [shared RAII utilities](../../include/bts/linux.hpp).
The six functional tests validate observable behavior, not architecture-specific
addresses, page fault counts or timing.
