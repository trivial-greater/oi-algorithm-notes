// Codeforces 380C / Luogu CF380C Sereja and Brackets
// 算法：线段树区间合并（构造虚拟节点 query + 左右有序括号抵消），时间复杂度 O((n + m) log n)
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

#define lc (p << 1)
#define rc (p << 1 | 1)

const int N = 1e6 + 10;

struct Node {
    int l, r;
    int mlen; // 区间内已匹配的括号对数（输出长度时乘 2）
    int rl;   // 消去内部合法对后，剩余未匹配的 '(' 数量
    int rr;   // 消去内部合法对后，剩余未匹配的 ')' 数量
} tr[N << 2];

string s;
int n;

// 消去内部合法对后，剩余队形必为 ")))...(((..."
// 合并 A + B 时，只有 A 尾巴的 '(' 与 B 开头的 ')' 能新配成 par = min(A.rl, B.rr) 对
Node merge(const Node& A, const Node& B) {
    Node tmp;
    tmp.l = A.l;
    tmp.r = B.r;
    int par = min(A.rl, B.rr);
    tmp.mlen = A.mlen + B.mlen + par;
    tmp.rr = A.rr + B.rr - par;
    tmp.rl = A.rl - par + B.rl;
    return tmp;
}

void pushup(int p) {
    tr[p] = merge(tr[lc], tr[rc]);
}

void build(int p, int l, int r) {
    tr[p] = {l, r, 0, 0, 0};
    if (l == r) {
        if (s[l] == '(') tr[p].rl = 1;
        else tr[p].rr = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(lc, l, mid);
    build(rc, mid + 1, r);
    pushup(p);
}

Node query(int p, int x, int y) {
    int l = tr[p].l, r = tr[p].r;
    if (l >= x && r <= y) return tr[p];
    int mid = (l + r) >> 1;
    if (x > mid) return query(rc, x, y);
    if (y <= mid) return query(lc, x, y);
    return merge(query(lc, x, y), query(rc, x, y));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> s;
    n = static_cast<int>(s.size());
    s = ' ' + s;
    build(1, 1, n);

    int m;
    cin >> m;
    while (m--) {
        int x, y;
        cin >> x >> y;
        cout << query(1, x, y).mlen * 2 << '\n';
    }
    return 0;
}
