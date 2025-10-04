#ifndef BFS_H
#define BFS_H

#include <vector>

/**
 * Performs Breadth-First Search (BFS) on a graph.
 * @param graph The adjacency list representation of the graph.
 * @param startNode The node to start BFS from.
 * @return A vector representing the order of nodes visited.
 */
std::vector<int> bfs(const std::vector<std::vector<int>>& graph, int startNode);

#endif // BFS_H
