// Luogu P1879 [USACO06NOV] Corn Fields G（玉米田）
// 算法：棋盘逐行状压 DP + 预处理合法行状态（4096 -> 377）+ 虚拟第 0 行初始化
#include <iostream>
#include <vector>
using namespace std;

#define int long long

const int MOD = 100000000;
const int MAXM = 15;
const int MAXV = 400; // N <= 12 时无相邻 1 的合法状态最多 377 个

int m, n;
int field[MAXM];       // field[i]: 第 i 行肥沃土地压缩成的二进制数（1=肥沃, 0=贫瘠）
int dp[MAXM][MAXV];    // dp[i][cur]: 前 i 行中第 i 行选第 cur 个合法状态的方案数

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> m >> n;
    for (int i = 1; i <= m; i++) {
        int row_mask = 0;
        for (int j = 0; j < n; j++) {
            int val;
            cin >> val;
            row_mask = (row_mask << 1) | val;
        }
        field[i] = row_mask;
    }

    // 1. 预处理单行无相邻 1 的所有合法状态（N=12 时仅 377 个，提速百倍）
    vector<int> valid;
    for (int s = 0; s < (1 << n); s++) {
        if ((s & (s << 1)) == 0) {
            valid.push_back(s);
        }
    }

    int cnt = static_cast<int>(valid.size());
    // 2. 虚拟第 0 行初始化（valid[0] == 0 表示空行，方案数为 1）
    dp[0][0] = 1;

    // 3. 逐行 DP 转移
    for (int i = 1; i <= m; i++) {
        for (int cur = 0; cur < cnt; cur++) {
            int s = valid[cur];
            // 不能种在贫瘠地上：s 必须是 field[i] 的子集
            if ((s & field[i]) != s) continue;
            for (int pre = 0; pre < cnt; pre++) {
                // 上下两行不能在同一列同时种草
                if ((s & valid[pre]) != 0) continue;
                dp[i][cur] = (dp[i][cur] + dp[i - 1][pre]) % MOD;
            }
        }
    }

    int ans = 0;
    for (int cur = 0; cur < cnt; cur++) {
        ans = (ans + dp[m][cur]) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
