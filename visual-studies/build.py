"""Regenerate the offline visual study from the immutable original datasets."""
import csv
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
DATA = ROOT / "experiments/01-timing/data"


def read(path):
    with path.open(newline="", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        if reader.fieldnames != ["elapsed_ns"]:
            raise ValueError(f"{path}: unexpected CSV header")
        values = [int(row["elapsed_ns"]) for row in reader]
    if len(values) != 1024 or any(value < 0 for value in values):
        raise ValueError(f"{path}: invalid data")
    return values


def main():
    data = {name: read(DATA / f"{name}.csv") for name in ("cpp", "node")}
    template = (HERE / "template.html").read_text(encoding="utf-8")
    page = template.replace("__DATA_JSON__", json.dumps(data, separators=(",", ":")))
    (HERE / "index.html").write_text(page, encoding="utf-8")


if __name__ == "__main__":
    main()
