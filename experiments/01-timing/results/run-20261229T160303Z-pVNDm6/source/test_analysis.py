import unittest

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


if __name__ == "__main__":
    unittest.main()