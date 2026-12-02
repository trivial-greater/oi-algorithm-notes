# 02. 线段树专题（Segment Tree）

---

## 一、线段树三阶成长路线

1. **无懒标记骨架**：[P1531 I Hate It](https://www.luogu.com.cn/problem/P1531)（普及/提高-）
   - **操作**：单点 `max` 更新（仅当原值 `< B` 时更新）+ 区间求最大值；
   - **重点**：敲熟 `build`、`pushup`、单点 `update`、`query` 四个基本功。
2. **单加法懒标记母题**：[P3372 【模板】线段树 1](https://www.luogu.com.cn/problem/P3372)（普及/提高-）
   - **操作**：区间加 + 区间求和；
   - **重点**：理解懒标记（`tag`）和 `pushdown`（下传欠账给左右儿子），将区间修改压到 $O(\log n)$；节点数组开 **`4 * N`**。
3. **乘加双懒标记**：[P3373 【模板】线段树 2](https://www.luogu.com.cn/problem/P3373)（普及+/提高）
   - **操作**：`1 x y k` 区间乘 `k`、`2 x y k` 区间加 `k`、`3 x y` 区间求和 `% m`。

*(后续进阶推荐：[P3870 开关](https://www.luogu.com.cn/problem/P3870) 区间翻转懒标记、[P4513 小白逛公园](https://www.luogu.com.cn/problem/P4513) 维护动态区间最大子段和，直接衔接分治里的 `P1115`！)*

---

## 二、P3373 乘加双懒标记深度推导

### 1. 核心铁律：永远约定「先乘 `mul`，再加 `add`」

每个节点挂两个懒标记 `(mul, add)`，表示该节点底下每个元素 $x$ 尚未下传的变换统一解释为：

$$x \;\longrightarrow\; x \times \text{mul} + \text{add}$$

- **无欠账初始值**：**`mul = 1`**（乘 1 不变），**`add = 0`**（加 0 不变）。

### 2. 用乘法分配律推出更新公式

设节点已欠着 $x \cdot \text{mul} + \text{add}$：
- **新来「区间加 `k`」**：
  $$(x \cdot \text{mul} + \text{add}) + k = x \cdot \text{mul} + (\text{add} + k)$$
  只改 `sum` 与 `add`，不动 `mul`：
  ```cpp
  void laadd(int p, int k) {
      tr[p].sum = (tr[p].sum + (tr[p].r - tr[p].l + 1) * k) % m;
      tr[p].add = (tr[p].add + k) % m;
  }
  ```
- **新来「区间乘 `k`」**：
  $$(x \cdot \text{mul} + \text{add}) \times k = x \cdot (\text{mul} \times k) + (\text{add} \times k)$$
  **乘法分配律决定：不仅 `sum` 和 `mul` 要乘 `k`，以前欠着的 `add` 也必须一起乘 `k`！**
  ```cpp
  void lamul(int p, int k) {
      tr[p].sum = tr[p].sum * k % m;
      tr[p].mul = tr[p].mul * k % m;
      tr[p].add = tr[p].add * k % m;
  }
  ```
- **下传标记 `pushdown`（必须先乘后加！）**：
  ```cpp
  void pushdown(int p) {
      if (tr[p].mul != 1) {       // 1. 必须先下传乘法标记
          lamul(lc, tr[p].mul);
          lamul(rc, tr[p].mul);
          tr[p].mul = 1;          // 清空乘法标记是置 1，不是 0！
      }
      if (tr[p].add != 0) {       // 2. 再下传加法标记
          laadd(lc, tr[p].add);
          laadd(rc, tr[p].add);
          tr[p].add = 0;
      }
  }
  ```
  *(等价写法：也可封装统一函数 `apply(u, len, k, v)`：`sum = (sum*k + v*len) % m; mul = mul*k % m; add = (add*k + v) % m;`。)*

---

## 三、P3373 真实踩坑全复盘（6 大高频 Bug 清单）

1. **❌ 在 `lamul` 里写 `for` 循环连乘 `sum`**
   - 写 `for(i=l..r) sum = sum * k % m` 会算出 $sum \times k^{len}$ 且退化成 $O(n)$！
   - **✅ 原因**：由分配律，$(a_1 + \dots + a_{len}) \times k = a_1 k + \dots + a_{len} k$，总和 `sum` **只用乘 1 次 `k`**。
2. **❌ 在 `laadd` 里乘了旧的 `tr[p].add` 而不是新参数 `k`**
   - 旧的 `tr[p].add` 早就已经计入 `tr[p].sum` 了，本次新增量是 **`(r - l + 1) * k`**。
3. **❌ 在 `lamul` 里调用 `laadd(p, (k - 1) * tr[p].add)`**
   - `tr[p].sum = tr[p].sum * k % m` 已经把旧 `add` 对 `sum` 的贡献一起乘过 `k` 了；再调 `laadd` 会把 `sum` **重复加两遍**！只需直接写 `tr[p].add = tr[p].add * k % m;`。
4. **❌ `main()` 里忘读原数组 `a[1..n]` 或忘调 `build(1, 1, n)`**
   - 不建树的话所有节点 `l = r = 0`，直接炸掉。
5. **❌ 漏取模 `% m` 导致爆 `long long`**
   - `build`、`pushup`、`laadd`、`lamul`、`query` 合并结果、以及读入的 `k %= m`，**6 处一个都不能漏**！
6. **⚠️ 宏定义加括号防优先级坑**
   - 写成 `#define lc (p << 1)`、`#define rc (p << 1 | 1)`，避免位移运算符优先级低于加减引发隐蔽 Bug。

完整可直接 AC 的代码见：[`templates/P3373_segment_tree_mul_add.cpp`](../templates/P3373_segment_tree_mul_add.cpp)
