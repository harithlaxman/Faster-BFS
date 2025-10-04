#!/bin/bash

# Define variables for file names
TEST_FILE="bfs_test.cpp"
SOURCE_FILES="bfs.cpp file_reader.cpp"
OUTPUT_EXEC="test_runner"

# Set OpenMP flags for MacOS
export LDFLAGS="-L/usr/local/opt/libomp/lib"
export CPPFLAGS="-I/usr/local/opt/libomp/include"

# Compilation with OpenMP
echo "Compiling test files..."
g++ -std=c++17 -O3 \
    -Xpreprocessor -fopenmp \
    $CPPFLAGS \
    $LDFLAGS \
    -lomp \
    -lgtest -lgtest_main -ltbb -lpthread \
    -lbenchmark -lgflags \
    $TEST_FILE $SOURCE_FILES -o $OUTPUT_EXEC


# Check if compilation was successful
if [ $? -ne 0 ]; then
    echo "Compilation failed. Exiting."
    exit 1
fi

# Running the test binary
echo "Running tests..."
./$OUTPUT_EXEC

# Capture exit status of test execution
TEST_EXIT_CODE=$?

# Display results
if [ $TEST_EXIT_CODE -eq 0 ]; then
    echo "✅ All tests passed successfully!"
else
    echo "❌ Some tests failed. Check the output above."
fi

exit $TEST_EXIT_CODE
