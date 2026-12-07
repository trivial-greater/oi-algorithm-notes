# 04. 二分答案、实数二分与防溢出快速幂

---

## 一、本专题三大模型总览

| 模型 | 核心特征与适用场景 | 代表洛谷题 | 复杂度 |
| :--- | :--- | :--- | :---: |
| **二分答案（整数）** | 问“最少时间 / 最大值的最小值”，答案单调且 `check(mid)` 好写 | [P1843 奶牛晒衣服](https://www.luogu.com.cn/problem/P1843) | $O(n\log V)$ |
| **实数二分** | 连续函数求零点 / 实数最值，用固定迭代次数替代 `eps` 判停 | [P1024 一元三次方程求解](https://www.luogu.com.cn/problem/P1024) | $O(R \cdot K)$ |
| **带上限快速幂** | 求 $a^b$ 并判断是否超过阈值，严防 `a *= a` 与 `ret * a` 溢出 | [P8813 [CSP-J 2022] 乘方](https://www.luogu.com.cn/problem/P8813) | $O(\log b)$ |

*(配套交互/基础二分练习：[P1947 猜数](https://www.luogu.com.cn/problem/P1947)、[P1733 猜数（IO交互版）](https://www.luogu.com.cn/problem/P1733)。)*

---

## 二、逐题精讲与真实踩坑复盘

### 1. P1843 奶牛晒衣服（二分答案思维母题）

- **如何一眼看出二分答案？**
  1. 题目问“弄干所有衣服的**最少时间**”，答案具有明显单调性（$T$ 秒能干 $\implies T+1$ 秒一定能干）；
  2. 正着模拟每秒烘哪件很麻烦，但**把总时间 $T$ 固定后，验证 $T$ 秒够不够用（`check(T)`）变得极其简单**！
- **`check(T)` 核心解耦推导**：
  - 把“自然风干”和“烘衣机”拆开：无论机器何时工作，每件衣服在 $T$ 秒内都能稳定自然晒掉 $a \times T$ 点湿度；
  - 若 $w_i \le a \times T$：自然干，需机器 `0` 秒；
  - 若 $w_i > a \times T$：剩余湿度 $w_i - a \times T$ 必须由机器额外烘干，至少占用机器：
    $$\left\lceil \frac{w_i - a \times T}{b} \right\rceil = \frac{w_i - a \times T + b - 1}{b} \text{ 秒}$$
  - 累加所有衣服所需机器总秒数 `need`，只要 **`need <= T`** 即可行（超过 `T` 可提前 `return false` 剪枝）。
- **与大根堆模拟的对比**：本题 $w_i \le 5 \times 10^5$，用大根堆 + 全局时间偏移 `t * a` 每秒挑最湿的烘也能过；但若 $w_i$ 放宽到 $10^9$，大根堆模拟会直接 TLE，而**二分答案只需 30 次循环照样秒杀**。

#### ⚠️ 避坑细节
1. **必开 `long long`**：$a \times T$ 和 `need` 最大均可达 $2.5 \times 10^{11}$，`int` 必爆。
2. **正整数向上取整公式**：写成 `(rem + b - 1) / b`，切勿写成 `rem / b + 1`（整除时会多算 1 秒）。
3. **标准整数二分求最小可行值模板**：
   ```cpp
   int l = 1, r = 5e5;
   while (l < r) {
       int mid = (l + r) >> 1;
       if (check(mid)) r = mid;
       else l = mid + 1;
   }
   ```

完整模板见：[`templates/P1843_binary_search_answer.cpp`](../templates/P1843_binary_search_answer.cpp)

---

### 2. P1024 [NOIP 2001 提高组] 一元三次方程求解（实数二分）

- **区间划分**：题目保证三个实根都在 $[-100, 100]$ 内，且**根与根之差的绝对值 $\ge 1$**。因此把 $[-100, 100]$ 切成 200 个长度为 1 的小区间 `[i, i + 1]`，每个区间内**至多只有 1 个根**！
- **秦九韶算法（Horner）求多项式**：`ret = ret * x + a[i]`，既快又减少浮点误差。
- **零点存在定理 + 固定次数二分**：
  - 若左端点 `fabs(f(l)) < 1e-7`，直接输出 `l` 并 `continue`（**只判左端点、不判右端点，避免整数根在相邻两个区间被重复输出**）；
  - 若 `f(l) * f(r) < 0 && fabs(f(r)) >= 1e-7`，在 `[l, r]` 内直接**固定二分 100 次**（$2^{-100} \approx 7.9 \times 10^{-31}$，远超 `double` 精度，彻底杜绝 `while (r - l > eps)` 因浮点精度死循环！）。
- **防 `-0.00` 坑**：输出前做 `fabs(x) < 0.005 ? 0.0 : x` 归一化。

完整模板见：[`templates/P1024_cubic_equation_bsearch.cpp`](../templates/P1024_cubic_equation_bsearch.cpp)

---

### 3. P8813 [CSP-J 2022] 乘方（带上限防溢出快速幂）

#### ⚠️ 真实踩坑复盘（极其经典！）

1. **❌ 踩坑一：只检查 `ret * a > 1e9`，放任 `a *= a` 裸乘**
   - **反例 1**：`a = 2, b = 64`（二进制 `1000000`）。前 6 轮 `b` 全是偶数不进 `if (b & 1)`，`a` 连乘到 $2^{64}$ 在 `long long` 里溢出变成 **`0`**，第 7 轮 `ret * 0 = 0 <= 1e9`，竟输出 **`0`**！
   - **反例 2**：`a = 10^9, b = 3`。第 1 轮后 `ret = 10^9, a = 10^{18}`；第 2 轮判断 `ret * a` 时，$10^{27}$ **在乘法这一步就先爆 `long long` 变负数**，导致 `ret * a > 1e9` 误判为 `false`！
2. **❌ 踩坑二：在 `a *= a` 后无条件写 `if (a > 1e9) return -1;`**
   - **反例**：`a = 1000, b = 3`（答案正好为合法的 $10^9$）或 `a = 10^9, b = 1`。
   - 当最后一轮 `b = 1` 算完 `ret` 后，`b >>= 1` 已经归零，**后面根本不再需要平方后的 `a`**；无条件判 `a * a > 1e9` 会把合法答案误杀成 `-1`！
3. **✅ 正确写法（先右移 `b`，确认 `b > 0` 再判 `a * a`）**：
   ```cpp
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
           if (b) { // 还有更高位需要用到 a 时才平方并判超限
               if (a * a > LIMIT) return -1;
               a *= a;
           }
       }
       return ret;
   }
   ```
   **不变量保证**：每轮开头必有 `ret <= 1e9` 且 `a <= 1e9`，因此所有乘法最大仅 $10^{18} < 9.22 \times 10^{18}$，绝对不会溢出 `long long`！

完整模板见：[`templates/P8813_fast_pow_overflow_guard.cpp`](../templates/P8813_fast_pow_overflow_guard.cpp)
