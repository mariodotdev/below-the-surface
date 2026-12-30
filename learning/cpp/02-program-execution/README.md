# 02 — Program Execution and Fundamental Types

## Objective

Understand the difference between a program
and a process, inspect a running process on
Linux, and explore fundamental C++ data types.

## Source code

[main.cpp](main.cpp)

## Build

Run the following commands from the repository root:

```bash
build_dir="$(mktemp -d)"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/02-program-execution/main.cpp \
  -o "$build_dir/main-demo"

"$build_dir/main-demo"
```

## Process inspection

While the program is waiting for input, run
the following command in another terminal:

```bash
ps -C main-demo -o pid,ppid,stat,comm
```

Observed process information:

| PID | PPID | State | Command |
| --- | --- | --- | --- |
| 12009 | 10687 | S+ | main-demo |

The process identifiers are specific to
the recorded execution.

## Observed type sizes

Environment: Ubuntu 26.04, x86-64, GCC 15.2.0.

| Type | Size |
| --- | ---: |
| int | 4 bytes |
| double | 8 bytes |
| bool | 1 byte |

These sizes describe the observed platform
and are not universal C++ guarantees.

## Key takeaways

- A program is distinct from a running process.
- A process is identified by its PID.
- A process can wait without continuously
  executing instructions on the CPU.
- An object's value is distinct from its size.
- An exit status of zero indicates success.

## References

- [Linux process status — ps](https://man7.org/linux/man-pages/man1/ps.1.html)
- [Linux process identification — getpid](https://man7.org/linux/man-pages/man2/getpid.2.html)

## Input Validation

The program checks the input stream before
confirming successful completion.

If input ends before a character is extracted,
the program reports an error and returns a
non-zero exit status.

The process inspection example uses Linux/POSIX
functionality through getpid().