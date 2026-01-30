# Option 1: Use locally installed GoogleTest (preferred for offline)
# Set GoogleTest_ROOT if installed in non-standard location:
# set(GoogleTest_ROOT "/path/to/googletest")

find_package(GTest QUIET)

if(NOT GTest_FOUND)
    message(STATUS "GoogleTest not found locally, attempting to fetch from internet...")
    # Fallback: Fetch GoogleTest (requires internet)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
else()
    message(STATUS "Using locally installed GoogleTest")
endif()

# Enable Google Test discovery
include(GoogleTest)

# C++ tests executable
add_executable(cpp_tests
    test_calculator.cpp
)

target_link_libraries(cpp_tests PRIVATE
    mathlib
    GTest::gtest_main
)

# Discover tests for test explorer
gtest_discover_tests(cpp_tests)
