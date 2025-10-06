#include <bits/stdc++.h>
#include <omp.h>  // Solo se usa para medir tiempo
using namespace std;

int simulateHotPlate(int N, double eps, int MAX_ITERS) {
    vector<vector<double>> A(N, vector<double>(N, 0.0));
    vector<vector<double>> B(N, vector<double>(N, 0.0));

    for (int j = 0; j < N; ++j) {
        A[0][j] = 100.0;
        B[0][j] = 100.0;
    }

    double start = omp_get_wtime();

    for (int iter = 0; iter < MAX_ITERS; ++iter) {
        for (int i = 1; i < N - 1; ++i) {
            for (int j = 1; j < N - 1; ++j) {
                B[i][j] = (
                    A[i - 1][j] + A[i + 1][j] + 
                    A[i][j - 1] + A[i][j + 1] + 
                    4 * A[i][j]
                ) / 8.0;
            }
        }
        swap(A, B);
    }

    int hotCells = 0;
    for (int i = 1; i < N - 1; ++i) {
        for (int j = 1; j < N - 1; ++j) {
            double nArvg = (
                A[i - 1][j] + A[i + 1][j] + 
                A[i][j - 1] + A[i][j + 1]
            ) / 4.0;

            if (fabs(A[i][j] - nArvg) > eps)
                hotCells++;
        }
    }

    double end = omp_get_wtime();

    cout << "\n--- Resultados (Secuencial) ---\n";
    cout << "Tamaño del plate: " << N << "x" << N << "\n";
    cout << "Tiempo total: " << (end - start) << " segundos\n";

    return hotCells;
}

int main(int argc, char* argv[]) {
    

    int N = stoi(argv[1]);
    const double eps = 0.1;
    const int MAX_ITERS = 200;

    int ans = simulateHotPlate(N, eps, MAX_ITERS);
    cout << "Total de zonas calientes: " << ans << "\n"; 
    return 0;
}
