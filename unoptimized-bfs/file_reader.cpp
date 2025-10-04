#include "file_reader.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>

bool readFirstLine(const std::string& filename, std::string& firstLine) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }
    
    std::getline(file, firstLine);
    file.close();
    
    return !firstLine.empty();
}

bool readGraph(const std::string& filename, std::vector<std::vector<int>>& adjacencyList) {
    std::ios::sync_with_stdio(false);  // Optimize input speed

    std::ifstream file(filename, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    std::string line;
    int numNodes = 0, numEdges = 0;

    // Read metadata (first line)
    if (std::getline(file, line)) {
        std::istringstream metaStream(line);
        metaStream >> numNodes >> numNodes >> numEdges;  // Ignore duplicate numNodes
    }

    // Resize adjacency list with preallocation to avoid frequent reallocation
    adjacencyList.resize(numNodes + 1);
    for (auto& vec : adjacencyList) {
        vec.reserve(10);  // Adjust based on expected edges per node
    }

    // Load the entire file into a buffer for fast processing
    file.seekg(0, std::ios::end);
    size_t fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<char> buffer(fileSize);
    file.read(buffer.data(), fileSize);
    file.close();

    // Use a string stream over the buffer
    std::istringstream edgeStream(std::string(buffer.data(), buffer.size()));

    // Skip the first line (metadata)
    std::getline(edgeStream, line);

    // Read edges efficiently
    int u, v;
    while (edgeStream >> u >> v) {
        adjacencyList[u].push_back(v);
        adjacencyList[v].push_back(u);  // Undirected graph
    }

    return true;
}
