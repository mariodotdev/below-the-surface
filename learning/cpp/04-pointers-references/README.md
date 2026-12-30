# 04 — Pointers and References

## Objective

Understand the relationship between objects,
memory addresses, pointers, and references.

## Source code

[main.cpp](main.cpp)

## Build and run

```bash
build_dir="$(mktemp -d)"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/04-pointers-references/main.cpp \
  -o "$build_dir/pointer-demo"

"$build_dir/pointer-demo"
```

## Observed results

| Expression | Observed value |
| --- | --- |
| `&value` | `0x7ffef9e78e94` |
| `pointer` | `0x7ffef9e78e94` |
| `&pointer` | `0x7ffef9e78e98` |
| `&reference` | `0x7ffef9e78e94` |

The original value changes from 42 to 73
through the pointer, and from 73 to 99
through the reference.

## Key takeaways

- A pointer stores a pointer value, such as
  the address of an object.
- A reference provides an alias for an object.
- Dereferencing a valid pointer allows
  access to the pointed-to object.
- Both mechanisms can modify the original object.

## Limitations

The observed addresses are virtual addresses
specific to the recorded execution.

## References

- [C++ pointers](https://en.cppreference.com/w/cpp/language/pointer)
- [C++ references](https://en.cppreference.com/w/cpp/language/reference)