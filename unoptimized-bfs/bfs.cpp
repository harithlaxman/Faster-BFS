#include "bfs.h"
#include <queue>
#include <vector>
#include <iostream>
#include <chrono>

std::vector<int> bfs(const std::vector<std::vector<int>> &graph, int startNode)
{
    std::vector<int> visitedOrder; // Stores BFS traversal order
    std::vector<bool> visited(graph.size(), false);
    std::queue<int> q;

    // Start timing
    auto startTime = std::chrono::high_resolution_clock::now();

    // Start BFS
    visited[startNode] = true;
    q.push(startNode);

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        visitedOrder.push_back(node);

        // Visit all neighbors
        for (int neighbor : graph[node])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    // End timing
    auto endTime = std::chrono::high_resolution_clock::now();
    double duration = std::chrono::duration<double>(endTime - startTime).count();

    std::cout << "BFS Execution Time: " << duration << " seconds\n";

    return visitedOrder;
}
