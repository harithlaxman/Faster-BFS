#include <gtest/gtest.h>
#include "file_reader.h"
#include <algorithm>  // for std::find

TEST(FileReaderTest, ReadFirstLine) {
    std::string filename = "../road-road-usa/road-road-usa.mtx";  // Ensure this path is correct
    std::string firstLine;
    bool success = readFirstLine(filename, firstLine);
    
    ASSERT_TRUE(success) << "Failed to read the first line.";
    
    // Update expected value to match actual first line of the file
    EXPECT_EQ(firstLine, "23947347 23947347 28854312");
}



TEST(FileReaderTest, ReadGraph) {
    std::string filename = "../road-road-usa/road-road-usa.mtx";
    std::vector<std::vector<int>> adjacencyList;

    bool success = readGraph(filename, adjacencyList);
    ASSERT_TRUE(success) << "Failed to read graph.";

    // Ensure adjacency list is not empty
    ASSERT_FALSE(adjacencyList.empty()) << "Adjacency list is empty.";

    // ✅ Picked edges from the **start** of the file
    std::vector<std::pair<int, int>> startEdges = {
        {2, 1}, {710, 1}, {1049674, 1}
    };

    // ✅ Picked edges from the **end** of the file
    std::vector<std::pair<int, int>> endEdges = {
        {23947286, 23947285}, {23947293, 23947292}, {23947302, 23947298},
        {23947300, 23947299}, {23947301, 23947300}, {23947304, 23947303},
        {23947332, 23947331}
    };

    auto checkEdge = [&](int u, int v) {
        EXPECT_NE(std::find(adjacencyList[u].begin(), adjacencyList[u].end(), v), adjacencyList[u].end())
            << "Edge (" << u << "," << v << ") not found!";
        EXPECT_NE(std::find(adjacencyList[v].begin(), adjacencyList[v].end(), u), adjacencyList[v].end())
            << "Edge (" << v << "," << u << ") not found!";
    };

    // Verify **start edges**
    for (const auto& edge : startEdges) {
        checkEdge(edge.first, edge.second);
    }

    // Verify **end edges**
    for (const auto& edge : endEdges) {
        checkEdge(edge.first, edge.second);
    }
}
