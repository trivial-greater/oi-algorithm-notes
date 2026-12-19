// Luogu P2879 [USACO07JAN] Tallest Cow S
// 算法：嵌套区间去重 + 开区间 [l + 1, r - 1] 一维差分，时间复杂度 O(N + R log R)
#include <algorithm>
#include <iostream>
#include <set>
#include <utility>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, idx, h, r;
    // 注意输入顺序为 N, I, H, R（I 为最高牛编号，H 为最高身高）
    if (!(cin >> n >> idx >> h >> r)) return 0;

    vector<int> diff(n + 2, 0);
    set<pair<int, int>> seen;

    for (int i = 0; i < r; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        if (seen.insert({a, b}).second) {
            // 仅对严格位于 (a, b) 之间的奶牛 [a + 1, b - 1] 减 1
            diff[a + 1] -= 1;
            diff[b] += 1;
        }
    }

    int cur = 0;
    for (int i = 1; i <= n; i++) {
        cur += diff[i];
        cout << h + cur << '\n';
    }
    return 0;
}
