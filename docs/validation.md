# Groups I–M — Completion and Validation

This delivery extends the A–H foundation from the supplied repository snapshot
(`b2af1a221cb1b191d631e8de38d9a999e5ccf348`). The original license statement,
historical datasets, archived source snapshots and C++ lessons were preserved.

## Deliverables

| Group | Implementation | Evidence |
| --- | --- | --- |
| I — Linux systems programming | Six Linux labs | [Guide](../learning/linux/README.md), functional tests |
| J — Node.js internals | Six dependency-free runtime labs | [Guide](../learning/node/README.md), JSON validation |
| K — Advanced experiments | Six paired studies, collection and statistical analysis | [Protocol](../experiments/advanced/README.md), [recorded smoke run](../experiments/advanced/results/README.md) |
| L — Visual studies | Offline interactive data plots and explanatory models | [Guide](../visual-studies/README.md), [page](../visual-studies/index.html) |
| M — Practical projects | Five bounded systems-oriented implementations | [Project index](../projects/README.md), functional and negative tests |

## Local evidence

Validation environment: Linux x86-64, GCC 14.2.0, Python 3.12.16,
Node.js 24.24.0. CMake, Ninja, clang++ and the LLVM analysis/format tools
were not installed in the delivery environment.

| Check | Result |
| --- | --- |
| Direct GCC Debug build, `-O0 -g` | 27 ordinary targets built with warnings as errors |
| Direct GCC Release build, `-O3 -DNDEBUG` | 27 ordinary targets built with warnings as errors |
| Debug behavioral and integrity checks | 46/46 passed |
| Release behavioral and integrity checks | 46/46 passed |
| ASan/UBSan on six new binaries (leak detection disabled) | 21/21 advanced cases passed |
| Markdown relative links | 136 checked; none missing |
| Original manifests | All five passed in each configuration |
| Advanced experiments | Six studies, 42 actual datasets; 50 files in verified manifest |
| Visual study | Embedded data and deterministic regeneration checked; JavaScript syntax checked |
| Historical preservation | All 124 original files below the original timing and C++ learning directories were byte-identical |

A separate GCC ASan/UBSan build of the six new C++ executables passed all
21 advanced cases with `ASAN_OPTIONS=detect_leaks=0:halt_on_error=1` and
`UBSAN_OPTIONS=halt_on_error=1`. The initial attempt with leak detection
enabled encountered a LeakSanitizer runtime fatal error under ptrace in
this environment; leak validation remains outstanding.

The two direct runs exercised the same existing 25 test cases and 21 new
cases, including real local sockets, worker threads, negative input validation,
CSV identity checks and historical checksums. The expanded toolkit check was
also rerun in both configurations after archiving the smoke results. These
are 92 successful case executions, not 92 distinct tests. Direct compilation
is deliberately a fallback, not an assertion that CMake/CTest executed.

```bash
python3 -B scripts/validate-direct.py --mode debug
python3 -B scripts/validate-direct.py --mode release
```

## Normal development and outstanding environment verification

On the target development machine, the supported workflow remains:

```bash
cmake --preset gcc-debug
cmake --build --preset gcc-debug --parallel 4
ctest --preset gcc-debug
```

The existing Debug/Release, GCC/Clang, sanitizer and CI workflow is retained.
The extended CMake configuration declares 27 ordinary executable targets
and 46 CTest entries; the TSan preset selects eight concurrency tests.
The existing formatting gate is unchanged and the strict analysis scope
includes the new active C++ sources. CMake generation, Clang compilation,
clang-tidy, clang-format, full sanitizer matrix and GitHub Actions were not
executed in this environment. The offline visual study was not tested in a
graphical browser. Treat these as pending independent checks, not passes.

The project is intentionally educational. It does not claim hard real-time
latency, production networking robustness, a comprehensive proof of race
freedom, cross-platform compatibility or statistical significance from a
small smoke experiment.

No generated executables, local build caches or credentials are included.
