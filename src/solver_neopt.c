/*
 * Tema 2 ASC
 * 2025 Spring
 */
#include "utils.h"

/*
 * Add your unoptimized implementation here
 */
double* my_solver(int N, double *A, double *B, double *x) {
	double *C = calloc(N * N, sizeof(double));
	double *D = calloc(N * N, sizeof(double));
	double *y = calloc(N, sizeof(double));
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < N; ++j) {
			double sum = 0;
			for (int k = 0; k < N; ++k)
				sum += B[i * N + k] * A[j * N + k];
			C[i * N + j] = sum;
		}
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < N; ++j) {
			double sum = 0;
			for (int k = 0; k < N; ++k)
				sum += C[k * N + i] * A[k * N + j];
			D[i * N + j] = sum;
		}
	int i = 0;
	while (i < N) {
		for (int j = 0; j < N; ++j) {
			double sum = 0;
			for (int k = 0; k < N; ++k)
				sum += C[k * N + j] * x[k];
			y[j] = sum;
		}
		for (int j = 0; j < N; ++j) {
			double sum = 0;
			for (int k = 0; k < N; ++k)
				sum += C[j * N + k] * y[k];
			x[j] = sum;
		}
		++i;
	}
	for (int i = 0; i < N; ++i) {
		double sum = 0;
		for (int k = 0; k < N; ++k)
			sum += D[i * N + k] * x[k];
		y[i] = sum;
	}
	free(C);
	free(D);
	return y;
}
