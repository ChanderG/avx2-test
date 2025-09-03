#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <immintrin.h>

int main()
{
  long i, N = 1000000;
  struct timespec start, end;
  uint64_t delta_us;

  // the addresses are aligned to support 256 bit operations
  int * A = (int *)aligned_alloc(sizeof(__m256), sizeof(int) * N);
  int * B = (int *)aligned_alloc(sizeof(__m256), sizeof(int) * N);
  int * C = (int *)aligned_alloc(sizeof(__m256), sizeof(int) * N);

  printf("Size of a single matrix: %d bytes\n", N * sizeof(int));

  // change this later to allow randomness
  srand(time(0));

  for (i = 0; i < N; i++) {
    A[i] = rand();
    B[i] = rand();
  }

  clock_gettime(CLOCK_MONOTONIC_RAW, &start);

  for (i = 0; i < N; i++) {
    C[i] = A[i] + B[i];
  }

  clock_gettime(CLOCK_MONOTONIC_RAW, &end);
  delta_us = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_nsec - start.tv_nsec) / 1000;

  printf("Basic: %lu us\n", delta_us);

  // Let's go again

  for (i = 0; i < N; i++) {
    A[i] = rand();
    B[i] = rand();
  }

  clock_gettime(CLOCK_MONOTONIC_RAW, &start);

  __m256i A_256_VEC, B_256_VEC, C_256_VEC;
  for (i = 0; i < N; i += 8) {
    A_256_VEC = _mm256_load_si256((__m256i *)&A[i]);
    B_256_VEC = _mm256_load_si256((__m256i *)&B[i]);
    C_256_VEC = _mm256_add_epi32(A_256_VEC, B_256_VEC);
    _mm256_store_si256((__m256i *)&C[i],C_256_VEC);
  }

  clock_gettime(CLOCK_MONOTONIC_RAW, &end);
  delta_us = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_nsec - start.tv_nsec) / 1000;

  printf("AVX2: %lu us\n", delta_us);
}
