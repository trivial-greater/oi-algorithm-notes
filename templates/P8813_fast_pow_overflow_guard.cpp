// Luogu P8813 [CSP-J 2022] 乘方
// 算法：带上限防溢出快速幂，时间复杂度 O(log b)
#include <iostream>
using namespace std;

#define int long long

const int LIMIT = 1e9;

int qpow(int a, int b) {
    if (b > 0 && a > LIMIT) return -1;
    int ret = 1;
    while (b) {
        if (b & 1) {
            if (ret * a > LIMIT) return -1;
            ret *= a;
        }
        b >>= 1;
        if (b) { // 仅当后面仍需乘 a 时才平方，避免误杀合法边界（如 1000^3 = 1e9）
            if (a * a > LIMIT) return -1;
            a *= a;
        }
    }
    return ret;
}

signed main() {
    int a, b;
    cin >> a >> b;
    cout << qpow(a, b) << '\n';
    return 0;
}
