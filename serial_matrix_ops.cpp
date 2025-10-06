#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

void fillMatrix(vector<vector<int>> &M, int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            M[i][j] = rand() % 10;
}

void printMatrix(const vector<vector<int>> &M) {
    for (int i = 0; i < M.size(); i++) {
        for (int j = 0; j < M[0].size(); j++)
            cout << M[i][j] << " ";
        cout << endl;
    }
}

vector<vector<int>> addMatrix(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    int rows = A.size(), cols = A[0].size();
    vector<vector<int>> C(rows, vector<int>(cols));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

vector<vector<int>> multiplyMatrix(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    int rows = A.size(), cols = B[0].size(), inner = B.size();
    vector<vector<int>> C(rows, vector<int>(cols, 0));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            for (int k = 0; k < inner; k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

vector<vector<int>> transposeMatrix(const vector<vector<int>> &A) {
    int rows = A.size(), cols = A[0].size();
    vector<vector<int>> T(cols, vector<int>(rows));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            T[j][i] = A[i][j];
    return T;
}

int main(int argc, char *argv[]) {
    srand(time(0));

    int r1 = 3, c1 = 3, r2 = 3, c2 = 3;
    if (argc == 3) {
        r1 = c1 = atoi(argv[1]);
        r2 = c2 = atoi(argv[2]);
    } else if (argc == 5) {
        r1 = atoi(argv[1]); c1 = atoi(argv[2]);
        r2 = atoi(argv[3]); c2 = atoi(argv[4]);
    }

    vector<vector<int>> A(r1, vector<int>(c1));
    vector<vector<int>> B(r2, vector<int>(c2));

    fillMatrix(A, r1, c1);
    fillMatrix(B, r2, c2);

    double ini = omp_get_wtime();

    addMatrix(A, B);
    multiplyMatrix(A, B);
    transposeMatrix(A);

    double end = omp_get_wtime();

    
    cout << "Tiempo Paralelo: " << end - ini << " s\n";
    return 0;
}
