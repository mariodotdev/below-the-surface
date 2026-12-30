"""Run paired studies 02–07. New runs never overwrite historical observations."""
import argparse
import datetime
import importlib.util
import json
import os
import platform
import select
import shutil
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOL = ROOT / "projects/05-measurement-toolkit/measure.py"
spec = importlib.util.spec_from_file_location("measure", TOOL)
measure = importlib.util.module_from_spec(spec)
spec.loader.exec_module(measure)

STUDIES = {
    "02": ("relative", "absolute"),
    "03": ("relative", "absolute"),
    "04": ("idle", "contended"),
    "05": ("shared", "separate"),
    "06": ("idle", "work"),
    "07": ("allocate", "reuse", "row", "column"),
}


def collect(study, condition, args, data):
    scheduler = str(args.bin_dir / "periodic_scheduler")
    probe = str(args.bin_dir / "performance_probe")
    load = None
    original_affinity = os.sched_getaffinity(0)
    if study in ("02", "03"):
        command = [scheduler, condition, str(args.samples), "1000"]
    elif study == "04":
        command = [scheduler, "absolute", str(args.samples), "1000"]
        # Only study 04 pins both processes to a single logical CPU.
    elif study == "05":
        command = [probe, condition, str(args.samples * 1000)]
    elif study == "06":
        command = ["node", str(ROOT / "experiments/advanced/event_loop.mjs"),
                   condition, str(args.samples)]
    else:
        command = [probe, condition, str(min(args.samples, 16) if condition in ("row", "column") else args.samples)]
    try:
        if study == "04":
            os.sched_setaffinity(0, {args.cpu})
            if condition == "contended":
                load = subprocess.Popen([probe, "burn", str(max(5000, args.samples * 5))],
                                        stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
                if not select.select([load.stdout], [], [], 5)[0] or load.stdout.readline().strip() != "READY":
                    raise RuntimeError("contention process did not become ready")
        result = subprocess.run(command, capture_output=True, text=True, check=True, timeout=90)
        data.write_text(result.stdout, encoding="utf-8")
        if load is not None and load.poll() is not None:
            raise RuntimeError("contention process ended before measurement completed")
        return {"command": [Path(arg).name if os.path.isabs(arg) else arg for arg in command],
                "stderr": result.stderr}
    finally:
        try:
            if load is not None:
                if load.poll() is None:
                    load.terminate()
                load.wait(timeout=10)
                load.stdout.close()
        finally:
            if study == "04":
                os.sched_setaffinity(0, original_affinity)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--study", choices=[*STUDIES, "all"], default="all")
    parser.add_argument("--bin-dir", type=Path, default=ROOT / "build/presets/gcc-release/bin")
    parser.add_argument("--output", type=Path, default=Path.home() / "Experiments/below-the-surface/advanced")
    parser.add_argument("--samples", type=int, default=128)
    parser.add_argument("--rounds", type=int, default=5)
    parser.add_argument("--cpu", type=int, help="CPU for study 04 only")
    args = parser.parse_args()
    if not 1 <= args.samples <= 1000 or not 1 <= args.rounds <= 20:
        parser.error("samples must be 1..1000 and rounds 1..20")
    args.bin_dir = args.bin_dir.resolve()
    os.environ.pop("NODE_OPTIONS", None)
    os.environ.pop("NODE_PATH", None)
    allowed = os.sched_getaffinity(0)
    if args.cpu is not None:
        if args.cpu not in allowed:
            parser.error("CPU outside allowed affinity")
    if args.study in ("04", "all") and args.cpu is None:
        if len(allowed) != 1:
            parser.error("study 04 requires --cpu or an existing single-CPU affinity mask")
        args.cpu = next(iter(allowed))
    args.output.mkdir(parents=True, exist_ok=True)
    destination = Path(tempfile.mkdtemp(prefix="advanced-", dir=args.output))
    raw = destination / "data"
    raw.mkdir()
    snapshots = destination / "source"
    snapshots.mkdir()
    for path in [Path(__file__), ROOT / "experiments/advanced/event_loop.mjs",
                 ROOT / "experiments/advanced/performance_probe.cpp",
                 ROOT / "projects/01-periodic-scheduler/main.cpp", TOOL,
                 ROOT / "include/bts/linux.hpp"]:
        shutil.copyfile(path, snapshots / path.name)
    metadata = {
        "started_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "platform": platform.platform(), "architecture": platform.machine(),
        "python": platform.python_version(),
        "affinity": sorted(os.sched_getaffinity(0)),
        "contention_cpu": args.cpu,
        "node": subprocess.check_output(["node", "--version"], text=True).strip(),
        "samples": args.samples, "rounds": args.rounds,
        "binaries": {name: measure.digest(args.bin_dir / name)
                     for name in ("periodic_scheduler", "performance_probe")},
        "note": "Build flags depend on supplied binaries; hash identifies the exact executable.",
    }
    (destination / "metadata.json").write_text(json.dumps(metadata, indent=2) + "\n")
    selected = STUDIES if args.study == "all" else {args.study: STUDIES[args.study]}
    report = []
    try:
        for study, conditions in selected.items():
            for round_number in range(1, args.rounds + 1):
                order = conditions if round_number % 2 else tuple(reversed(conditions))
                for position, condition in enumerate(order, 1):
                    path = raw / f"{study}-{round_number}-{condition}.csv"
                    command = collect(study, condition, args, path)
                    column = "drift_ns" if study == "03" else "elapsed_ns"
                    values = measure.load(path, column)
                    expected = 1 if study in ("05", "07") else args.samples
                    if len(values) != expected:
                        raise ValueError(f"{path}: expected {expected} observations")
                    report.append({"study": study, "round": round_number,
                                   "position": position, "condition": condition,
                                   "dataset": str(path.relative_to(destination)),
                                   "column": column, "statistics": measure.summarize(values),
                                   **command})
        (destination / "summary.json").write_text(json.dumps(report, indent=2) + "\n")
        (destination / "SHA256SUMS").write_text(measure.manifest(destination))
        print(f"Verified files: {measure.verify(destination)}")
        print(destination)
    except Exception:
        print(f"Incomplete run (do not archive): {destination}")
        raise


if __name__ == "__main__":
    main()
