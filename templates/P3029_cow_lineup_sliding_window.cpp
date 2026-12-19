// Luogu P3029 [USACO11NOV] Cow Lineup S
// 算法：按坐标排序 + 哈希表滑动窗口求覆盖全品种的最小坐标跨度，时间复杂度 O(n log n)
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

struct Cow {
    int x, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<Cow> a(n);
    unordered_map<int, int> cnt;
    cnt.reserve(n * 2);

    for (int i = 0; i < n; i++) {
        cin >> a[i].x >> a[i].id;
        cnt[a[i].id] = 0;
    }
    int total = static_cast<int>(cnt.size());

    sort(a.begin(), a.end(), [](const Cow& u, const Cow& v) {
        return u.x < v.x;
    });

    int l = 0, valid = 0;
    int ans = a.back().x - a.front().x;

    for (int r = 0; r < n; r++) {
        if (cnt[a[r].id]++ == 0) valid++;
        while (valid == total) {
            ans = min(ans, a[r].x - a[l].x);
            if (--cnt[a[l].id] == 0) valid--;
            l++;
        }
    }

    cout << ans << '\n';
    return 0;
}
