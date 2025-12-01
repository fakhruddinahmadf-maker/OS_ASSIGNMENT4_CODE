//CODE FOR NANO SEQ.C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000   // You can increase later (1000, 5000, ...)

int main() {
    int i, j, k;
    double **A = malloc(N * sizeof(double*));
    double **B = malloc(N * sizeof(double*));
    double **C = malloc(N * sizeof(double*));

    for(i=0; i<N; i++) {
        A[i] = malloc(N * sizeof(double));
        B[i] = malloc(N * sizeof(double));
        C[i] = malloc(N * sizeof(double));
    }

    // Initialize matrices
    for(i=0;i<N;i++)
        for(j=0;j<N;j++) {
            A[i][j] = i+j;
            B[i][j] = i-j;
            C[i][j] = 0;
        }

    clock_t start = clock();

    // Matrix multiplication
    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            for(k=0;k<N;k++)
                C[i][j] += A[i][k] * B[k][j];

    clock_t end = clock();
    double time_taken = (double)(end - start)/CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);

    // Free memory
    for(i=0;i<N;i++) {
        free(A[i]); free(B[i]); free(C[i]);
    }
