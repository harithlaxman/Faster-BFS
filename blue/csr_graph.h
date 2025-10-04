#ifndef CSR_GRAPH_H
#define CSR_GRAPH_H

struct CSRGraph {
    int* row_ptr;
    int* col_idx;
    int num_nodes;
    int num_edges;
};

#endif // CSR_GRAPH_H