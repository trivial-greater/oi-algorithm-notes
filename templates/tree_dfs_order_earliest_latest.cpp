// 树上 DFS 序最早/最晚访问位置（多测模板）
// 结论（以 1 为根）：
//   最早访问次序 fast[u] = depth[u]（depth[1] = 1）
//   最晚访问次序 late[u] = late[fa] + sz[fa] - sz[u] = n - sz[u] + 1
// 关键避坑：树边建双向边 + DFS 传 fa；多测按 1..n 局部清空，严禁 memset 整个大数组
// 时间复杂度：O(sum n)
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> g(n + 1);
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> sz(n + 1, 0), fast(n + 1, 0), late(n + 1, 0);

        auto dfs_sz = [&](auto&& self, int u, int fa) -> void {
            sz[u] = 1;
            for (int v : g[u]) {
                if (v == fa) continue;
                self(self, v, u);
                sz[u] += sz[v];
            }
        };

        auto dfs_ans = [&](auto&& self, int u, int fa) -> void {
            for (int v : g[u]) {
                if (v == fa) continue;
                fast[v] = fast[u] + 1;
                late[v] = late[u] + sz[u] - sz[v]; // 等价于 n - sz[v] + 1
                self(self, v, u);
            }
        };

        fast[1] = late[1] = 1;
        dfs_sz(dfs_sz, 1, 0);
        dfs_ans(dfs_ans, 1, 0);

        for (int i = 1; i <= n; i++) {
            cout << fast[i] << ' ' << late[i] << '\n';
        }
    }
    return 0;
}
