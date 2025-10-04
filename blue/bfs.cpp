
#include "bfs.h"
#include <deque>
#include <vector>
#include <iostream>
#include <chrono>
#include <cstring>
#include <iomanip>
#include <thread>
#include <omp.h>    // Add OpenMP support
#include "csr_graph.h"  // Add this include

// Remove the CSRGraph struct definition since it's now in csr_graph.h

std::vector<int> bfs(const std::vector<std::vector<int>> &graph, int startNode)
{
    std::vector<int> visitedOrder;
    std::vector<char> visited(graph.size(), 0);
    std::deque<int> q;

    auto startTime = std::chrono::high_resolution_clock::now();

    visited[startNode] = 1;
    q.push_back(startNode);

    while (!q.empty())
    {
        int node = q.front();
        q.pop_front();
        visitedOrder.push_back(node);

        for (int neighbor : graph[node])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = 1;
                q.push_back(neighbor);
            }
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    double duration = std::chrono::duration<double>(endTime - startTime).count();
  

    return visitedOrder;
}

std::vector<int> bfs_csr(const CSRGraph& graph, int startNode) {
    std::vector<int> visitedOrder;
    visitedOrder.reserve(graph.num_nodes); // Pre-allocate for better performance
    
    bool* visited = new bool[graph.num_nodes]();
    std::vector<int> current_frontier;
    std::vector<int> next_frontier;
    current_frontier.reserve(graph.num_nodes);
    next_frontier.reserve(graph.num_nodes);

    auto startTime = std::chrono::high_resolution_clock::now();
    int num_threads = omp_get_max_threads();
    

    // Initialize
    if (startNode < 0 || startNode >= graph.num_nodes) {
        delete[] visited;
        return visitedOrder;
    }

    visited[startNode] = true;
    current_frontier.push_back(startNode);

    while (!current_frontier.empty()) {
        next_frontier.clear();
        
        #pragma omp parallel
        {
            std::vector<int> private_frontier;
            private_frontier.reserve(graph.num_nodes / num_threads);

            // Process current frontier in parallel
            #pragma omp for schedule(dynamic, 64)
            for (size_t i = 0; i < current_frontier.size(); i++) {
                int node = current_frontier[i];
                
                // Process node's neighbors
                int start = graph.row_ptr[node];
                int end = graph.row_ptr[node + 1];

                for (int j = start; j < end; j++) {
                    int neighbor = graph.col_idx[j];
                    if (neighbor >= 0 && neighbor < graph.num_nodes) {
                        bool was_visited = false;
                        #pragma omp atomic capture
                        {
                            was_visited = visited[neighbor];
                            visited[neighbor] = true;
                        }
                        if (!was_visited) {
                            private_frontier.push_back(neighbor);
                        }
                    }
                }
            }

            // Merge private frontiers
            #pragma omp critical
            {
                next_frontier.insert(next_frontier.end(), 
                                   private_frontier.begin(), 
                                   private_frontier.end());
            }
        }

        // Update visited order
        #pragma omp critical
        {
            visitedOrder.insert(visitedOrder.end(), 
                              current_frontier.begin(), 
                              current_frontier.end());
        }

        current_frontier.swap(next_frontier);
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    double duration = std::chrono::duration<double>(endTime - startTime).count();
    
    // Simplified graph analysis
    // std::cout << "Graph Analysis:\n"
    //           << "- Total nodes: " << graph.num_nodes << "\n"
    //           << "- Visited nodes: " << visitedOrder.size() << "\n"
    //           << "Parallel CSR BFS Execution Time: " << std::fixed 
    //           << std::setprecision(6) << duration << " seconds\n";

    delete[] visited;
    return visitedOrder;
}
