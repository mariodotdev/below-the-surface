
# Continuous Integration

## Objective

Establish an automated validation workflow for
Below the Surface.

The continuous integration infrastructure builds
on the existing CMake, Ninja, CTest, sanitizer,
static analysis, and formatting configurations.

## Principles

- Repeatable validation procedures
- Isolated build directories
- Explicit toolchain requirements
- Automated correctness verification
- Failure propagation
- Machine-readable test reports
- Experimental artifact preservation

## Local CI Pipeline

The initial validation pipeline is implemented in:

[scripts/ci-local.sh](../scripts/ci-local.sh)

Execute it from the repository root:

```bash
bash scripts/ci-local.sh
```

The pipeline performs four stages:

1. Required tool verification.
2. GCC Debug configuration.
3. Compilation of ordinary C++ targets.
4. Automated CTest execution.

Each invocation creates a unique build directory.

Existing build caches are not reused.

## Generated Artifacts

The pipeline preserves its generated files under:

```text
build/ci-local-XXXXXX/
```

| Artifact | Purpose |
|----------|---------|
| configure.log | Configuration diagnostics |
| build.log | Compiler and linker diagnostics |
| test.log | Automated test output |
| ctest.xml | Machine-readable JUnit test report |
| compile_commands.json | Compilation database |

Generated artifacts are excluded from version control.

## Failure Handling

Successful validation returns exit status zero.

Configuration errors, compilation failures,
and failed automated tests prevent the pipeline
from reporting successful completion.

The pipeline also rejects executions in which
no tests are selected.

The Bash configuration enables error propagation
through command pipelines.

## Quality Gates

The initial quality gates validate:

- Successful project configuration
- Successful compilation
- Functional program behavior
- Statistical analysis unit tests
- Timing dataset structure
- Historical experimental artifact integrity

Additional compiler configurations, sanitizers,
static analysis, and formatting checks will be
integrated into subsequent CI workflows.

## Performance Measurement Policy

Continuous integration validates the correctness
and integrity of experimental programs.

It does not enforce machine-dependent latency
thresholds or performance expectations.

Controlled experimental measurements remain
separate from ordinary CI execution.

## Recorded Local Validation

The initial local CI pipeline was successfully
validated on December 30, 2026.

| Verification | Result |
|--------------|-------:|
| Ordinary executable targets | 21 |
| Automated tests passed | 25 |
| Failed tests | 0 |
| Skipped tests | 0 |
| CTest execution time | 8.59 s |
| Pipeline exit status | 0 |
| JUnit report validation | Passed |
| Intentional test failure detection | Passed |
| Empty test selection detection | Passed |
| Generated artifact exclusion from Git | Passed |

The negative controls confirmed that CTest
reports unsuccessful validation when a test
fails or no tests are selected.

The pipeline successfully configured a fresh
build directory, compiled the ordinary executable
targets, and generated a machine-readable
JUnit report.

This validation was performed locally.
Independent remote validation remains pending.


## GitHub Actions

The remote CI workflow is defined in:

[.github/workflows/ci.yml](../.github/workflows/ci.yml)

It executes on GitHub-hosted Ubuntu 26.04 runners
and reuses the repository's CMake presets.

## Recorded Complete Remote Validation

The complete GitHub Actions workflow was
successfully validated on December 30, 2026.

Reference commit:

    0673972

Workflow run:

    52783130578

| Job | Tests Passed | Result |
|-----|-------------:|--------|
| gcc-debug | 25 | Passed |
| gcc-release | 25 | Passed |
| clang-debug | 25 | Passed |
| clang-release | 25 | Passed |
| asan-ubsan | 25 | Passed |
| tsan | 6 | Passed |
| code-quality | 5 | Passed |
| quality-gate | N/A | Passed |
| Total | 136 | Passed |

### Additional Verification

- Strict static analysis: 21 translation units.
- Formatting validation: 21 educational sources.
- Intentional data race detection: passed.
- Experimental artifact integrity: passed.
- Aggregate quality gate: passed.
- Signed commit verification: passed.

The workflow successfully validated the repository
on a GitHub-hosted Ubuntu 26.04 runner environment.

These results provide independent remote validation
of the development infrastructure.

They do not establish exhaustive correctness,
performance reproducibility, or real-time guarantees.

The recorded test count represents executions across
multiple configurations, not distinct test cases.

### Complete Validation Matrix

The extended workflow includes:

| Job | Responsibility |
|-----|----------------|
| gcc-debug | GCC Debug validation |
| gcc-release | GCC Release validation |
| clang-debug | Clang Debug validation |
| clang-release | Clang Release validation |
| asan-ubsan | Memory and undefined behavior diagnostics |
| tsan | Concurrency diagnostics |
| code-quality | Static analysis, formatting, and artifact integrity |
| quality-gate | Aggregate validation result |

### Sanitizer Validation

The instrumented builds preserve separate
AddressSanitizer, UndefinedBehaviorSanitizer,
and ThreadSanitizer configurations.

The ThreadSanitizer job also executes the
intentional data race positive control.

Both the expected diagnostic and exit status
must be observed for the control to succeed.

### Code Quality

The code quality job verifies:

- Strict clang-tidy analysis.
- Repository-defined clang-format compliance.
- Historical experimental artifact integrity.

Historical source snapshots remain excluded
from automatic source analysis and formatting.

### Quality Gate

The aggregate quality gate succeeds only when
the complete build and test matrix and the
code quality job both succeed.

Failed, skipped, or cancelled prerequisite jobs
do not satisfy the quality gate.

### CI Artifacts

The workflow preserves configuration logs,
build logs, test logs, JUnit XML reports,
and diagnostic reports for seven days.

Generated build artifacts are not committed
to the repository.

The extended workflow requires independent
remote validation before its results can be
recorded as successful.

## Repository Protection

The main branch is protected by repository rules.

The protection policy requires:

- Pull requests before integration.
- Signed and verified commits.
- Successful aggregate CI validation.
- Up-to-date topic branches.
- Resolution of pull request conversations.
- Protection against branch deletion and force pushes.

The required status check is the aggregate
quality-gate job produced by GitHub Actions.

The repository uses merge commits to preserve
the development history.

Mandatory external approvals are not currently
required because the repository is maintained
by a single developer.


## Limitations

The initial pipeline validates the current local
working tree using an existing development
environment.

A fresh build directory does not constitute
a fresh operating system environment or an
independent repository checkout.

Remote validation will be introduced separately
using GitHub Actions.

## Related Documentation

- [Development Guide](development.md)
- [Project Overview](../README.md)
- [Experimental Studies](../experiments/README.md)

## Extended Groups I–M

The existing eight-job workflow is retained. Five full-matrix presets now
register 46 tests each, TSan selects eight concurrency tests, and the separate
quality job checks the five historical manifests (243 expected test executions
in total). The advanced toolkit test also checks the new smoke manifest,
statistics and visual data. Static analysis covers 27 active translation units;
the original formatting scope is preserved. These are configuration expectations,
not recorded GitHub Actions results for the extended source tree. See the
[delivery validation report](validation.md).
