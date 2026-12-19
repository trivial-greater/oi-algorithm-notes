// Luogu P1638 逛画展
// 算法：同向滑动窗口双指针（普通数组计数替代哈希表），时间复杂度 O(n)
#include <iostream>
#include <vector>
using namespace std;

int cnt[2005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    int l = 1, valid = 0;
    int best_len = n + 1, best_l = 1;

    for (int r = 1; r <= n; r++) {
        if (cnt[a[r]] == 0) valid++;
        cnt[a[r]]++;

        while (valid == m) {
            // 严格小于保证同长度时保留左端点最小的答案
            if (r - l + 1 < best_len) {
                best_len = r - l + 1;
                best_l = l;
            }
            cnt[a[l]]--;
            if (cnt[a[l]] == 0) valid--;
            l++;
        }
    }

    cout << best_l << ' ' << best_l + best_len - 1 << '\n';
    return 0;
}
