# 06 — Object Lifetime and RAII

## Objective

Understand object lifetime, constructors,
destructors, scope, and automatic resource
management through RAII.

## Source code

[main.cpp](main.cpp)

## Build and run

```bash
build_dir="$(mktemp -d)"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/06-object-lifetime-raii/main.cpp \
  -o "$build_dir/lifetime-demo"

"$build_dir/lifetime-demo"
```

## Expected execution order

```text
Construct: outer
Construct: inner
Construct: dynamic
Leaving inner scope
Destroy: dynamic
Destroy: inner
Leaving main
Destroy: outer
```

## Key takeaways

- Constructors initialize objects.
- Destructors perform cleanup when objects
  are destroyed.
- Successfully constructed automatic objects
  within a scope are destroyed in reverse
  order of completed initialization when
  leaving that scope.
- RAII associates resource management with
  object lifetime.
- std::unique_ptr automatically releases
  the object it owns.

## Applications

RAII can manage memory, files, locks,
sockets, and other system resources.

## References

- [C++ object lifetime](https://en.cppreference.com/w/cpp/language/lifetime)
- [C++ Core Guidelines — Resource management](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-resource)