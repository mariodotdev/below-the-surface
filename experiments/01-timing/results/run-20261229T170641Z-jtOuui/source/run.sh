#!/usr/bin/env bash

set -euo pipefail

export LC_ALL=C

if [[ $# -ne 1 ]]; then
    echo "Usage: bash run.sh CPU_ID" >&2
    exit 1
fi

cpu="$1"

if [[ ! "$cpu" =~ ^(0|[1-9][0-9]*)$ ]]; then
    echo "CPU_ID must be a non-negative integer" >&2
    exit 1
fi

script_dir="$(
    cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
    pwd
)"

repo_root="$(
    cd "$script_dir/../../.."
    pwd
)"

cd "$repo_root"

python3 -B - "$cpu" <<'PYCPU'
import os
import sys

cpu = int(sys.argv[1])

if cpu not in os.sched_getaffinity(0):
    raise SystemExit(
        f"CPU {cpu} is outside the current affinity mask"
    )
PYCPU

taskset -c "$cpu" true

output_root="$HOME/Experiments/below-the-surface"

mkdir -p "$output_root"

run_dir="$(
    mktemp -d \
        "$output_root/run-$(date -u +%Y%m%dT%H%M%SZ)-XXXXXX"
)"

build_dir="$(mktemp -d)"

trap 'rm -rf -- "$build_dir"' EXIT

mkdir -p "$run_dir/source"
mkdir -p "$run_dir/data"

echo "Output directory: $run_dir"

cp experiments/01-timing/src/sleep.cpp \
    "$run_dir/source/"

cp learning/cpp/19-latency-jitter-percentiles/analyze.py \
    "$run_dir/source/"

cp learning/cpp/19-latency-jitter-percentiles/test_analysis.py \
    "$run_dir/source/"

cp "$script_dir/run.sh" "$run_dir/source/"

flags=(
    -std=c++17
    -Wall
    -Wextra
    -Wpedantic
    -O2
    -g
    -pthread
)

{
    echo "=== Experiment ==="
    echo "Started UTC: $(date -u +%FT%TZ)"
    echo "Requested delay: 1000000 ns"
    echo "Samples per run: 1024"
    echo "Measured runs: 5"
    echo "Selected CPU: $cpu"

    echo
    echo "=== Git ==="
    git rev-parse HEAD
    git status --short

    echo
    echo "=== Operating System ==="
    cat /etc/os-release
    uname -srmo

    echo
    echo "=== Compiler ==="
    command -v g++
    g++ --version
    echo "Flags: ${flags[*]}"

    echo
    echo "=== Python ==="
    python3 --version

    echo
    echo "=== CPU topology ==="
    lscpu -e=CPU,CORE,SOCKET,NODE

    echo
    echo "=== Cache topology ==="
    lscpu -C

    echo
    echo "=== Scheduling ==="
    taskset -pc "$$"
    chrt -p "$$"

    echo
    echo "=== Selected CPU affinity ==="
    taskset -c "$cpu" bash -c 'taskset -pc "$$"'

    echo
    echo "=== Initial system load ==="
    cat /proc/loadavg

} > "$run_dir/metadata.txt"

echo "Running analysis unit tests..."

python3 -B -m unittest discover \
    -s "$run_dir/source" \
    -p "test_*.py" \
    -v > "$run_dir/tests.txt" 2>&1

echo "Compiling timing experiment..."

g++ "${flags[@]}" \
    "$run_dir/source/sleep.cpp" \
    -o "$build_dir/timing-demo"

echo "Executable SHA-256:" >> "$run_dir/metadata.txt"

sha256sum "$build_dir/timing-demo" \
    >> "$run_dir/metadata.txt"

echo "Collecting measurements..."

for run in 1 2 3 4 5; do
    echo "Run $run of 5"

    taskset -c "$cpu" \
        "$build_dir/timing-demo" \
        > "$run_dir/data/run-$run.csv"
done

echo "Validating datasets..."

python3 -B - "$run_dir" <<'PY'
import sys
from pathlib import Path

root = Path(sys.argv[1])

sys.path.insert(0, str(root / "source"))

from analyze import load_samples

files = sorted((root / "data").glob("run-*.csv"))

if len(files) != 5:
    raise SystemExit("Expected exactly five datasets")

for path in files:
    samples = load_samples(path)

    if len(samples) != 1024:
        raise SystemExit(f"Invalid sample count: {path}")

    print(f"{path.name}: {len(samples)} samples")
PY

echo "Analyzing results..."

python3 -B "$run_dir/source/analyze.py" \
    "$run_dir"/data/run-*.csv \
    --target-ns 1000000 \
    --deadline-ns 2000000 \
    > "$run_dir/summary.txt"

{
    echo
    echo "=== Final system load ==="
    cat /proc/loadavg
    echo "Completed UTC: $(date -u +%FT%TZ)"
} >> "$run_dir/metadata.txt"

(
    cd "$run_dir"

    sha256sum \
        metadata.txt \
        tests.txt \
        summary.txt \
        source/* \
        data/*.csv \
        > SHA256SUMS.tmp

    sha256sum -c SHA256SUMS.tmp
    mv -- SHA256SUMS.tmp SHA256SUMS
)

echo
echo "Experiment completed successfully."
echo "Results directory: $run_dir"