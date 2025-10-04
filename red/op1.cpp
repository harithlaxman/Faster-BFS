#include <benchmark/benchmark.h>
#include <fcntl.h>
#include <gperftools/profiler.h>
#include <omp.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <climits>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <ostream>
#include <queue>
#include <utility>
#include <vector>

#include "utils.h"

using namespace std;

Graph G;
intE* p;

intE* OP_OPENMP(Graph& G, intE source) {
    intE* parents = newA(intE, CACHE_LINE, G.alloc_size);
    for (intE i = 0; i < G.n; i++) parents[i] = UINT_MAX;

    parents[source] = source;
    vector<intE> frontier = {source};

    while (!frontier.empty()) {
        vector<intE> next;

        #pragma omp parallel
        {
            vector<intE> local_frontier;
            #pragma omp for schedule(dynamic, 64) nowait
            for (size_t i = 0; i < frontier.size(); ++i) {
                intE u = frontier[i];
                for (intE j = G.offsets[u]; j < G.offsets[u + 1]; ++j) {
                    intE v = G.edges[j];
                    if (parents[v] == UINT_MAX) {
                        if (__sync_bool_compare_and_swap(&parents[v], UINT_MAX, u)) {
                            local_frontier.push_back(v);
                        }
                    }
                }
            }

            #pragma omp critical
            next.insert(next.end(), local_frontier.begin(), local_frontier.end());
        }
        frontier = std::move(next);
    }
    return parents;
}

intE* OP4(Graph& G, intE source) {
    intE* curr = newA(intE, CACHE_LINE, G.alloc_size);
    intE* next = newA(intE, CACHE_LINE, G.alloc_size);
    intE curr_len = 0, next_len = 0;

    intE* parents = newA(intE, CACHE_LINE, G.alloc_size);
    for (intE i = 0; i < G.n; ++i) parents[i] = UINT_MAX;

    intE buckets = (G.n + 31) / 32;
    int v_size =
        ((buckets * sizeof(intE) + CACHE_LINE - 1) / CACHE_LINE) * CACHE_LINE;
    intE* visited = newA(intE, CACHE_LINE, v_size);
    memset(visited, 0, buckets * sizeof(intE));

    curr[curr_len++] = source;
    visited[source / 32] = (intE)1 << (source % 32);

    while (curr_len > 0) {
        next_len = 0;
        for (intE j = 0; j < curr_len; ++j) {
            intE v = curr[j];
            for (intE i = G.offsets[v]; i < G.offsets[v + 1]; ++i) {
                if (!(visited[G.edges[i] / 32] &
                      ((intE)1 << (G.edges[i] % 32)))) {
                    visited[G.edges[i] / 32] |= ((intE)1 << (G.edges[i] % 32));
                    parents[G.edges[i]] = v;
                    next[next_len++] = G.edges[i];
                }
            }
        }
        std::swap(next, curr);
        curr_len = next_len;
    }
    free(visited);
    free(parents);
    free(curr);
    free(next);
    return parents;
}

intE* OP3(Graph& G, intE source) {
    intE* frontier = newA(intE, CACHE_LINE, G.alloc_size);
    intE* parents = newA(intE, CACHE_LINE, G.alloc_size);
    for (intE i = 0; i < G.n; ++i) parents[i] = UINT_MAX;

    intE buckets = (G.n + 31) / 32;
    int v_size =
        ((buckets * sizeof(intE) + CACHE_LINE - 1) / CACHE_LINE) * CACHE_LINE;
    intE* visited = newA(intE, CACHE_LINE, v_size);
    memset(visited, 0, buckets * sizeof(intE));

    intE k = 0;
    frontier[k] = source;
    k++;
    visited[source / 32] = (intE)1 << (source % 32);
    intE j = 0;

    while (j < k) {
        intE v = frontier[j];
        j++;
        for (intE i = G.offsets[v]; i < G.offsets[v + 1]; ++i) {
            if (!(visited[G.edges[i] / 32] & ((intE)1 << (G.edges[i] % 32)))) {
                visited[G.edges[i] / 32] =
                    visited[G.edges[i] / 32] | ((intE)1 << (G.edges[i] % 32));
                parents[G.edges[i]] = v;
                frontier[k] = G.edges[i];
                k++;
            }
        }
    }
    free(frontier);
    free(visited);
    free(parents);
    return parents;
}

intE* OP2(Graph& G, intE source) {
    vector<intE> q(G.n);
    vector<intE> parents(G.n, UINT_MAX);
    parents[source] = source;

    intE k = 0;
    q[k] = source;
    k++;
    intE j = 0;

    while (j < q.size()) {
        intE v = q[j];
        j++;
        for (intE i = G.offsets[v]; i < G.offsets[v + 1]; ++i) {
            if (parents[G.edges[i]] == UINT_MAX) {
                parents[G.edges[i]] = v;
                q[k] = G.edges[i];
                k++;
            }
        }
    }
    return p;
}

intE* OP1(Graph& G, intE source) {
    vector<intE> q;
    vector<intE> parents(G.n, UINT_MAX);
    parents[source] = source;

    intE k = 0;
    q.push_back(source);
    intE j = 0;

    while (j < q.size()) {
        intE v = q[j];
        j++;
        for (intE i = G.offsets[v]; i < G.offsets[v + 1]; ++i) {
            if (parents[G.edges[i]] == UINT_MAX) {
                q.push_back(G.edges[i]);
                parents[G.edges[i]] = v;
            }
        }
    }
    return p;
}

intE* qBfsCsr(Graph& G, intE source) {
    queue<intE> q;
    vector<intE> parents(G.n, -1);
    parents[source] = source;

    q.push(source);

    while (!q.empty()) {
        intE v = q.front();
        q.pop();
        for (intE i = G.offsets[v]; i < G.offsets[v + 1]; ++i) {
            if (parents[G.edges[i]] == -1) continue;
            q.push(G.edges[i]);
            parents[G.edges[i]] = v;
        }
    }
    return p;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << "<executable> <input_graph_file_path>" << endl;
        return 1;
    }

    G.loadFromFile(argv[1]);

    ::benchmark::Initialize(&argc, argv);
    BFS_BENCHMARK(OP1, OP1);
    BFS_BENCHMARK(OP2, OP2);
    BFS_BENCHMARK(OP3, OP3);
    BFS_BENCHMARK(OP4, OP4);
    BFS_BENCHMARK(OP_OPENMP, OP_OPENMP);
    ::benchmark::RunSpecifiedBenchmarks();

    intE source = rand() % G.n;
    // RunBFS("OP1", OP1, G, source);
    //RunBFS("OP2", OP2, G, source);
    // RunBFS("OP3", OP3, G, source);
    // RunBFS("OP4", OP4, G, source);
    // RunBFS("OPMP", OP_OPENMP, G, source);
    return 0;
}
