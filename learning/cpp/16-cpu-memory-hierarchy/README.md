# CPU Architecture and Memory Hierarchy

## Objective

Understand how memory hierarchy, data layout,
alignment, and access patterns influence the
interaction between C++ programs and hardware.

## Concepts

- Physical cores and logical CPUs
- CPU registers
- L1, L2, and L3 caches
- Cache lines
- Spatial and temporal locality
- Memory alignment
- Contiguous memory
- Row-major array layout

## Reference Environment

- Processor: Intel Core i7-8565U
- Architecture: x86-64
- Physical cores: 4
- Logical CPUs: 8
- L1 data cache: 32 KiB per core
- L1 instruction cache: 32 KiB per core
- L2 cache: 256 KiB per core
- L3 cache: 8 MiB shared

## Experiments

### Memory Layout

Inspect the byte offsets of a contiguous array
containing 32 unsigned 32-bit integers.

The example uses a 64-byte alignment requirement
and models the array as two 64-byte memory blocks.

### Access Patterns

Compare row-major and column-major traversal
of a two-dimensional array.

Both traversal patterns visit the same elements
but follow different sequences of memory addresses.

## Verified CPU Topology

| Physical core | Logical CPUs |
|---------------|--------------|
| 0 | 0, 4 |
| 1 | 1, 5 |
| 2 | 2, 6 |
| 3 | 3, 7 |

## Verified Cache Geometry

| Cache | Capacity | Ways | Sets | Line size |
|-------|----------|-----:|-----:|----------:|
| L1d | 32 KiB | 8 | 64 | 64 B |
| L1i | 32 KiB | 8 | 64 | 64 B |
| L2 | 256 KiB | 4 | 1024 | 64 B |
| L3 | 8 MiB | 16 | 8192 | 64 B |

The cache geometry was inspected using lscpu
and the Linux sysfs interface.

The memory layout and traversal experiments
produced the expected results.

## Observed Alignment

Base address observed in one execution:

    0x7ffe212c4a40

The address satisfied the requested 64-byte
alignment.

Virtual addresses may differ between executions.


## Interpretation

Memory access patterns can influence the
effectiveness of the CPU cache hierarchy.

Contiguous storage can improve spatial locality.

## Limitations

Calculated cache line transitions do not
represent measured hardware cache misses.

The examples assume a 64-byte cache line model.

No hardware performance counters or execution
time measurements were collected.

## References

- [Intel Software Developer Manuals](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)
- [Linux Kernel Documentation](https://docs.kernel.org/)