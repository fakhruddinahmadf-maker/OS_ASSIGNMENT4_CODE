//CODE FOR PTHREAD.C
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 1000
#define NUM_THREADS 4

double **A, **B, **C;

typedef struct {
    int start_row;
    int end_row;
} ThreadData;

void* multiply(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    int i, j, k;
    for(i = data->start_row; i < data->end_row; i++)
        for(j = 0; j < N; j++) {
            C[i][j] = 0;
            for(k = 0; k < N; k++)
                C[i][j] += A[i][k]*B[k][j];
        }
    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];
    ThreadData tdata[NUM_THREADS];

    A = malloc(N * sizeof(double*));
    B = malloc(N * sizeof(double*));
    C = malloc(N * sizeof(double*));
    for(i=0;i<N;i++) {
        A[i] = malloc(N * sizeof(double));
        B[i] = malloc(N * sizeof(double));
        C[i] = malloc(N * sizeof(double));
    }

    for(i=0;i<N;i++)