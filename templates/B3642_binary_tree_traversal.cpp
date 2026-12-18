// Luogu B3642 二叉树的遍历
// 算法：静态数组存储左右儿子 + 前/中/后序递归遍历，时间复杂度 O(n)
#include <iostream>
#include <vector>
using namespace std;

vector<int> ls, rs;

void preorder(int u) {
    if (!u) return;
    cout << u << ' ';
    preorder(ls[u]);
    preorder(rs[u]);
}

void inorder(int u) {
    if (!u) return;
    inorder(ls[u]);
    cout << u << ' ';
    inorder(rs[u]);
}

void postorder(int u) {
    if (!u) return;
    postorder(ls[u]);
    postorder(rs[u]);
    cout << u << ' ';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    ls.assign(n + 1, 0);
    rs.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> ls[i] >> rs[i];
    }

    preorder(1);
    cout << '\n';
    inorder(1);
    cout << '\n';
    postorder(1);
    cout << '\n';
    return 0;
}
