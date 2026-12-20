// Luogu P5365 [SNOI2017] 英雄联盟
// 算法：状态与值域互换（花费作容量、策略数作 DP 值）+ 乘法分组背包 + 截断防溢出与上界剪枝
// 时间复杂度：O(N * ans * max(K_i))，剪枝后远小于 O(N * V * K)
#include <algorithm>
#include <iostream>
using namespace std;

const int MAXN = 205;
const int MAXV = 410005; // N <= floor(log2(10)^4) = 121，总花费 V <= 121 * 10 * 199 ≈ 2.4e5

int K[MAXN], C[MAXN];
long long dp[MAXV]; // dp[j]: 花费 j Q币能得到的最大展示策略数（超过 M 截断为 M）

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long M;
    if (!(cin >> N >> M)) return 0;

    int totalV = 0;
    for (int i = 1; i <= N; i++) cin >> K[i];
    for (int i = 1; i <= N; i++) {
        cin >> C[i];
        totalV += K[i] * C[i];
    }

    if (M <= 1) {
        cout << 0 << '\n';
        return 0;
    }

    dp[0] = 1; // 乘法单位元
    int sum = 0;
    int ans = totalV + 1;

    for (int i = 1; i <= N; i++) {
        if (K[i] <= 1) continue; // 只买 1 款只乘 1，严格不如不买
        sum += K[i] * C[i];
        int upper = min(sum, ans - 1);
        // 分组背包：容量 j 倒序防同一英雄被重复买，组内决策 k 放内层保互斥
        for (int j = upper; j >= 2 * C[i]; j--) {
            for (int k = 2; k <= K[i] && k * C[i] <= j; k++) {
                long long prev = dp[j - k * C[i]];
                if (prev == 0) continue;
                long long val = prev * k; // prev < M <= 1e17 且 k <= 10，最大 1e18，不爆 long long
                if (val >= M) {
                    dp[j] = M;
                    ans = min(ans, j);
                    break;
                }
                if (val > dp[j]) dp[j] = val;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
