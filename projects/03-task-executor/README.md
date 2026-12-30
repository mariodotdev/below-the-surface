# Task Executor

```bash
build/presets/gcc-debug/bin/task_executor 4 100
```

Arguments: worker count and number of tasks. A mutex guards the queue and
closure flag; a condition variable waits on a predicate. Workers drain queued
tasks before joining. The deterministic sum of squares is 338350 for 100
tasks, independent of the number of workers. This exercise does not provide
production cancellation, backpressure or arbitrary task submission APIs.
Tests use one and four workers, and reject invalid counts.
