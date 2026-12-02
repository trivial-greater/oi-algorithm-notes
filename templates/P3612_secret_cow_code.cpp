// Luogu P3612 [USACO17JAN] Secret Cow Code S
// 算法：倍增字符串逆向分治映射，时间复杂度 O(log N)
#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long n;
    cin >> s >> n;

    long long L = s.size();
    while (n > L) {
        long long half = L;
        while (half * 2 < n) half *= 2; // 找到满足 half < n <= 2*half 的前半段长度
        if (n == half + 1) n = half;    // 后半段第 1 位来自前半段最后 1 位
        else n = n - half - 1;          // 后半段其余位右移了 1 格
    }
    cout << s[n - 1] << '\n';
    return 0;
}
