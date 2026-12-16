// Luogu P3853 [TJOI2007] 路标设置
// 算法：二分答案 + 贪心区间插点 (len - 1) / d，时间复杂度 O(n log L)
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L, k;
    int n;
    if (!(cin >> L >> n >> k)) return 0;

    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());

    // 判定最大间距不超过 d 时，所需新增路标数是否 <= k
    auto judge = [&](ll d) -> bool {
        ll need = 0;
        for (int i = 1; i < n; i++) {
            ll len = a[i] - a[i - 1];
            if (len > d) {
                // 切分为每段 <= d 至少需 ceil(len / d) 段，即 (len - 1) / d 个切点
                need += (len - 1) / d;
            }
            if (need > k) return false;
        }
        return true;
    };

    ll l = 1, r = L;
    while (l < r) {
        ll mid = l + ((r - l) >> 1);
        if (judge(mid)) r = mid;
        else l = mid + 1;
    }

    cout << l << '\n';
    return 0;
}
