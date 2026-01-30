import unittest
import sys
import os

# Add the build directory to Python path to import the module
# This will be adjusted based on your build configuration
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', 'build', 'lib'))

try:
    import mathlib_py
except ImportError:
    print("Warning: mathlib_py module not found. Make sure to build the project first.")
    print("Expected location: build/lib/mathlib_py.*.so (Linux) or build/lib/Release/mathlib_py.*.pyd (Windows)")
    sys.exit(1)


class TestCalculatorBindings(unittest.TestCase):
    def setUp(self):
        self.calc = mathlib_py.Calculator()

    def test_add(self):
        self.assertEqual(self.calc.add(2, 3), 5)
        self.assertEqual(self.calc.add(100, 200), 300)

    def test_add_negative(self):
        self.assertEqual(self.calc.add(-5, -3), -8)
        self.assertEqual(self.calc.add(-10, 5), -5)

    def test_subtract(self):
        self.assertEqual(self.calc.subtract(10, 3), 7)
        self.assertEqual(self.calc.subtract(5, 10), -5)

    def test_multiply(self):
        self.assertEqual(self.calc.multiply(4, 5), 20)
        self.assertEqual(self.calc.multiply(-3, 7), -21)

    def test_divide(self):
        self.assertAlmostEqual(self.calc.divide(10.0, 2.0), 5.0)
        self.assertAlmostEqual(self.calc.divide(7.0, 2.0), 3.5)

    def test_divide_by_zero(self):
        with self.assertRaises(Exception):
            self.calc.divide(10.0, 0.0)

    def test_add_vectors(self):
        a = [1, 2, 3]
        b = [4, 5, 6]
        result = self.calc.add_vectors(a, b)
        self.assertEqual(result, [5, 7, 9])

    def test_add_vectors_different_sizes(self):
        a = [1, 2, 3]
        b = [4, 5]
        with self.assertRaises(Exception):
            self.calc.add_vectors(a, b)

    def test_mean(self):
        values = [1.0, 2.0, 3.0, 4.0, 5.0]
        self.assertAlmostEqual(self.calc.mean(values), 3.0)

    def test_mean_empty_vector(self):
        with self.assertRaises(Exception):
            self.calc.mean([])

    def test_reverse_string(self):
        self.assertEqual(self.calc.reverse("hello"), "olleh")
        self.assertEqual(self.calc.reverse(""), "")
        self.assertEqual(self.calc.reverse("a"), "a")


if __name__ == '__main__':
    unittest.main()
