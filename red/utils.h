// utils.h
#ifndef UTILS_H
#define UTILS_H

#include <benchmark/benchmark.h>

#include <cstdint>
#include <iostream>
#include <chrono>

using namespace std;

#define newA(__E, __m, __s) static_cast<__E*>(aligned_alloc(__m, __s));

typedef int32_t intE;

constexpr intE CACHE_LINE = 64;
constexpr intE S_WIDTH    = 16;

struct Graph {
    intE n, m, alloc_size;
    intE* offsets;
    intE* edges;

    Graph();  // Constructor
    ~Graph(); // Destructor

    void loadFromFile(const char* filePath);
};

template <typename BFSFunc>
void RunBFS(const std::string& name, BFSFunc bfs, Graph& G, intE source) {
    cout << "Running " << name << "...\n";

    auto start = chrono::high_resolution_clock::now();
    bfs(G, source);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duration_ms = end - start;
    cout << "Done. Time: " << duration_ms.count() << " ms\n";
}

// ---- Benchmark BFS using Google Benchmark ----
typedef intE* (*BfsFunc)(Graph&, intE);

// Global graph variable assumed to be defined in main file
extern Graph G;

#define BFS_BENCHMARK(fn, name) \
    BENCHMARK_CAPTURE(BenchmarkBFS, name, fn, #name) \
        ->Repetitions(64) \
        ->ReportAggregatesOnly(true)

static void BenchmarkBFS(benchmark::State& state, BfsFunc bfs,
                         const std::string& label) {
    intE source = rand() % G.n;
    for (auto _ : state) {
        bfs(G, source);
    }
    state.SetLabel(label);
}


#endif  // UTILS_H
