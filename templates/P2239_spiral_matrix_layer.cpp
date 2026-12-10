// Luogu P2239 [NOIP 2014 普及组] 螺旋矩阵
// 算法：剥洋葱分层坐标映射（O(1) 数学定位），时间复杂度 O(1)
#include <algorithm>
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, x, y;
    cin >> n >> x >> y;

    // t 表示 (x, y) 外围完整绕过的圈数（最外圈 t = 0）
    long long t = min({x - 1, y - 1, n - x, n - y});
    long long len = n - 2 * t;          // 当前所在圈的边长
    long long st = 1 + 4 * t * (n - t); // 当前圈左上角 (t+1, t+1) 的起始编号

    if (x == t + 1) {
        cout << st + (y - (t + 1)) << '\n';
    } else if (y == n - t) {
        cout << st + (len - 1) + (x - (t + 1)) << '\n';
    } else if (x == n - t) {
        cout << st + 2 * (len - 1) + (n - t - y) << '\n';
    } else {
        cout << st + 3 * (len - 1) + (n - t - x) << '\n';
    }
    return 0;
}
