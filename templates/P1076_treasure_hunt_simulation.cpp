// Luogu P1076 [NOIP 2012 普及组] 寻宝
// 算法：环形模拟 + 按当前层有楼梯房间数 s[x] 取模（(v - 1) % s[x] + 1 防余 0 死循环）
// 时间复杂度：O(N * M)
#include <iostream>
using namespace std;

const int MAXN = 10005;
const int MAXM = 105;
const int MOD = 20123;

int n, m;
int v[MAXN][MAXM], s[MAXN]; // s[i]: 第 i 层有楼梯的房间总数
bool has_stair[MAXN][MAXM];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> m)) return 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < m; j++) {
            int flag;
            cin >> flag >> v[i][j];
            has_stair[i][j] = (flag != 0);
            if (has_stair[i][j]) s[i]++;
        }
    }

    int cur;
    cin >> cur;

    int ans = 0;
    for (int floor = 1; floor <= n; floor++) {
        ans = (ans + v[floor][cur]) % MOD;
        // 每绕完整一圈经过 s[floor] 个有楼梯房间；映射到 [1, s[floor]] 防余数为 0 时死循环
        int need = (v[floor][cur] - 1) % s[floor] + 1;
        int cnt = 0, pos = cur;
        while (true) {
            // 先判当前房间再右移：若起点本身有楼梯，它算第 1 个
            if (has_stair[floor][pos]) cnt++;
            if (cnt == need) break;
            pos = (pos + 1) % m;
        }
        cur = pos;
    }

    cout << ans << '\n';
    return 0;
}
