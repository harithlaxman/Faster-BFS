#include "utils.h"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <iostream>
#include <cstring>
#include <cerrno>

using namespace std;

Graph::Graph() : n(0), m(0), alloc_size(0), offsets(nullptr), edges(nullptr) {}

Graph::~Graph() {
    delete[] offsets;
    delete[] edges;
}

void Graph::loadFromFile(const char* INPUT_FILE_PATH) {
    int fd = open(INPUT_FILE_PATH, O_RDONLY);
    if (fd == -1) {
        cerr << "Error opening file" << endl;
        return;
    }

    struct stat file_stat;
    if (fstat(fd, &file_stat) == -1) {
        cerr << "Error getting file size" << endl;
        return;
    }

    intE file_size = file_stat.st_size;
    cout << (file_size / 1024) / 1024 << "MB" << endl;

    void* file = mmap(nullptr, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (file == MAP_FAILED) {
        cerr << "Mapping failed" << endl;
        close(fd);
        return;
    }

    char* ptr = static_cast<char*>(file);
    while (true) {
        ptr++;
        if (*ptr == '\n') {
            ptr++;
            break;
        }
    }

    char* nextPtr;
    n = static_cast<intE>(strtol(ptr, &nextPtr, 10));
    ptr = nextPtr;
    m = static_cast<intE>(strtol(ptr, &nextPtr, 10));
    ptr = nextPtr;

    printf("Nodes: %u, Edges: %u\n", n, m);

    alloc_size =
        ((n * sizeof(intE) + CACHE_LINE - 1) / CACHE_LINE) * CACHE_LINE;

    offsets = new intE[n + 1];
    edges = new intE[m];

    for (intE i = 0; i < n; ++i) {
        offsets[i] = static_cast<intE>(strtol(ptr, &nextPtr, 10));
        ptr = nextPtr;
    }
    for (intE i = 0; i < m; ++i) {
        edges[i] = static_cast<intE>(strtol(ptr, &nextPtr, 10));
        ptr = nextPtr;
    }

    if (munmap(file, file_size) == -1) {
        cerr << "Error unmapping file: " << strerror(errno) << endl;
    }
    close(fd);
}
