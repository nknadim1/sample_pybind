#include "calculator.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace mathlib {

int Calculator::add(int a, int b) const {
    return a + b;
}

int Calculator::subtract(int a, int b) const {
    return a - b;
}

int Calculator::multiply(int a, int b) const {
    return a * b;
}

double Calculator::divide(double a, double b) const {
    if (b == 0.0) {
        throw std::invalid_argument("Division by zero");
    }
    return a / b;
}

std::vector<int> Calculator::addVectors(const std::vector<int>& a, const std::vector<int>& b) const {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vectors must have the same size");
    }
    
    std::vector<int> result(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        result[i] = a[i] + b[i];
    }
    return result;
}

double Calculator::mean(const std::vector<double>& values) const {
    if (values.empty()) {
        throw std::invalid_argument("Cannot compute mean of empty vector");
    }
    
    double sum = std::accumulate(values.begin(), values.end(), 0.0);
    return sum / values.size();
}

std::string Calculator::reverse(const std::string& input) const {
    std::string result = input;
    std::reverse(result.begin(), result.end());
    return result;
}

} // namespace mathlib
