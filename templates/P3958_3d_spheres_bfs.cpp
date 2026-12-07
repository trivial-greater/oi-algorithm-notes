// Luogu P3958 [NOIP 2017 提高组] 奶酪
// 算法：三维球体连通性多源 BFS + unsigned long long 防距离平方溢出，时间复杂度 O(Tn^2)
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <queue>
using namespace std;

const int N = 1e3 + 10;
bool vis[N];
long long x[N], y[N], z[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        long long h, r;
        cin >> n >> h >> r;
        memset(vis, 0, sizeof(bool) * (n + 1));

        queue<int> q;
        for (int i = 1; i <= n; i++) {
            cin >> x[i] >> y[i] >> z[i];
            if (llabs(z[i]) <= r) { // 与下表面 z = 0 相切或相交
                q.push(i);
                vis[i] = true;
            }
        }

        unsigned long long lim = 2ULL * (unsigned long long)r;
        unsigned long long lim2 = lim * lim;
        bool ok = false;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (llabs(z[u] - h) <= r) { // 与上表面 z = h 相切或相交
                ok = true;
                break;
            }
            for (int i = 1; i <= n; i++) {
                if (vis[i]) continue;
                unsigned long long dx = (unsigned long long)llabs(x[i] - x[u]);
                unsigned long long dy = (unsigned long long)llabs(y[i] - y[u]);
                unsigned long long dz = (unsigned long long)llabs(z[i] - z[u]);
                if (dx <= lim && dy <= lim && dz <= lim &&
                    dx * dx + dy * dy + dz * dz <= lim2) {
                    vis[i] = true;
                    q.push(i);
                }
            }
        }

        cout << (ok ? "Yes\n" : "No\n");
    }
    return 0;
}
