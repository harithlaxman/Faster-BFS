#ifndef FILE_READER_H
#define FILE_READER_H

#include <vector>
#include <string>

/**
 * Reads the first line (metadata) of the given file.
 * @param filename Path to the file.
 * @param firstLine Reference to store the first line.
 * @return True if the file was successfully read.
 */
bool readFirstLine(const std::string& filename, std::string& firstLine);

/**
 * Reads the graph edges from a file into an adjacency list.
 * @param filename Path to the graph file.
 * @param adjacencyList Reference to adjacency list (vector of vectors).
 * @return True if graph is read successfully.
 */
bool readGraph(const std::string& filename, std::vector<std::vector<int>>& adjacencyList);

#endif // FILE_READER_H
