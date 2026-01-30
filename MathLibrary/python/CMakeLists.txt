# Find Python
find_package(Python COMPONENTS Interpreter Development REQUIRED)

# Option 1: Use locally installed pybind11 (preferred for offline)
# Set pybind11_ROOT if installed in non-standard location:
# set(pybind11_ROOT "/path/to/pybind11")

find_package(pybind11 QUIET)

if(NOT pybind11_FOUND)
    message(STATUS "pybind11 not found locally, attempting to fetch from internet...")
    # Fallback: Fetch pybind11 (requires internet)
    include(FetchContent)
    FetchContent_Declare(
        pybind11
        GIT_REPOSITORY https://github.com/pybind/pybind11.git
        GIT_TAG v2.11.1
    )
    FetchContent_MakeAvailable(pybind11)
else()
    message(STATUS "Using locally installed pybind11")
endif()

# Python bindings module
pybind11_add_module(mathlib_py bindings.cpp)

target_link_libraries(mathlib_py PRIVATE mathlib)

# Set output name to mathlib_py
set_target_properties(mathlib_py PROPERTIES
    OUTPUT_NAME "mathlib_py"
)

# Install the Python module
install(TARGETS mathlib_py
    LIBRARY DESTINATION ${CMAKE_CURRENT_SOURCE_DIR}
)
