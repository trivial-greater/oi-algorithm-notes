// Luogu P1525 [NOIP 2010 提高组] 关押罪犯（解法二：二分答案 + 二分图 BFS 染色）
// 算法：二分最大允许冲突 mid，仅保留 w > mid 的边判是否为二分图，时间复杂度 O((N + M) log C)
#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<pair<int, int>>> adj(n + 1);
    int maxC = 0;
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
        maxC = max(maxC, c);
    }

    auto judge = [&](int mid) -> bool {
        vector<int> color(n + 1, 0); // 0: 未染色, 1: 监狱 A, 2: 监狱 B
        queue<int> q;
        for (int i = 1; i <= n; i++) {
            if (color[i] != 0) continue;
            color[i] = 1;
            q.push(i);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto [v, w] : adj[u]) {
                    if (w <= mid) continue; // 允许同狱，忽略此边
                    if (color[v] == 0) {
                        color[v] = 3 - color[u];
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        return false; // 撞色，存在奇环
                    }
                }
            }
        }
        return true;
    };

    // 注意左边界必须是 0（全图本身为二分图时答案为 0）
    int l = 0, r = maxC;
    while (l < r) {
        int mid = l + ((r - l) >> 1);
        if (judge(mid)) r = mid;
        else l = mid + 1;
    }

    cout << l << '\n';
    return 0;
}
