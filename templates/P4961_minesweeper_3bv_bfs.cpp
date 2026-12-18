// Luogu P4961 小埋与扫雷
// 算法：网格预处理 + 八连通 BFS（Flood Fill）求 3bv，防递归爆栈
// 时间复杂度：O(n * m)
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<int>> mine(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> mine[i][j];
        }
    }

    const int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    const int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    // type: 0 = 空格（非雷且周围无雷）, 1 = 数字（非雷且周围有雷）, 2 = 雷
    vector<vector<int>> type(n, vector<int>(m, 2));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mine[i][j] == 1) continue;
            bool has_mine = false;
            for (int k = 0; k < 8; k++) {
                int ni = i + dx[k], nj = j + dy[k];
                if (ni >= 0 && ni < n && nj >= 0 && nj < m && mine[ni][nj] == 1) {
                    has_mine = true;
                    break;
                }
            }
            type[i][j] = has_mine ? 1 : 0;
        }
    }

    int ans = 0;
    vector<vector<char>> vis(n, vector<char>(m, 0));
    queue<pair<int, int>> q;

    // 1. 八连通 BFS 统计“空”（空格连通块）的个数
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (type[i][j] != 0 || vis[i][j]) continue;
            ans++;
            vis[i][j] = 1;
            q.push({i, j});
            while (!q.empty()) {
                auto [x, y] = q.front();
                q.pop();
                for (int k = 0; k < 8; k++) {
                    int nx = x + dx[k], ny = y + dy[k];
                    if (nx >= 0 && nx < n && ny >= 0 && ny < m &&
                        type[nx][ny] == 0 && !vis[nx][ny]) {
                        vis[nx][ny] = 1;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }

    // 2. 统计周围八格没有任何空格的“孤立数字”个数
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (type[i][j] != 1) continue;
            bool adj_empty = false;
            for (int k = 0; k < 8; k++) {
                int ni = i + dx[k], nj = j + dy[k];
                if (ni >= 0 && ni < n && nj >= 0 && nj < m && type[ni][nj] == 0) {
                    adj_empty = true;
                    break;
                }
            }
            if (!adj_empty) ans++;
        }
    }

    cout << ans << '\n';
    return 0;
}
