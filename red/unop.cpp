#include <benchmark/benchmark.h>

#include <fstream>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

string INPUT_FILE_PATH;

void bfs(vector<vector<long>>& adjMat, long source) {
    queue<long> q;
    vector<bool> visited(adjMat.size(), false);
    vector<long> parents(adjMat.size(), -1);
    parents[source] = source;

    q.push(source);
    visited[source] = true;

    while (!q.empty()) {
        long v = q.front();
        q.pop();
        for (long i = 0; i < adjMat[v].size(); ++i) {
            if (visited[adjMat[v][i]]) continue;
            q.push(adjMat[v][i]);
            visited[adjMat[v][i]] = true;
            parents[adjMat[v][i]] = v;
        }
    }
}

long setupData(vector<vector<long>>& adjMat, string file_path) {
    ifstream file(file_path);
    string graphFormat;
    long n, m;
    file >> graphFormat >> n >> m;
    adjMat.resize(n);

    vector<long> offset, edges;
    long a;
    for (long i = 0; i < n; ++i) {
        file >> a;
        offset.push_back(a);
    }
    for (long i = 0; i < m; ++i) {
        file >> a;
        edges.push_back(a);
    }
    for (long i = 0; i < n; ++i) {
        int end;
        if (i == n - 1) {
            end = edges.size();
        } else {
            end = offset[i + 1];
        }
        for (long j = offset[i]; j < end; ++j) {
            adjMat[i].push_back(edges[j]);
        }
    }
    return n;
}

static void BM_BFS(benchmark::State& state) {
    vector<vector<long>> adjList;
    long n = setupData(adjList, INPUT_FILE_PATH);

    srand(time(0));
    long source = rand() % n;

    for (auto _ : state) {
        bfs(adjList, source);
    }
}

BENCHMARK(BM_BFS);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <input_graph_file_path>" << endl;
        return 1;
    }
    INPUT_FILE_PATH = argv[1];

    ::benchmark::Initialize(&argc, argv);
    ::benchmark::RunSpecifiedBenchmarks();
}
