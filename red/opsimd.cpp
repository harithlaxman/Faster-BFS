#include "utils.h"
#include <cstring>
#include <immintrin.h>
#include <iostream>
#include <cstdlib>

using namespace std;

intE* OP_SIMD(Graph& G, intE source) {
    intE* frontier = newA(intE, CACHE_LINE, G.alloc_size);
    intE* parents = newA(intE, CACHE_LINE, G.alloc_size);
    for(intE i = 0; i < G.n; i++) parents[i] = -1;
    parents[source] = source;

    intE buckets = (G.n + 31) / 32;
    int v_size = ((buckets * sizeof(intE) + CACHE_LINE - 1) / CACHE_LINE) * CACHE_LINE;
    intE* visited = newA(intE, CACHE_LINE, v_size);
    memset(visited, 0, buckets * sizeof(intE));
    intE k = 0;
    frontier[k] = source;
    k++;
    visited[source / 32] = (intE)1 << (source & 31);
    intE j = 0;

    __m512i all_ones = _mm512_set1_epi32(31);
    __m512i ones = _mm512_set1_epi32(1);

    while (j < k) {
        intE v = frontier[j];

        intE start = G.offsets[v];
        intE end = G.offsets[v + 1];
        intE degree = end - start;
        j++;
        
        for(intE i = 0; i < degree; i+=S_WIDTH) {
            intE bucket_size = min(S_WIDTH, degree - i);
            if (bucket_size == S_WIDTH) {
                // SIMD Vectorization
                __m512i neighbors = _mm512_load_si512(&G.edges[start +i]);
                __m512i visited_idx = _mm512_srli_epi32(neighbors, 5);
                __m512i visited_gathered = _mm512_i32gather_epi32(visited_idx, visited, sizeof(intE));

                __m512i bit_pos = _mm512_and_epi32(neighbors, all_ones);
                __m512i bit_masks = _mm512_sllv_epi32(ones, bit_pos);

                __mmask16 not_visited = _mm512_testn_epi32_mask(visited_gathered, bit_masks);
                __m512i new_visited = _mm512_or_epi32(visited_gathered, bit_masks);

                // Scatter to visited array
                _mm512_mask_i32scatter_epi32(
                    visited,      // Scatter to? 
                    not_visited,  // The mask
                    visited_idx,  // to which indices?
                    new_visited,  // Scatter what?
                    sizeof(intE)  // size of data type
                );
                
                // Scatter to parents array
                _mm512_mask_i32scatter_epi32(
                    parents,
                    not_visited,
                    neighbors,
                    _mm512_set1_epi32(v),
                    sizeof(intE)
                );

                _mm512_mask_compressstoreu_epi32(&frontier[k], not_visited, neighbors);
                k += _mm_popcnt_u32((intE)not_visited);
            } else {
                // Process them separately
                for(;i < degree; ++i) {
                    intE idx = start + i;
                    intE bit_idx = G.edges[idx] / 32;
                    intE bit_mask = (intE)1 << (G.edges[idx] & 31);
                    if (!(visited[bit_idx] & bit_mask)) {
                        visited[bit_idx] |= bit_mask;
                        parents[G.edges[idx]] = v;
                        frontier[k] = G.edges[idx];
                        k++;
                    }
                }
                break;
            }
        }
    }
    free(frontier);
    free(parents);
    free(visited);
    return parents;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: ./simd <input_file>" << std::endl;
        return 1;
    }

    Graph G;
    G.loadFromFile(argv[1]);

    intE source = rand() % G.n;

    RunBFS("SIMD", OP_SIMD, G, source);

    return 0;
}
