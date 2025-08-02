#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void monteCarloPi(long long int totalPoints, int numThreads) {
    long long int insideCircle = 0;

    double start = omp_get_wtime();

    #pragma omp parallel num_threads(numThreads)
    {
        struct drand48_data randBuffer;
        int threadId = omp_get_thread_num();
        srand48_r(time(NULL) + threadId, &randBuffer);

        long long int localCount = 0;
        double x, y;

        #pragma omp for
        for (long long int i = 0; i < totalPoints; i++) {
            drand48_r(&randBuffer, &x);
            drand48_r(&randBuffer, &y);

            if ((x * x + y * y) <= 1.0) {
                localCount++;
            }
        }

        #pragma omp atomic
        insideCircle += localCount;
    }

    double pi = 4.0 * (double)insideCircle / (double)totalPoints;
    double end = omp_get_wtime();

    printf("Estimated Value of Pi = %.10f\n", pi);
    printf("Total Points = %lld\n", totalPoints);
    printf("Points inside Circle = %lld\n", insideCircle);
    printf("Threads used = %d\n", numThreads);
    printf("Execution Time = %.6f seconds\n", end - start);
}


int main() {
    long long int N = 100000;
    int K = 8;

    printf("=== Monte Carlo Estimation of Pi using OpenMP ===\n");
    monteCarloPi(N, K);
    return 0;
}
