// Luogu P9749 [CSP-J 2023] 公路
// 算法：前缀最低油价贪心 + 余油里程结转，时间复杂度 O(n)
#include <iostream>
#include <vector>
using namespace std;

#define int long long

const int N = 1e5 + 10;
int dist_pre[N], price[N];

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d;
    cin >> n >> d;
    for (int i = 1; i < n; i++) {
        int x;
        cin >> x;
        dist_pre[i] = dist_pre[i - 1] + x;
    }

    vector<int> stops;
    stops.push_back(1);
    for (int i = 1; i <= n; i++) {
        cin >> price[i];
        if (price[i] < price[stops.back()]) stops.push_back(i);
    }
    if (stops.back() != n) stops.push_back(n);

    int rem = 0, cost = 0; // rem 为油箱余油还能跑的里程
    for (int i = 0; i + 1 < (int)stops.size(); i++) {
        int seg = dist_pre[stops[i + 1] - 1] - dist_pre[stops[i] - 1];
        if (rem >= seg) {
            rem -= seg;
        } else {
            int need = seg - rem;
            int liters = (need + d - 1) / d;
            cost += liters * price[stops[i]];
            rem = liters * d - need;
        }
    }

    cout << cost << '\n';
    return 0;
}
