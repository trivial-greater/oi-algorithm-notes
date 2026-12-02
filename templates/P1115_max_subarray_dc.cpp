// Luogu P1115 最大子段和
// 算法：区间跨中线分治写法，时间复杂度 O(n log n)
#include <algorithm>
#include <iostream>
using namespace std;

const int N = 2e5 + 10;
const long long NEG_INF = -4e18;
long long a[N];

long long solve(int l, int r) {
    if (l == r) return a[l];
    int mid = (l + r) >> 1;

    long long left_ans = solve(l, mid);
    long long right_ans = solve(mid + 1, r);

    // 跨中线最大子段和 = 左半最大后缀和 + 右半最大前缀和
    long long sum = 0, lmax = NEG_INF;
    for (int i = mid; i >= l; i--) {
        sum += a[i];
        lmax = max(lmax, sum);
    }
    sum = 0;
    long long rmax = NEG_INF;
    for (int i = mid + 1; i <= r; i++) {
        sum += a[i];
        rmax = max(rmax, sum);
    }

    return max({left_ans, right_ans, lmax + rmax});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cout << solve(1, n) << '\n';
    return 0;
}
