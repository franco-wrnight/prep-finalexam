#include <algorithm>
#include <cctype>
#include <climits>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int R, C;
long long K;
vector<string> g;
vector<vector<bool>> vis;

long long resp = 0;
long long min_cost = LLONG_MAX;

const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

void bt(int r, int c, long long cost) {
    if (g[r][c] == 'E') {
        resp++;
        min_cost = min(min_cost, cost);
        return;
    }

    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
        if (g[nr][nc] == '#' || vis[nr][nc]) continue;

        long long next_cost = cost + (isdigit(g[nr][nc]) ? (g[nr][nc] - '0') : 0);
        if (next_cost > K) continue;

        vis[nr][nc] = true;
        bt(nr, nc, next_cost);
        vis[nr][nc] = false;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> R >> C >> K)) return 0;
    g.resize(R);
    vis.assign(R, vector<bool>(C, false));

    for (int i = 0; i < R; i++) cin >> g[i];

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (g[i][j] == 'S') {
                vis[i][j] = true;
                bt(i, j, 0);
                vis[i][j] = false;
            }
        }
    }

    if (resp == 0) {
        cout << "0 -1\n";
    } else {
        cout << resp << ' ' << min_cost << '\n';
    }

    return 0;
}
