#include <bits/stdc++.h>
using namespace std;

int main() {
    int m = 4, n = 3;  

    vector<vector<double>> A(m, vector<double>(n));
    vector<double> x(n), y(m, 0.0);

    srand(time(0));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            A[i][j] = rand() % 10;

    for (int j = 0; j < n; ++j)
        x[j] = rand() % 10;

    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            y[i] += A[i][j] * x[j];

    cout << "Resultado (y): ";
    for (double v : y) cout << v << " ";
    cout << endl;
    return 0;
}
