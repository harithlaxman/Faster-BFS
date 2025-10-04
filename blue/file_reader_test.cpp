#include <gtest/gtest.h>
#include "file_reader.h"
#include <algorithm>  // for std::find
#include <fstream>

TEST(FileReaderTest, ReadGraphCSR) {
    // Create a temporary file
    std::string filename = "test_graph.txt";
    std::ofstream testFile(filename);
    
    // Write test data
    testFile << "AdjacencyGraph\n"
             << "5\n"    // num_nodes
             << "8\n"    // num_edges
             // row_ptr array (size = num_nodes + 1)
             << "0\n"    // node 0 starts at index 0
             << "2\n"    // node 1 starts at index 2
             << "4\n"    // node 2 starts at index 4
             << "6\n"    // node 3 starts at index 6
             << "7\n"    // node 4 starts at index 7
             << "8\n"    // end index
             // col_idx array (size = num_edges)
             << "1\n"    // edges from node 0
             << "2\n"
             << "0\n"    // edges from node 1
             << "2\n"
             << "0\n"    // edges from node 2
             << "1\n"
             << "4\n"    // edges from node 3
             << "3\n";   // edges from node 4
    testFile.close();

    // Read the graph
    CSRGraph csrGraph;
    bool success = readGraphCSR(filename, csrGraph);
    ASSERT_TRUE(success) << "Failed to read CSR graph.";

    // Verify dimensions
    EXPECT_EQ(csrGraph.num_nodes, 5);
    EXPECT_EQ(csrGraph.num_edges, 8);

    // Expected values
    int expected_row_ptr[] = {0, 2, 4, 6, 7, 8};
    int expected_col_idx[] = {1, 2, 0, 2, 0, 1, 4, 3};

    // Verify row_ptr array
    for (int i = 0; i <= csrGraph.num_nodes; i++) {
        EXPECT_EQ(csrGraph.row_ptr[i], expected_row_ptr[i])
            << "row_ptr mismatch at index " << i;
    }

    // Verify col_idx array
    for (int i = 0; i < csrGraph.num_edges; i++) {
        EXPECT_EQ(csrGraph.col_idx[i], expected_col_idx[i])
            << "col_idx mismatch at index " << i;
    }

    // Clean up
    delete[] csrGraph.row_ptr;
    delete[] csrGraph.col_idx;
    std::remove(filename.c_str());
}
