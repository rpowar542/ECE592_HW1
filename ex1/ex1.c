#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <x86intrin.h>
#include <stdlib.h>

#define NO_OF_ITERATIONS 1000000
#define TOTAL_L1 (2.6 * 1024 * 1024)  // L1d total
#define CORES_L1 56
#define SIZE_L1 ((size_t)(TOTAL_L1 / CORES_L1)) // ~48 KB per core

#define TOTAL_L2 (112 * 1024 * 1024)  // L2 total
#define CORES_L2 56
#define SIZE_L2 ((size_t)(TOTAL_L2 / CORES_L2)) // 2 MB per core

#define BUFFER (SIZE_L1 + SIZE_L2) // Buffer to evict L1+L2

int main(void) {
    static volatile int data = 42;
    uint64_t start_time, end_time, hit, hit_llc, miss;
    unsigned aux;
    int tmp;

    // Buffer to evict L1+L2
    size_t buf_len = BUFFER / sizeof(int);
    int* buf = malloc(buf_len * sizeof(int));
    if (!buf) { perror("malloc"); return 1; }
    for (size_t i = 0; i < buf_len; i++) buf[i] = i;

    // Open CSV file
    FILE* f = fopen("ex1.csv", "w");
    if (!f) { perror("fopen"); return 1; }

    // Write header for Excel
    fprintf(f, "hit,hit_llc,miss\n");

    for (int i = 0; i < NO_OF_ITERATIONS; i++) {
        // --- 1) Full hit
        tmp = data;
        _mm_mfence();
        start_time = __rdtscp(&aux);
        tmp = data;
        end_time = __rdtscp(&aux);
        hit = end_time - start_time;

        // --- 2) Evict L1+L2, hit L3
        _mm_mfence();
        for (size_t j = 0; j < buf_len; j += 16)
            buf[j]++;
        _mm_mfence();

        start_time = __rdtscp(&aux);
        tmp = data;   // L1/L2 miss, L3 hit
        end_time = __rdtscp(&aux);
        hit_llc = end_time - start_time;

        // --- 3) Full miss (evict all caches) ---
        _mm_mfence();
        _mm_clflush((void*)&data); // evict from all caches
        _mm_mfence();

        start_time = __rdtscp(&aux);
        tmp = data;   // memory access
        end_time = __rdtscp(&aux);
        miss = end_time - start_time;

        // Write all three timings into CSV
        fprintf(f, "%" PRIu64 ",%" PRIu64 ",%" PRIu64 "\n", hit, hit_llc, miss);
    }

    fclose(f);
    free(buf);
    return 0;
}

