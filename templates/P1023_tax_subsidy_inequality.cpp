// Luogu P1023 [NOIP 2000 普及组] 税收与补贴问题
// 算法：排序 + 线性插值补全销量表 + 一次不等式求整数可行域（纯整数上下取整，零精度误差）
// 时间复杂度：O(V)，其中 V <= 2e5 为有效价位总数
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

using ll = long long;

// 纯整数向上取整 ceil(a / b)，要求 b > 0
ll ceil_div(ll a, ll b) {
    if (a >= 0) return (a + b - 1) / b;
    return a / b;
}

// 纯整数向下取整 floor(a / b)，要求 b > 0
ll floor_div(ll a, ll b) {
    if (a >= 0) return a / b;
    return (a - b + 1) / b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll target;
    if (!(cin >> target)) return 0;

    vector<pair<ll, ll>> pts;
    unordered_map<ll, ll> sales;
    ll u, v;
    while (cin >> u >> v) {
        if (u == -1 && v == -1) break;
        pts.push_back({u, v});
        sales[u] = v;
    }

    ll drop;
    if (!(cin >> drop) || pts.empty()) {
        cout << "NO SOLUTION\n";
        return 0;
    }

    sort(pts.begin(), pts.end());

    // 1. 线性插值补全相邻已知价位之间的销量
    for (size_t i = 0; i + 1 < pts.size(); i++) {
        ll l = pts[i].first, r = pts[i + 1].first;
        if (r - l <= 1) continue;
        ll step = (sales[l] - sales[r]) / (r - l);
        for (ll p = l + 1; p < r; p++) {
            sales[p] = sales[l] - step * (p - l);
        }
    }

    ll cost = pts[0].first;
    ll max_p = pts.back().first;

    // 2. 高于已知最高价位后，按固定递减量 drop 补全至销量 <= 0
    while (sales[max_p] - drop > 0) {
        sales[max_p + 1] = sales[max_p] - drop;
        max_p++;
    }

    if (!sales.count(target) || sales[target] <= 0) {
        cout << "NO SOLUTION\n";
        return 0;
    }

    // 3. 令 (target - cost + x) * S(target) >= (p - cost + x) * S(p)
    //    整理为 A * x >= B，求所有不等式整数解的交集 [lo, hi]
    const ll INF = (ll)1e18;
    ll lo = -INF, hi = INF;
    ll s_t = sales[target];

    for (ll p = cost; p <= max_p; p++) {
        if (p == target || sales[p] <= 0) continue;
        ll A = s_t - sales[p];
        ll B = (p - cost) * sales[p] - (target - cost) * s_t;
        if (A > 0) {
            lo = max(lo, ceil_div(B, A));
        } else if (A < 0) {
            hi = min(hi, floor_div(-B, -A));
        } else if (B > 0) {
            cout << "NO SOLUTION\n";
            return 0;
        }
    }

    // 4. 在 [lo, hi] 中取绝对值最小的整数
    if (lo > hi) {
        cout << "NO SOLUTION\n";
    } else if (lo > 0) {
        cout << lo << '\n';
    } else if (hi < 0) {
        cout << hi << '\n';
    } else {
        cout << 0 << '\n';
    }
    return 0;
}
