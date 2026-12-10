// Luogu P1309 [NOIP2011 普及组] 瑞士轮
// 算法：初始排序 + 每轮胜败分组的 O(n) 二路归并（std::merge），时间复杂度 O(n log n + r * n)
#include <algorithm>
#include <iostream>
#include <utility>
using namespace std;

const int N = 1e5 + 10;
using pi = pair<int, int>; // {总分, 编号}

int w[N << 1];
pi s[N << 1], win[N], lose[N];

bool cmp(const pi& a, const pi& b) {
    if (a.first != b.first) return a.first > b.first; // 分数从大到小
    return a.second < b.second;                       // 同分编号从小到大
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, r, q;
    cin >> n >> r >> q;
    for (int i = 1; i <= 2 * n; i++) {
        cin >> s[i].first;
        s[i].second = i;
    }
    for (int i = 1; i <= 2 * n; i++) cin >> w[i];

    // 仅在开赛前排序一次
    sort(s + 1, s + 1 + 2 * n, cmp);

    while (r--) {
        for (int i = 1; i <= n; i++) {
            int p1 = 2 * i - 1, p2 = 2 * i;
            // 按当前选手的真实编号 s[p].second 查询实力值 w
            if (w[s[p1].second] > w[s[p2].second]) {
                s[p1].first++;
                win[i] = s[p1];
                lose[i] = s[p2];
            } else {
                s[p2].first++;
                win[i] = s[p2];
                lose[i] = s[p1];
            }
        }
        // win[1..n] 与 lose[1..n] 各自天然有序，O(n) 归并回 s[1..2n]
        merge(win + 1, win + 1 + n, lose + 1, lose + 1 + n, s + 1, cmp);
    }

    cout << s[q].second << '\n';
    return 0;
}
