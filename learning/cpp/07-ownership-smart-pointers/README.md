# 07 — Ownership and Smart Pointers

## Objective

Understand exclusive ownership, ownership
transfer, shared ownership, and non-owning
observation of dynamically allocated objects.

## Examples

- [Exclusive ownership](main.cpp)
- [Shared ownership](shared.cpp)

## Build and run

Run from the repository root:

```bash
build_dir="$(mktemp -d)"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/07-ownership-smart-pointers/main.cpp \
  -o "$build_dir/ownership-demo"

"$build_dir/ownership-demo"

g++ -std=c++20 -Wall -Wextra -Wpedantic -O0 -g \
  learning/cpp/07-ownership-smart-pointers/shared.cpp \
  -o "$build_dir/shared-demo"

"$build_dir/shared-demo"
```

## Expected behavior

### Exclusive ownership

- The original owner becomes empty after
  ownership is transferred.
- The managed object's address is unchanged.
- A non-owning pointer can access the object
  while it remains alive.
- Resetting the owner releases the object.

### Shared ownership

- Copying a shared pointer creates another owner.
- A weak pointer does not contribute to
  the strong reference count.
- The managed object is destroyed when the
  last shared owner releases it.

## Key takeaways

- Prefer exclusive ownership when possible.
- Use shared ownership only when multiple
  owners are genuinely required.
- Separate ownership from non-owning access.
- Avoid accessing objects after their
  lifetime has ended.

## References

- [std::unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr)
- [std::shared_ptr](https://en.cppreference.com/w/cpp/memory/shared_ptr)
- [std::weak_ptr](https://en.cppreference.com/w/cpp/memory/weak_ptr)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)

### Weak Ownership and the Control Block

A weak pointer does not extend the lifetime
of the managed object.

However, the shared ownership control block
can remain alive while weak references exist.

The lock() operation attempts to obtain a
shared owner. If the managed object has already
expired, it returns an empty shared pointer.
