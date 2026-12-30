import argparse
import csv
import statistics
from pathlib import Path


def load_samples(path):
    with path.open(newline="", encoding="utf-8") as file:
        reader = csv.DictReader(file)

        if "elapsed_ns" not in (reader.fieldnames or []):
            raise ValueError(f"{path}: missing elapsed_ns column")

        samples = [
            int(row["elapsed_ns"])
            for row in reader
        ]

    if not samples:
        raise ValueError(f"{path}: empty dataset")

    if any(value < 0 for value in samples):
        raise ValueError(f"{path}: negative elapsed duration")

    return samples


def nearest_rank(samples, percentile):
    if not samples:
        raise ValueError("Empty dataset")

    if not 1 <= percentile <= 100:
        raise ValueError("Percentile must be between 1 and 100")

    ordered = sorted(samples)

    rank = (percentile * len(ordered) + 99) // 100

    return ordered[rank - 1]


def milliseconds(value):
    return value / 1_000_000


def analyze(path, target_ns, deadline_ns):
    samples = load_samples(path)

    p50 = nearest_rank(samples, 50)
    p90 = nearest_rank(samples, 90)
    p95 = nearest_rank(samples, 95)
    p99 = nearest_rank(samples, 99)

    misses = sum(
        value > deadline_ns
        for value in samples
    )

    miss_rate = 100 * misses / len(samples)

    print(f"\nDataset: {path}")
    print(f"Samples: {len(samples)}")

    metrics = {
        "Minimum": min(samples),
        "Mean": statistics.mean(samples),
        "Median": statistics.median(samples),
        "P50": p50,
        "P90": p90,
        "P95": p95,
        "P99": p99,
        "Maximum": max(samples),
        "Range": max(samples) - min(samples),
        "P99-P50 spread": p99 - p50,
        "Median delay error": statistics.median(samples) - target_ns,
    }

    for name, value in metrics.items():
        print(f"{name}: {milliseconds(value):.6f} ms")

    print(f"Target: {milliseconds(target_ns):.3f} ms")
    print(f"Deadline: {milliseconds(deadline_ns):.3f} ms")
    print(f"Deadline misses: {misses}/{len(samples)}")
    print(f"Deadline miss rate: {miss_rate:.4f}%")


def main():
    parser = argparse.ArgumentParser()

    parser.add_argument(
        "files",
        nargs="+",
        type=Path,
    )

    parser.add_argument(
        "--target-ns",
        type=int,
        default=1_000_000,
    )

    parser.add_argument(
        "--deadline-ns",
        type=int,
        default=2_000_000,
    )

    args = parser.parse_args()

    if args.target_ns <= 0 or args.deadline_ns <= 0:
        parser.error("Target and deadline must be positive")

    for path in args.files:
        analyze(path, args.target_ns, args.deadline_ns)


if __name__ == "__main__":
    main()