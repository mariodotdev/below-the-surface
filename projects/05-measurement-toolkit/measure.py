"""Strict, dependency-free CSV analysis and manifest verification."""
import argparse
import csv
import hashlib
import json
import math
import statistics
from pathlib import Path


def load(path, column="elapsed_ns"):
    with Path(path).open(encoding="utf-8", newline="") as stream:
        reader = csv.reader(stream, strict=True)
        header = next(reader, None)
        if not header or len(header) != len(set(header)) or column not in header:
            raise ValueError(f"{path}: invalid header")
        index = header.index(column)
        values = []
        for line, row in enumerate(reader, 2):
            if len(row) != len(header):
                raise ValueError(f"{path}:{line}: wrong field count")
            field = row[index]
            unsigned = field[1:] if field.startswith("-") else field
            if not unsigned.isascii() or not unsigned.isdecimal():
                raise ValueError(f"{path}:{line}: invalid integer")
            value = int(field)
            if column == "elapsed_ns" and value < 0:
                raise ValueError(f"{path}:{line}: negative duration")
            values.append(value)
    if not values:
        raise ValueError(f"{path}: empty dataset")
    return values


def summarize(values):
    ordered = sorted(values)
    if not ordered:
        raise ValueError("empty sample")
    def percentile(p):
        return ordered[math.ceil(p * len(ordered) / 100) - 1]
    return {"count": len(ordered), "min": ordered[0],
            "median": statistics.median(ordered), "p95": percentile(95),
            "p99": percentile(99), "max": ordered[-1]}


def digest(path):
    hasher = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda: stream.read(65536), b""):
            hasher.update(chunk)
    return hasher.hexdigest()


def manifest(directory):
    root = Path(directory).resolve()
    files = sorted(path for path in root.rglob("*")
                   if path.is_file() and path != root / "SHA256SUMS")
    if not files:
        raise ValueError("no files to preserve")
    lines = []
    for path in files:
        name = path.relative_to(root).as_posix()
        if path.is_symlink() or "\n" in name or "\\" in name:
            raise ValueError("unsupported manifest path")
        lines.append(f"{digest(path)}  {name}\n")
    return "".join(lines)


def verify(directory):
    root = Path(directory).resolve()
    expected = (root / "SHA256SUMS").read_text(encoding="utf-8")
    if expected != manifest(root):
        raise ValueError("manifest mismatch: missing, changed or unexpected files")
    return len(expected.splitlines())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    stats = sub.add_parser("stats")
    stats.add_argument("csv", type=Path)
    stats.add_argument("--column", default="elapsed_ns")
    checks = sub.add_parser("verify")
    checks.add_argument("directory", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "stats":
            print(json.dumps(summarize(load(args.csv, args.column)), indent=2))
        else:
            print(f"Verified files: {verify(args.directory)}")
    except (ValueError, OSError, csv.Error) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
