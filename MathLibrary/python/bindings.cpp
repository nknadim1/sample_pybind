#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "calculator.h"

namespace py = pybind11;

PYBIND11_MODULE(mathlib_py, m) {
    m.doc() = "Python bindings for mathlib calculator";

    py::class_<mathlib::Calculator>(m, "Calculator")
        .def(py::init<>())
        .def("add", &mathlib::Calculator::add,
             "Add two integers",
             py::arg("a"), py::arg("b"))
        .def("subtract", &mathlib::Calculator::subtract,
             "Subtract two integers",
             py::arg("a"), py::arg("b"))
        .def("multiply", &mathlib::Calculator::multiply,
             "Multiply two integers",
             py::arg("a"), py::arg("b"))
        .def("divide", &mathlib::Calculator::divide,
             "Divide two numbers",
             py::arg("a"), py::arg("b"))
        .def("add_vectors", &mathlib::Calculator::addVectors,
             "Add two vectors element-wise",
             py::arg("a"), py::arg("b"))
        .def("mean", &mathlib::Calculator::mean,
             "Calculate mean of a vector",
             py::arg("values"))
        .def("reverse", &mathlib::Calculator::reverse,
             "Reverse a string",
             py::arg("input"));
}
