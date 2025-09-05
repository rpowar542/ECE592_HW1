#include <stdio.h>
#include <stdint.h>
#include <immintrin.h>

#define NO_OF_ITERATIONS 1000000

int main() 
{
    static uint64_t avx2[NO_OF_ITERATIONS];
    uint64_t start, end;
    unsigned int aux;

    __m256 evens = _mm256_set_ps(2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0);
    __m256 odds = _mm256_set_ps(1.0, 3.0, 5.0, 7.0, 9.0, 11.0, 13.0, 15.0);

    volatile __m256 result;

    for (int i = 0; i < NO_OF_ITERATIONS; i++) 
    {
        start = _rdtscp(&aux);
        result = _mm256_mul_ps(evens, odds);
        end = _rdtscp(&aux);
        avx2[i] = end - start;
    }

    printf("avx2_timing\n");
    for (int i = 0; i < NO_OF_ITERATIONS; i++) 
    {
        printf("%llu\n", (unsigned long long)avx2[i]);
    }

    return 0;
}