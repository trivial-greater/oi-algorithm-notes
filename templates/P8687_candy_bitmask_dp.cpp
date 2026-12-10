// Luogu P8687 [蓝桥杯 2019 省 A] 糖果
// 算法：状压 DP（0-1 背包集合覆盖模型），时间复杂度 O(n * 2^m)
#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

const int MAXN = 110;
const int MAXS = (1 << 20) + 5;
const int INF = 0x3f3f3f3f;

int bag[MAXN];
int dp[MAXS];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            bag[i] |= (1 << (x - 1));
        }
    }

    int fullMask = (1 << m) - 1;
    memset(dp, 0x3f, sizeof(dp));
    dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        for (int mask = fullMask; mask >= 0; mask--) {
            if (dp[mask] == INF) continue;
            int nxt = mask | bag[i];
            dp[nxt] = min(dp[nxt], dp[mask] + 1);
        }
    }

    cout << (dp[fullMask] == INF ? -1 : dp[fullMask]) << '\n';
    return 0;
}
