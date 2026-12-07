// Luogu P1843 奶牛晒衣服
// 算法：二分答案（自然晒干与烘衣机解耦），时间复杂度 O(n log max_w)
#include <iostream>
using namespace std;

#define int long long

const int N = 5e5 + 10;
int n, a, b, w[N];

bool check(int t) {
    int need = 0;
    for (int i = 1; i <= n; i++) {
        if (a * t >= w[i]) continue;
        need += (w[i] - a * t + b - 1) / b; // 正整数向上取整
        if (need > t) return false;
    }
    return true;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> a >> b;
    for (int i = 1; i <= n; i++) cin >> w[i];

    int l = 1, r = 5e5;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (check(mid)) r = mid;
        else l = mid + 1;
    }

    cout << l << '\n';
    return 0;
}
