# Implementation Overview
> Author - **Layla Scott**   | 🔵 LLM Optimization
> LLM - **ChatGPT 4o**


## Reading the First Line

Started by prompting the LLM with instructions and overview from course materials to high level outline the purpose of the project. 

Then prompted the LLM to break down the project into smaller steps using TDD 
> "Yes, I would like to write an unoptimized naive approach to BFS to later be improved. I want to use Test Driven Development. So before we write any code we should develop a test case that fails first, and then implement code to get that test case to pass. So for example since we are performing BFS on a large file, let's first create a c++ test that reads the first line of the file." 

The LLM then gave the test case and code to pass the test case. This did not work upon running, but only because it did not correctly asses the file data. After uploading the test files and sending only the error indicated in the test output the LLM corrected and fixed the code I had to interviene to add the full and correct first line but the LLM was very close to correct.

>"Your test is failing because the expected first line of the file does not match the actual first line that is being read."

> __File Reading Test Case__
``` cpp
#include <gtest/gtest.h>
#include <fstream>
#include <string>

// Test Case: Ensure the file can be opened and the first line can be read
TEST(FileReaderTest, ReadFirstLine) {
    std::ifstream file("road-usa.mtx");  // Ensure this path matches your file location
    ASSERT_TRUE(file.is_open()) << "Failed to open the file.";

    std::string firstLine;
    std::getline(file, firstLine);
    
    // The first line of a .mtx file should start with "%%MatrixMarket"
    ASSERT_FALSE(firstLine.empty()) << "File is empty or first line could not be read.";
    EXPECT_EQ(firstLine.substr(0, 13), "%%MatrixMarket");  
}
```
```diff
- EXPECT_EQ(firstLine.substr(0, 13), "%%MatrixMarket");  
+ EXPECT_EQ(firstLine, "23947347 23947347");
```
> __File Reading Code__
``` cpp
#include <iostream>
#include <fstream>
#include <string>

bool readFirstLine(const std::string& filename, std::string& firstLine) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }
    
    std::getline(file, firstLine);
    return !firstLine.empty();
}

```


## Reading the Full File
Prompted the LLM to continue and reminded it of the scale of the project
> "Okay we have successfully passed the test to read the first line. Suggest next steps in reading the file. Remember that this file is massive and represents 23.9M Nodes and 28.9M Edges."

The LLM then outputed an updated header file, file reader `readGraph()` function, the test case, and bash script for running.

These functions did work upon running.

We then worked on verfiying specific edges and nodes from the file, and the LLM sucessfully navigated this also.

## Now to BFS
We started by writing BFS that worked on a small test graph
The BFS code that was generated for that test, is the one that was used throughout the rest of the tests.
> __BFS Unoptimized LLM Generated__
``` cpp
#include "bfs.h"
#include <queue>
#include <vector>

std::vector<int> bfs(const std::vector<std::vector<int>>& graph, int startNode) {
    std::vector<int> visitedOrder;  // Stores BFS traversal order
    std::vector<bool> visited(graph.size(), false);
    std::queue<int> q;

    // Start BFS
    visited[startNode] = true;
    q.push(startNode);

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        visitedOrder.push_back(node);

        // Visit all neighbors
        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }

    return visitedOrder;
}

```
> __BFS Test Case__
``` cpp
#include <gtest/gtest.h>
#include "bfs.h"

TEST(BFSTest, SmallGraphTraversal) {
    std::vector<std::vector<int>> graph = {
        {1, 2},  // Node 0 → 1, 2
        {0, 3},  // Node 1 → 0, 3
        {0, 3},  // Node 2 → 0, 3
        {1, 2}   // Node 3 → 1, 2
    };

    std::vector<int> expectedOrder = {0, 1, 2, 3};  // BFS from node 0
    std::vector<int> bfsResult = bfs(graph, 0);

    EXPECT_EQ(bfsResult, expectedOrder);
}
```

This passed upon running. So we moved on to trying to run 10 nodes from our file parsing. The LLM needed to be prompted again due to my human copy paste error but their intial code was correct.

I then moved on to 100 nodes without LLM intervention (I just changed the for loop end amount). When that passed I prompted the LLM to then traverse the entire graph. Their code ran and worked so we went on to timeing as a form of Benchmarking.


``` cpp
#include <gtest/gtest.h>
#include "bfs.h"
#include "file_reader.h"
#include <iostream>
#include <unordered_set>

TEST(BFSTest, BFSFullTraversal) {
    std::string filename = "../road-road-usa/road-road-usa.mtx";
    std::vector<std::vector<int>> adjacencyList;

    // Load the full graph
    bool success = readGraph(filename, adjacencyList);
    ASSERT_TRUE(success) << "Failed to read graph.";

    // Ensure the graph is not empty
    ASSERT_FALSE(adjacencyList.empty()) << "Adjacency list is empty.";

    // Start BFS from node 1
    int startNode = 1;
    std::vector<int> bfsResult = bfs(adjacencyList, startNode);

    // Ensure BFS visited at least 90% of the graph
    double visitRatio = static_cast<double>(bfsResult.size()) / adjacencyList.size();
    std::cout << "BFS visited " << bfsResult.size() << " out of " << adjacencyList.size() << " nodes." << std::endl;

    ASSERT_GT(visitRatio, 0.90) << "BFS did not visit enough nodes (should be at least 90% of the graph).";
}

```

## Benchmarking

ChatGPT provided working code to add to see the time spent and then the macOS way to see other memory metadata. 


## Testing Output
``` bash
laylas@Laylas-MacBook-Pro unoptimized-bfs % gtime -v ./test_runner

Running main() from /tmp/googletest-20250207-4988-60mk7t/googletest-1.16.0/googletest/src/gtest_main.cc
[==========] Running 4 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 4 tests from BFSTest
[ RUN      ] BFSTest.SmallGraphTraversal
BFS Execution Time: 1.2334e-05 seconds
[       OK ] BFSTest.SmallGraphTraversal (0 ms)
[ RUN      ] BFSTest.BFSOnLargeGraph
BFS Execution Time: 7.97711 seconds
BFS visited first 100 nodes: 1 ,2 ,710 ,1049674 ,2097155 ,2097292 ,1049671 ,1049687 ,13 ,1048577 ,1048578 ,342 ,343 ,296 ,1103 ,1102 ,1048587 ,353 ,659 ,2027 ,2097983 ,1049015 ,2097332 ,1099 ,1048872 ,2097604 ,1049673 ,1049682 ,656 ,1797 ,877 ,1116 ,1100 ,2097605 ,1049669 ,1049672 ,1050413 ,1281 ,1111 ,2097608 ,1106 ,1049675 ,1071 ,1097 ,1098 ,1101 ,1284 ,2097420 ,2097609 ,2097679 ,1109 ,1049678 ,1049676 ,1084 ,2097606 ,1049670 ,2097592 ,1070 ,1049645 ,1114 ,1049646 ,1325 ,1049856 ,1050435 ,1049231 ,1049854 ,1049855 ,1049681 ,1049679 ,1049842 ,1105 ,2097607 ,1104 ,1049677 ,1092 ,2097598 ,1049642 ,1049643 ,1072 ,2097593 ,2097611 ,1075 ,1326 ,1282 ,2097526 ,2097682 ,418 ,2097920 ,914 ,1049489 ,916 ,1049680 ,1107 ,1270 ,1262 ,1049846 ,1049656 ,1049664 ,1085 ,1049655 ,
[       OK ] BFSTest.BFSOnLargeGraph (77205 ms)
[ RUN      ] BFSTest.BFSFullTraversal
BFS Execution Time: 9.11888 seconds
BFS visited 23947347 out of 23947348 nodes.
[       OK ] BFSTest.BFSFullTraversal (77540 ms)
[ RUN      ] BFSTest.BFSBenchmarkLargeGraph
BFS Execution Time: 8.05762 seconds
BFS on full graph executed in: 8.05846 seconds
BFS visited 23947347 nodes.
[       OK ] BFSTest.BFSBenchmarkLargeGraph (76489 ms)
[----------] 4 tests from BFSTest (231236 ms total)

[----------] Global test environment tear-down
[==========] 4 tests from 1 test suite ran. (231236 ms total)
[  PASSED  ] 4 tests.
        Command being timed: "./test_runner"
        User time (seconds): 226.90
        System time (seconds): 2.37
        Percent of CPU this job got: 99%
        Elapsed (wall clock) time (h:mm:ss or m:ss): 3:51.25
        Average shared text size (kbytes): 0
        Average unshared data size (kbytes): 0
        Average stack size (kbytes): 0
        Average total size (kbytes): 0
        Maximum resident set size (kbytes): 1173624
        Average resident set size (kbytes): 0
        Major (requiring I/O) page faults: 0
        Minor (reclaiming a frame) page faults: 760505
        Voluntary context switches: 15
        Involuntary context switches: 107605
        Swaps: 0
        File system inputs: 0
        File system outputs: 0
        Socket messages sent: 0
        Socket messages received: 0
        Signals delivered: 0
        Page size (bytes): 4096
        Exit status: 0
```