#include <stdio.h>
#include <stdint.h>
#include <immintrin.h>
#include <unistd.h> 
#define NO_OF_ITERATIONS 1000000

int main ()
{
    static uint64_t before_delay[NO_OF_ITERATIONS];
    static uint64_t after_delay[NO_OF_ITERATIONS];

    uint64_t start, end;
    unsigned int aux;

    __m256 vec1 = _mm256_set_ps(2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0);
    __m256 vec2 = _mm256_set_ps(1.0, 3.0, 5.0, 7.0, 9.0, 11.0, 13.0, 15.0);
    
    volatile __m256 result;

    for (int i = 0; i < NO_OF_ITERATIONS; i++) 
    {
        start = _rdtscp(&aux);
        result = _mm256_mul_ps(vec1, vec2);
        // Get end time
        end = _rdtscp(&aux);
        // Store the elapsed time
        before_delay[i] = end - start;
    
        usleep(100000);
    
        start = _rdtscp(&aux);
        result = _mm256_mul_ps(vec1, vec2);
        // Get end time
        end = _rdtscp(&aux);
        // Store the elapsed time
        after_delay[i] = end - start;
    }
    
    printf("before_delay,after_delay\n");
    for (int i = 0; i < NO_OF_ITERATIONS; i++) 
    {
        printf("%llu,%llu\n", (unsigned long long)before_delay[i], (unsigned long long)after_delay[i]);
    }

    return 0;
}