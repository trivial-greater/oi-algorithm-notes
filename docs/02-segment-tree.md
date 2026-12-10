# 02. 线段树专题（Segment Tree）

---

## 一、线段树四阶成长路线

1. **无懒标记骨架**：[P1531 I Hate It](https://www.luogu.com.cn/problem/P1531)（普及/提高-）
   - **操作**：单点 `max` 更新（仅当原值 `< B` 时更新）+ 区间求最大值；
   - **重点**：敲熟 `build`、`pushup`、单点 `update`、`query` 四个基本功。
2. **单加法懒标记母题**：[P3372 【模板】线段树 1](https://www.luogu.com.cn/problem/P3372)（普及/提高-）
   - **操作**：区间加 + 区间求和；
   - **重点**：理解懒标记（`tag`）和 `pushdown`（下传欠账给左右儿子），将区间修改压到 $O(\log n)$；节点数组开 **`4 * N`**。
3. **乘加双懒标记**：[P3373 【模板】线段树 2](https://www.luogu.com.cn/problem/P3373)（普及+/提高）
   - **操作**：`1 x y k` 区间乘 `k`、`2 x y k` 区间加 `k`、`3 x y` 区间求和 `% m`。
4. **复杂信息区间合并（虚拟节点 `query` + `merge`）**：
   - [P4513 小白逛公园](https://www.luogu.com.cn/problem/P4513)（提高+/省选-）：单点修改 + 动态区间最大子段和（4 字段合并）；
   - [CF380C Sereja and Brackets](https://www.luogu.com.cn/problem/CF380C)（普及+/提高）：静态区间最长合法括号子序列（左右有序抵消，深化虚拟节点 `query` 理解）；
   - [P6492 [COCI 2010/2011 #6] STEP](https://www.luogu.com.cn/problem/P6492)（普及+/提高）：单点翻转 + 最长交替子串（连续段 + 左右端点字符拼接）。

*(后续进阶推荐：[P3870 开关](https://www.luogu.com.cn/problem/P3870) 区间异或翻转懒标记、[P1503 鬼子进村](https://www.luogu.com.cn/problem/P1503) 连续完好区间维护、[P7706 文文的摄影布置](https://www.luogu.com.cn/problem/P7706) 三元组无懒标记合并、[P2572 序列操作](https://www.luogu.com.cn/problem/P2572) 区间合并 + 懒标记综合。)*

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

---

## 四、P4513 小白逛公园：动态区间最大子段和（4 字段区间合并）

### 1. 节点含义与 4 个闭环字段

线段树中**每个节点 `p` 只对自己管辖的区间 `[l, r]` 负责**，维护 4 个非空统计量：
- `sum`：区间 `[l, r]` 内所有元素之和；
- `lmax`：紧贴左端点 `l` 的最大前缀和（至少选 1 个）；
- `rmax`：紧贴右端点 `r` 的最大后缀和（至少选 1 个）；
- `tm`：区间 `[l, r]` 内的最大连续子段和（至少选 1 个）。

### 2. 三类穷举证明（衔接 `P1115` 分治）

把 `p` 的区间 `[l, r]` 从 `mid` 劈成左儿子 `A = [l, mid]` 与右儿子 `B = [mid+1, r]`。`[l, r]` 内任意一段连续子段 `[i, j]` 只有 **3 种不重不漏的位置关系**：
1. 完全在左半 `A` 内 → 最大值为 **`A.tm`**；
2. 完全在右半 `B` 内 → 最大值为 **`B.tm`**；
3. 横跨中线（`i <= mid < j`）→ 必然拆成 `A` 的后缀 `[i, mid]` + `B` 的前缀 `[mid+1, j]`，左右独立取最大即 **`A.rmax + B.lmax`**！

因此合并任意两个相邻区间 `A`、`B` 的公式构成完全自洽的闭环：
```cpp
// 重载三参数 pushup：原地只更新 4 个数据字段，不覆盖 u.l / u.r（将来加懒标记也不会误伤）
void pushup(Node& u, const Node& A, const Node& B) {
    u.sum  = A.sum + B.sum;
    u.lmax = max(A.lmax, A.sum + B.lmax);
    u.rmax = max(B.rmax, B.sum + A.rmax);
    u.tm   = max({A.tm, B.tm, A.rmax + B.lmax});
}
void pushup(int p) { pushup(tr[p], tr[lc], tr[rc]); }
```

### 3. `query` 必须返回 `Node` 并复用合并（三分支防哨兵溢出）

查询区间 `[x, y]` 跨越节点中线时，同样会产生跨中线的最大子段，因此 `query` 不能只返回 `int` 取 `max`，必须返回 `Node` 并调用同一套合并逻辑：
```cpp
Node query(int p, int x, int y) {
    int l = tr[p].l, r = tr[p].r;
    if (l >= x && r <= y) return tr[p];
    int mid = (l + r) >> 1;
    if (y <= mid) return query(lc, x, y);           // 全在左边，直接返回
    if (x > mid)  return query(rc, x, y);           // 全在右边，直接返回
    Node res{};
    pushup(res, query(lc, x, y), query(rc, x, y));  // 横跨中线，复用同一套 pushup
    return res;
}
```
> 写成 `y <= mid` / `x > mid` / 跨中线三分支的好处：**每一步返回的都是真实非空子区间**，无需构造 `-INF` 哨兵空节点，彻底杜绝哨兵相加溢出坑。

### 4. ⚠️ P4513 真实踩坑全复盘（6 大 Bug 清单）

1. **❌ `pushup` 只比 `max(lc.tm, rc.tm, sum)`，漏掉跨中线半截拼接**
   - 反例：`A = [-10, 5]`、`B = [6, -10]`，整段和只有 `-9`，但跨中线 `[5, 6] = 11`；必须维护 `lmax`、`rmax` 并比较 `A.rmax + B.lmax`。
2. **❌ `query` 只返回 `int` 取左右 `max`**
   - 就算 `pushup` 改对了，查询区间横跨中线时一样会漏掉 `左后缀 + 右前缀`；必须返回 `Node` 并在回溯时 `pushup` 合并。
3. **❌ `query` 误删递归出口 `if (l >= x && r <= y) return tr[p];`**
   - 会一路向下递归进未初始化的空节点导致死循环 / 越界 RE。
4. **❌ `build` 叶子节点初始化少写两个字段**
   - `struct Node` 扩展到 6 个字段后，仍写 `tr[p] = {l, r, num[l], num[l]};` 会让所有叶子的 `lmax = rmax = 0`，直接导致全错；必须写齐 6 项 `{l, r, num[l], num[l], num[l], num[l]}`。
5. **❌ `modify` 叶子只改了 `sum` 和 `tm`，漏改 `lmax` 和 `rmax`**
   - 单点修改后 `lmax`/`rmax` 停留在旧值，后续所有跨中线合并全部算错；叶子处 4 个统计量必须同步赋值 `s`。
6. **⚠️ 细节防翻车**：
   - 判断全覆盖写成单 `&`（`l >= x & r <= y`）应改为逻辑与 `&&`；
   - 题目查询操作 `1 a b` **可能给出 `a > b`**，务必先 `if (a > b) swap(a, b);`；
   - $n \le 5 \times 10^5$ 必加快读，且节点里 `l, r` 用 `int`、4 个统计量用 `long long` 兼顾防溢出与内存（约 80 MB）。

完整可直接 AC 的代码见：[`templates/P4513_segment_tree_max_subarray.cpp`](../templates/P4513_segment_tree_max_subarray.cpp)

---

## 五、深度剖析：`node query` 的“虚拟节点”本质与连续性证明

很多复杂线段树题的 `query` 长这样：
```cpp
Node query(int p, int x, int y) {
    int l = tr[p].l, r = tr[p].r;
    if (l >= x && r <= y) return tr[p];
    int mid = (l + r) >> 1;
    if (x > mid)  return query(rc, x, y);
    if (y <= mid) return query(lc, x, y);
    return merge(query(lc, x, y), query(rc, x, y));
}
```
三个常见核心直觉一次讲透：
1. **核心本质——构造“虚拟节点”**：树中 `tr[]` 永远不会新建 `[x, y]` 节点；`query` 只是借出覆盖 `[x, y]` 的 $O(\log n)$ 个预制真实节点，在函数栈上用 `merge` 临时拼装出一个字段含义与真实节点完全等价的**虚拟 `[x, y]` 节点**返回，取完答案即毁。
2. **为什么 `merge(左, 右)` 拼出来的区间永远严格连续？**
   - 对任意节点 `[l, r]`，`query` 返回的结果永远严格对应交集 $[\max(l, x),\ \min(r, y)]$。
   - 能走到 `merge` 必然同时满足 $x \le \text{mid}$ 且 $y \ge \text{mid} + 1$：
     - 左分支的交集右端点必卡死在 $\text{mid}$：$[\max(l, x),\ \text{mid}]$；
     - 右分支的交集左端点必卡死在 $\text{mid} + 1$：$[\text{mid} + 1,\ \min(r, y)]$。
   - 两者差刚好为 $1$，**绝无断层、绝无重叠**，因此只要不把 `lc` / `rc` 参数写反，合并永远无缝衔接。
3. **与归并排序的关系**：两者同源（二分分治 + 自底向上 `merge`），但归并排序每次遍历整棵树且 `merge` 代价为 $O(\text{len})$；线段树把分治树实体化缓存在 `tr[]` 中，`query` 通过完全包含与单边剪枝把查询压到 $O(\log n)$。

---

## 六、CF380C Sereja and Brackets：括号序列虚拟节点合并

### 1. 为什么只需存 3 个整数？
对任意括号串，只要把内部能匹配的 `()` 全部消干净，剩下的落单括号**必然形成固定队形 `)))...(((...`**（先一堆 `)`，后一堆 `(`——因为只要还有 `(` 在 `)` 左边就能继续消）。因此每个节点只需存：
- `mlen`：内部已配对成功的括号对数（最终长度乘 `2`）；
- `rl`：消完后剩余未匹配的 `(` 数量；
- `rr`：消完后剩余未匹配的 `)` 数量。

### 2. 合并公式与两大常见疑惑澄清
把左区间 `A` 和右区间 `B` 肩并肩拼起：`A.rr` 与 `B.rl` 背靠背朝外永不配对，只有 `A` 尾巴的 `(` 与 `B` 开头的 `)` 面对面撞上：
```cpp
int par = min(A.rl, B.rr);
tmp.mlen = A.mlen + B.mlen + par;
tmp.rr   = A.rr + B.rr - par;
tmp.rl   = A.rl - par + B.rl;
```
- **疑惑 1：`(A.rl - par)` 和 `B.rl` 中间不是隔着 `B.rr` 吗？**
  - 因为 `par = min(A.rl, B.rr)`，打完一架**至少有一方归零**：若 `A.rl > B.rr`，中间的 `B.rr` 已彻底清零，两坨 `(` 无缝合并；若 `A.rl <= B.rr`，`A.rl - par = 0`，直接退化为 `B.rl`。
- **疑惑 2：`A` 剩下的 `(` 物理上不在最右端也行吗？**
  - 行！括号匹配允许嵌套（`(` + `[合法括号]` + `)` 依然合法），已经配好对的括号相当于“透明空气”，落单的 `(` 跨过已配对括号照样可与更右边的 `)` 嵌套配对（如 `( () () )`）。

### 3. ⚠️ CF380C 真实踩坑复盘
1. **❌ `main()` 里忘调 `build(1, 1, n)`**：树内全 0，所有查询输出 0。
2. **❌ `query` 单边分支忘记递归**：误写 `if (x > mid) return tr[rc];` 会直接把整个右子树区间返回，必须写 `return query(rc, x, y);`。
3. **❌ 忘记将匹配对数乘 `2`**：题目求的是最长合法子序列**长度**（字符数），`par` 是对数，合并或输出时必须 `* 2`。
4. **⚠️ 内存与 IO 优化**：$n \le 10^6, m \le 10^5$ 必加快读，且用 `int` 即可（全开 `long long` 会使 `tr[4e6]` 飙到 ~160 MB）。

完整可直接 AC 的代码见：[`templates/CF380C_segment_tree_brackets.cpp`](../templates/CF380C_segment_tree_brackets.cpp)

---

## 七、P6492 [COCI 2010/2011 #6] STEP：连续段与端点字符合并

### 1. 节点设计与合并逻辑
维护一个 `L`/`R` 串（0/1 表示），支持单点翻转并随时查询整串最长交替子串长度。节点保存：
- `numl, numr`：区间最左 / 最右端字符；
- `maxl, maxr`：紧贴左端点 / 右端点的最长交替子串长度；
- `ret`：整个区间内的最长交替子串长度。

合并 `A` 与 `B` 时，先看交界处能否拼接 `canLink = (A.numr != B.numl)`：
```cpp
tmp.ret  = max({A.ret, B.ret, canLink ? A.maxr + B.maxl : 0});
tmp.maxl = (A.maxl == A.r - A.l + 1 && canLink) ? A.maxl + B.maxl : A.maxl;
tmp.maxr = (B.maxr == B.r - B.l + 1 && canLink) ? B.maxr + A.maxr : B.maxr;
```
每次单点翻转后直接输出 `tr[1].ret` 即可。

### 2. ⚠️ P6492 真实踩坑复盘（3 大高频 Bug）
1. **❌ `tmp.ret` 误写成 `max({A.maxl, B.maxr, ...})`**：漏掉了子区间内部不靠边的最长段，必须是 `max({A.ret, B.ret, ...})`！
2. **❌ `modify` 二分边界写成 `if (x >= mid) modify(rc, x)`**：左儿子管辖 `[l, mid]`、右儿子管辖 `[mid + 1, r]`，`x == mid` 时必须进左儿子，条件必须是 **`x > mid`**（否则 `x == mid` 错进右子树导致死递归 / RE）。
3. **❌ `int query()` 函数无 `return` 语句**：声明返回 `int` 却只 `cout` 不 `return`，在 `-O2` 下属于未定义行为（UB），应改为 `void` 或直接输出 `tr[1].ret`。

完整可直接 AC 的代码见：[`templates/P6492_segment_tree_step.cpp`](../templates/P6492_segment_tree_step.cpp)
