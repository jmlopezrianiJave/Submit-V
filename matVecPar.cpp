#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

int main(int argc, char* argv[]) {

    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int numThreads = atoi(argv[3]);

    vector<vector<double>> A(m, vector<double>(n));
    vector<double> x(n), y(m, 0.0);

    srand(time(0));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            A[i][j] = rand() % 10;

    for (int j = 0; j < n; ++j)
        x[j] = rand() % 10;

    double start = omp_get_wtime();

    #pragma omp parallel for num_threads(numThreads)
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j)
            y[i] += A[i][j] * x[j];
    }

    double end = omp_get_wtime();

    cout << "--- Resultados ---\n";
    cout << "Tiempo total: " << (end - start) << " segundos\n";
    //for (double v : y) cout << v << " ";
    return 0;
}
