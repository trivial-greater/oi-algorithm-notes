// Luogu P6492 [COCI 2010/2011 #6] STEP
// 算法：线段树连续段区间合并（单点翻转 + 维护左右端点字符与最长交替子串），时间复杂度 O((n + q) log n)
#include <algorithm>
#include <iostream>
using namespace std;

#define lc (p << 1)
#define rc (p << 1 | 1)

const int N = 2e5 + 10;

struct Node {
    int l, r;
    int maxl, maxr; // 紧贴左端点 / 右端点的最长交替子串长度
    int numl, numr; // 区间最左端 / 最右端的字符（0 表示 'L'，1 表示 'R'）
    int ret;        // 区间内最长交替子串长度
} tr[N << 2];

Node merge(const Node& A, const Node& B) {
    Node tmp;
    tmp.l = A.l;
    tmp.r = B.r;
    tmp.numl = A.numl;
    tmp.numr = B.numr;
    bool canLink = (A.numr != B.numl);
    tmp.ret = max({A.ret, B.ret, canLink ? A.maxr + B.maxl : 0});
    tmp.maxl = (A.maxl == A.r - A.l + 1 && canLink) ? A.maxl + B.maxl : A.maxl;
    tmp.maxr = (B.maxr == B.r - B.l + 1 && canLink) ? B.maxr + A.maxr : B.maxr;
    return tmp;
}

void pushup(int p) {
    tr[p] = merge(tr[lc], tr[rc]);
}

void build(int p, int l, int r) {
    tr[p] = {l, r, 1, 1, 0, 0, 1};
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(lc, l, mid);
    build(rc, mid + 1, r);
    pushup(p);
}

void modify(int p, int x) {
    int l = tr[p].l, r = tr[p].r;
    if (l == r) {
        tr[p].numl ^= 1;
        tr[p].numr ^= 1;
        return;
    }
    int mid = (l + r) >> 1;
    if (x > mid) modify(rc, x);
    else modify(lc, x);
    pushup(p);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--) {
        int x;
        cin >> x;
        modify(1, x);
        cout << tr[1].ret << '\n';
    }
    return 0;
}
