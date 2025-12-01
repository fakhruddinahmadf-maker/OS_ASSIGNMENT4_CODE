//Code for nano omp.c

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 1000

int main() {
    int i,j,k;
    double **A = malloc(N*sizeof(double*));
    double **B = malloc(N*sizeof(double*));
    double **C = malloc(N*sizeof(double*));

    for(i=0;i<N;i++) {
        A[i]=malloc(N*sizeof(double));
        B[i]=malloc(N*sizeof(double));
        C[i]=malloc(N*sizeof(double));
    }

    for(i=0;i<N;i++)
        for(j=0;j<N;j++) {
            A[i][j] = i+j;
            B[i][j] = i-j;
            C[i][j] = 0;
        }

    double start = omp_get_wtime();

    #pragma omp parallel for private(i,j,k) shared(A,B,C)
    for(i=0;i<N;i++)
        for(j=0;j<N;j++) {
            C[i][j] = 0;
            for(k=0;k<N;k++)
                C[i][j] += A[i][k]*B[k][j];
        }

    double end = omp_get_wtime();
    printf("OpenMP Time taken: %f seconds\n", end-start);

    for(i=0;i<N;i++) { free(A[i]); free(B[i]); free(C[i]); }
    free(A); free(B); free(C);

    return 0;