// Luogu P1613 跑路
// 算法：图上路径倍增（2^k 步 1 秒直达） + Floyd 最短路，时间复杂度 O(n^3 log L)
#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

#define int long long

int n, m;
bool can[55][55][65];
int dist[55][55];

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    memset(dist, 0x3f, sizeof(dist));
    for (int i = 1; i <= n; i++) dist[i][i] = 0;

    while (m--) {
        int u, v;
        cin >> u >> v;
        can[u][v][0] = true;
        dist[u][v] = 1;
    }

    // 倍增合并长度为 2^k 的路径并连 1 秒边
    for (int k = 1; k <= 63; k++) {
        for (int mid = 1; mid <= n; mid++) {
            for (int i = 1; i <= n; i++) {
                if (!can[i][mid][k - 1]) continue;
                for (int j = 1; j <= n; j++) {
                    if (can[mid][j][k - 1]) {
                        can[i][j][k] = true;
                        dist[i][j] = 1;
                    }
                }
            }
        }
    }

    // Floyd 求新图最短路
    for (int mid = 1; mid <= n; mid++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                dist[i][j] = min(dist[i][j], dist[i][mid] + dist[mid][j]);
            }
        }
    }

    cout << dist[1][n] << '\n';
    return 0;
}
