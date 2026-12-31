# 浙江大学《数据结构》编程作业题库（VS Code Jupyter · C++17）

本套题库整理自 [callmePicacho/Data-Structres](https://github.com/callmePicacho/Data-Structres) 中的全部编程作业练习（共 **37** 题：README 表格 **34** 题 + `编程作业/` 目录补充 **3** 题；**仅收录题目，不含概念博客**）。

- 36 道题目题面、限制条件、样例与函数题裁判程序均自 **PTA（拼题 A）官方公开题集**逐题核实；第 37 题 `KMP 串的模式匹配` 依据 MOOC 原题与仓库代码核实。
- 8 张官方题目配图（`树的同构`、`Tree Traversals Again`、`Root of AVL Tree`、`六度空间`）已离线保存于 [assets/](./assets/)。
- 全部 **37** 道题目（含 3 道函数题的裁判测试程序与所有参考答案）均已统一为 **C++17**，并通过本机 `g++ -std=c++17 -O2 -Wall -Wextra` 零警告实测与全部 **142** 组测试用例。

## 文件结构

- [ZJU_DSA_编程题库.ipynb](./ZJU_DSA_编程题库.ipynb)：单文件练习 Notebook（按 7 章组织，含目录、题目、作答代码格与折叠参考答案）
- [dsa_judge.py](./dsa_judge.py)：本地 C++17 编译运行与自动判题引擎（支持函数题自动嵌入 C++17 裁判程序与大规模压力用例生成）
- [cases/zju_dsa.json](./cases/zju_dsa.json)：37 题测试数据与 3 道函数题裁判测试程序
- [assets/](./assets/)：题目官方配图（离线本地加载）

## 快速开始

1. 在 VS Code 中打开 [ZJU_DSA_编程题库.ipynb](./ZJU_DSA_编程题库.ipynb)。
2. 右上角选择本机 Python 3 内核（已安装 `ipykernel`）。
3. 先运行顶部的初始化代码格（`import dsa_judge; dsa_judge.check_env()`），加载 `%%cpp` 魔法。
4. 在各题作答格内编写 C++17 代码并按 `Shift + Enter` 即可自动判题并记录进度至本地 `.progress.json`。

### 常用命令速查

| 指令 / 函数 | 说明 |
|---|---|
| `%%cpp Q01_01` | 使用 C++17 编译当前代码格并跑完 `Q01_01` 全部测试用例 |
| `%%cpp Q01_03` | 函数题：自动嵌入 C++17 裁判测试程序并判题 |
| `%%cpp --stdin "6\n-2 11 -4 13 -5 -2"` | 自定义输入调试运行 |
| `%%cpp --strict-ws Q04_01` | 开启逐字节严格空白校验 |
| `dsa_judge.show_cases('Q01_01')` | 查看该题测试样例 |
| `dsa_judge.list_problems()` | 查看全部 37 题列表与通过状态 |
| `dsa_judge.progress()` | 查看各章节通过率统计 |
| `dsa_judge.reset_progress()` | 清空本地通过记录 |

## 题目总索引（37 题）

| 题号 | 章节 | 题目 | 题型 | 知识点 | 难度 | PTA 来源 | 仓库文件 |
|---|---|---|---|---|---|---|---|
| `Q01_01` | 一、基本概念 | 最大子列和问题 | 编程题 | 时间复杂度、算法优化 | 简单 | [15 / 7-1](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=709) | `编程作业/1.最大子列和问题.cpp` |
| `Q01_02` | 一、基本概念 | Maximum Subsequence Sum | 编程题 | 时间复杂度 | 中等 | [16 / 7-1](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=663) | `编程作业/2.Maximum Subsequence Sum.cpp` |
| `Q01_03` | 一、基本概念 | 二分查找 | 函数题 | 二分查找算法 | 简单 | [15 / 6-10](https://pintia.cn/problem-sets/15/exam/problems/type/6?problemSetProblemId=923) | `编程作业/3.二分查找.cpp` |
| `Q02_01` | 二、线性结构 | 两个有序链表序列的合并 | 函数题 | 线性表 | 简单 | [434 / 习题2.5](https://pintia.cn/problem-sets/434/exam/problems/type/6?problemSetProblemId=5803) | `编程作业/4.两个有序链表序列的合并.cpp` |
| `Q02_02` | 二、线性结构 | 一元多项式的乘法与加法运算 | 编程题 | 线性表 | 中等 | [15 / 7-2](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=710) | `编程作业/5.一元多项式的乘法与加法运算.cpp` |
| `Q02_03` | 二、线性结构 | Reversing Linked List | 编程题 | 线性表 | 中等 | [16 / 7-2](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=664) | `编程作业/6.Reversing Linked List.cpp` |
| `Q02_04` | 二、线性结构 | Pop Sequence | 编程题 | 栈 | 中等 | [16 / 7-3](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=665) | `编程作业/7.Pop Sequence.cpp` |
| `Q03_01` | 三、树 | 树的同构 | 编程题 | 树的性质 | 简单 | [15 / 7-3](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=711) | `编程作业/8.树的同构.cpp` |
| `Q03_02` | 三、树 | List Leaves | 编程题 | 树的建立与遍历 | 简单 | [16 / 7-4](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=666) | `编程作业/9.List Leaves.cpp` |
| `Q03_03` | 三、树 | Tree Traversals Again | 编程题 | 树的遍历 | 中等 | [16 / 7-5](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=667) | `编程作业/11.Tree Traversals Again.cpp` |
| `Q03_04` | 三、树 | 是否同一棵二叉搜索树 | 编程题 | BST的建立与遍历 | 简单 | [15 / 7-4](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=712) | `编程作业/10.是否为同一棵搜索树.cpp` |
| `Q03_05` | 三、树 | Root of AVL Tree | 编程题 | AVL的调整 | 简单 | [16 / 7-6](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=668) | `编程作业/12.Root of AVL Tree.cpp` |
| `Q03_06` | 三、树 | Complete Binary Search Tree | 编程题 | BST的花样建立 | 中等 | [16 / 7-7](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=669) | `编程作业/13.Complete Binary Search Tree.cpp` |
| `Q03_07` | 三、树 | 二叉搜索树的操作集 | 函数题 | BST的操作集合 | 简单 | [15 / 6-12](https://pintia.cn/problem-sets/15/exam/problems/type/6?problemSetProblemId=927) | `编程作业/14.二叉搜索树的操作集.cpp` |
| `Q03_08` | 三、树 | 堆中的路径 | 编程题 | 最小堆的建立 | 简单 | [15 / 7-5](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=713) | `编程作业/15.堆中的路径.cpp` |
| `Q03_09` | 三、树 | File Transfer | 编程题 | 并查集 | 中等 | [16 / 7-8](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=670) | `编程作业/16.File Transfer.cpp` |
| `Q03_10` | 三、树 | Huffman Codes | 编程题 | 哈夫曼树编码 | 中等 | [16 / 7-9](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=671) | `编程作业/17.Huffman Codes.cpp` |
| `Q04_01` | 四、图 | 列出连通集 | 编程题 | 图的遍历 | 简单 | [15 / 7-6](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=714) | `编程作业/18.列出连通集.cpp` |
| `Q04_02` | 四、图 | Saving James Bond - Easy Version | 编程题 | 图的遍历 | 简单 | [16 / 7-10](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=672) | `编程作业/19.Saving James Bond - Easy Version.cpp` |
| `Q04_03` | 四、图 | 六度空间 | 编程题 | 图的遍历 | 中等 | [15 / 7-7](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=715) | `编程作业/20.六度空间.cpp` |
| `Q04_04` | 四、图 | 哈利·波特的考试 | 编程题 | 最短路径 | 简单 | [15 / 7-8](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=716) | `编程作业/21.哈利·波特的考试.cpp` |
| `Q04_05` | 四、图 | Saving James Bond - Hard Version（仓库补充） | 编程题 | 最短路径（BFS） | 困难 | [16 / 7-11](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=673) | `编程作业/22.Saving James Bond - Hard Version.cpp` |
| `Q04_06` | 四、图 | 旅游规划 | 编程题 | 最短路径 | 简单 | [15 / 7-9](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=717) | `编程作业/23.旅游规划.cpp` |
| `Q04_07` | 四、图 | 公路村村通 | 编程题 | 最小生成树 | 简单 | [15 / 7-10](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=718) | `编程作业/24.公路村村通.cpp` |
| `Q04_08` | 四、图 | How Long Does It Take（仓库补充） | 编程题 | 拓扑排序（AOE网） | 中等 | [16 / 7-12](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=674) | `编程作业/25.How Long Does It Take.cpp` |
| `Q04_09` | 四、图 | 关键活动（仓库补充） | 编程题 | 拓扑排序、关键路径 | 困难 | [15 / 7-11](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=719) | `编程作业/26.关键活动.cpp` |
| `Q05_01` | 五、排序 | 排序 | 编程题 | 用来测试排序算法 | 简单 | [15 / 7-12](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=720) | `编程作业/27.排序.cpp` |
| `Q05_02` | 五、排序 | Insert or Merge | 编程题 | 插入排序、归并排序 | 简单 | [16 / 7-13](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=675) | `编程作业/28.Insert or Merge.cpp` |
| `Q05_03` | 五、排序 | Insertion or Heap Sort | 编程题 | 插入排序、堆排序 | 简单 | [16 / 7-14](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=676) | `编程作业/29.Insertion or Heap Sort.cpp` |
| `Q05_04` | 五、排序 | 统计工龄 | 编程题 | 桶排序 | 简单 | [15 / 7-13](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=721) | `编程作业/30.统计工龄.cpp` |
| `Q05_05` | 五、排序 | PAT Judge | 编程题 | 结构体排序 | 中等 | [16 / 7-15](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=677) | `编程作业/31.PAT Judge.cpp` |
| `Q05_06` | 五、排序 | Sort with Swap(0, i) | 编程题 | 表排序 | 简单 | [16 / 7-16](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=678) | `编程作业/32.Sort with Swap(0, i).cpp` |
| `Q06_01` | 六、散列查找 | 电话聊天狂人 | 编程题 | 散列查找 | 简单 | [15 / 7-14](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=722) | `编程作业/33.电话聊天狂人.cpp` |
| `Q06_02` | 六、散列查找 | Hashing | 编程题 | 散列查找 | 简单 | [16 / 7-17](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=679) | `编程作业/34.Hashing.cpp` |
| `Q06_03` | 六、散列查找 | QQ帐户的申请与登陆 | 编程题 | 散列查找 | 简单 | [15 / 7-15](https://pintia.cn/problem-sets/15/exam/problems/type/7?problemSetProblemId=723) | `编程作业/35.QQ帐户的申请与登陆.cpp` |
| `Q06_04` | 六、散列查找 | Hashing - Hard Version | 编程题 | 散列查找、拓扑排序 | 中等 | [16 / 7-18](https://pintia.cn/problem-sets/16/exam/problems/type/7?problemSetProblemId=680) | `编程作业/36.Hashing - Hard Version.cpp` |
| `Q07_01` | 七、KMP | KMP 串的模式匹配 | 编程题 | 串的匹配 | 中等 | [MOOC 11-KMP](https://pintia.cn/problem-sets/dashboard) | `编程作业/37.KMP 串的模式匹配.cpp` |

上级入口：[ZJU DSA README](../README.md)
