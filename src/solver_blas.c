/*
 * Tema 2 ASC
 * 2024 Spring
 */
#include "utils.h"
#include <cblas.h>

/* 
 * Add your BLAS implementation here
 */
double* my_solver(int N, double *A, double *B, double *x) {
	double *C = calloc(N * N, sizeof(double));
	double *D = calloc(N * N, sizeof(double));
	double *prod = calloc(N * N, sizeof(double));
	double *y = calloc(N, sizeof(double));
	cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasTrans, N, N, N, 1, B, N, A, N, 0, C, N);
	cblas_dgemm(CblasRowMajor, CblasTrans, CblasNoTrans, N, N, N, 1, C, N, A, N, 0, D, N);
	int i = 0;
	cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasTrans, N, N, N, 1, C, N, C, N, 0, prod, N);
	while (i < N) {
		cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, N, 1, N, 1, prod, N, x, 1, 0, y, 1);
		cblas_dcopy(N, y, 1, x, 1);
		++i;
	}
	cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, N, 1, N, 1, D, N, x, 1, 0, y, 1);
	free(C);
	free(D);
	free(prod);
	return y;
}
