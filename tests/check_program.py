import argparse
import csv
import io
import subprocess
import sys


SANITIZER_DIAGNOSTICS = (
    "AddressSanitizer",
    "LeakSanitizer",
    "ThreadSanitizer",
    "UndefinedBehaviorSanitizer",
    "runtime error:"
)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def validate_csv(output):
    reader = csv.reader(
        io.StringIO(output),
        strict=True
    )

    require(
        next(reader, None) == ["elapsed_ns"],
        "Expected elapsed_ns CSV header"
    )

    samples = []

    for row in reader:
        require(
            len(row) == 1,
            "Expected exactly one CSV field"
        )

        value = row[0]

        require(
            value.isascii() and value.isdecimal(),
            f"Invalid elapsed time: {value!r}"
        )

        samples.append(int(value))

    require(
        len(samples) == 1024,
        f"Expected 1024 samples, got {len(samples)}"
    )

    print(f"Validated {len(samples)} timing samples")


def validate_lines(output, expected):
    lines = iter(
        line.strip()
        for line in output.splitlines()
    )

    for requirement in expected:
        for line in lines:
            if line == requirement:
                break
        else:
            raise ValueError(
                f"Expected output line: {requirement!r}"
            )


def validate_sanitizer_diagnostics(stderr):
    for diagnostic in SANITIZER_DIAGNOSTICS:
        require(
            diagnostic not in stderr,
            f"Unexpected sanitizer diagnostic: {diagnostic}"
        )


def main():
    parser = argparse.ArgumentParser(
        description="Validate an executable's observable behavior"
    )

    parser.add_argument("program")

    parser.add_argument(
        "--arg",
        action="append",
        default=[]
    )

    parser.add_argument(
        "--exit-code",
        type=int,
        default=0
    )

    parser.add_argument(
        "--line",
        action="append",
        default=[]
    )

    parser.add_argument(
        "--contains",
        action="append",
        default=[]
    )

    parser.add_argument(
        "--absent",
        action="append",
        default=[]
    )

    parser.add_argument(
        "--newline",
        action="store_true"
    )

    parser.add_argument(
        "--csv",
        action="store_true"
    )

    args = parser.parse_args()

    command = [args.program, *args.arg]

    try:
        result = subprocess.run(
            command,
            input="\n" if args.newline else "",
            capture_output=True,
            text=True,
            timeout=45,
            check=False
        )

    except (OSError, subprocess.TimeoutExpired) as error:
        print(
            f"Execution failed: {error}",
            file=sys.stderr
        )

        return 1

    combined_output = result.stdout + result.stderr

    try:
        validate_sanitizer_diagnostics(result.stderr)

        require(
            result.returncode == args.exit_code,
            f"Expected exit code {args.exit_code}, "
            f"got {result.returncode}"
        )

        validate_lines(result.stdout, args.line)

        for fragment in args.contains:
            require(
                fragment in combined_output,
                f"Missing output: {fragment!r}"
            )

        for fragment in args.absent:
            require(
                fragment not in combined_output,
                f"Unexpected output: {fragment!r}"
            )

        if args.csv:
            validate_csv(result.stdout)

    except (ValueError, csv.Error) as error:
        print(
            f"Validation failed: {error}",
            file=sys.stderr
        )

        print(
            f"STDOUT:\n{result.stdout}",
            file=sys.stderr
        )

        print(
            f"STDERR:\n{result.stderr}",
            file=sys.stderr
        )

        return 1

    print(f"Validation passed: {args.program}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
