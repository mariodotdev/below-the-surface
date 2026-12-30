
#!/usr/bin/env bash

set -euo pipefail

export LC_ALL=C
umask 077

# Validate command-line arguments.

if [[ $# -ne 1 || ! "$1" =~ ^(0|[1-9][0-9]*)$ ]]; then
    echo "Usage: bash run-paired.sh CPU_ID" >&2
    exit 1
fi

cpu="$1"

# Verify required tools.

for tool in g++ node python3 git taskset sha256sum lscpu chrt; do
    command -v "$tool" >/dev/null
done

# Verify that the selected CPU is available.

python3 -B - "$cpu" <<'PY'
import os
import sys

cpu = int(sys.argv[1])

if cpu not in os.sched_getaffinity(0):
    raise SystemExit(
        f"CPU {cpu} is outside the current affinity mask"
    )
PY

taskset -c "$cpu" true

# Locate the repository.

script_dir="$(
    cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd
)"

repo_root="$(
    cd -- "$script_dir/../../.." && pwd
)"

cd "$repo_root"

# Do not inherit Node-specific user configuration.

unset NODE_OPTIONS NODE_PATH

# Create an isolated output directory.

output_root="$HOME/Experiments/below-the-surface"

mkdir -p "$output_root"

run_dir="$(
    mktemp -d \
        "$output_root/paired-$(date -u +%Y%m%dT%H%M%SZ)-XXXXXX"
)"

mkdir -p "$run_dir/source" "$run_dir/data"

echo "Results directory: $run_dir"

build_dir="$(mktemp -d)"

trap 'rm -rf -- "${build_dir:?}"' EXIT

# Preserve the source files.

cp experiments/01-timing/src/{sleep.cpp,timer.mjs} \
    "$run_dir/source/"

cp learning/cpp/19-latency-jitter-percentiles/{analyze.py,test_analysis.py} \
    "$run_dir/source/"

cp "$script_dir/run-paired.sh" \
    "$run_dir/source/"

# Define compilation flags.

flags=(
    -std=c++17
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
    -O2
    -g
    -pthread
)

# Record experimental metadata.

{
    echo "Started UTC: $(date -u +%FT%TZ)"
    echo "Protocol: six alternating paired rounds"
    echo "Requested delay (ns): 1000000"
    echo "Deadline (ns): 2000000"
    echo "Samples per execution: 1024"
    echo "Selected CPU: $cpu"
    echo "Node options: NODE_OPTIONS and NODE_PATH unset"

    echo "=== Git ==="
    git rev-parse HEAD
    git status --short

    echo "=== OS and hardware ==="
    cat /etc/os-release
    uname -srmo

    lscpu -e=CPU,CORE,SOCKET,NODE \
        || echo "CPU topology unavailable"

    lscpu -C \
        || echo "Cache topology unavailable"

    echo "=== Runtime and compiler ==="

    command -v g++
    g++ --version
    echo "Flags: ${flags[*]}"

    command -v node
    node -p 'JSON.stringify(process.versions, null, 2)'

    command -v python3
    python3 --version

    echo "=== Scheduling and initial load ==="

    taskset -pc "$$"
    chrt -p "$$"

    taskset -c "$cpu" bash -c 'taskset -pc "$$"'

    cat /proc/loadavg

} > "$run_dir/metadata.txt" 2>&1

# Test and compile the preserved implementations.

echo "Running preflight checks..."

python3 -B -m unittest discover \
    -s "$run_dir/source" \
    -p 'test_*.py' \
    -v > "$run_dir/tests.txt" 2>&1

node --check "$run_dir/source/timer.mjs"

g++ "${flags[@]}" \
    "$run_dir/source/sleep.cpp" \
    -o "$build_dir/timing-demo"

sha256sum "$build_dir/timing-demo" \
    >> "$run_dir/metadata.txt"

# Record the execution order.

printf 'round,position,runtime,dataset\n' \
    > "$run_dir/order.csv"

# Execute a single measurement.

measure() {
    local round="$1"
    local position="$2"
    local runtime="$3"

    local dataset="round-${round}-${runtime}.csv"

    printf '%s,%s,%s,%s\n' \
        "$round" "$position" "$runtime" "$dataset" \
        >> "$run_dir/order.csv"

    echo "Round $round | Position $position | $runtime"

    if [[ "$runtime" == cpp ]]; then
        taskset -c "$cpu" \
            "$build_dir/timing-demo" \
            > "$run_dir/data/$dataset"
    else
        taskset -c "$cpu" \
            node "$run_dir/source/timer.mjs" \
            > "$run_dir/data/$dataset"
    fi
}

# Collect six alternating paired rounds.

for round in 1 2 3 4 5 6; do
    if (( round % 2 == 1 )); then
        measure "$round" 1 cpp
        measure "$round" 2 node
    else
        measure "$round" 1 node
        measure "$round" 2 cpp
    fi
done

# Validate datasets and generate statistical results.

echo "Validating and analyzing datasets..."

(
    cd "$run_dir"

    python3 -B - <<'PY' > comparison.csv
import csv
import statistics
import sys

from pathlib import Path

sys.path.insert(0, "source")

from analyze import load_samples, nearest_rank

writer = csv.writer(sys.stdout, lineterminator="\n")

writer.writerow([
    "round",
    "runtime",
    "samples",
    "median_ns",
    "p99_ns",
    "max_ns",
    "below_target",
    "deadline_misses"
])

for round_id in range(1, 7):
    for runtime in ("cpp", "node"):
        path = Path(
            f"data/round-{round_id}-{runtime}.csv"
        )

        samples = load_samples(path)

        if len(samples) != 1024:
            raise SystemExit(
                f"{path}: expected 1024 samples"
            )

        writer.writerow([
            round_id,
            runtime,
            len(samples),
            statistics.median(samples),
            nearest_rank(samples, 99),
            max(samples),
            sum(x < 1_000_000 for x in samples),
            sum(x > 2_000_000 for x in samples)
        ])
PY

    python3 -B source/analyze.py \
        data/round-*.csv \
        --target-ns 1000000 \
        --deadline-ns 2000000 \
        > summary.txt
)

# Record final metadata.

{
    echo "=== Final system load ==="
    cat /proc/loadavg

    echo "Completed UTC: $(date -u +%FT%TZ)"

} >> "$run_dir/metadata.txt"

# Verify and finalize the integrity manifest.

(
    cd "$run_dir"

    sha256sum \
        metadata.txt \
        tests.txt \
        order.csv \
        comparison.csv \
        summary.txt \
        source/* \
        data/*.csv \
        > SHA256SUMS.tmp

    sha256sum -c SHA256SUMS.tmp

    mv -- SHA256SUMS.tmp SHA256SUMS
)

echo "Paired experiment completed successfully."
echo "Results directory: $run_dir"
