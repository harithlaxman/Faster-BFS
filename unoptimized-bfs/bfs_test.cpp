#include <gtest/gtest.h>
#include "bfs.h"
#include "file_reader.h"
#include <iostream>

TEST(BFSTest, SmallGraphTraversal)
{
    std::vector<std::vector<int>> graph = {
        {1, 2}, // Node 0 → 1, 2
        {0, 3}, // Node 1 → 0, 3
        {0, 3}, // Node 2 → 0, 3
        {1, 2}  // Node 3 → 1, 2
    };

    std::vector<int> expectedOrder = {0, 1, 2, 3}; // BFS from node 0
    std::vector<int> bfsResult = bfs(graph, 0);

    EXPECT_EQ(bfsResult, expectedOrder);
}

TEST(BFSTest, BFSOnLargeGraph)
{
    std::string filename = "../road-road-usa/road-road-usa.mtx";
    std::vector<std::vector<int>> adjacencyList;

    // Load the graph from the file
    bool success = readGraph(filename, adjacencyList);
    ASSERT_TRUE(success) << "Failed to read graph.";

    // Ensure the graph is not empty
    ASSERT_FALSE(adjacencyList.empty()) << "Adjacency list is empty.";

    // Pick a reasonable start node (e.g., node 1)
    int startNode = 1;

    // Run BFS on the large graph
    std::vector<int> bfsResult = bfs(adjacencyList, startNode);

    // Ensure BFS visited at least one node
    ASSERT_FALSE(bfsResult.empty()) << "BFS did not visit any nodes.";

    // Print the first few nodes visited for debugging
    std::cout << "BFS visited first 100 nodes: ";
    for (size_t i = 0; i < std::min(bfsResult.size(), size_t(100)); i++)
    {
        std::cout << bfsResult[i] << " ,";
    }
    std::cout << std::endl;

    // Check if BFS visits a reasonable number of nodes (arbitrary threshold)
    ASSERT_GT(bfsResult.size(), 100) << "BFS did not explore enough nodes.";
}

TEST(BFSTest, BFSFullTraversal)
{
    std::string filename = "../road-road-usa/road-road-usa.mtx";
    std::vector<std::vector<int>> adjacencyList;

    // Load the full graph
    bool success = readGraph(filename, adjacencyList);
    ASSERT_TRUE(success) << "Failed to read graph.";

    // Ensure the graph is not empty
    ASSERT_FALSE(adjacencyList.empty()) << "Adjacency list is empty.";

    // Start BFS from node 1
    int startNode = 1;
    std::vector<int> bfsResult = bfs(adjacencyList, startNode);

    // Ensure BFS visited at least 90% of the graph
    double visitRatio = static_cast<double>(bfsResult.size()) / adjacencyList.size();
    std::cout << "BFS visited " << bfsResult.size() << " out of " << adjacencyList.size() << " nodes." << std::endl;

    ASSERT_GT(visitRatio, 0.90) << "BFS did not visit enough nodes (should be at least 90% of the graph).";
}

TEST(BFSTest, BFSBenchmarkLargeGraph)
{
    std::string filename = "../road-road-usa/road-road-usa.mtx";
    std::vector<std::vector<int>> adjacencyList;

    // Load graph
    bool success = readGraph(filename, adjacencyList);
    ASSERT_TRUE(success) << "Failed to read graph.";

    // Start BFS from node 1
    int startNode = 1;

    auto startTime = std::chrono::high_resolution_clock::now();
    std::vector<int> bfsResult = bfs(adjacencyList, startNode);
    auto endTime = std::chrono::high_resolution_clock::now();

    double duration = std::chrono::duration<double>(endTime - startTime).count();
    std::cout << "BFS on full graph executed in: " << duration << " seconds\n";
    std::cout << "BFS visited " << bfsResult.size() << " nodes.\n";

    // Ensure BFS covered at least 90% of the graph
    double visitRatio = static_cast<double>(bfsResult.size()) / adjacencyList.size();
    ASSERT_GT(visitRatio, 0.90) << "BFS did not explore enough nodes!";
}
