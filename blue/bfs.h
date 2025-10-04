#ifndef BFS_H
#define BFS_H

#include <vector>
#include "csr_graph.h"

std::vector<int> bfs(const std::vector<std::vector<int>> &graph, int startNode);
std::vector<int> bfs_csr(const CSRGraph& graph, int startNode);

#endif // BFS_H
