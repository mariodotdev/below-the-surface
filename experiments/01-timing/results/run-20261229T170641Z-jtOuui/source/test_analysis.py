import io
import statistics
import unittest

from contextlib import redirect_stdout
from pathlib import Path
from tempfile import TemporaryDirectory

from analyze import analyze, load_samples, nearest_rank

from analyze import nearest_rank


class PercentileTests(unittest.TestCase):

    def test_p50(self):
        self.assertEqual(
            nearest_rank([1, 2, 3, 4, 5], 50),
            3,
        )

    def test_p99_small_dataset(self):
        self.assertEqual(
            nearest_rank([1, 2, 3, 4, 5], 99),
            5,
        )

    def test_unsorted_dataset(self):
        self.assertEqual(
            nearest_rank([5, 1, 4, 2, 3], 90),
            5,
        )

    def test_outlier(self):
        samples = [1] * 99 + [101]

        self.assertEqual(nearest_rank(samples, 99), 1)
        self.assertEqual(nearest_rank(samples, 100), 101)

    def test_empty_dataset(self):
        with self.assertRaises(ValueError):
            nearest_rank([], 99)

    def test_invalid_percentile(self):
        with self.assertRaises(ValueError):
            nearest_rank([1, 2, 3], 101)
class DatasetTests(unittest.TestCase):

    def setUp(self):
        directory = TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.path = Path(directory.name) / "samples.csv"

    def write(self, text):
        self.path.write_text(text, encoding="utf-8")

    def test_valid_dataset(self):
        self.write("elapsed_ns\n0\n1000\n")
        self.assertEqual(
            load_samples(self.path), [0, 1000]
        )

    def test_invalid_header(self):
        for header in (
            "duration", "elapsed_ns,elapsed_ns", ""
        ):
            with self.subTest(header=header):
                self.write(header + "\n1\n")

                with self.assertRaises(ValueError):
                    load_samples(self.path)

    def test_empty_dataset(self):
        self.write("elapsed_ns\n")

        with self.assertRaises(ValueError):
            load_samples(self.path)

    def test_invalid_row_width(self):
        for row in ("1,2", ""):
            with self.subTest(row=row):
                self.write("elapsed_ns\n" + row + "\n")

                with self.assertRaises(ValueError):
                    load_samples(self.path)

    def test_invalid_duration(self):
        for value in ("-1", "1.5", "1_000", "abc", " 1"):
            with self.subTest(value=value):
                self.write("elapsed_ns\n" + value + "\n")

                with self.assertRaises(ValueError):
                    load_samples(self.path)

    def test_invalid_csv(self):
        self.write('elapsed_ns\n"123\n')

        with self.assertRaises(ValueError):
            load_samples(self.path)

    def test_even_sample_median(self):
        samples = [1, 2, 3, 4]

        self.assertEqual(nearest_rank(samples, 50), 2)
        self.assertEqual(statistics.median(samples), 2.5)

    def test_deadline_boundary(self):
        self.write(
            "elapsed_ns\n1999999\n2000000\n2000001\n"
        )

        output = io.StringIO()

        with redirect_stdout(output):
            analyze(self.path, 1_000_000, 2_000_000)

        self.assertIn(
            "Deadline misses: 1/3", output.getvalue()
        )

        self.assertIn(
            "Deadline miss rate: 33.3333%",
            output.getvalue()
        )

if __name__ == "__main__":
    unittest.main()