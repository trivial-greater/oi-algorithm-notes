# 01. 分治算法专题（Divide & Conquer）

> **OI 术语速记**：**OI** = **O**lympiad in **I**nformatics（信息学奥林匹克竞赛，常见赛事阶梯：`CSP-J/S → NOIP → NOI → IOI`）。

---

## 一、分治五大核心模型总览

| 模型 | 核心发力点 | 代表洛谷题 | 复杂度 |
| :--- | :--- | :--- | :---: |
| **快排系分治（快速选择）** | 先划分，**只递归含答案的一半**，另一半直接扔掉 | [P1923 求第 k 小的数](https://www.luogu.com.cn/problem/P1923) | 平均 $O(n)$ |
| **归并系分治** | 先各自排好左右，**在合并时顺手统计跨界贡献** | [P1908 逆序对](https://www.luogu.com.cn/problem/P1908) | $O(n\log n)$ |
| **二维四分构造** | 十字劈成 4 块，**中心补一块制造同构子问题** | [P1228 地毯填补问题](https://www.luogu.com.cn/problem/P1228) | $O(4^k)$ |
| **逆向折半映射** | 规模过大存不下，把目标坐标**一层层倒推回初始串** | [P3612 Secret Cow Code S](https://www.luogu.com.cn/problem/P3612) | $O(\log N)$ |
| **区间跨中线分治** | 答案 = $\max(\text{左半}, \text{右半}, \text{跨中线})$ | [P1115 最大子段和](https://www.luogu.com.cn/problem/P1115) | $O(n\log n)$ |
| **剥洋葱分层映射** | 算外围完整圈数 $t$，直接 $O(1)$ 跳过外层定位单点 | [P2239 螺旋矩阵](https://www.luogu.com.cn/problem/P2239) | $O(1)$ |

*(延伸练习：[P1226 快速幂](https://www.luogu.com.cn/problem/P1226)、[P1498 南蛮图腾](https://www.luogu.com.cn/problem/P1498)、[P1010 幂次方](https://www.luogu.com.cn/problem/P1010)、[P1257 / P1429 平面最近点对](https://www.luogu.com.cn/problem/P1257)。)*

---

## 二、逐题精讲与真实踩坑复盘

### 1. P1923 【深基9.例4】求第 k 小的数（三路快速选择）

- **核心直觉（偷懒版快排）**：随机选标杆 `key`，把区间 `[left..right]` 三路划分为：
  - 左段（`< key`）：`[left .. l]`，个数 `dl = l - left + 1`
  - 中段（`== key`）：`[l + 1 .. r - 1]`，个数 `dm = r - l - 1`
  - 右段（`> key`）：`[r .. right]`
- **只递归一边**：
  - `k <= dl` → 递归左段 `qusort(left, l, k)`
  - `k <= dl + dm` → 落在相等段，**直接 `return key;`**！
  - 否则 → 跳过左段和中段共 `dl + dm` 个数，递归右段 `qusort(r, right, k - dl - dm)`
- **为什么平均是 $O(n)$？** 每次只处理一半，总工作量为等比数列：$n + \frac{n}{2} + \frac{n}{4} + \dots < 2n = O(n)$。

#### ⚠️ 真实踩坑复盘
1. **数组大小笔误**：`5e+10` 是 500 亿（直接 MLE），必须是 **`5e6 + 10`**！
2. **三路划分 `> key` 分支绝对不能 `i++`**：
   ```cpp
   if (a[i] == key) i++;
   else if (a[i] < key) swap(a[i++], a[++l]);  // 换来的是已检查过的 ==key，可 i++
   else swap(a[i], a[--r]);                    // 必须先 --r，且换来的数未检查，绝不能 i++！
   ```
   反例：`[5, 3, 1]` 取 `key=3`，若写 `swap(a[i++], a[--r])`，把 `1` 换到下标 1 后直接跳过，会把它错留在 `== 3` 中段导致 WA！
3. **0-indexed 偏移**：题目 `k` 从 `0` 开始，若数组读到 `a[1..n]`，首次调用必须传 **`k + 1`**。
4. **必加读入优化**：$n = 5 \times 10^6$，不写 `ios::sync_with_stdio(false); cin.tie(nullptr);` 直接 TLE。

完整模板见：[`templates/P1923_quick_select_3way.cpp`](../templates/P1923_quick_select_3way.cpp)

---

### 2. P1908 逆序对（归并排序分治计数）

- **核心思想**：将 `[l, r]` 从 `mid` 劈开，先递归统计左半与右半内部逆序对；合并两个**已经升序**的子数组时：
  - 若 `a[i] <= a[j]`：取 `a[i]`，无贡献（**必须带等号 `<=`，相等不算逆序对**）；
  - 若 `a[i] > a[j]`：由于左半有序，从 `a[i]` 到 `a[mid]` 全都大于 `a[j]`，一次性贡献 **`ans += mid - i + 1`**，再取 `a[j]`。
- **注意**：答案上限约 $1.25 \times 10^{11}$，必须开 `long long`。

完整模板见：[`templates/P1908_inversions_mergesort.cpp`](../templates/P1908_inversions_mergesort.cpp)

---

### 3. P1228 地毯填补问题（二维棋盘四分分治）

- **核心直觉**：把 $2^k \times 2^k$ 棋盘十字劈成 4 个 $2^{k-1} \times 2^{k-1}$ 子棋盘。真缺口落在其中 1 块里；在**正中心交界处铺 1 块 L 型地毯**盖住其余 3 块靠近中心的 3 个角，相当于给它们各造 1 个“假缺口”，于是 1 个大问题瞬间变成 **4 个完全同构的小问题**！
- **中心 4 格坐标公式**（左上角 `(x, y)`，半边长 `h = len / 2`）：
  - `TL = (x + h - 1, y + h - 1)`、`TR = (x + h - 1, y + h)`
  - `BL = (x + h,     y + h - 1)`、`BR = (x + h,     y + h)`
  - 缺口在左上 / 右上 / 左下 / 右下 → 中心地毯分别输出 `BR 1` / `BL 2` / `TR 3` / `TL 4`。

#### ⚠️ 真实踩坑复盘
1. **不要手写 `len == 2` 的复杂出口！**
   - 当 `len == 2` 时 `h = 1`，通用 4 象限公式本身就会精准输出那一块地毯并调用 4 次 `len == 1`；
   - 所以**唯一出口只有一行：`if (len == 1) return;`**！
2. **坐标辨析**：本题全程**没有几何顶点坐标**，全部是**方格的 `(行, 列)` 编号**（拐角即 L 型 3 格中转弯的那 1 格），且 **`x` 管上下（行）、`y` 管左右（列）**，切勿和数学坐标系写反。

完整模板见：[`templates/P1228_carpet_divide_conquer.cpp`](../templates/P1228_carpet_divide_conquer.cpp)

---

### 4. P3612 [USACO17JAN] Secret Cow Code S（逆向映射分治）

- **翻倍对齐规律**（如 `COW` 长 3 → `COW|WCO` 长 6 → `COWWCO|OCOWWC` 长 12）：
  - 当目标位置 `n` 落在当前长度的后半段（`half < n <= 2 * half`）：
    - 若 **`n == half + 1`**（后半段第 1 位）：来自前半段最后一位 → **`n = half`**；
    - 否则（后半段其余位置，整体右移了 1 格）：→ **`n = n - half - 1`**。
- **6 行核心代码**：
  ```cpp
  long long L = s.size();
  while (n > L) {
      long long half = L;
      while (half * 2 < n) half *= 2;
      if (n == half + 1) n = half;
      else n = n - half - 1;
  }
  cout << s[n - 1] << '\n';
  ```

完整模板见：[`templates/P3612_secret_cow_code.cpp`](../templates/P3612_secret_cow_code.cpp)

---

### 5. P1115 最大子段和（区间跨中线分治写法）

- **合并三取大**：
  1. 完全在左半：`solve(l, mid)`
  2. 完全在右半：`solve(mid + 1, r)`
  3. 跨越中线：从 `mid` 向左扫最大后缀和 `lmax` + 从 `mid + 1` 向右扫最大前缀和 `rmax` → `lmax + rmax`
- **避坑**：数组可能全为负数，**`lmax` 和 `rmax` 必须初始化为极小值 `-1e18`，不能初始化为 `0`**！

完整模板见：[`templates/P1115_max_subarray_dc.cpp`](../templates/P1115_max_subarray_dc.cpp)

---

### 6. P2239 [NOIP 2014 普及组] 螺旋矩阵（剥洋葱 $O(1)$ 坐标映射）

- **核心直觉**：$n \le 30000$，暴力模拟建矩阵会直接 MLE/TLE；观察同心方环结构，目标格 $(x, y)$ 外围完整绕过的圈数为：
  $$t = \min(x - 1,\ y - 1,\ n - x,\ n - y)$$
- **两行关键公式**：
  - 外围 $t$ 圈的总格数 = 大正方形减内正方形：$n^2 - (n - 2t)^2 = 4t(n - t)$，因此当前圈左上角 $(t+1, t+1)$ 的起始编号为 **`st = 1 + 4 * t * (n - t)`**；
  - 当前圈边长为 **`len = n - 2 * t`**，四条边（上、右、下、左）每条贡献 `len - 1` 步，直接按坐标落点四分支算出答案（用 `long long` 防 `4*t*(n-t)` 乘法溢出）。

完整模板见：[`templates/P2239_spiral_matrix_layer.cpp`](../templates/P2239_spiral_matrix_layer.cpp)
