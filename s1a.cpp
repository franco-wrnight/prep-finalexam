#include <iostream>
#include <vector>
using namespace std;

int main() {
    int R, C, res = 0;
    if (!(cin >> R >> C)) return 0;
    vector<vector<long long>> m(R, vector<long long>(C));
    vector<long long> f(R, 0), c(C, 0);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) { cin >> m[i][j]; f[i] += m[i][j]; c[j] += m[i][j]; }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            res += m[i][j] > 0 ? (f[i] == c[j]) : (f[i] > 0 && c[j] > 0 && (f[i] == 2 * c[j] || c[j] == 2 * f[i]));
    cout << res << '\n';
}
