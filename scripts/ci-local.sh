
#!/usr/bin/env bash

set -euo pipefail

export LC_ALL=C

repo_root="$(
    cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." &&
    pwd
)"

cd "$repo_root"

echo "========================================"
echo "Below the Surface - Local CI"
echo "========================================"

echo
echo "[1/4] Checking required tools"

required_tools=(
    cmake
    ninja
    g++
    python3
    node
    sha256sum
)

for tool in "${required_tools[@]}"; do
    if ! command -v "$tool" > /dev/null 2>&1; then
        echo "Required tool not found: $tool" >&2
        exit 1
    fi

    echo "Available: $tool"
done

mkdir -p "$repo_root/build"

build_dir="$(
    mktemp -d "$repo_root/build/ci-local-XXXXXX"
)"

echo
echo "Build directory: $build_dir"

echo
echo "[2/4] Configuring GCC Debug"

cmake \
    --preset gcc-debug \
    -B "$build_dir" \
    -DBUILD_TESTING=ON \
    -DBTS_BUILD_UNSAFE_EXAMPLES=OFF \
    -DBTS_SANITIZER=none \
    2>&1 | tee "$build_dir/configure.log"

echo
echo "[3/4] Building executable targets"

cmake \
    --build "$build_dir" \
    --parallel 4 \
    2>&1 | tee "$build_dir/build.log"

echo
echo "[4/4] Running automated tests"

ctest \
    --test-dir "$build_dir" \
    --output-on-failure \
    --no-tests=error \
    --output-junit "$build_dir/ctest.xml" \
    2>&1 | tee "$build_dir/test.log"

echo
echo "========================================"
echo "Local CI: SUCCESS"
echo "========================================"

echo "Build directory: $build_dir"
echo "Test report: $build_dir/ctest.xml"
