// Luogu P1006 [NOIP 2008 提高组] 传纸条
// 算法：双路径按步数 s = x + y 分层对角线 DP，强制 x1 < x2 避交，时间复杂度 O((m + n) * m^2)
#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

constexpr int MAXN = 55;
int a[MAXN][MAXN];
int dp[MAXN * 2][MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    if (!(cin >> m >> n)) return 0;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    memset(dp, -1, sizeof(dp));
    dp[2][1][1] = 0;

    for (int s = 3; s <= m + n - 1; s++) {
        // 关键边界：列坐标 y = s - x 需满足 1 <= y <= n => s - n <= x <= s - 1
        // 切勿把 s - n 误写成 s - m（方阵样例会掩盖该错误）
        int lo = max(1, s - n);
        int hi = min(m, s - 1);
        for (int x1 = lo; x1 <= hi; x1++) {
            for (int x2 = x1 + 1; x2 <= hi; x2++) {
                int y1 = s - x1, y2 = s - x2;
                int best = max({
                    dp[s - 1][x1][x2],
                    dp[s - 1][x1][x2 - 1],
                    dp[s - 1][x1 - 1][x2],
                    dp[s - 1][x1 - 1][x2 - 1],
                });
                if (best >= 0) {
                    dp[s][x1][x2] = best + a[x1][y1] + a[x2][y2];
                }
            }
        }
    }

    cout << dp[m + n - 1][m - 1][m] << '\n';
    return 0;
}
