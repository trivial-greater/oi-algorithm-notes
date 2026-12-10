// Luogu P5682 [CSP-J2019 江西] 次大值
// 算法：排序 + 去重 + 余数严格次大值数学结论，时间复杂度 O(n log n)
#include <algorithm>
#include <iostream>
using namespace std;

const int N = 2e5 + 10;
int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];

    sort(a + 1, a + 1 + n);
    int m = static_cast<int>(unique(a + 1, a + 1 + n) - (a + 1));

    if (m < 2) {
        cout << -1 << '\n';
    } else if (m == 2) {
        cout << a[2] % a[1] << '\n'; // 注意：答案可以为 0（如 [2, 4]）
    } else {
        cout << max(a[m - 2], a[m] % a[m - 1]) << '\n';
    }
    return 0;
}
