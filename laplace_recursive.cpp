#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> get_matrix(int n) {
    vector<vector<int>> matrix(n, vector<int>(n));
    cout << "Enter matrix:\n";
    for (auto& row : matrix)
        for (auto& i : row)
            cin >> i;
    return matrix;
}
long long detmatrix(vector<vector<int>> x, int r, int c, int n) {
    if (n == 1) return x[0][0];
    if (n == 2)
        return 1LL * x[0][0] * x[1][1] - 1LL * x[0][1] * x[1][0];
    if (c >= n) return 0;

    vector<vector<int>> a = x;
    a.erase(a.begin() + r);
    for (auto& row : a)
        row.erase(row.begin() + c);

    long long det = x[r][c] * detmatrix(a, 0, 0, n - 1);
    if ((r + c) % 2 != 0) det = -det;

    return det + detmatrix(x, r, c + 1, n);
}
int main() {
    int n;
    cout << "Enter matrix size: ";
    if (!(cin >> n) || n <= 0) return 1;
    auto x = get_matrix(n);
    if (!cin) return 1;
    cout << "Determinant: " << detmatrix(x, 0, 0, n) << '\n';
    return 0;
}
