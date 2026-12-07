// Luogu P1481 魔族密码
// 算法：Trie 字典树统计前缀词链最大长度，时间复杂度 O(sum(|s_i|))
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int N = 2e5 + 10;
int tr[N][26], ed[N], idx;

void insert_word(const string& s) {
    int cur = 0;
    for (char ch : s) {
        int c = ch - 'a';
        if (!tr[cur][c]) tr[cur][c] = ++idx;
        cur = tr[cur][c];
    }
    ed[cur]++;
}

int query_chain(const string& s) {
    int cur = 0, cnt = 0;
    for (char ch : s) {
        cur = tr[cur][ch - 'a'];
        if (ed[cur]) cnt++;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> words(n);
    for (int i = 0; i < n; i++) {
        cin >> words[i];
        insert_word(words[i]);
    }

    int ans = 0;
    for (const string& s : words) {
        ans = max(ans, query_chain(s));
    }
    cout << ans << '\n';
    return 0;
}
