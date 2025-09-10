# Explanations for Each Version

## Unoptimized Version

For this version, I strictly followed the algorithm described in the
assignment. For matrix multiplication, I did not take into account any
optimizations related to loop traversal order or the use of `register`
variables for faster memory operations.

## Manually Optimized Version

In this version, I first tried to organize the i-j-k loop traversal so
that I did not need to access elements from different rows, allowing me
to access the elements stored in 1D compressed matrices in a more linear
way. Additionally, when forming the result, I avoided unnecessary memory
access by using `register` variables as intermediates, storing partial
results before writing them back. Another optimization was to avoid
accessing values with `[]` operators, instead keeping a pointer to the
beginning of the matrix vector and iterating linearly.

Moreover, I noticed that in the `while` loop, two matrix operations were
performed N times. To optimize, instead of repeatedly computing
`x = ((C * C_t)^N) * x`, I precomputed the product `C * C_t` once and
then repeatedly multiplied it with the vector, reducing redundant
operations. I also considered computing `(C * C_t)^N` using fast
exponentiation (logarithmic time), but the final complexity would have
been `O(N^3 * log(N))`, which is worse than the original `O(N^3)`
requirement, so I stuck with the initial approach.

Another optimization was splitting the matrix multiplication into
smaller block multiplications, following the Blocked Matrix
Multiplication technique. I chose a block size of 50 to work with N as
multiples of 50. Additionally, I sometimes used transposed matrices to
enable more efficient traversal. Finally, after deeper analysis, I
realized that declaring most frequently used variables (iterators,
partial sums, memory addresses) as `register` was critical. This
optimization brought execution time below 12 seconds and even under 9
seconds.

## BLAS-based Version

For this version, I followed the same algorithm but replaced all matrix
operations with BLAS functions. Specifically, I used `cblas_dgemm()` for
matrix multiplication and `cblas_dcopy()` for copying matrices, without
introducing manual optimizations.

------------------------------------------------------------------------

# Existence of the N-sized Loop for the Last Three Matrix Operations

``` c
while (i < N) {
    y = Ct * x;
    x = C * y;
    i += 1;
}
```

This loop implements the operation `x = ((C * C_t)^N) * x` in an
iterative manner. Instead of directly raising a large matrix to the Nth
power (which would be computationally expensive and memory intensive),
the loop: - avoids matrix exponentiation, - ensures precise control of
the number of transformations applied, - optimizes memory usage by only
storing intermediate vectors, - and allows optimizations like
precomputing `prod = C * C_t` and repeatedly applying it.

------------------------------------------------------------------------

# Prompt Explanations

As seen in the prompt history, I asked ChatGPT questions about BLAS
operations, since the documentation was not easy to follow. I requested
examples of using BLAS functions like `cblas_dgemm()` and asked for
detailed explanations of its parameters. I also asked how to copy
matrices using BLAS (`cblas_dcopy()`), and how to generate `.memory` and
`.cache` files with Valgrind. For `solver_neopt.c` and `solver_opt.c`, I
did not use ChatGPT, since they were very similar to lab exercises.

------------------------------------------------------------------------

# Explanation of Metrics (I refs, D refs, Branches, etc.)

### 1. Executed Instructions (I refs)

-   **neopt**: 6,709,145,375
-   **opt_m**: 4,224,573,922
-   **blas**: 752,219,271

The total number of executed instructions indicates efficiency.
Optimized versions significantly reduced instruction count, with BLAS
showing the best results thanks to its low-level optimizations. The
manual optimization halved the instruction count compared to the naive
version.

### 2. Data Accesses (D refs)

-   **neopt**: 3,612,135,380
-   **opt_m**: 941,246,939
-   **blas**: 354,772,056

Reduced data accesses in optimized versions indicate better memory
locality, achieved by compressing matrices into 1D arrays and optimizing
loop order.

### 3. Cache Efficiency (D1 misses, LLd misses)

-   **neopt**: D1 miss rate 5.9%, LLd miss rate 0.0%\
-   **opt_m**: D1 miss rate 2.8%, LLd miss rate 0.0%\
-   **blas**: D1 miss rate 2.9%, LLd miss rate 0.0%

Optimized versions improve cache usage by better memory access patterns
and `register` usage.

### 4. Branches and Predictions

-   **neopt**: 261,657,903 branches, 0.3% mispredict rate\
-   **opt_m**: 204,703,724 branches, 1.9% mispredict rate\
-   **blas**: 13,372,302 branches, 1.5% mispredict rate

BLAS has far fewer branches, showing vectorized and optimized
implementations.

### 5. Execution Time

-   **neopt**: 71.097488 sec
-   **opt_m**: 27.174728 sec
-   **blas**: 9.069649 sec

Manual optimization reduced execution time by more than 3x, while BLAS
improved runtime over 7x compared to the naive implementation.

------------------------------------------------------------------------

# Graph Explanations

### Performance of the Unoptimized Version

This version shows steep execution time growth, confirming its high
complexity (`O(N^3)`). It is significantly slower than the other two
versions.

### Performance of the Manually Optimized Version

This version shows clear improvements, but still consumes significant
time for large dimensions, showing the limits of manual optimization.

### Performance of the BLAS Version

The BLAS version provides the best results. Execution time grows much
slower, making it ideal for large matrix sizes.

### Comparative Analysis of All Versions

The combined performance chart (`combined.png`) shows:\
- **blas** is consistently the fastest,\
- **opt_m** is a reasonable compromise between speed and complexity,\
- **neopt** becomes impractical for large N.

**Conclusion:** Optimizations are critical. BLAS is the most efficient
and scalable, manual optimization is useful but limited, while the
unoptimized version is only good for didactic purposes or small
datasets.
