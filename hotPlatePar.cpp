#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

void simularCalor(vector<vector<double>> &A, vector<vector<double>> &B, int N, int MAX_ITERS, int MAX_THREADS) {
    for (int iter = 0; iter < MAX_ITERS; ++iter) {
        #pragma omp parallel num_threads(MAX_THREADS) shared(A, B)
        {
            int tid = omp_get_thread_num();
            int numThreads = omp_get_num_threads();

            int rowsPerThread = N / numThreads;
            int startRow = tid * rowsPerThread;
            int endRow = (tid == numThreads - 1) ? N - 1 : startRow + rowsPerThread - 1;

            if (startRow == 0) startRow = 1;
            if (endRow == N - 1) endRow = N - 2;

            for (int i = startRow; i <= endRow; ++i) {
                for (int j = 1; j < N - 1; ++j) {
                    B[i][j] = (
                        A[i - 1][j] + A[i + 1][j] +
                        A[i][j - 1] + A[i][j + 1] +
                        4 * A[i][j]
                    ) / 8.0;
                }
            }
        }
        swap(A, B);
    }
}

int main(int argc, char* argv[]) {
    const double eps = 0.1;
    const int MAX_ITERS = 200;
    const int MAX_THREADS = 8;

    int N = 256;
    if (argc > 1) N = atoi(argv[1]);

    vector<vector<double>> A(N, vector<double>(N, 0.0));
    vector<vector<double>> B(N, vector<double>(N, 0.0));

    for (int j = 0; j < N; ++j) {
        A[0][j] = 100.0;
        B[0][j] = 100.0;
    }

    double start = omp_get_wtime();
    simularCalor(A, B, N, MAX_ITERS, MAX_THREADS);

    int hotCells = 0;
    #pragma omp parallel for reduction(+:hotCells) num_threads(MAX_THREADS)
    for (int i = 1; i < N - 1; ++i) {
        for (int j = 1; j < N - 1; ++j) {
            double neighborAvg = (A[i - 1][j] + A[i + 1][j] + A[i][j - 1] + A[i][j + 1]) / 4.0;
            if (fabs(A[i][j] - neighborAvg) > eps)
                hotCells++;
        }
    }

    double end = omp_get_wtime();

    cout << "\n--- Resultados Paralelo---\n";
    cout << "Total hot cells = " << hotCells << "\n";
    cout << "Tiempo total: " << (end - start) << " segundos\n";

    return 0;
}
