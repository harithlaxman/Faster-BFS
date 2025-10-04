#include "bfs.h"

#include <gtest/gtest.h>
#include <string>

#include <iostream>

#include "file_reader.h"
#include <numeric>
#include <algorithm>
#include <cmath>
// #include "../red/utils.h"

// intE* OP1(Graph& G, intE source);


TEST(BFSTest, LLM_RoadUSA) {
    std::string filename = "../inputs/roadAdj";
    CSRGraph csrGraph;
    bool success = readGraphCSR(filename, csrGraph);
    ASSERT_TRUE(success) << "Failed to read graph in CSR format.";

    // Print graph information
    std::cout << "\nGraph Statistics:\n"
              << "Number of nodes: " << csrGraph.num_nodes << "\n"
              << "Number of edges: " << csrGraph.num_edges << "\n";

    std::vector<double> times;
    times.reserve(64);

    for (int i = 0; i < 64; ++i) {
        int startNode = 1;
        auto startTime = std::chrono::high_resolution_clock::now();
        std::vector<int> bfsResult = bfs_csr(csrGraph, startNode);
        auto endTime = std::chrono::high_resolution_clock::now();
        
        // Print traversal information for first iteration
        if (i == 0) {
            std::cout << "First BFS traversal visited " << bfsResult.size() 
                      << " nodes out of " << csrGraph.num_nodes << "\n";
        }
        
        times.push_back(std::chrono::duration<double>(endTime - startTime).count());
    }

    // Calculate statistics
    double mean = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
    
    std::vector<double> sorted_times = times;
    std::sort(sorted_times.begin(), sorted_times.end());
    double median = sorted_times[sorted_times.size()/2];
    
    double sq_sum = std::inner_product(times.begin(), times.end(), times.begin(), 0.0);
    double std_dev = std::sqrt(sq_sum / times.size() - mean * mean);
    
    double cv = (std_dev / mean) * 100.0;
 
     std::cout << "\nCSR Benchmark Statistics:\n"
               << "Mean Time: " << mean << " s\n"
               << "Median Time: " << median << " s\n"
               << "Std Dev: " << std_dev<< " s\n"
               << "CV: " << cv << "%\n";

    delete[] csrGraph.row_ptr;
    delete[] csrGraph.col_idx;
}


TEST(BFSTest, LLM_rMAt) {
    std::string filename = "../inputs/rMat10M";
    CSRGraph csrGraph;
    bool success = readGraphCSR(filename, csrGraph);
    ASSERT_TRUE(success) << "Failed to read graph in CSR format.";

    std::vector<double> times;
    times.reserve(64);

    for (int i = 0; i < 64; ++i) {
        int startNode = 1;
        auto startTime = std::chrono::high_resolution_clock::now();
        std::vector<int> bfsResult = bfs_csr(csrGraph, startNode);
        auto endTime = std::chrono::high_resolution_clock::now();
        times.push_back(std::chrono::duration<double>(endTime - startTime).count());
    }

    // Calculate statistics
    double mean = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
    
    std::vector<double> sorted_times = times;
    std::sort(sorted_times.begin(), sorted_times.end());
    double median = sorted_times[sorted_times.size()/2];
    
    double sq_sum = std::inner_product(times.begin(), times.end(), times.begin(), 0.0);
    double std_dev = std::sqrt(sq_sum / times.size() - mean * mean);
    
    double cv = (std_dev / mean) * 100.0;

 
     std::cout << "\nCSR Benchmark Statistics:\n"
               << "Mean Time: " << mean << " s\n"
               << "Median Time: " << median << " s\n"
               << "Std Dev: " << std_dev << " s\n"
               << "CV: " << cv << "%\n";

    delete[] csrGraph.row_ptr;
    delete[] csrGraph.col_idx;
}

TEST(BFSTest, LLM_randLocal10M) {
    std::string filename = "../inputs/randLocal10M";
    CSRGraph csrGraph;
    bool success = readGraphCSR(filename, csrGraph);
    ASSERT_TRUE(success) << "Failed to read graph in CSR format.";

    std::vector<double> times;
    times.reserve(64);

    for (int i = 0; i < 64; ++i) {
        int startNode = 1;
        auto startTime = std::chrono::high_resolution_clock::now();
        std::vector<int> bfsResult = bfs_csr(csrGraph, startNode);
        auto endTime = std::chrono::high_resolution_clock::now();
        times.push_back(std::chrono::duration<double>(endTime - startTime).count());
    }

    // Calculate statistics
    double mean = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
    
    std::vector<double> sorted_times = times;
    std::sort(sorted_times.begin(), sorted_times.end());
    double median = sorted_times[sorted_times.size()/2];
    
    double sq_sum = std::inner_product(times.begin(), times.end(), times.begin(), 0.0);
    double std_dev = std::sqrt(sq_sum / times.size() - mean * mean);
    
    double cv = (std_dev / mean) * 100.0;
    


    std::cout << "\nCSR Benchmark Statistics:\n"
              << "Mean Time: " << mean << " s\n"
              << "Median Time: " << median << " s\n"
              << "Std Dev: " << std_dev << " s\n"
              << "CV: " << cv << "%\n";

    delete[] csrGraph.row_ptr;
    delete[] csrGraph.col_idx;
}

