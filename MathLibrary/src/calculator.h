#pragma once

#include <vector>
#include <string>

namespace mathlib {

class Calculator {
public:
    Calculator() = default;
    ~Calculator() = default;

    // Basic arithmetic operations
    int add(int a, int b) const;
    int subtract(int a, int b) const;
    int multiply(int a, int b) const;
    double divide(double a, double b) const;

    // Vector operations
    std::vector<int> addVectors(const std::vector<int>& a, const std::vector<int>& b) const;
    double mean(const std::vector<double>& values) const;

    // String operations
    std::string reverse(const std::string& input) const;
};

} // namespace mathlib
