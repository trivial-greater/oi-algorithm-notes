// Luogu P1908 逆序对
// 算法：归并排序分治计数，时间复杂度 O(n log n)
#include <iostream>
using namespace std;

const int N = 5e5 + 10;
int a[N], tmp[N];
long long ans = 0;

void msort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    msort(l, mid);
    msort(mid + 1, r);

    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) { // 相等不算逆序对，必须写 <=
            tmp[k++] = a[i++];
        } else {
            ans += (mid - i + 1); // a[i..mid] 均大于 a[j]
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int p = l; p <= r; p++) a[p] = tmp[p];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    msort(1, n);
    cout << ans << '\n';
    return 0;
}
