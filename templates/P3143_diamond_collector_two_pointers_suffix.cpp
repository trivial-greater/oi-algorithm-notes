// Luogu P3143 [USACO16OPEN] Diamond Collector S
// 算法：排序 + 同向双指针预处理单段最大长度 + 后缀最大值拼接两段，时间复杂度 O(n log n)
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    if (!(cin >> n >> k)) return 0;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a.begin() + 1, a.end());

    // len[i]: 以 i 为左端点的单个展柜最多能装下的钻石数
    vector<int> len(n + 2, 0);
    int r = 1;
    for (int l = 1; l <= n; l++) {
        while (r <= n && a[r] - a[l] <= k) r++;
        len[l] = r - l;
    }

    // suf[i]: 从位置 i 到 n 范围内，单个展柜最多能装下的钻石数
    vector<int> suf(n + 3, 0);
    for (int i = n; i >= 1; i--) {
        suf[i] = max(len[i], suf[i + 1]);
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = max(ans, len[i] + suf[i + len[i]]);
    }

    cout << ans << '\n';
    return 0;
}
