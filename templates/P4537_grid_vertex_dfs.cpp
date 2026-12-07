// Luogu P4537 [CQOI2007] 矩形
// 算法：(a+1)*(b+1) 格点图 DFS 搜分割线 + 上下/左右对称性减半去重
#include <iostream>
using namespace std;

#define int long long

int a, b, ans;
bool vis[10][10];
int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};

void dfs(int x, int y) {
    if (x == 0 || x == a || y == 0 || y == b) {
        ans++;
        return;
    }
    vis[x][y] = true;
    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (vis[nx][ny]) continue;
        dfs(nx, ny);
    }
    vis[x][y] = false;
}

signed main() {
    cin >> a >> b;
    // 只从上边和左边非角点出发：利用对称性恰好抵消正反重复计数，且省一半时间
    for (int i = 1; i < b; i++) {
        vis[0][i] = true;
        dfs(1, i);
        vis[0][i] = false;
    }
    for (int i = 1; i < a; i++) {
        vis[i][0] = true;
        dfs(i, 1);
        vis[i][0] = false;
    }
    cout << ans << '\n';
    return 0;
}
