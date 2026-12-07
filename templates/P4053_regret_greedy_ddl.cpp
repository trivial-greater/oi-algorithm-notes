// Luogu P4053 [JSOI2007] 建筑抢修
// 算法：反悔贪心（按截止时间升序 + 大根堆维护已选耗时），时间复杂度 O(n log n)
#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;

#define int long long

struct Task {
    int t, d;
    bool operator<(const Task& other) const {
        if (d != other.d) return d < other.d;
        return t < other.t;
    }
};

const int N = 2e5 + 10;
Task p[N];

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> p[i].t >> p[i].d;
    sort(p + 1, p + 1 + n);

    priority_queue<int> max_heap;
    int total_time = 0;

    for (int i = 1; i <= n; i++) {
        total_time += p[i].t;
        max_heap.push(p[i].t);
        if (total_time > p[i].d) { // 超时则反悔，踢出已选集合中耗时最长的任务
            total_time -= max_heap.top();
            max_heap.pop();
        }
    }

    cout << max_heap.size() << '\n';
    return 0;
}
