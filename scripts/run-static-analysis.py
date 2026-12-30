
import argparse
import json
import shutil
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent

ALLOWED_ROOTS = (
    ROOT / "learning/cpp",
    ROOT / "experiments/01-timing/src",
    ROOT / "learning/linux",
    ROOT / "experiments/advanced",
    ROOT / "projects"
)

EXCLUDED_ROOT = ROOT / "learning/cpp/11-data-races"


def load_sources(build_directory):
    database = build_directory / "compile_commands.json"

    entries = json.loads(
        database.read_text(encoding="utf-8")
    )

    sources = set()

    for entry in entries:
        source = (
            Path(entry["directory"])
            / entry["file"]
        ).resolve()

        if not source.is_file():
            raise ValueError(f"Source file not found: {source}")

        if source.suffix != ".cpp":
            raise ValueError(f"Unexpected source type: {source}")

        if not any(
            source.is_relative_to(directory)
            for directory in ALLOWED_ROOTS
        ):
            raise ValueError(
                f"Source outside analysis scope: {source}"
            )

        if source.is_relative_to(EXCLUDED_ROOT):
            raise ValueError(
                f"Unsafe example in analysis scope: {source}"
            )

        sources.add(source)

    if not sources:
        raise ValueError("No source files found")

    return sorted(sources)


def main():
    parser = argparse.ArgumentParser(
        description="Run static analysis on active C++ sources"
    )

    parser.add_argument(
        "--build-dir",
        default="build/presets/clang-debug"
    )

    parser.add_argument(
        "--tool",
        default="clang-tidy"
    )

    parser.add_argument(
        "--strict",
        action="store_true",
        help="Treat clang-tidy warnings as errors"
    )

    args = parser.parse_args()

    tool = shutil.which(args.tool)

    if tool is None:
        print(
            f"Static analysis tool not found: {args.tool}",
            file=sys.stderr
        )

        return 1

    build_directory = (
        ROOT / args.build_dir
    ).resolve()

    config = ROOT / ".clang-tidy"

    if not config.is_file():
        print(
            f"Configuration not found: {config}",
            file=sys.stderr
        )

        return 1

    try:
        sources = load_sources(build_directory)

    except (OSError, ValueError, KeyError) as error:
        print(
            f"Cannot load compilation database: {error}",
            file=sys.stderr
        )

        return 1

    failed = []

    for index, source in enumerate(sources, start=1):
        relative = source.relative_to(ROOT)

        print(
            f"[{index}/{len(sources)}] {relative}",
            flush=True
        )

        command = [
            tool,
            "-p",
            str(build_directory),
            f"--config-file={config}",
        ]

        if args.strict:
            command.append("--warnings-as-errors=*")

        command.append(str(source))

        try:
            result = subprocess.run(
                command,
                cwd=ROOT,
                check=False
            )

        except OSError as error:
            print(
                f"Execution failed: {error}",
                file=sys.stderr
            )

            return 1

        if result.returncode != 0:
            failed.append(relative)

    print("\nStatic analysis summary")

    print(f"Sources analyzed: {len(sources)}")
    print(f"Tool failures: {len(failed)}")

    for source in failed:
        print(f"FAILED: {source}")

    if failed:
        return 1

    print("Static analysis completed successfully.")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
