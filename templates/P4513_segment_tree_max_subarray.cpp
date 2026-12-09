// Luogu P4513 小白逛公园
// 算法：线段树维护动态区间最大子段和（4 字段区间合并），时间复杂度 O((n + m) log n)
#include <algorithm>
#include <iostream>
using namespace std;

#define lc (p << 1)
#define rc (p << 1 | 1)

const int N = 5e5 + 10;
long long num[N];

struct Node {
    int l, r;
    long long sum, lmax, rmax, tm;
} tr[N << 2];

// 只更新 u 的 4 个统计字段，不覆盖 u.l / u.r（将来加懒标记也安全）
void pushup(Node& u, const Node& A, const Node& B) {
    u.sum  = A.sum + B.sum;
    u.lmax = max(A.lmax, A.sum + B.lmax);
    u.rmax = max(B.rmax, B.sum + A.rmax);
    u.tm   = max({A.tm, B.tm, A.rmax + B.lmax});
}

void pushup(int p) {
    pushup(tr[p], tr[lc], tr[rc]);
}

void build(int p, int l, int r) {
    tr[p] = {l, r, num[l], num[l], num[l], num[l]};
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(lc, l, mid);
    build(rc, mid + 1, r);
    pushup(p);
}

void modify(int p, int x, long long s) {
    int l = tr[p].l, r = tr[p].r;
    if (l == r) {
        tr[p].sum = tr[p].lmax = tr[p].rmax = tr[p].tm = s;
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) modify(lc, x, s);
    else modify(rc, x, s);
    pushup(p);
}

Node query(int p, int x, int y) {
    int l = tr[p].l, r = tr[p].r;
    if (l >= x && r <= y) return tr[p];
    int mid = (l + r) >> 1;
    if (y <= mid) return query(lc, x, y);
    if (x > mid)  return query(rc, x, y);
    Node res{};
    pushup(res, query(lc, x, y), query(rc, x, y));
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> num[i];
    build(1, 1, n);

    while (m--) {
        int k;
        cin >> k;
        if (k == 1) {
            int a, b;
            cin >> a >> b;
            if (a > b) swap(a, b);
            cout << query(1, a, b).tm << '\n';
        } else {
            int x;
            long long s;
            cin >> x >> s;
            modify(1, x, s);
        }
    }
    return 0;
}
