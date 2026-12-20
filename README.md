# OI Algorithm Notes：洛谷算法刷题笔记与 C++ 模板库

记录 OI / 算法竞赛（信息学奥赛与洛谷刷题）的核心算法笔记、真实踩坑复盘，以及全部经 `g++ -std=c++17 -O2 -Wall -Wextra` 编译和样例验证的 AC 级 C++ 模板代码。

---

## 目录导航

### 一、专题学习笔记（`docs/`）

1. **[01. 分治算法专题（Divide & Conquer）](./docs/01-divide-and-conquer.md)**
   - 分治经典模型：快排划分（快速选择）、归并合并计数、二维四分构造、逆向折半映射、区间跨中线合并、剥洋葱分层坐标映射
   - 覆盖题目：`P1923`、`P1908`、`P1228`、`P3612`、`P1115`、`P2239`
2. **[02. 线段树专题（Segment Tree）](./docs/02-segment-tree.md)**
   - 从无懒标记入门（`P1531`）→ 单加法懒标记（`P3372`）→ 乘加双懒标记（`P3373`）→ 复杂区间合并三连（`P4513` 最大子段和、`CF380C` 括号匹配、`P6492` 最长交替子串）
   - “先乘后加”双标记分配律推导、虚拟节点 `query` 连续性证明与高频 Bug 避坑清单
3. **[03. 倍增专题：ST 表、LCA 与图上倍增](./docs/03-binary-lifting-st-lca.md)**
   - 静态 RMQ 的 $O(1)$ 查询（`P3865`）、树上倍增 LCA（`P3379`）、图上路径倍增 + Floyd（`P1613`）
4. **[04. 二分答案、实数二分与防溢出快速幂](./docs/04-binary-search-and-fast-pow.md)**
   - 二分答案解耦思路（`P1843`）、秦九韶 + 固定次数实数二分（`P1024`）、带上限防溢出快速幂（`P8813`）与真实溢出反例复盘
5. **[05. 贪心经典模型与反悔贪心专题](./docs/05-greedy-and-regret-greedy.md)**
   - 穿身等价（`P1007`）、差分贪心（`P5019`）、双轨并行（`P1095`）、前缀最低价加油（`P9749`）、大根堆 DDL 反悔贪心（`P4053`）及反悔条件踩坑复盘
6. **[06. 二维前缀和、网格搜索、Trie 与可行性背包](./docs/06-prefix-sum-search-knapsack.md)**
   - 二维前缀和（`P2004`、`P1387`）、$(a+1)\times(b+1)$ 格点图 DFS + 对称性优化（`P4537`）、三维球体多源 BFS（`P3958`）、0-1 背包与 `bitset` 压位（`P2347`）、Trie 前缀链（`P1481`）
7. **[07. 状压 DP 专题与字符串图建模 DFS](./docs/07-bitmask-dp-and-dfs.md)**
   - 字符串最小重合预处理 + DFS 回溯（`P1019`）、状压 DP 位运算套路与阶段拓扑序铁律、TSP 集合路径模型（`P1433`）、棋盘逐行状压预处理优化（`P1879`，4096 → 377）、0-1 背包集合覆盖（`P8687`）
8. **[08. DAG 拓扑 DP、前缀和分离变量、取模结论与二路归并](./docs/08-dag-dp-prefix-hash-and-merge.md)**
   - DAG 拓扑排序 DP 与负权/不可达避坑（`P1807`）、前缀和分离变量 + 哈希表（`P1114`）、排序去重余数严格次大值结论（`P5682`）、瑞士轮局部有序 $O(n)$ 归并（`P1309`）与 `std::merge` / `std::inplace_merge` 速查
9. **[09. 排序 + 后缀最值、一维差分与 CCF CSP 认证速查](./docs/09-suffix-max-difference-array-and-csp.md)**
   - 固定一维排序 + 倒序维护后缀最大值（`P1158`）、主客互换反解区间 + 一维差分与负下标截断避坑（`P16663`）、OI/IOI/ACM/CF/乐多赛制对比与大学生 CCF CSP 认证备考速查
10. **[10. 二分答案边界精析、扩展域并查集、二分图染色与计挑赛国赛速查](./docs/10-binary-search-boundary-dsu-and-bipartite.md)**
    - 二分答案 `i - bk > d` vs `i - bk == d` 三重 Bug 复盘与 `(len - 1) / d` 整除插点（`P3853`）、`2N` 扩展域并查集与零基础二分图 BFS 黑白染色双解精讲（`P1525`）、全国高校计算机能力挑战赛国赛备考速查
11. **[11. 一次不等式可行域、网格八连通 BFS、树上 DFS 序与网络流概念入门](./docs/11-inequality-grid-bfs-tree-dfs-and-network-flow.md)**
    - 线性插值 + 一次不等式整数可行域及 5 处真实踩坑复盘（`P1023`）、扫雷 3bv 八连通 Flood Fill BFS 防爆栈（`P4961`）、二叉树 4 种存储方式对比与遍历（`B3642`）、树上 DFS 序最早/最晚位置及双向边/多测 `memset` 避坑、网络流与费用流零基础概念与洛谷刷题路线（`P3376`、`P3381`、`P3386`、`P2756`）
12. **[12. 双路径对角线 DP、嵌套区间差分与双指针专题](./docs/12-diagonal-dp-difference-array-and-two-pointers.md)**
    - 双路径对角线 DP 与非方阵 `s - m` vs `s - n` 真实反例复盘（`P1006`）、嵌套区间套娃递减链直觉证明与开区间去重差分（`P2879`）、双指针四大经典模型（`P1638` 同向滑动窗口、`P1094` 左右对撞、`P3029` 坐标排序滑窗、`P3143` 双指针 + 后缀最值拼接）及高频踩坑复盘
13. **[13. 背包 DP 进阶变形（值域互换分组背包、完全 + 0-1 混合背包）与环形取模模拟](./docs/13-knapsack-dp-variations-and-cyclic-simulation.md)**
    - 状态与值域互换乘法分组背包 + 截断防溢出与双上界剪枝（`P5365`）、环形模拟按有楼梯房间数 `(v - 1) % s[x] + 1` 取模及 5 处连环 Bug 复盘（`P1076`）、飞扬的小鸟完全背包 + 0-1 下降混合 DP 推导与二维爆内存（1.6 GB / 767 MB / 160 MB）MLE 复盘（`P1941`）

---

### 二、精选洛谷题单与 C++ 模板（`templates/`，共 48 题 · 49 份模板）

| 题号与链接 | 难度 | 专题 | 核心套路 | C++ 模板 |
| :--- | :---: | :---: | :--- | :--- |
| [P1923 求第 k 小的数](https://www.luogu.com.cn/problem/P1923) | 普及- | 分治 | 三路快速选择（平均 $O(n)$） | [`P1923_quick_select_3way.cpp`](./templates/P1923_quick_select_3way.cpp) |
| [P1908 逆序对](https://www.luogu.com.cn/problem/P1908) | 普及/提高- | 分治 | 归并排序分治计数（$O(n\log n)$） | [`P1908_inversions_mergesort.cpp`](./templates/P1908_inversions_mergesort.cpp) |
| [P1228 地毯填补问题](https://www.luogu.com.cn/problem/P1228) | 普及/提高- | 分治 | 二维棋盘四分 + 中心补 L 毯 | [`P1228_carpet_divide_conquer.cpp`](./templates/P1228_carpet_divide_conquer.cpp) |
| [P3612 Secret Cow Code S](https://www.luogu.com.cn/problem/P3612) | 普及- | 分治 | 倍增字符串逆向坐标映射 | [`P3612_secret_cow_code.cpp`](./templates/P3612_secret_cow_code.cpp) |
| [P1115 最大子段和](https://www.luogu.com.cn/problem/P1115) | 普及- | 分治 | 区间跨中线分治合并（$O(n\log n)$） | [`P1115_max_subarray_dc.cpp`](./templates/P1115_max_subarray_dc.cpp) |
| [P2239 [NOIP 2014 普及组] 螺旋矩阵](https://www.luogu.com.cn/problem/P2239) | 普及- | 分治/递推 | 剥洋葱分层公式 $O(1)$ 坐标定位 | [`P2239_spiral_matrix_layer.cpp`](./templates/P2239_spiral_matrix_layer.cpp) |
| [P3373 【模板】线段树 2](https://www.luogu.com.cn/problem/P3373) | 普及+/提高 | 线段树 | 乘加双懒标记（先乘后加 + 全程取模） | [`P3373_segment_tree_mul_add.cpp`](./templates/P3373_segment_tree_mul_add.cpp) |
| [P4513 小白逛公园](https://www.luogu.com.cn/problem/P4513) | 提高+/省选- | 线段树 | 动态区间最大子段和（4 字段区间合并） | [`P4513_segment_tree_max_subarray.cpp`](./templates/P4513_segment_tree_max_subarray.cpp) |
| [CF380C Sereja and Brackets](https://www.luogu.com.cn/problem/CF380C) | 普及+/提高 | 线段树 | 虚拟节点 `query` + 左右有序括号抵消 | [`CF380C_segment_tree_brackets.cpp`](./templates/CF380C_segment_tree_brackets.cpp) |
| [P6492 [COCI 2010/2011 #6] STEP](https://www.luogu.com.cn/problem/P6492) | 普及+/提高 | 线段树 | 单点翻转 + 左右端点字符连续交替段合并 | [`P6492_segment_tree_step.cpp`](./templates/P6492_segment_tree_step.cpp) |
| [P3865 【模板】ST 表](https://www.luogu.com.cn/problem/P3865) | 普及/提高- | 倍增 | 静态 RMQ，$O(n\log n)$ 建表 / $O(1)$ 查询 | [`P3865_st_table_rmq.cpp`](./templates/P3865_st_table_rmq.cpp) |
| [P3379 【模板】最近公共祖先（LCA）](https://www.luogu.com.cn/problem/P3379) | 普及+/提高 | 倍增 | 树上倍增拉平深度 + 同步上跳 | [`P3379_lca_binary_lifting.cpp`](./templates/P3379_lca_binary_lifting.cpp) |
| [P1613 跑路](https://www.luogu.com.cn/problem/P1613) | 普及+/提高 | 倍增 | 路径长度 $2^k$ 倍增建边 + Floyd 最短路 | [`P1613_binary_lifting_floyd.cpp`](./templates/P1613_binary_lifting_floyd.cpp) |
| [P1843 奶牛晒衣服](https://www.luogu.com.cn/problem/P1843) | 普及/提高- | 二分答案 | 自然风干与机器解耦 + `check(t)` 单调验证 | [`P1843_binary_search_answer.cpp`](./templates/P1843_binary_search_answer.cpp) |
| [P1024 一元三次方程求解](https://www.luogu.com.cn/problem/P1024) | 普及- | 实数二分 | 秦九韶求值 + 固定 100 次迭代防死循环 | [`P1024_cubic_equation_bsearch.cpp`](./templates/P1024_cubic_equation_bsearch.cpp) |
| [P8813 [CSP-J 2022] 乘方](https://www.luogu.com.cn/problem/P8813) | 入门 | 快速幂 | 先右移 `b` 再判 `a*a > 1e9`，严防乘法溢出 | [`P8813_fast_pow_overflow_guard.cpp`](./templates/P8813_fast_pow_overflow_guard.cpp) |
| [P9749 [CSP-J 2023] 公路](https://www.luogu.com.cn/problem/P9749) | 普及- | 贪心 | 前缀最低油价跳板 + 余油里程结转 | [`P9749_greedy_refuel.cpp`](./templates/P9749_greedy_refuel.cpp) |
| [P4053 [JSOI2007] 建筑抢修](https://www.luogu.com.cn/problem/P4053) | 普及+/提高 | 反悔贪心 | 按 DDL 升序 + 大根堆先入后弹最长耗时 | [`P4053_regret_greedy_ddl.cpp`](./templates/P4053_regret_greedy_ddl.cpp) |
| [P2004 领地选择](https://www.luogu.com.cn/problem/P2004) | 普及- | 前缀和 | 二维前缀和（注意 `+1` 偏移与 `-1e18` 初值） | [`P2004_2d_prefix_sum.cpp`](./templates/P2004_2d_prefix_sum.cpp) |
| [P4537 [CQOI2007] 矩形](https://www.luogu.com.cn/problem/P4537) | 提高+/省选- | 网格搜索 | 格点图分割线 DFS + 上下左右对称减半 | [`P4537_grid_vertex_dfs.cpp`](./templates/P4537_grid_vertex_dfs.cpp) |
| [P3958 [NOIP 2017] 奶酪](https://www.luogu.com.cn/problem/P3958) | 普及/提高- | 搜索/BFS | 三维球体相交多源 BFS + `unsigned long long` 防溢出 | [`P3958_3d_spheres_bfs.cpp`](./templates/P3958_3d_spheres_bfs.cpp) |
| [P2347 [NOIP 1996] 砝码称重](https://www.luogu.com.cn/problem/P2347) | 普及- | 背包 DP | 0-1 可行性背包的 `bitset` 压位优化 | [`P2347_knapsack_bitset.cpp`](./templates/P2347_knapsack_bitset.cpp) |
| [P1481 魔族密码](https://www.luogu.com.cn/problem/P1481) | 普及- | 字符串 | Trie 字典树统计前缀词链最大长度 | [`P1481_trie_prefix_chain.cpp`](./templates/P1481_trie_prefix_chain.cpp) |
| [P1019 [NOIP 2000 提高组] 单词接龙](https://www.luogu.com.cn/problem/P1019) | 普及/提高- | 搜索/DFS | 最小重合长度贪心预处理 + 有向图每点最多走 2 次回溯 | [`P1019_word_chain_dfs.cpp`](./templates/P1019_word_chain_dfs.cpp) |
| [P1433 吃奶酪](https://www.luogu.com.cn/problem/P1433) | 普及+/提高 | 状压 DP | TSP 集合路径最短路（`mask` 置外层保证拓扑序） | [`P1433_eat_cheese_tsp_dp.cpp`](./templates/P1433_eat_cheese_tsp_dp.cpp) |
| [P1879 [USACO06NOV] Corn Fields G](https://www.luogu.com.cn/problem/P1879) | 普及+/提高 | 状压 DP | 棋盘逐行转移 + 合法行状态预处理（$4096 \to 377$） | [`P1879_corn_fields_bitmask_dp.cpp`](./templates/P1879_corn_fields_bitmask_dp.cpp) |
| [P8687 [蓝桥杯 2019 省 A] 糖果](https://www.luogu.com.cn/problem/P8687) | 普及+/提高 | 状压 DP | 0-1 背包集合覆盖（`dp[mask \| bag[i]]` 最少包数） | [`P8687_candy_bitmask_dp.cpp`](./templates/P8687_candy_bitmask_dp.cpp) |
| [P1807 最长路](https://www.luogu.com.cn/problem/P1807) | 普及/提高- | DAG DP / 拓扑排序 | 全入度 0 入队降入度 + `vis[]` 隔离不可达转移（$O(n+m)$） | [`P1807_dag_longest_path.cpp`](./templates/P1807_dag_longest_path.cpp) |
| [P1114 “非常男女”计划](https://www.luogu.com.cn/problem/P1114) | 普及- | 前缀和 + 哈希表 | 等式分离变量（`0` 视作 `-1`）+ 哈希表记录首次出现位置（$O(n)$） | [`P1114_balanced_subarray_hash.cpp`](./templates/P1114_balanced_subarray_hash.cpp) |
| [P5682 [CSP-J2019 江西] 次大值](https://www.luogu.com.cn/problem/P5682) | 普及/提高- | 排序 / 数论 | 排序去重 + 严格次大余数 $\max(a_{m-2}, a_m \bmod a_{m-1})$ | [`P5682_second_max_mod.cpp`](./templates/P5682_second_max_mod.cpp) |
| [P1309 [NOIP2011 普及组] 瑞士轮](https://www.luogu.com.cn/problem/P1309) | 普及/提高- | 排序 / 归并 | 初始 `sort` + 每轮胜败分组 `std::merge` 线性归并（$O(n\log n + rn)$） | [`P1309_swiss_round_merge.cpp`](./templates/P1309_swiss_round_merge.cpp) |
| [P1158 [NOIP 2010 普及组] 导弹拦截](https://www.luogu.com.cn/problem/P1158) | 普及- | 排序 / 后缀最值 | 按到系统 1 距离平方升序 + 倒序动态维护系统 2 后缀最大值（$O(n\log n)$） | [`P1158_missile_interception_suffix_max.cpp`](./templates/P1158_missile_interception_suffix_max.cpp) |
| [P16663 [CSPro 25] 出行计划](https://www.luogu.com.cn/problem/P16663) | 普及- | 差分 / 前缀和 | 反解合法查询区间 $[t-k-c+1,\; t-k]$ + 截断负下标后一维差分统计（$O(n+V+m)$） | [`P16663_travel_plan_difference_array.cpp`](./templates/P16663_travel_plan_difference_array.cpp) |
| [P3853 [TJOI2007] 路标设置](https://www.luogu.com.cn/problem/P3853) | 普及- | 二分答案 | 二分最大间距 `d` + 区间插点 `(len - 1) / d`（$O(n\log L)$） | [`P3853_road_signs_bsearch.cpp`](./templates/P3853_road_signs_bsearch.cpp) |
| [P1525 [NOIP 2010 提高组] 关押罪犯](https://www.luogu.com.cn/problem/P1525) | 普及+/提高 | 扩展域并查集 / 二分图 | 解法一：按怨气降序 + `2N` 敌人域并查集（$O(M\log M)$）；解法二：二分答案 + BFS 二染色 | [`P1525_prisoners_extended_dsu.cpp`](./templates/P1525_prisoners_extended_dsu.cpp) · [`P1525_prisoners_bsearch_bipartite.cpp`](./templates/P1525_prisoners_bsearch_bipartite.cpp) |
| [P1023 [NOIP 2000 普及组] 税收与补贴问题](https://www.luogu.com.cn/problem/P1023) | 普及- | 数学 / 不等式 | 线性插值补全销量表 + $Ax \ge B$ 纯整数上下取整求可行域（$O(V)$） | [`P1023_tax_subsidy_inequality.cpp`](./templates/P1023_tax_subsidy_inequality.cpp) |
| [P4961 小埋与扫雷](https://www.luogu.com.cn/problem/P4961) | 普及- | 网格搜索 / BFS | 雷/空格/数字分类 + 八连通 BFS 统计“空” + 孤立数字计数（$O(nm)$） | [`P4961_minesweeper_3bv_bfs.cpp`](./templates/P4961_minesweeper_3bv_bfs.cpp) |
| [B3642 二叉树的遍历](https://www.luogu.com.cn/problem/B3642) | 入门 | 二叉树 | 静态数组存左右儿子 + 前/中/后序递归遍历（$O(n)$） | [`B3642_binary_tree_traversal.cpp`](./templates/B3642_binary_tree_traversal.cpp) |
| 树上 DFS 序最早/最晚访问位置（多测通用） | 普及- | 树上 DFS | 双向边 + `fa` 判回头；`fast = depth`，`late = n - sz + 1`（$O(\sum n)$） | [`tree_dfs_order_earliest_latest.cpp`](./templates/tree_dfs_order_earliest_latest.cpp) |
| [P1006 [NOIP 2008 提高组] 传纸条](https://www.luogu.com.cn/problem/P1006) | 普及+/提高 | 对角线 DP | 双路径按步数 $s = x + y$ 分层 DP，强制 $x_1 < x_2$ 避交（$O((m+n)m^2)$） | [`P1006_pass_note_diagonal_dp.cpp`](./templates/P1006_pass_note_diagonal_dp.cpp) |
| [P2879 [USACO07JAN] Tallest Cow S](https://www.luogu.com.cn/problem/P2879) | 普及- | 贪心 / 一维差分 | 区间不交叉只嵌套 $\implies$ `set` 去重 + 开区间 $[l+1, r-1]$ 差分减 $1$（$O(N + R\log R)$） | [`P2879_tallest_cow_diff.cpp`](./templates/P2879_tallest_cow_diff.cpp) |
| [P1638 逛画展](https://www.luogu.com.cn/problem/P1638) | 普及- | 双指针 / 滑动窗口 | 普通数组 `cnt[2005]` 维护画师种类数，满 $m$ 种左缩求最短区间（$O(n)$） | [`P1638_art_exhibition_sliding_window.cpp`](./templates/P1638_art_exhibition_sliding_window.cpp) |
| [P1094 [NOIP 2007 普及组] 纪念品分组](https://www.luogu.com.cn/problem/P1094) | 普及- | 左右对撞双指针 | 价格排序后最轻配最重，配不下则最重独占一组（$O(n\log n)$） | [`P1094_souvenir_two_pointers.cpp`](./templates/P1094_souvenir_two_pointers.cpp) |
| [P3029 [USACO11NOV] Cow Lineup S](https://www.luogu.com.cn/problem/P3029) | 普及/提高- | 排序 + 滑动窗口 | 按坐标 $x$ 排序 + 哈希表统计大编号品种，最小化坐标跨度 $x_r - x_l$（$O(n\log n)$） | [`P3029_cow_lineup_sliding_window.cpp`](./templates/P3029_cow_lineup_sliding_window.cpp) |
| [P3143 [USACO16OPEN] Diamond Collector S](https://www.luogu.com.cn/problem/P3143) | 普及/提高- | 双指针 + 后缀最值 | 双指针求单段最长 `len[i]` + 倒序后缀最大值 `suf[]` 拼接两段（$O(n\log n)$） | [`P3143_diamond_collector_two_pointers_suffix.cpp`](./templates/P3143_diamond_collector_two_pointers_suffix.cpp) |
| [P5365 [SNOI2017] 英雄联盟](https://www.luogu.com.cn/problem/P5365) | 普及+/提高 | 分组背包 DP | 状态与值域互换（花费作容量、策略数作 DP 值）+ `min(M, ...)` 截断防溢出 + 双上界剪枝 | [`P5365_lol_grouped_knapsack.cpp`](./templates/P5365_lol_grouped_knapsack.cpp) |
| [P1076 [NOIP 2012 普及组] 寻宝](https://www.luogu.com.cn/problem/P1076) | 普及- | 环形模拟 | 按当前层楼梯数 `(v - 1) % s[x] + 1` 防余 `0` 死循环 + 先判起点再移动（$O(NM)$） | [`P1076_treasure_hunt_simulation.cpp`](./templates/P1076_treasure_hunt_simulation.cpp) |
| [P1941 [NOIP 2014 提高组] 飞扬的小鸟](https://www.luogu.com.cn/problem/P1941) | 普及+/提高 | 混合背包 DP | 上升完全背包（算到 $m+X_i$ 压回 $m$）+ 后做 0-1 下降 + 最后清管道 + 滚动数组（$O(nm)$） | [`P1941_flappy_bird_knapsack_dp.cpp`](./templates/P1941_flappy_bird_knapsack_dp.cpp) |

---

### 三、通用刷题铁律（C++）

- **快读防 TLE**：当 $n \ge 10^5$ 或读入量 $\ge 10^6$（如 `P1923`、`P3865`、`P2004`、`P3373`）时，`main()` 开头务必加上：
  ```cpp
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ```
- **防溢出与极值初值**：
  - 求和 / 逆序对 / 乘积 / 倍增位置默认开 `long long`；三维坐标差平方和可达 $1.2 \times 10^{19}$ 时升级为 `unsigned long long`（`P3958`）。
  - 含负数求最大值初值统一用 **`-1e18`**（`P1115`、`P2004`），切勿只写 `0` 或 `-1e9`。
- **正整数向上取整**：统一写 `(x + b - 1) / b`，避免浮点精度误差与整除多加 1（`P1843`、`P9749`）。
- **DFS 标记回溯规范**：优先在 `dfs(u)` **入口标记、出口回溯**，避免调用方（尤其是 `main()` 首次进入）漏标或漏清（`P4537`）。
- **递归边界**：遇到特判很繁琐的出口（如 `len == 2`），优先检查能否**再往下退一层到最干净的空边界**（如 `if (len == 1) return;`）。
- **DP 阶段顺序与 `double` 初值防呆**：
  - DP 最外层循环必须放**每转移一步必然严格递增的阶段变量**（如状压集合 `mask`、棋盘行号 `i`），切勿把会来回跳转的位置 `i` 放在最外层（`P1433`）。
  - `double` 求最小值切勿用 `memset(dp, 0x3f, ...)`，应显式循环赋 `1e18`；状压初始化循环统一写 `mask < (1 << n)`，严防差一错误漏掉全集 `M = (1 << 15) - 1`（`P1433`）。
- **C++ 运算符优先级与 STL 细节防坑**：
  - **三目运算符 `?:` 优先级低于 `+` / `-` / 位运算**：参与运算时一律整体加括号，如 `f[i-1] + (x ? 1 : -1)`（`P1114`）。
  - **`unordered_map` 查重**：绝不用 `if (mp[key])`（会误杀合法值 `0` 并插入默认值），统一用 `mp.count(key)` 且配合 `mp.reserve(n + 1)` 提速（`P1114`）。
  - **自定义 `cmp` 规范**：比较函数参数务必加 `const` 引用（`const T& a, const T& b`），避免 `std::merge` 等 STL 算法传常引用时编译报错（`P1309`）。
- **关联数据打包与差分/平方防坑**：
  - **排序必须打包关联字段**：不要开多个平行数组再靠下标互查，优先用 `struct` 或 `pair` 打包一起排序，从根源消灭排序后下标混用（`P1158`、`P1309`）。
  - **整数平方禁用 `pow()`**：`pow(x, 2)` 返回 `double` 有精度风险，一律手写 `x * x` 并注意升级 `long long`（`P1158`）。
  - **差分数组先判边界再写入**：反解区间 $[l, r]$ 后务必先判 `if (r < 1) continue;` 并做 `l = max(1, l)`，严防负下标越界踩坏相邻全局变量或漏计前缀和（`P16663`）。
- **二分答案边界、扩展域并查集与二分图染色防坑**：
  - **区间等距插点数为 `(len - 1) / d`**：不是 `len / d`（整除边界如 `len=6, d=3` 只需 1 个点）；且逐格模拟判定须用 `i - bk == d` 而非 `i - bk > d`（`P3853`）。
  - **扩展域并查集与二分图下界**：敌人域数组必须开 **`2 * N + 5`**；二分图染色外层必须 `for (int i = 1; i <= n; i++)` 扫完所有连通块，答案可能为 `0` 时二分左边界务必从 `l = 0` 开始（`P1525`）。
- **不等式取整、大网格搜索与树上多测防坑**：
  - **禁止对整数除法套 `ceil`/`floor`**：`ceil(B / A)` 会先截断成整数，必须先转浮点或手写纯整数 `ceil_div`/`floor_div`；且区间收紧为 `lo = max`、`hi = min`（`P1023`）。
  - **大网格 Flood Fill 优先 BFS**：$1000 \times 1000$ 网格连通块用队列 BFS 防递归爆栈，且按题意严格区分 4 方向与 8 方向（`P4961`）。
  - **树边默认双向 + 多测禁用全量 `memset`**：无向树边一律建双向边并在 DFS 中传 `fa`；多测严禁 `memset(..., sizeof ...)` 清空大数组，改按 `1 .. n` 局部清空或直接赋值覆盖。
- **对角线 DP、开区间差分与双指针防坑**：
  - **矩形网格 DP 务必用非方阵自测**：官方样例常给 $m = n$ 方阵掩盖变量混用，对角线 DP 列约束 $1 \le s - x \le n$ 的下界是 `max(1, s - n)` 而非 `s - m`（`P1006`）。
  - **差分看清开闭区间与输入顺序**：开区间 $(l, r)$ 减 $1$ 是 `d[l + 1]--, d[r]++`（切勿写成闭区间 `d[l]--, d[r + 1]++`），无序区间先 `swap` 再 `set` 去重（`P2879`）。
  - **滑动窗口三查**：核对输出的是最优左端点 `best_l` 而非滑到末尾的 `l`；核对 $100\%$ 数据规模防数组开小 RE；值域小（如 $m \le 2000$）直接用数组计数替代 `unordered_map` 防 TLE（`P1638`、`P3029`、`P3143`）。
- **背包变形、环形取模与二维 DP 内存防坑**：
  - **大目标小花费做值域互换**：目标值达 $10^{17}$ 而总花费 $\le 2.5 \times 10^5$ 时，把花费设成背包容量；乘法背包用 `min(M, ...)` 截断防爆 `long long`（`P5365`）。
  - **环形有效元素取模防余 `0` 死循环**：对每圈有效个数 `s` 取模一律写 `(v - 1) % s + 1`，且起点有效时先判断再移步（`P1076`）。
  - **二维 DP 开数组先算字节数 + 规范 `memset` / `cin`**：谨防 `#define int long long` 或把 `1e4` 错写成 `1e5` 导致二维数组直接 MLE；`memset(..., 0x3f)` 须严格匹配 `0x3f3f3f3f`（`int`）或 `0x3f3f3f3f3f3f3f3fLL`（`long long`）；`cin >> p >> a[p]` 必须拆成两句避免 C++14 求值顺序 UB（`P1941`）。
