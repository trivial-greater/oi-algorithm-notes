// Luogu P3379 【模板】最近公共祖先（LCA）
// 算法：树上倍增 LCA，预处理 O(n log n)，单次查询 O(log n)
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

const int N = 5e5 + 10;
const int LOG = 20;

vector<int> g[N];
int n, m, root;
int fa[N][LOG], depth[N];

void dfs(int u, int parent) {
    fa[u][0] = parent;
    depth[u] = depth[parent] + 1; // depth[0] = 0 作为树顶哨兵
    for (int v : g[u]) {
        if (v == parent) continue;
        dfs(v, u);
    }
}

void init() {
    for (int j = 1; j < LOG; j++) {
        for (int i = 1; i <= n; i++) {
            fa[i][j] = fa[fa[i][j - 1]][j - 1];
        }
    }
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    for (int j = LOG - 1; j >= 0; j--) {
        if (depth[fa[u][j]] >= depth[v]) u = fa[u][j];
    }
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--) {
        if (fa[u][j] != fa[v][j]) {
            u = fa[u][j];
            v = fa[v][j];
        }
    }
    return fa[u][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> root;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(root, 0);
    init();

    while (m--) {
        int u, v;
        cin >> u >> v;
        cout << lca(u, v) << '\n';
    }
    return 0;
}
