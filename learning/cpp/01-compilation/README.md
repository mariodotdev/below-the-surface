# 01 — From Source Code to Executable

## Objective

Understand how a C++ source file becomes
an executable program on Linux.

## Environment

- OS: Ubuntu 26.04 LTS
- Architecture: x86-64
- Compiler: GCC 15.2.0
- Language standard: C++17
- Optimization level: -O0

## Source program

This lesson uses the original
[Timing and Scheduling program](../../../experiments/01-timing/src/sleep.cpp).

## Compilation pipeline

Run the following commands from the repository root:

```bash
src="experiments/01-timing/src/sleep.cpp"
build_dir="$(mktemp -d)"

g++ -std=c++17 -pthread -E "$src" \
  -o "$build_dir/sleep.ii"

g++ -std=c++17 -pthread -O0 -S "$build_dir/sleep.ii" \
  -o "$build_dir/sleep.s"

g++ -c "$build_dir/sleep.s" \
  -o "$build_dir/sleep.o"

g++ -pthread "$build_dir/sleep.o" \
  -o "$build_dir/sleep-test"
```

## Observations

| Artifact | Approximate size |
| --- | ---: |
| Preprocessed source | 1.1 MB |
| Assembly source | 38 KB |
| Object file | 19 KB |
| Executable | 20 KB |

The original source contained 16 lines.
The preprocessed source contained 42,223 lines.

These values are specific to the observed
compiler and environment.

## Binary inspection

```bash
file "$build_dir"/*

readelf -d "$build_dir/sleep-test" | grep NEEDED

nm -C "$build_dir/sleep.o" \
  | grep -E 'main$|steady_clock::now|nanosleep'
```

### Observed dependencies

- libstdc++.so.6
- libc.so.6

### Observed symbols

| Symbol | Type |
| --- | --- |
| main | T — defined in the text section |
| nanosleep | U — undefined reference |
| steady_clock::now() | U — undefined reference |

## Key takeaways

- Preprocessing expands directives and headers.
- Compilation translates C++ into assembly.
- Assembly produces relocatable machine code.
- Linking combines object code and resolves
  references as required.
- Shared libraries provide functionality
  outside the executable itself.

## Limitations

This exercise examines the compilation process.
It does not measure runtime performance or
establish which Linux system calls are executed.

## References

- [GCC — Overall Options](https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html)
- [GNU Binary Utilities](https://sourceware.org/binutils/docs/binutils/)
- [Linux dynamic linker](https://man7.org/linux/man-pages/man8/ld.so.8.html)