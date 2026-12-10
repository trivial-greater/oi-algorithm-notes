// Luogu P1114 “非常男女”计划
// 算法：前缀和分离变量（0 视作 -1）+ 哈希表记录首次出现位置，时间复杂度 O(n)
#include <algorithm>
#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n;

    unordered_map<int, int> pos;
    pos.reserve(static_cast<size_t>(n) + 1);
    pos[0] = 0; // 关键：空前缀和为 0，出现在下标 0

    int s = 0, ans = 0;
    for (int i = 1; i <= n; i++) {
        cin >> x;
        // 注意括号：+ 优先级高于 ?:，不可漏括号写成 s + x ? 1 : -1
        s += (x == 1 ? 1 : -1);
        if (pos.count(s)) {
            ans = max(ans, i - pos[s]);
        } else {
            pos[s] = i;
        }
    }

    cout << ans << '\n';
    return 0;
}
