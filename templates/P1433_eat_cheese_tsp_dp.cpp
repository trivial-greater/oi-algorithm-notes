// Luogu P1433 吃奶酪
// 算法：集合路径类状压 DP（TSP 模型），dp[mask][i] 表示已吃集合 mask 且停在第 i 块的最短路程
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

#define int long long

const int N = 16;
const int MAXS = 1 << 15;
const double INF = 1e18;

int n;
double x[N], y[N];
double dist_mat[N][N];
double dp[MAXS][N]; // 将阶段变量 mask 放在第一维，缓存友好且提醒外层先枚举 mask

double calc_dist(double x1, double y1, double x2, double y2) {
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist_mat[i][j] = calc_dist(x[i], y[i], x[j], y[j]);
        }
    }

    int total_states = 1 << n;
    int full = total_states - 1;

    // 注意：循环上界写 < (1 << n) 防止漏初始化 full，且 double 不要用 memset(0x3f)
    for (int mask = 0; mask < total_states; mask++) {
        for (int i = 0; i < n; i++) {
            dp[mask][i] = INF;
        }
    }

    // 起点 (0, 0) 到每块奶酪
    for (int i = 0; i < n; i++) {
        dp[1 << i][i] = calc_dist(0.0, 0.0, x[i], y[i]);
    }

    // 阶段变量 mask 必须在最外层从小到大枚举（保证拓扑序）
    for (int mask = 1; mask < total_states; mask++) {
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i))) continue;
            for (int k = 0; k < n; k++) {
                if (mask & (1 << k)) continue;
                int next_mask = mask | (1 << k);
                dp[next_mask][k] = min(dp[next_mask][k], dp[mask][i] + dist_mat[i][k]);
            }
        }
    }

    double ans = INF;
    for (int i = 0; i < n; i++) {
        ans = min(ans, dp[full][i]);
    }

    cout << fixed << setprecision(2) << ans << '\n';
    return 0;
}
