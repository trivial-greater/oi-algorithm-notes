// Luogu P1094 [NOIP 2007 普及组] 纪念品分组
// 算法：排序 + 左右对撞双指针，时间复杂度 O(n log n)
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int w, n;
    // 注意第 1 行是上限 w，第 2 行才是件数 n
    if (!(cin >> w >> n)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());

    int l = 0, r = n - 1, ans = 0;
    while (l <= r) {
        if (l < r && a[l] + a[r] <= w) {
            l++;
            r--;
        } else {
            r--;
        }
        ans++;
    }

    cout << ans << '\n';
    return 0;
}
