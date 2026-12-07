// Luogu P3865 【模板】ST 表 && RMQ 问题
// 算法：倍增 ST 表，预处理 O(n log n)，单次区间最值查询 O(1)
#include <algorithm>
#include <iostream>
using namespace std;

const int N = 1e5 + 10;
int n, m, lg2[N], st[N][20];

void init() {
    lg2[1] = 0;
    for (int i = 2; i <= n; i++) lg2[i] = lg2[i >> 1] + 1;
    for (int j = 1; j <= lg2[n]; j++) {
        for (int i = 1; i + (1 << j) - 1 <= n; i++) {
            st[i][j] = max(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
        }
    }
}

int query(int l, int r) {
    int j = lg2[r - l + 1];
    return max(st[l][j], st[r - (1 << j) + 1][j]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> st[i][0];
    init();

    while (m--) {
        int l, r;
        cin >> l >> r;
        cout << query(l, r) << '\n';
    }
    return 0;
}
