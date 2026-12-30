"""Fallback GCC validation when CMake/Ninja are unavailable (Linux only)."""
import argparse
import concurrent.futures
import re
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=("debug", "release"), default="release")
    parser.add_argument("--compiler", default="g++")
    parser.add_argument("--jobs", type=int, default=4)
    args = parser.parse_args()
    output = ROOT / "build/direct" / args.mode / "bin"
    output.mkdir(parents=True, exist_ok=True)
    targets = []
    for path in ["learning/cpp", "experiments/01-timing", "learning/linux",
                 "experiments/advanced", "projects"]:
        directory = ROOT / path
        for match in re.finditer(r"bts_add_cpp_executable\(\s*(\w+)\s+(\d+)\s+(\S+?)(?=\s|\))",
                                 (directory / "CMakeLists.txt").read_text()):
            name, standard, file = match.groups()
            if name != "cpp_11_data_race":
                targets.append((name, standard, directory / file))
    def build(target):
        name, standard, source = target
        flags = ["-O0", "-g"] if args.mode == "debug" else ["-O3", "-DNDEBUG"]
        subprocess.run([args.compiler, f"-std=c++{standard}", *flags, "-Wall", "-Wextra",
                        "-Wpedantic", "-Wconversion", "-Wshadow", "-Werror",
                        "-pthread", "-I", str(ROOT / "include"), str(source),
                        "-o", str(output / name)], check=True)
        print(f"BUILD PASS {name}", flush=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as executor:
        list(executor.map(build, targets))
    tests = ROOT / "tests/CMakeLists.txt"
    count = 0
    for match in re.finditer(r"^bts_check\((.*?)\n\)", tests.read_text(), re.M | re.S):
        name, target, *options = shlex.split(match.group(1))
        subprocess.run([sys.executable, "-B", str(ROOT / "tests/check_program.py"),
                        str(output / target), *options], check=True)
        count += 1
        print(f"PASS {name}", flush=True)
    subprocess.run([sys.executable, "-B", str(ROOT / "tests/check_program.py"), "node",
                    "--arg", str(ROOT / "experiments/01-timing/src/timer.mjs"), "--csv"], check=True)
    subprocess.run([sys.executable, "-B", "-m", "unittest", "test_analysis.py"],
                   cwd=ROOT / "learning/cpp/19-latency-jitter-percentiles", check=True)
    count += 2
    for directory in [ROOT / "experiments/01-timing/data",
                      *sorted((ROOT / "experiments/01-timing/results").glob("*/"))]:
        if (directory / "SHA256SUMS").is_file():
            subprocess.run(["sha256sum", "--strict", "-c", "SHA256SUMS"], cwd=directory,
                           stdout=subprocess.DEVNULL, check=True)
            print(f"PASS integrity {directory.name}", flush=True)
            count += 1
    subprocess.run([sys.executable, "-B", str(ROOT / "tests/check_advanced.py"),
                    "--bin-dir", str(output)], check=True)
    count += sum(1 for line in subprocess.check_output(
        [sys.executable, "-B", "-c",
         "import sys; sys.path.insert(0,'tests'); from check_advanced import CASES; print(*CASES,sep='\\n')"],
        cwd=ROOT, text=True).splitlines() if line)
    print(f"DIRECT VALIDATION PASSED: {len(targets)} targets, {count} test cases ({args.mode})")


if __name__ == "__main__":
    main()
