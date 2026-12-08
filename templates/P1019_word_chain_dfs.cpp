// Luogu P1019 [NOIP 2000 提高组] 单词接龙
// 算法：预处理两词最小合法重合长度（贪心 + 避包含）-> 有向图每点最多访问 2 次 DFS 回溯
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

#define int long long

const int N = 25;
int n, ans;
string w[N];
int overlap[N][N]; // overlap[i][j]: w[i] 接 w[j] 的最小合法重合长度，不能接为 0
int used[N];       // 每个单词已使用次数（最多 2 次）

// 计算 a 接 b 的最小合法重合长度（严格小于两串长度以避免包含关系）
int calc_overlap(const string& a, const string& b) {
    int limit = static_cast<int>(min(a.size(), b.size()));
    for (int k = 1; k < limit; k++) {
        // 注意：长度为 k 的后缀起点是 a.size() - k，切勿写成 a.substr(k)
        if (a.substr(a.size() - k) == b.substr(0, k)) {
            return k;
        }
    }
    return 0;
}

void dfs(int last, int cur_len) {
    ans = max(ans, cur_len);
    for (int i = 0; i < n; i++) {
        if (used[i] < 2 && overlap[last][i] > 0) {
            used[i]++;
            dfs(i, cur_len + static_cast<int>(w[i].size()) - overlap[last][i]);
            used[i]--;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; i++) cin >> w[i];
    char start_ch;
    cin >> start_ch;

    // 预处理任意两词间的最小重合长度（包含 i == j 自己接自己）
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            overlap[i][j] = calc_overlap(w[i], w[j]);
        }
    }

    for (int i = 0; i < n; i++) {
        if (w[i][0] == start_ch) {
            used[i]++;
            dfs(i, static_cast<int>(w[i].size()));
            used[i]--;
        }
    }

    cout << ans << '\n';
    return 0;
}
