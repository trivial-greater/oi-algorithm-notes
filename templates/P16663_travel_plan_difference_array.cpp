// Luogu P16663 [CSPro 25] 出行计划 (CCF CSP 202203-2)
// 算法：不等式反解合法查询区间 [t - k - c + 1, t - k] + 一维差分与前缀和，时间复杂度 O(n + V + m)
#include <algorithm>
#include <iostream>
using namespace std;

constexpr int MAXV = 200005;
int diff[MAXV + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;

    for (int i = 0; i < n; i++) {
        int t, c;
        cin >> t >> c;
        // 合法做核酸时刻 q 需满足：q + k <= t <= q + k + c - 1
        // 反解得：t - k - c + 1 <= q <= t - k
        int l = t - k - c + 1;
        int r = t - k;
        if (r < 1) continue; // 任意合法查询 q >= 1 均无法满足，跳过防负下标越界
        l = max(1, l);       // 左端点截断到 1，防止 +1 落在负下标未被前缀和计入
        diff[l] += 1;
        diff[r + 1] -= 1;
    }

    for (int x = 1; x <= MAXV; x++) {
        diff[x] += diff[x - 1];
    }

    while (m--) {
        int q;
        cin >> q;
        cout << diff[q] << '\n';
    }
    return 0;
}
