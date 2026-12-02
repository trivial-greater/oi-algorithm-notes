// Luogu P1923 【深基9.例4】求第 k 小的数
// 算法：三路快速选择分治（Quick Select），平均时间复杂度 O(n)
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

const int N = 5e6 + 10;
int a[N], n, k;

int getr(int l, int r) {
    return a[rand() % (r - l + 1) + l];
}

// 在 a[left..right] 中找第 k 小的数（k 从 1 开始计数）
int qselect(int left, int right, int k) {
    if (left == right) return a[left];
    int key = getr(left, right);
    int l = left - 1, r = right + 1, i = left;
    while (i < r) {
        if (a[i] == key) i++;
        else if (a[i] < key) swap(a[i++], a[++l]);
        else swap(a[i], a[--r]); // 注意：换过来的数尚未检查，i 不能 ++
    }
    int dl = l - left + 1; // < key 的元素个数
    int dm = r - l - 1;    // == key 的元素个数

    if (k <= dl) return qselect(left, l, k);
    if (k <= dl + dm) return key;
    return qselect(r, right, k - dl - dm);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    srand(time(0));

    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    // 题目 k 从 0 开始，1-indexed 需传 k + 1
    cout << qselect(1, n, k + 1) << '\n';
    return 0;
}
