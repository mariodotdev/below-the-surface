# 03 — Memory Representation and Endianness

## Objective

Understand how a fixed-width integer is
represented in memory and inspect its
object representation using GDB.

## Environment

- OS: Ubuntu 26.04 LTS
- Architecture: x86-64
- Compiler: GCC 15.2.0
- Debugger: GDB 17.1
- Language standard: C++20

## Source code

[main.cpp](main.cpp)

## Build

Run from the repository root:

```bash
build_dir="$(mktemp -d)"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/03-memory-representation/main.cpp \
  -o "$build_dir/memory-demo"

gdb -q "$build_dir/memory-demo"
```

## Debugger inspection

Enter each GDB command individually:

1. `break main`
2. `run`
3. `next`
4. `print/x value`
5. `print &value`
6. `x/4xb &value`

## Observed results

| Property | Value |
| --- | --- |
| Object type | std::uint32_t |
| Hexadecimal value | 0x12345678 |
| Virtual address | 0x7fffffffd69c |
| Byte representation | 78 56 34 12 |
| Byte order | Little endian |

## Key takeaways

- An object's numeric value is distinct
  from its byte representation.
- The address-of operator provides the
  address of an object.
- Endianness determines the order of bytes
  in a multi-byte representation.
- GDB allows direct inspection of process
  memory.

## Limitations

The observed virtual address is specific
to the debugging session. It is not a
physical memory address.

Byte order depends on the target architecture.

## References

- [GDB — Examining Memory](https://sourceware.org/gdb/current/onlinedocs/gdb.html/Memory.html)
- [C++ fixed-width integer types](https://en.cppreference.com/w/cpp/types/integer)