"""Functional checks for Groups I–M; no latency thresholds."""
import argparse
import csv
import importlib.util
import io
import json
import os
import select
import socket
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NODE_LAB = ROOT / "learning/node/runtime.mjs"
EVENT_LOOP = ROOT / "experiments/advanced/event_loop.mjs"
MEASURE = ROOT / "projects/05-measurement-toolkit/measure.py"
DIAGNOSTICS = ("AddressSanitizer", "LeakSanitizer", "ThreadSanitizer",
               "UndefinedBehaviorSanitizer", "runtime error:")


def require(ok, message):
    if not ok:
        raise ValueError(message)


def execute(command, expected=0):
    env = {k: v for k, v in os.environ.items() if k not in ("NODE_OPTIONS", "NODE_PATH")}
    result = subprocess.run([str(x) for x in command], capture_output=True,
                            text=True, timeout=30, env=env)
    require(not any(pattern in result.stderr for pattern in DIAGNOSTICS), result.stderr)
    require(result.returncode == expected,
            f"{command}: expected {expected}, got {result.returncode}\n{result.stderr}")
    return result.stdout


def csv_rows(output, header, count):
    reader = csv.reader(io.StringIO(output), strict=True)
    require(next(reader, None) == header, "unexpected CSV header")
    rows = list(reader)
    require(len(rows) == count and all(len(row) == len(header) for row in rows),
            "unexpected CSV shape")
    return [[int(value) for value in row] for row in rows]


def server_check(binary):
    with subprocess.Popen([str(binary), "0", "2"], text=True,
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE) as process:
        try:
            require(bool(select.select([process.stdout], [], [], 10)[0]), "server startup timeout")
            line = process.stdout.readline()
            require(line.startswith("PORT: "), f"server startup failed: {line}")
            port = int(line.split()[1])
            with socket.create_connection(("127.0.0.1", port), timeout=5) as first:
                with socket.create_connection(("127.0.0.1", port), timeout=5) as second:
                    first.sendall(b"frag")
                    second.sendall(b"second\n")
                    first.sendall(b"mented\n")
                    for conn, expected in ((first, b"fragmented\n"), (second, b"second\n")):
                        chunks = []
                        while True:
                            chunk = conn.recv(1024)
                            if not chunk:
                                break
                            chunks.append(chunk)
                        require(b"".join(chunks) == expected, "echo mismatch")
            output, error = process.communicate(timeout=10)
            require(process.returncode == 0 and "Completed: 2" in output and
                    not any(pattern in error for pattern in DIAGNOSTICS),
                    f"server failed: {output} {error}")
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()


def toolkit_check():
    spec = importlib.util.spec_from_file_location("measure", MEASURE)
    measure = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(measure)
    reference = ROOT / "experiments/advanced/results/reference-smoke"
    require(measure.verify(reference) == 50, "reference manifest")
    summary = json.loads((reference / "summary.json").read_text())
    require(len(summary) == 42, "reference dataset count")
    for record in summary:
        values = measure.load(reference / record["dataset"], record["column"])
        require(measure.summarize(values) == record["statistics"], "stored statistics")
    import re
    page = (ROOT / "visual-studies/index.html").read_text(encoding="utf-8")
    template = (ROOT / "visual-studies/template.html").read_text(encoding="utf-8")
    data = {name: measure.load(ROOT / f"experiments/01-timing/data/{name}.csv")
            for name in ("cpp", "node")}
    require(page == template.replace("__DATA_JSON__", json.dumps(data, separators=(",", ":"))),
            "stale offline visual data")
    require(re.search(r"<script>.*</script>", page, re.S) is not None, "missing visual script")
    with tempfile.TemporaryDirectory() as temp:
        path = Path(temp)
        sample = path / "test.csv"
        sample.write_text("elapsed_ns\n1\n2\n99\n")
        stats = measure.summarize(measure.load(sample))
        require(stats["median"] == 2 and stats["p99"] == 99, "wrong statistics")
        (path / "SHA256SUMS").write_text(measure.manifest(path))
        require(measure.verify(path) == 1, "wrong file count")
        sample.write_text("elapsed_ns\n-1\n")
        for action in (lambda: measure.load(sample), lambda: measure.verify(path)):
            try:
                action()
            except ValueError:
                pass
            else:
                raise ValueError("invalid input unexpectedly accepted")
        sample.write_text("elapsed_ns\n1,2\n")
        try:
            measure.load(sample)
        except ValueError:
            pass
        else:
            raise ValueError("malformed CSV accepted")


def check(case, bin_dir, node):
    binary = lambda name: bin_dir / name
    modes = {"elf": "ELF class:", "fd": "Received: X", "process": "Child exit: 0",
             "memory": "Pages touched: 4", "epoll": "Ready byte: R",
             "observe": "Process status read"}
    if case in modes:
        require(modes[case] in execute([binary("linux_lab"), case]), "unexpected Linux output")
    elif case.startswith("node-"):
        mode = case[5:]
        result = json.loads(execute([node, NODE_LAB, mode]))
        if mode == "execution":
            require(result["sum"] == 338350 and result["v8"], "wrong execution result")
        elif mode == "memory":
            require(result["retained"] == 10000 and result["after"]["heapUsed"] > 0, "missing memory data")
        elif mode == "event-loop":
            require(result["order"] == ["sync", "microtask", "promise", "timer"], "unexpected event order")
        elif mode == "io":
            import hashlib
            require(result["sha256"] == hashlib.sha256(NODE_LAB.read_bytes()).hexdigest(), "wrong SHA")
        elif mode == "workers":
            require(result["workerSum"] == 338350 and result["threadPoolBytes"] == 16, "wrong worker result")
        elif mode == "diagnostics":
            require(0 <= result["utilization"] <= 1 and result["count"] >= 0, "invalid diagnostics")
        else:
            raise ValueError("unknown Node test")
    elif case == "scheduler":
        for mode in ("relative", "absolute"):
            rows = csv_rows(execute([binary("periodic_scheduler"), mode, "8", "1000"]),
                            ["sample", "elapsed_ns", "lateness_ns", "drift_ns"], 8)
            require([row[0] for row in rows] == list(range(1, 9)), "sample order")
            require(all(row[1] >= 0 for row in rows), "negative duration")
            elapsed = 0
            for index, duration, _, drift in rows:
                elapsed += duration
                require(abs(elapsed - index * 1000000 - drift) <= index, "drift identity")
    elif case == "monitor":
        require("Threads:" in execute([binary("system_monitor")]), "missing process metric")
    elif case == "executor":
        for threads in (1, 4):
            require("Sum of squares: 338350" in execute([binary("task_executor"), threads, 100]),
                    "task checksum mismatch")
    elif case == "server":
        server_check(binary("epoll_server"))
    elif case == "toolkit":
        toolkit_check()
    elif case in ("atomic", "allocation"):
        modes = ("shared", "separate") if case == "atomic" else ("allocate", "reuse", "row", "column")
        for mode in modes:
            rows = csv_rows(execute([binary("performance_probe"), mode, 32]), ["elapsed_ns"], 1)
            require(rows[0][0] >= 0, "negative duration")
    elif case == "event-timing":
        for mode in ("idle", "work"):
            rows = csv_rows(execute([node, EVENT_LOOP, mode, 8]), ["elapsed_ns"], 8)
            require(all(row[0] >= 0 for row in rows), "negative duration")
    elif case == "invalid":
        for command in ([binary("linux_lab"), "invalid"],
                        [binary("periodic_scheduler"), "absolute", 0, 1000],
                        [binary("system_monitor"), "../etc"],
                        [binary("task_executor"), 0, 100],
                        [binary("epoll_server"), 65536, 1],
                        [binary("performance_probe"), "allocate", 999999],
                        [node, NODE_LAB, "invalid"],
                        [node, EVENT_LOOP, "work", 0]):
            execute(command, expected=1)
    else:
        raise ValueError(f"unknown case: {case}")


CASES = ["elf", "fd", "process", "memory", "epoll", "observe",
         "node-execution", "node-memory", "node-event-loop", "node-io", "node-workers",
         "node-diagnostics", "scheduler", "monitor", "executor", "server", "toolkit",
         "atomic", "allocation", "event-timing", "invalid"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin-dir", type=Path, required=True)
    parser.add_argument("--node", default="node")
    parser.add_argument("--case", choices=[*CASES, "all"], default="all")
    args = parser.parse_args()
    for case in CASES if args.case == "all" else [args.case]:
        check(case, args.bin_dir.resolve(), args.node)
        print(f"PASS {case}")


if __name__ == "__main__":
    main()
