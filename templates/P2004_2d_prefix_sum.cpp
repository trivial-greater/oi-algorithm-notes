// Luogu P2004 领地选择
// 算法：二维前缀和，时间复杂度 O(nm)
#include <iostream>
using namespace std;

#define int long long

const int N = 1e3 + 10;
int f[N][N];

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, c;
    cin >> n >> m >> c;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int x;
            cin >> x;
            f[i][j] = f[i - 1][j] + f[i][j - 1] - f[i - 1][j - 1] + x;
        }
    }

    int best = -1e18; // 全负数矩阵和可低至 -3.27e10，切勿只设 -1e9
    int best_x = c, best_y = c;
    for (int i = c; i <= n; i++) {
        for (int j = c; j <= m; j++) {
            int sum = f[i][j] - f[i - c][j] - f[i][j - c] + f[i - c][j - c];
            if (sum > best) {
                best = sum;
                best_x = i;
                best_y = j;
            }
        }
    }

    // 对应区域为 [best_x - c + 1 .. best_x] × [best_y - c + 1 .. best_y]
    cout << best_x - c + 1 << ' ' << best_y - c + 1 << '\n';
    return 0;
}
