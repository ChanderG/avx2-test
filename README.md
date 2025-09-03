# avx2-test

Some useful links:
1. https://en.wikipedia.org/wiki/Advanced_Vector_Extensions
2. https://stackoverflow.com/questions/59146296/what-is-the-difference-between-avx2-and-avx-512
3. https://www.intel.com/content/www/us/en/docs/intrinsics-guide/index.html
4. AVX\_VNNI and AVX512\_VNNI: https://en.wikichip.org/wiki/x86/avx512_vnni
5. Search for "dpbusd" on the Intrinsics reference for AVX_VNNI instructions.
6. https://www.intel.com/content/www/us/en/developer/articles/guide/deep-learning-with-avx512-and-dl-boost.html

## Check compatibility

```
lscpu | grep "avx"
```

## Compile

A simple program that tests AVX2 performance.

The program does the same simple vector addition, once normally and once using AVX2 instructions.

To compile:
```
gcc main.c -mavx2
```

## Direct numbers

Run output:
```
Basic: 2371 us
AVX2: 584 us
```
(Of course output varies a bit over runs, but the numbers are representative)

## With optimization flags

To be extra sure, we can compile with optimization flag like `-O1`.

```
$ gcc main.c -mavx2 -O1
$ ./a.out
Basic: 1633 us
AVX2: 351 us
```

With higher tiers of optimization:
```
$ gcc main.c -mavx2 -O3
$ ./a.out
Basic: 1710 us
AVX2: 350 us
```

Same ballpark. Also tried with the `march` flag:
```
$ gcc main.c -mavx2 -O3 -march=native
$ ./a.out
Basic: 1569 us
AVX2: 297 us
```
Numbers vary a bit, but within a clear ballpark.

Summary: w/ and w/o optimizations, the AVX2 version is around 5 times faster than the simple version.
