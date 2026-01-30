# Core C++ library
add_library(mathlib STATIC
    calculator.cpp
    calculator.h
)

target_include_directories(mathlib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
