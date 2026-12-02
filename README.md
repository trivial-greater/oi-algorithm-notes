# OI Algorithm Notes：洛谷算法刷题笔记与 C++ 模板库

记录 OI / 算法竞赛（信息学奥赛与洛谷刷题）的核心算法笔记、易错点复盘，以及可直接 AC 的 C++ 模板代码。

---

## 目录导航

### 一、专题学习笔记（`docs/`）
1. **[分治算法专题（Divide & Conquer）](./docs/01-divide-and-conquer.md)**
   - 分治五大经典模型：快排划分（快速选择）、归并合并计数、二维四分构造、逆向折半映射、区间跨中线合并
   - 覆盖题目：`P1923`、`P1908`、`P1228`、`P3612`、`P1115`（附推荐刷题顺序与真实踩坑复盘）
2. **[线段树专题（Segment Tree）](./docs/02-segment-tree.md)**
   - 从无懒标记入门（`P1531`）→ 单加法懒标记（`P3372`）→ 乘加双懒标记（`P3373`）
   - “先乘后加”双标记分配律推导、统一 `apply` / 分离 `lamul + laadd` 写法与 6 大高频 Bug 避坑清单

---

### 二、精选洛谷题单与 C++ 模板（`templates/`）

| 题号与链接 | 难度 | 专题 | 核心套路 | C++ 模板 |
| :--- | :---: | :---: | :--- | :--- |
| [P1923 求第 k 小的数](https://www.luogu.com.cn/problem/P1923) | 普及- | 分治 | 三路快速选择（平均 $O(n)$） | [`P1923_quick_select_3way.cpp`](./templates/P1923_quick_select_3way.cpp) |
| [P1908 逆序对](https://www.luogu.com.cn/problem/P1908) | 普及/提高- | 分治 | 归并排序分治计数（$O(n\log n)$） | [`P1908_inversions_mergesort.cpp`](./templates/P1908_inversions_mergesort.cpp) |
| [P1228 地毯填补问题](https://www.luogu.com.cn/problem/P1228) | 普及/提高- | 分治 | 二维棋盘四分 + 中心补 L 毯 | [`P1228_carpet_divide_conquer.cpp`](./templates/P1228_carpet_divide_conquer.cpp) |
| [P3612 Secret Cow Code S](https://www.luogu.com.cn/problem/P3612) | 普及- | 分治 | 倍增字符串逆向坐标映射 | [`P3612_secret_cow_code.cpp`](./templates/P3612_secret_cow_code.cpp) |
| [P1115 最大子段和](https://www.luogu.com.cn/problem/P1115) | 普及- | 分治 | 区间跨中线分治合并（$O(n\log n)$） | [`P1115_max_subarray_dc.cpp`](./templates/P1115_max_subarray_dc.cpp) |
| [P3373 【模板】线段树 2](https://www.luogu.com.cn/problem/P3373) | 普及+/提高 | 线段树 | 乘加双懒标记（先乘后加 + 全程取模） | [`P3373_segment_tree_mul_add.cpp`](./templates/P3373_segment_tree_mul_add.cpp) |

---

### 三、通用刷题铁律（C++）

- **快读防 TLE**：当 $n \ge 10^5$（如 `P1923` $n=5\times 10^6$、`P3373` $n,q=10^5$）时，`main()` 开头务必加上：
  ```cpp
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ```
- **防溢出**：求和/逆序对/快速幂/倍增位置（$N \le 10^{18}$）默认开 `long long`。
- **递归边界**：遇到特判很繁琐的出口（如 `len == 2`），优先检查能否**再往下退一层到最干净的空边界**（如 `if (len == 1) return;`）。
