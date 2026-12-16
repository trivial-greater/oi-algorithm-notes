// Luogu P1525 [NOIP 2010 提高组] 关押罪犯（解法一：贪心 + 扩展域并查集）
// 算法：怨气降序排序 + 2N 敌人域并查集，时间复杂度 O(M log M)
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

struct Conflict {
    int a, b, c;
};

struct DSU {
    vector<int> fa;
    explicit DSU(int n) : fa(n + 1) { iota(fa.begin(), fa.end(), 0); }
    int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx != ry) fa[rx] = ry;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<Conflict> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].a >> edges[i].b >> edges[i].c;
    }

    sort(edges.begin(), edges.end(), [](const Conflict& x, const Conflict& y) {
        return x.c > y.c;
    });

    // 1..n 为本体（同监狱），n+1..2n 为敌人域（不同监狱）
    DSU dsu(2 * n);
    for (const auto& e : edges) {
        if (dsu.find(e.a) == dsu.find(e.b)) {
            cout << e.c << '\n';
            return 0;
        }
        // 敌人的敌人是朋友：a 与 b 的敌人同狱，b 与 a 的敌人同狱
        dsu.unite(e.a, e.b + n);
        dsu.unite(e.b, e.a + n);
    }

    // 全部仇人都能成功拆散，零冲突输出 0
    cout << 0 << '\n';
    return 0;
}
