# 05 — Arrays and Memory Layout

## Objective

Understand contiguous memory, fixed-size
arrays, and the difference between accessing
array elements by value and by reference.

## Source code

[main.cpp](main.cpp)

## Build and run

```bash
build_dir="$(mktemp -d)"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/05-arrays-memory-layout/main.cpp \
  -o "$build_dir/array-demo"

"$build_dir/array-demo"
```

## Expected behavior

| Operation | Values |
| --- | --- |
| Initial array | 10, 20, 30 |
| Incremented copies | 11, 21, 31 |
| Original array after copy loop | 10, 20, 30 |
| Original array after reference loop | 11, 21, 31 |

On the target x86-64 platform, consecutive
int elements are expected to be four bytes apart.

## Key takeaways

- std::array represents a fixed-size container
  with contiguous element storage.
- Iteration by value creates copies.
- Iteration by reference provides access
  to the original elements.
- Contiguous storage is an important foundation
  for understanding memory access and cache behavior.

## Connection to the timing study

The original timing program uses a reference
in its range-based loop to store measurements
directly in the samples array.

## References

- [std::array](https://en.cppreference.com/w/cpp/container/array)
- [Range-based for loop](https://en.cppreference.com/w/cpp/language/range-for)
