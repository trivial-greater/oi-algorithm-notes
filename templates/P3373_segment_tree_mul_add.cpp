// Luogu P3373 【模板】线段树 2
// 算法：乘加双懒标记线段树（先乘后加 + 全程取模），时间复杂度 O((n + q) log n)
#include <iostream>
using namespace std;

#define int long long
#define lc (p << 1)
#define rc (p << 1 | 1)

const int N = 1e5 + 10;
int a[N], n, q, m;

struct Node {
    int l, r, sum;
    int mul = 1, add = 0;
} tr[N << 2];

void pushup(int p) {
    tr[p].sum = (tr[lc].sum + tr[rc].sum) % m;
}

void build(int p, int l, int r) {
    tr[p].l = l;
    tr[p].r = r;
    tr[p].mul = 1;
    tr[p].add = 0;
    if (l == r) {
        tr[p].sum = a[l] % m;
        return;
    }
    int mid = (l + r) >> 1;
    build(lc, l, mid);
    build(rc, mid + 1, r);
    pushup(p);
}

void laadd(int p, int k) {
    tr[p].sum = (tr[p].sum + (tr[p].r - tr[p].l + 1) * k) % m;
    tr[p].add = (tr[p].add + k) % m;
}

void lamul(int p, int k) {
    tr[p].sum = tr[p].sum * k % m;
    tr[p].mul = tr[p].mul * k % m;
    tr[p].add = tr[p].add * k % m;
}

void pushdown(int p) {
    if (tr[p].mul != 1) { // 必须先下传乘法标记
        lamul(lc, tr[p].mul);
        lamul(rc, tr[p].mul);
        tr[p].mul = 1;
    }
    if (tr[p].add != 0) { // 再下传加法标记
        laadd(lc, tr[p].add);
        laadd(rc, tr[p].add);
        tr[p].add = 0;
    }
}

void modiadd(int p, int x, int y, int k) {
    int l = tr[p].l, r = tr[p].r;
    if (l >= x && r <= y) {
        laadd(p, k);
        return;
    }
    int mid = (l + r) >> 1;
    pushdown(p);
    if (x <= mid) modiadd(lc, x, y, k);
    if (y > mid) modiadd(rc, x, y, k);
    pushup(p);
}

void modimul(int p, int x, int y, int k) {
    int l = tr[p].l, r = tr[p].r;
    if (l >= x && r <= y) {
        lamul(p, k);
        return;
    }
    int mid = (l + r) >> 1;
    pushdown(p);
    if (x <= mid) modimul(lc, x, y, k);
    if (y > mid) modimul(rc, x, y, k);
    pushup(p);
}

int query(int p, int x, int y) {
    int l = tr[p].l, r = tr[p].r;
    if (l >= x && r <= y) return tr[p].sum;
    int mid = (l + r) >> 1;
    pushdown(p);
    int ret = 0;
    if (x <= mid) ret = (ret + query(lc, x, y)) % m;
    if (y > mid) ret = (ret + query(rc, x, y)) % m;
    return ret;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);

    while (q--) {
        int op, x, y, k;
        cin >> op >> x >> y;
        if (op == 3) {
            cout << query(1, x, y) << '\n';
        } else {
            cin >> k;
            k %= m;
            if (op == 1) modimul(1, x, y, k);
            else modiadd(1, x, y, k);
        }
    }
    return 0;
}
