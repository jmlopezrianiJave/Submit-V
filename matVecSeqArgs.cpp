#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Uso: " << argv[0] << " <m> <n>\n";
        return 1;
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);

    vector<vector<double>> A(m, vector<double>(n));
    vector<double> x(n), y(m, 0.0);

    srand(time(0));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            A[i][j] = rand() % 10;

    for (int j = 0; j < n; ++j)
        x[j] = rand() % 10;

    double ini = omp_get_wtime();

    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            y[i] += A[i][j] * x[j];

    double end = omp_get_wtime();

    cout << "Tiempo: " << end - ini << " s\n";
    /* for (double v : y) cout << v << " ";
    cout << "\n"; */
    return 0;
}
