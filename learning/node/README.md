# Node.js Internals (Group J)

Run each mode with Node.js 22 or newer; no npm packages are required.

```bash
for mode in execution memory event-loop io workers diagnostics; do
    node learning/node/runtime.mjs "$mode"
done
```

| Lesson | Mode | Concept |
| --- | --- | --- |
| J1 | execution | V8 executes JavaScript and can optimize hot functions; optimization is not guaranteed. |
| J2 | memory | Compare process RSS, heap usage and retained objects. GC is nondeterministic. |
| J3 | event-loop | Synchronous operations precede the controlled microtask and timer sequence. Do not generalize this order to unrelated I/O callbacks. |
| J4 | io | Asynchronous filesystem reads and SHA-256; a Promise is an abstraction, not necessarily a separate thread. |
| J5 | workers | Explicit worker threads run JavaScript in separate isolates; async PBKDF2 uses the libuv worker pool. |
| J6 | diagnostics | Event-loop delay histogram and utilization describe different properties. |

Optional experiments:

```bash
node --trace-opt --trace-deopt learning/node/runtime.mjs execution
node --trace-gc learning/node/runtime.mjs memory
mkdir -p build/node-profile
(cd build/node-profile && node --prof ../../learning/node/runtime.mjs execution)
```

Use `node --prof-process` on a generated isolate log to inspect the profile.
Profiler overhead, warmup, heap size and runtime version influence results.
Compare equivalent workloads rather than declaring one runtime inherently faster.
The [runtime lab](runtime.mjs) emits JSON and has one behavioral test per mode.
