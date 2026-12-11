// Luogu P1158 [NOIP 2010 普及组] 导弹拦截
// 算法：固定一维（按到系统 1 距离平方升序）+ 倒序维护到系统 2 的后缀最大值，时间复杂度 O(n log n)
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

using ll = long long;

inline ll sq(ll v) { return v * v; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll x1, y1, x2, y2;
    int n;
    if (!(cin >> x1 >> y1 >> x2 >> y2 >> n)) return 0;

    // 直接打包 {到系统 1 距离平方, 到系统 2 距离平方}，避免多数组下标混用
    vector<pair<ll, ll>> d(n + 1);
    for (int i = 1; i <= n; i++) {
        ll x, y;
        cin >> x >> y;
        d[i] = {sq(x - x1) + sq(y - y1), sq(x - x2) + sq(y - y2)};
    }

    sort(d.begin() + 1, d.end());

    // 倒序枚举切分点：mx 动态维护后缀 [i + 1, n] 中到系统 2 距离平方的最大值
    ll ans = d[n].first; // 情况 1：全部由系统 1 拦截（r2 = 0）
    ll mx = 0;
    for (int i = n; i >= 1; i--) {
        // 情况 2：前 i 枚归系统 1（r1 = d[i].first），第 i+1 ~ n 枚归系统 2（r2 = mx）
        ans = min(ans, d[i].first + mx);
        mx = max(mx, d[i].second);
    }
    ans = min(ans, mx); // 情况 3：全部由系统 2 拦截（r1 = 0）

    cout << ans << '\n';
    return 0;
}
