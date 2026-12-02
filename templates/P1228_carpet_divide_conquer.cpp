// Luogu P1228 地毯填补问题
// 算法：二维棋盘四分分治，时间复杂度 O(4^k)
#include <iostream>
using namespace std;

// (x, y): 当前棋盘左上角方格坐标；(ex, ey): 缺口方格坐标；len: 边长
void solve(int x, int y, int ex, int ey, int len) {
    if (len == 1) return; // 唯一出口：退化到 1×1 时直接返回
    int h = len / 2;

    if (ex < x + h && ey < y + h) { // 1. 缺口在左上
        cout << x + h << ' ' << y + h << " 1\n";
        solve(x,     y,     ex,        ey,        h);
        solve(x,     y + h, x + h - 1, y + h,     h);
        solve(x + h, y,     x + h,     y + h - 1, h);
        solve(x + h, y + h, x + h,     y + h,     h);
    } else if (ex < x + h && ey >= y + h) { // 2. 缺口在右上
        cout << x + h << ' ' << y + h - 1 << " 2\n";
        solve(x,     y,     x + h - 1, y + h - 1, h);
        solve(x,     y + h, ex,        ey,        h);
        solve(x + h, y,     x + h,     y + h - 1, h);
        solve(x + h, y + h, x + h,     y + h,     h);
    } else if (ex >= x + h && ey < y + h) { // 3. 缺口在左下
        cout << x + h - 1 << ' ' << y + h << " 3\n";
        solve(x,     y,     x + h - 1, y + h - 1, h);
        solve(x,     y + h, x + h - 1, y + h,     h);
        solve(x + h, y,     ex,        ey,        h);
        solve(x + h, y + h, x + h,     y + h,     h);
    } else { // 4. 缺口在右下
        cout << x + h - 1 << ' ' << y + h - 1 << " 4\n";
        solve(x,     y,     x + h - 1, y + h - 1, h);
        solve(x,     y + h, x + h - 1, y + h,     h);
        solve(x + h, y,     x + h,     y + h - 1, h);
        solve(x + h, y + h, ex,        ey,        h);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, x, y;
    cin >> k >> x >> y;
    solve(1, 1, x, y, 1 << k);
    return 0;
}
