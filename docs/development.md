
# Development Guide

## Overview

This document describes the development environment,
build system, testing infrastructure, and code quality
workflow used by Below the Surface.

The engineering infrastructure supports the educational
C++ modules and the original timing experiment without
modifying historical experimental artifacts.

## Supported Environment

The project currently targets Linux.

The reference development environment is Ubuntu 26.04 LTS
on x86-64 hardware.

Other operating systems, architectures, and toolchain
configurations have not yet been validated.

### Requirements

| Component | Requirement |
|-----------|-------------|
| Operating system | Linux |
| CMake | 3.25 or newer |
| Build generator | Ninja |
| C++ compiler | GCC or Clang |
| C++ standard library | Support for the required C++20 features |
| Python | 3.9 or newer for automated testing |
| Node.js | Required for JavaScript timing validation |
| Bash | Required for experimental workflows |
| GNU Coreutils | Required for integrity verification |

Optional development tools:

- GDB
- clang-tidy
- clang-format
- Visual Studio Code
- EditorConfig

The educational C++ targets use C++20.

The original C++ timing experiment uses C++17 to
preserve its existing language requirements.

### Reference Toolchain

The following versions were used during the
engineering infrastructure validation.

| Tool | Recorded version |
|------|------------------|
| GCC | 15.2.0 |
| Clang | 21.1.8 |
| CMake | 4.2.3 |
| Ninja | 1.13.2 |
| Python (system interpreter) | 3.14.4 |
| Node.js | 22.22.1 |
| GDB | 17.1 |
| clang-tidy | 21.1.8 |
| clang-format | 21.x |

Both GCC and Clang were validated using the GNU
C++ standard library (libstdc++).

These versions describe the reference environment.
They do not constitute an exhaustive compatibility
matrix or an exact dependency lockfile.

## Installing Development Tools

On Ubuntu, the primary development dependencies can
be installed using the system package manager.

```bash
sudo apt update

sudo apt install \
  build-essential \
  cmake \
  ninja-build \
  python3 \
  nodejs \
  git
```

Additional development tools:

```bash
sudo apt install clang gdb
```

For the reference LLVM 21 tools:

```bash
sudo apt install clang-tidy-21 clang-format-21
```

Package availability and versions depend on the
distribution and its configured repositories.

Verify the installed toolchain:

```bash
cmake --version
ninja --version
g++ --version
clang++ --version
python3 --version
node --version
gdb --version
clang-tidy-21 --version
clang-format-21 --version
```

## Quick Start

Run the following commands from the repository root.

```bash
cmake --preset gcc-debug &&
cmake --build --preset gcc-debug --parallel 4 &&
ctest --preset gcc-debug
```

The extended default configuration declares 27 C++ executable
targets and 46 automated tests (21 targets and 25 entries in the A–H baseline).

Generated executables are located under:

```text
build/presets/gcc-debug/bin/
```

For example:

```bash
build/presets/gcc-debug/bin/cpp_12_atomic
```

Expected output:

```text
Counter: 200000
```

Build artifacts are excluded from version control.

## Build System Architecture

The project uses modern target-based CMake.

| File | Responsibility |
|------|----------------|
| [CMakeLists.txt](../CMakeLists.txt) | Project configuration and orchestration |
| [CMakePresets.json](../CMakePresets.json) | Named development configurations |
| [ProjectTargets.cmake](../cmake/ProjectTargets.cmake) | Target creation and compiler warnings |
| [Sanitizers.cmake](../cmake/Sanitizers.cmake) | Runtime instrumentation |
| [C++ CMakeLists.txt](../learning/cpp/CMakeLists.txt) | Educational executables |
| [Timing CMakeLists.txt](../experiments/01-timing/CMakeLists.txt) | Original timing executable |
| [Test CMakeLists.txt](../tests/CMakeLists.txt) | Automated validation |

Compiler options, language requirements, and
threading dependencies are assigned to individual
targets.

Historical source snapshots stored in experimental
archives are excluded from the build system.

## CMake Presets

The repository provides separate build directories
for compiler, optimization, and instrumentation
configurations.

| Preset | Compiler | Purpose | Test preset |
|--------|----------|---------|-------------|
| gcc-debug | GCC | Debug development | Yes |
| gcc-release | GCC | Optimized build | Yes |
| clang-debug | Clang | Debug development | Yes |
| clang-release | Clang | Optimized build | Yes |
| asan-ubsan | GCC | Memory and undefined behavior diagnostics | Yes |
| tsan | GCC | Concurrency diagnostics | Yes |
| unsafe-examples | GCC | Intentional undefined behavior example | No |
| tsan-unsafe | GCC | Intentional data race detection | No |

List the available presets:

```bash
cmake --list-presets=all
```

### Release Build

```bash
cmake --preset gcc-release &&
cmake --build --preset gcc-release --parallel 4 &&
ctest --preset gcc-release
```

### Clang Build

```bash
cmake --preset clang-debug &&
cmake --build --preset clang-debug --parallel 4 &&
ctest --preset clang-debug
```

### Individual Targets

An individual target can be built without rebuilding
all unrelated executables.

```bash
cmake --preset gcc-debug &&
cmake --build --preset gcc-debug \
  --target cpp_12_atomic
```

List the available build targets:

```bash
cmake --build build/presets/gcc-debug --target help
```

### Build Without Automated Testing

A separate build directory can be used when the
test dependencies are not required.

```bash
cmake -S . \
  -B build/build-only \
  -G Ninja \
  -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTING=OFF &&
cmake --build build/build-only --parallel 4
```

## Compiler Diagnostics

The standard compiler warning policy includes:

```text
-Wall
-Wextra
-Wpedantic
-Wconversion
-Wshadow
```

The project was validated with both GCC and Clang
to identify compiler-specific assumptions and
diagnostic differences.

Successful compilation with multiple compilers
does not establish complete portability or
the absence of undefined behavior.

## Automated Testing

CTest orchestrates functional tests, statistical
analysis tests, dataset validation, and historical
artifact integrity checks.

| Category | CTest entries |
|----------|--------------:|
| Functional | 17 |
| Analysis | 1 |
| Data | 2 |
| Integrity | 5 |
| Advanced | 21 |
| Total | 46 |

The analysis test entry executes 14 Python unit tests.

The executable validation helper is located at:

[tests/check_program.py](../tests/check_program.py)

It validates observable program behavior, including
exit status, expected output, timing CSV structure,
and unexpected sanitizer diagnostics.

### Running Tests

```bash
ctest --preset gcc-debug
```

List registered tests without executing them:

```bash
ctest --preset gcc-debug -N
```

Run tests belonging to a specific category:

```bash
ctest --preset gcc-debug -L functional
ctest --preset gcc-debug -L analysis
ctest --preset gcc-debug -L data
ctest --preset gcc-debug -L integrity
```

Run only the synchronization tests:

```bash
ctest --preset gcc-debug -R '^cpp\.12\.'
```

Timing dataset tests validate the structure and
sample counts of generated measurements.

They do not enforce machine-dependent latency
thresholds or benchmark performance.

Not all compiled educational examples are executed
by the automated test suite.

## Runtime Instrumentation

### AddressSanitizer and UndefinedBehaviorSanitizer

```bash
cmake --preset asan-ubsan &&
cmake --build --preset asan-ubsan --parallel 4 &&
ctest --preset asan-ubsan
```

The configuration enables AddressSanitizer,
UndefinedBehaviorSanitizer, and supported leak
detection for instrumented native executables.

Python, JavaScript, and integrity checks remain
complementary, non-instrumented validation steps.

### ThreadSanitizer

```bash
cmake --preset tsan &&
cmake --build --preset tsan --parallel 4 &&
ctest --preset tsan
```

The ThreadSanitizer test preset selects six
functional concurrency tests.

AddressSanitizer and ThreadSanitizer use separate
build configurations.

Instrumented executables must not be used as
reference performance measurement binaries.

### Intentional Undefined Behavior

The educational data race example is excluded
from ordinary builds and automated tests.

To build it with ThreadSanitizer:

```bash
cmake --preset tsan-unsafe &&
cmake --build --preset tsan-unsafe
```

Execute the positive diagnostic control:

```bash
(
    set -u

    program="build/presets/tsan-unsafe/bin/cpp_11_data_race"
    log="build/presets/tsan-unsafe/tsan-report.log"

    if [[ ! -x "$program" ]]; then
        echo "Executable not found." >&2
        exit 1
    fi

    if timeout 60s env \
        TSAN_OPTIONS="halt_on_error=1:exitcode=66" \
        "$program" > "$log" 2>&1
    then
        status=0
    else
        status=$?
    fi

    cat "$log"

    if [[ "$status" -eq 66 ]] &&
       grep -qF 'WARNING: ThreadSanitizer: data race' "$log"
    then
        echo "Intentional data race correctly detected."
    else
        echo "Expected data race diagnostic not confirmed."
        exit 1
    fi
)
```

A successful positive control requires both the
expected diagnostic and the configured exit status.

An arbitrary execution failure is not considered
evidence of successful data race detection.

Sanitizer results describe the executions observed.
They do not prove that a program is free from defects.

## Static Analysis

The project uses clang-tidy with a repository-level
configuration.

Configuration:

[.clang-tidy](../.clang-tidy)

Analysis runner:

[scripts/run-static-analysis.py](../scripts/run-static-analysis.py)

Configure the Clang compilation database:

```bash
cmake --preset clang-debug
```

Run the standard analysis:

```bash
python3 -B scripts/run-static-analysis.py \
  --tool clang-tidy-21
```

Run strict analysis:

```bash
python3 -B scripts/run-static-analysis.py \
  --tool clang-tidy-21 \
  --strict
```

Strict mode treats enabled, reported warnings
as errors.

The analysis scope consists of the ordinary
C++ translation units in the compilation database.

Intentional undefined behavior examples and
historical source snapshots are excluded.

Diagnostics originating outside the configured
project-code scope may be suppressed.

## Code Formatting

The project uses clang-format with a shared
repository-level style.

Configuration:

[.clang-format](../.clang-format)

Check formatting without modifying files:

```bash
find learning/cpp \
  -mindepth 2 \
  -maxdepth 2 \
  -type f \
  -name '*.cpp' \
  -exec clang-format-21 \
    --style=file \
    --dry-run \
    --Werror {} +
```

Apply formatting to the educational C++ sources:

```bash
find learning/cpp \
  -mindepth 2 \
  -maxdepth 2 \
  -type f \
  -name '*.cpp' \
  -exec clang-format-21 \
    --style=file \
    -i {} +
```

Review formatting changes before committing them.

After formatting, repeat the regression tests
and strict static analysis.

The formatting scope includes 21 educational C++
source files, including the intentional data race
example.

The original timing implementation and historical
experimental source snapshots are not automatically
reformatted.

The formatting gate retains its original 21-source scope. Static analysis
now includes all 27 active translation units; the original timing source
is analyzed but not reformatted. New sources have not been verified with
clang-format in the delivery environment.

## Development Environment

Visual Studio Code is supported as an optional
development environment.

Open the repository root:

```bash
code .
```

### Recommended Extensions

- C/C++ by Microsoft
- CMake Tools by Microsoft
- Python by Microsoft
- EditorConfig

### Workspace Configuration

| File | Purpose |
|------|---------|
| [extensions.json](../.vscode/extensions.json) | Recommended extensions |
| [settings.json](../.vscode/settings.json) | Workspace behavior |
| [c_cpp_properties.json](../.vscode/c_cpp_properties.json) | C++ configuration provider |
| [tasks.json](../.vscode/tasks.json) | Development automation |
| [launch.json](../.vscode/launch.json) | GDB debugging configurations |
| [.editorconfig](../.editorconfig) | Shared editor conventions |

CMake Tools provides the C++ configuration
information used by IntelliSense.

The recommended development configuration is
the gcc-debug preset.

Automatic formatting is disabled to keep source
modifications intentional and protect historical
experimental artifacts.

The command-line formatter is the reference
formatting tool.

### Development Tasks

The shared workspace provides the following tasks:

| Task | Purpose |
|------|---------|
| BTS: Configure GCC Debug | Configure the Debug build |
| BTS: Build GCC Debug | Compile the project |
| BTS: Test GCC Debug | Execute automated tests |
| BTS: Configure Clang Debug | Generate the Clang build configuration |
| BTS: Static Analysis | Execute strict clang-tidy analysis |
| BTS: Check Formatting | Validate educational source formatting |

Use the VS Code Command Palette and select
Tasks: Run Task to execute a task.

### Debugging

GDB configurations are provided for:

- Memory representation
- Pointers and references

Select a configuration from the Run and Debug view.

The pre-launch task builds the GCC Debug configuration
before starting the debugger.

Breakpoints, stepping, variable inspection, and
watch expressions support the investigation of
program execution and memory representation.

## Full Regression Workflow

Run the complete normal and instrumented
validation matrix before substantial changes
are integrated.

```bash
(
    set -e

    for preset in \
        gcc-debug \
        gcc-release \
        clang-debug \
        clang-release \
        asan-ubsan \
        tsan
    do
        echo "=== $preset ==="

        cmake --preset "$preset"

        cmake --build --preset "$preset" --parallel 4

        ctest --preset "$preset"
    done

    echo "Regression validation passed."
)
```

Run strict static analysis and formatting
validation separately.

The intentionally unsafe example requires its
own positive diagnostic control.

## Recorded Engineering Validation

The engineering infrastructure was validated on
the reference Linux environment in December 2026.

### Regression Matrix

| Configuration | Passed | Failed |
|---------------|-------:|-------:|
| GCC Debug | 25 | 0 |
| GCC Release | 25 | 0 |
| Clang Debug | 25 | 0 |
| Clang Release | 25 | 0 |
| ASan and UBSan | 25 | 0 |
| ThreadSanitizer | 6 | 0 |
| Total test executions | 131 | 0 |

### Additional Verification

| Verification | Recorded result |
|--------------|-----------------|
| Ordinary executable targets | 21 |
| Strict static analysis | 21 translation units analyzed |
| Static analysis tool failures | 0 |
| Formatting validation | 21 educational source files |
| Files modified during initial formatting | 14 |
| Intentional data race detection | Confirmed |
| Expected ThreadSanitizer exit status | 66 |
| Historical artifact integrity | Passed |
| VS Code JSON configuration files | 5 validated |

These results describe the recorded local validation.
They do not imply exhaustive test coverage or
independent reproduction on other machines.

## Reproducible Performance Experiments

The build and testing infrastructure is separate
from the experimental measurement protocols.

Before selecting a logical CPU, inspect the
available CPU topology and affinity mask.

```bash
lscpu -e=CPU,CORE,SOCKET,NODE

taskset -pc $$
```

Execute the reproducible C++ timing protocol:

```bash
bash learning/cpp/20-reproducible-experiments/run.sh 1
```

Execute the paired C++ and Node.js timing protocol:

```bash
bash experiments/01-timing/analysis/run-paired.sh 1
```

CPU 1 is an example and must be replaced if it
is outside the current process affinity mask.

The experimental scripts create unique output
directories outside the repository:

```text
~/Experiments/below-the-surface/
```

Historical experimental archives are preserved
separately from newly generated measurements.

See:

- [Reproducible Performance Experiments](../learning/cpp/20-reproducible-experiments/README.md)
- [Original Timing Experiment](../experiments/01-timing/README.md)
- [Experimental Archives](../experiments/01-timing/results/README.md)

## Generated Files and Version Control

The following artifacts are local to the
development environment:

- CMake build directories
- Object files and executables
- Compilation databases
- Local CMake user presets
- Temporary analysis and sanitizer logs
- Personal editor configuration

The shared build definitions, CMake presets,
editor configuration, analysis scripts, and test
definitions belong to the repository.

Historical experimental artifacts must not be
modified by ordinary build, testing, analysis,
or formatting operations.

## Troubleshooting

### Missing Build Directory

Configure the desired preset before attempting
to build or execute its tests.

```bash
cmake --preset gcc-debug
```

### Changing Compilers

Use the separate GCC and Clang presets rather
than switching compilers inside an existing
configured build directory.

### No Tests Found

Ensure that the configuration completed
successfully and that automated testing is enabled.

```bash
cmake --preset gcc-debug
ctest --preset gcc-debug -N
```

### Python Interpreter Selection

If an activated virtual environment or Conda
installation selects an unintended Python
interpreter, configure the local build explicitly.

For example, on Ubuntu:

```bash
cmake --preset gcc-debug \
  -DPython3_EXECUTABLE=/usr/bin/python3
```

### IntelliSense Configuration

If standard library symbols or C++20 features
are reported as unresolved by the editor,
verify that the repository root is open and
that CMake Tools has successfully configured
the selected preset.

Editor diagnostics and actual compiler diagnostics
must be distinguished.

### Sanitizer Runtime Failures

Inspect the complete sanitizer output and
verify the compiler and runtime configuration.

Do not classify an unsupported runtime
environment as a successful sanitizer test.

### Formatting Diagnostics

A clang-format violation indicates a difference
from the configured formatting policy.

It is not necessarily a compilation or
program correctness error.

## Limitations

The current development infrastructure targets Linux
and has been validated on one reference machine.

Some educational examples depend on Linux-specific
interfaces and hardware assumptions, including
cache line size and lock-free atomic operations.

Successful builds, tests, static analysis, and
sanitizer runs provide complementary evidence
of correctness within their respective scopes.

They do not establish exhaustive correctness,
real-time guarantees, or performance portability.

## Related Documentation

- [Project Overview](../README.md)
- [C++ Learning Path](../learning/cpp/README.md)
- [Experimental Studies](../experiments/README.md)
- [Original Timing Experiment](../experiments/01-timing/README.md)
- [Experimental Archives](../experiments/01-timing/results/README.md)
