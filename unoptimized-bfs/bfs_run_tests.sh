#!/bin/bash

# Define variables for file names
TEST_FILE="bfs_test.cpp"
SOURCE_FILES="bfs.cpp file_reader.cpp"  # Ensure file_reader.cpp is included
OUTPUT_EXEC="test_runner"

# Compilation
echo "Compiling test files..."
g++ -std=c++17 -lgtest -lgtest_main -pthread $TEST_FILE $SOURCE_FILES -o $OUTPUT_EXEC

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
