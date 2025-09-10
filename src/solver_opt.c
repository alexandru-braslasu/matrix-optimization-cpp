/*
 * Tema 2 ASC
 * 2025 Spring
 */
#include "utils.h"

/*
 * Add your optimized implementation here
 */
double* my_solver(int N, double *A, double *B, double *x) {
	double *prod = calloc(N * N, sizeof(double));
	double *C = calloc(N * N, sizeof(double));
	double *C_rev = calloc(N * N, sizeof(double));
	double *D = calloc(N * N, sizeof(double));
	double *D_rev = calloc(N * N, sizeof(double));
	double *y = calloc(N, sizeof(double));
	double *x1 = calloc(N, sizeof(double));
	register int blockSize = 50;
	for (register int bi = 0; bi < N; bi += blockSize)
		for (register int bj = 0; bj < N; bj += blockSize)
			for (register int bk = 0; bk < N; bk += blockSize) {
				for (register int i = bi; i < blockSize + bi; ++i) {
					register double *orig_pb = &B[i * N] + bk;
					register double *pc = &C[i * N] + bj;
					for (register int j = bj; j < blockSize + bj; ++j) {
						register double sum = 0;
						register double *pa = &A[j * N] + bk;
						register double *pb = orig_pb;
						for (register int k = bk; k < blockSize + bk; ++k) {
							sum += *pb * *pa;
							++pb;
							++pa;
						}
						*pc += sum;
						++pc;
					}
				}
			}
	for (register int i = 0; i < N; ++i)
		for (register int j = 0; j < N; ++j)
			D_rev[i * N + j] = D[j * N + i], C_rev[i * N + j] = C[j * N + i];
	for (register int bk = 0; bk < N; bk += blockSize)
		for (register int bj = 0; bj < N; bj += blockSize)
			for (register int bi = 0; bi < N; bi += blockSize) {
				for (register int k = bk; k < blockSize + bk; ++k) {
					register double *orig_pc = &C[k * N];
					register double *pa = &A[k * N] + bj;
					register double *p_prod = &prod[k * N] + bj;
					for (register int j = bj; j < blockSize + bj; ++j) {
						register double *pc_rev = &C_rev[j * N] + bi;
						register double *pc = orig_pc + bi;
						register double *pd = &D_rev[j * N] + bi;
						for (register int i = bi; i < blockSize + bi; ++i) {
							*pd += *pc * *pa;
							*p_prod += *pc * *pc_rev;
							++pc;
							++pc_rev;
							++pd;
						}
						++pa;
						++p_prod;
					}
				}
			}
	for (register int i = 0; i < N; ++i)
		for (register int j = 0; j < N; ++j)
			D[i * N + j] = D_rev[j * N + i];

	register int i = 0;
	while (i < N) {
		for (register int j = 0; j < N; ++j)
			x1[j] = x[j], x[j] = 0;
		for (register int bj = 0; bj < N; bj += blockSize)
			for (register int bk = 0; bk < N; bk += blockSize)
				for (register int j = bj; j < blockSize + bj; ++j) {
					register double sum = 0;
					register double *pc = &prod[j * N] + bk;
					register double *py = &x1[bk];
					for (register int k = bk; k < blockSize + bk; ++k) {
						sum += *pc * *py;
						++pc;
						++py;
					}
					x[j] += sum;
				}
		++i;
	}
	for (register int i = 0; i < N; ++i) {
		register double sum = 0;
		register double *pd = &D[i * N];
		register double *px = x;
		for (register int k = 0; k < N; ++k) {
			sum += *pd * *px;
			++pd;
			++px;
		}
		y[i] = sum;
	}
	free(prod);
	free(C);
	free(C_rev);
	free(D);
	free(D_rev);
	free(x1);
	return y;
}
