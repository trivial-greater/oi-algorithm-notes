// Luogu P1807 最长路
// 算法：DAG 拓扑排序 + 动态规划（不依赖 u < v，通用 DAG 写法），时间复杂度 O(n + m)
#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> deg(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        deg[v]++;
    }

    vector<long long> dp(n + 1, -INF);
    vector<bool> vis(n + 1, false);
    dp[1] = 0;
    vis[1] = true;

    // 关键：所有入度为 0 的点都要入队删边降入度，避免卡死从 1 可达的后续点
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (deg[i] == 0) q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (auto [v, w] : adj[u]) {
            // 仅当 u 能从起点 1 到达时，才用 u 更新 dp[v] 与可达性
            if (vis[u]) {
                dp[v] = max(dp[v], dp[u] + w);
                vis[v] = true;
            }
            if (--deg[v] == 0) q.push(v);
        }
    }

    if (!vis[n]) cout << -1 << '\n';
    else cout << dp[n] << '\n';
    return 0;
}
