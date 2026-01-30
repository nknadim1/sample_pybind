#include <gtest/gtest.h>
#include "calculator.h"

using namespace mathlib;

class CalculatorTest : public ::testing::Test {
protected:
    Calculator calc;
};

// Basic arithmetic tests
TEST_F(CalculatorTest, AddPositiveNumbers) {
    EXPECT_EQ(calc.add(2, 3), 5);
    EXPECT_EQ(calc.add(100, 200), 300);
}

TEST_F(CalculatorTest, AddNegativeNumbers) {
    EXPECT_EQ(calc.add(-5, -3), -8);
    EXPECT_EQ(calc.add(-10, 5), -5);
}

TEST_F(CalculatorTest, Subtract) {
    EXPECT_EQ(calc.subtract(10, 3), 7);
    EXPECT_EQ(calc.subtract(5, 10), -5);
}

TEST_F(CalculatorTest, Multiply) {
    EXPECT_EQ(calc.multiply(4, 5), 20);
    EXPECT_EQ(calc.multiply(-3, 7), -21);
}

TEST_F(CalculatorTest, Divide) {
    EXPECT_DOUBLE_EQ(calc.divide(10.0, 2.0), 5.0);
    EXPECT_DOUBLE_EQ(calc.divide(7.0, 2.0), 3.5);
}

TEST_F(CalculatorTest, DivideByZeroThrows) {
    EXPECT_THROW(calc.divide(10.0, 0.0), std::invalid_argument);
}

// Vector operations tests
TEST_F(CalculatorTest, AddVectors) {
    std::vector<int> a = {1, 2, 3};
    std::vector<int> b = {4, 5, 6};
    std::vector<int> expected = {5, 7, 9};
    
    EXPECT_EQ(calc.addVectors(a, b), expected);
}

TEST_F(CalculatorTest, AddVectorsDifferentSizesThrows) {
    std::vector<int> a = {1, 2, 3};
    std::vector<int> b = {4, 5};
    
    EXPECT_THROW(calc.addVectors(a, b), std::invalid_argument);
}

TEST_F(CalculatorTest, Mean) {
    std::vector<double> values = {1.0, 2.0, 3.0, 4.0, 5.0};
    EXPECT_DOUBLE_EQ(calc.mean(values), 3.0);
}

TEST_F(CalculatorTest, MeanEmptyVectorThrows) {
    std::vector<double> empty;
    EXPECT_THROW(calc.mean(empty), std::invalid_argument);
}

// String operations tests
TEST_F(CalculatorTest, ReverseString) {
    EXPECT_EQ(calc.reverse("hello"), "olleh");
    EXPECT_EQ(calc.reverse(""), "");
    EXPECT_EQ(calc.reverse("a"), "a");
}
