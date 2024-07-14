# CMakeLists.txt
cmake_minimum_required(VERSION 3.10)
project(gra24cdaproject-g128)

# Set the C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add include directories
include_directories(/usr/local/include)

# Add SystemC include directory
include_directories(/usr/local/systemc/include)

# Add the SystemC library directory
link_directories(/usr/local/systemc/lib-linux64)

# Find the SystemC library
find_library(SYSTEMC_LIB NAMES systemc HINTS /usr/local/systemc/lib-linux64)

# Add Google Test
find_library(GTEST_LIB gtest HINTS /usr/local/lib)
find_library(GTEST_MAIN_LIB gtest_main HINTS /usr/local/lib)

# Add executable and specify source files
add_executable(runTests tests/test_modules.cpp)

# Link the Google Test libraries, pthread, and SystemC
target_link_libraries(runTests ${GTEST_LIB} ${GTEST_MAIN_LIB} pthread ${SYSTEMC_LIB})

# Optional: Define SC_ALLOW_DEPRECATED_IEEE_API to suppress deprecation warnings
add_definitions(-DSC_ALLOW_DEPRECATED_IEEE_API)
