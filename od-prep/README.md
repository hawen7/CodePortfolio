# od-prep · 华为 OD 机考 C 语言工具库与母题模板

面向 **2026 年 4 月改革后的核心代码模式**（题目给函数签名，只写函数体，
不写 main / 不读写标准输入输出）准备的一套 C 语言基础设施。

## 为什么需要它

C 没有 STL。OD 机考里哈希表、动态数组、队列、栈、字符串分割、qsort 比较器
全要手写，同一道 BFS/DP 题的 C 代码量是 C++/Python 的两三倍。考场现场设计
这些结构既慢又容易越界，因此把固定工具库**背熟、默写三遍**，考场上 5 分钟
铺好底层，把时间留给算法思路。

## 核心代码模式的 C 接口约定

```
int* twoSum(int* numbers, int numbersLen, int target, int* returnSize)
```
- 数组长度独立传入（如 `numbersLen`）；
- 返回一维数组要填 `*returnSize`；
- 返回二维数组还要填 `**returnColumnSizes` 的每一行长度；
- 环境支持 C99/C11，禁用非标库；允许本地 IDE 但必须禁用 AI 插件。

## 目录

| 路径 | 内容 |
| --- | --- |
| `include/od_util.h` | 工具库接口：ivec / istack / iqueue / imap / od_split / 比较器 |
| `src/od_util.c` | 工具库实现 |
| `tests/test_od_util.c` | 工具库断言测试 |
| `刷题记录表模板.md` | 每日刷题记录表 + 每日收尾三问 + 四次模考记录表 |
| **阶段 0 找回手感（对应 `leetcode/题单.md` 阶段 0）** | |
| `templates/two_pointers.c` | 快慢指针原地覆盖（283/27/26/80）、逆向双指针归并（88）、对撞双指针（344/167/125） |
| **第 1 周基础题型** | |
| `templates/string_basics.c` | 压缩串合法性校验与解压、十六进制帧解析、分割统计 |
| `templates/hash_count.c` | two_sum（值→下标哈希）、首个唯一、去重计数、多数元素 |
| `templates/multi_sort.c` | 多级自定义排序：频次降序 + 字典序 + id 兜底、双字段比较器 |
| `templates/simulation.c` | 8 位 LED 位运算控制、区间不重叠贪心、档位加权统计 |
| `templates/stack_monotonic.c` | 单调栈下一个更大元素、柱状图最大矩形、撤销重做模拟 |
| **第 2/3 周进阶题型** | |
| `templates/sliding_window.c` | 滑动窗口：最长无重复子串、最多 k 次修正的最长连续段 |
| `templates/interval_merge.c` | 区间合并 + `*returnColumnSizes` 二维数组返回接口 |
| `templates/grid_bfs.c` | 网格 BFS 最短路径 / 连通块计数 + 拓扑排序 |
| `templates/dp_knapsack.c` | 0-1 背包 / 完全背包 / 二维 DP 最小路径和 |
| `templates/binary_answer.c` | 二分答案 + 固定目标枚举双指针 |
| `Makefile` | `make test` 一键编译并运行全部 12 组自测 |

每个 `templates/*.c` 都带一个 `main()` 自测（用断言验证），可直接编译运行；
函数本身按核心代码模式签名书写，考场上删掉 main 即可搬用。

## 构建（Windows MinGW 或 Linux gcc 均可）

```bash
make test
```

## 与备考规划的关系

本目录覆盖 `D:\document\个人简历\华为OD备考详细规划.html` 第 0 周「手抄工具库」、
第 1 周「基础四大家族」、第 2 周「窗口/区间/图搜索」与第 3 周「DP/二分」的全部实操材料，
`刷题记录表模板.md` 对应第 0 周「建立刷题记录表」。
共 11 类母题模板，全部在本机用 MinGW 13.1.0 编译并跑通自测（12 组、零警告），
验证记录见 `docs/构建与验证记录.md`。

`leetcode/` 是**真实做题记录**（逐题原始代码、水平追踪、题单），本目录是**可复用的模板**，
两者按 `leetcode/题单.md` 的「对应模板」列互相指向，不重复。
