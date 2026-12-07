// Luogu P2347 [NOIP 1996 提高组] 砝码称重
// 算法：0-1 背包可行性 DP 的 bitset 压位优化，时间复杂度 O(W * sum(a_i) / 64)
#include <bitset>
#include <iostream>
using namespace std;

int main() {
    const int w[6] = {1, 2, 3, 5, 10, 20};
    bitset<1005> f;
    f[0] = 1; // 不选任何砝码可凑出 0g

    for (int i = 0; i < 6; i++) {
        int cnt;
        cin >> cnt;
        while (cnt--) {
            f |= (f << w[i]); // 等价于倒序 0-1 背包转移 if (dp[j - w]) dp[j] = true;
        }
    }

    cout << "Total=" << f.count() - 1 << '\n'; // 减 1 排除不选砝码的 0g
    return 0;
}
