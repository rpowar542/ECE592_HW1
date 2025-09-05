#include <stdio.h>
#include <stdint.h>
#include <immintrin.h>
#define NO_OF_ITERATIONS 1000000

int main() 
{
    static uint64_t avx512[NO_OF_ITERATIONS];

    uint64_t start, end;
    unsigned int aux;

    __m512 vec1 = _mm512_set_ps(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    __m512 vec2 = _mm512_set_ps(16.0f, 15.0f, 14.0f, 13.0f, 12.0f, 11.0f, 10.0f, 9.0f, 8.0f, 7.0f, 6.0f, 5.0f, 4.0f, 3.0f, 2.0f, 1.0f);
    
    volatile __m512 result;

    for (int i = 0; i < NO_OF_ITERATIONS; i++) 
    {
        start = _rdtscp(&aux);
        result = _mm512_div_ps(vec1, vec2);
        // Get end time
        end = _rdtscp(&aux);
        // Store the elapsed time
        avx512[i] = end - start;
    }


    printf("avx512_timing\n");
    for (int i = 0; i < NO_OF_ITERATIONS; i++) 
    {
        printf("%llu\n", (unsigned long long)avx512[i]);
    }

    return 0;
}