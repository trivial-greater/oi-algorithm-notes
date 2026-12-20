// Luogu P1941 [NOIP 2014 提高组] 飞扬的小鸟
// 算法：二维 DP 降维滚动（上升完全背包 + 天花板压回 m + 下降 0-1 转移 + 最后清管道）
// 时间复杂度：O(n * m)，空间复杂度：O(m)
#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

const int MAXN = 10005;
const int MAXM = 2005; // 开到 2*m 以上，上升先算到 m + X[i] 再压回 m
const int INF = 0x3f3f3f3f;

int n, m, k;
int X[MAXN], Y[MAXN];   // 从第 i-1 列移向第 i 列时的上升 / 下降高度
int L[MAXN], H[MAXN];   // 第 i 列管道缝隙 (L[i], H[i])，安全高度为 L[i]+1 ~ H[i]-1
bool has_pipe[MAXN];
int pre[MAXM], cur[MAXM]; // 滚动数组：pre 对应 dp[i-1]，cur 对应 dp[i]

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> m >> k)) return 0;
    for (int i = 1; i <= n; i++) {
        cin >> X[i] >> Y[i];
    }
    for (int i = 1; i <= k; i++) {
        int p;
        cin >> p; // 拆分读入，避免 C++14 下 cin >> p >> L[p] >> H[p] 的求值顺序 UB
        cin >> L[p] >> H[p];
        has_pipe[p] = true;
    }

    // 第 0 列：高度 1 ~ m 均可作为免费起点，高度 0 落水非法保持 INF
    memset(pre, 0x3f, sizeof(pre));
    for (int j = 1; j <= m; j++) pre[j] = 0;

    int passed = 0;

    for (int i = 1; i <= n; i++) {
        memset(cur, 0x3f, sizeof(cur));

        // 1. 上升（完全背包）：从 X[i]+1 起防止由非法高度 0 转移；允许暂超天花板到 m + X[i]
        for (int j = X[i] + 1; j <= m + X[i]; j++) {
            cur[j] = min(cur[j], min(pre[j - X[i]], cur[j - X[i]]) + 1);
        }
        // 将所有超出天花板 m 的高度压回 cur[m]
        for (int j = m + 1; j <= m + X[i]; j++) {
            cur[m] = min(cur[m], cur[j]);
        }

        // 2. 下降（0-1 转移）：必须在上升之后做，防止同一秒内“先下降再上升”
        for (int j = 1; j <= m - Y[i]; j++) {
            cur[j] = min(cur[j], pre[j + Y[i]]);
        }

        // 3. 管道阻挡：必须等上升、下降都算完后再清（避免误杀连点跃过管壁时的虚拟过渡态）
        if (has_pipe[i]) {
            for (int j = 1; j <= L[i]; j++) cur[j] = INF;
            for (int j = H[i]; j <= m; j++) cur[j] = INF;
        }

        bool alive = false;
        for (int j = 1; j <= m; j++) {
            if (cur[j] < INF) {
                alive = true;
                break;
            }
        }
        if (!alive) {
            cout << 0 << '\n' << passed << '\n';
            return 0;
        }
        if (has_pipe[i]) passed++;

        memcpy(pre, cur, sizeof(int) * (m + 1));
    }

    int ans = INF;
    for (int j = 1; j <= m; j++) ans = min(ans, pre[j]);
    cout << 1 << '\n' << ans << '\n';
    return 0;
}
