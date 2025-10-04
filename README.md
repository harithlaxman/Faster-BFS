# Breadth-First Search (BFS) Optimization

## Team Members
- **Harith Laxman** | 🔴 Manual Optimization
- **Layla Scott**   | 🔵 LLM Optimization

## Project Overview
This repository contains implementations and optimizations of the **Breadth-First Search (BFS)** algorithm in **C++**. The project aims to compare manual optimizations against AI-assisted optimizations using **Large Language Models (LLMs)**.

## Language & Platform
- **Language:** C++  
- **Hardware Platform:** CPU  

## Run Tests
Both BFS algorithms were built and run on Macs. So all dependencies were installed with brew. It is untested what will happen if you are trying to run not on a Mac.
Dependencies:
 - Opmenmp
 - TBB
 - Google Benchmark
 - Google Test
 - llvm
 - gflags


🔵 LLM Tests

To run the tests, execute the following commands:
```bash
cd blue
./bfs_run_tests.sh
```
🔴 Manual Tests

To run the tests, execute the following commands:

```bash
cd red

export LDFLAGS="-L/usr/local/opt/libomp/lib"
export CPPFLAGS="-I/usr/local/opt/libomp/include"

g++ -O2 --std=c++20 -Xpreprocessor -fopenmp -lomp -g op1.cpp utils.cpp -o op1 -lbenchmark -L/opt/homebrew/lib -I/opt/homebrew/include $CPPFLAGS \
    $LDFLAGS \

./op1 ../inputs/roadAdj 
./op1 ../inputs/rMat10M
./op1 ../inputs/randLocal10M 
```


