---
title: "05 数据分析基础（NumPy、Matplotlib、Pandas）与机器学习入门"
date: '2025-12-25'
date_source: 原始资料日期
subject: 计算机基础
note_type: 课程笔记
course: 大学计算机基础
tags:
  - 领域/计算机基础
  - 类型/课程笔记
  - 课程/大学计算机基础
aliases:
  - 数据分析基础与机器学习入门
  - NumPy Matplotlib Pandas与机器学习
cssclasses:
  - learning-note
  - subject-cs
  - learning-study
---

# 05 数据分析基础（NumPy、Matplotlib、Pandas）与机器学习入门

%% learning-vault-navigation:v1 %%
> [!abstract]- 笔记导航
> 目录：[[CS Learning/大学计算机基础/大学计算机基础导航|大学计算机基础导航]]
> 上一篇：[[CS Learning/大学计算机基础/笔记/04 算法评价与 Python 程序设计核心|04 算法评价与 Python 程序设计核心]] · 下一篇：[[CS Learning/大学计算机基础/笔记/06 数据库基础、关系模型与 SQLite|06 数据库基础、关系模型与 SQLite]]

> [!abstract] 本节定位与核心脉络
> 本节对应教材第 4 章数据分析三大核心库（4.2 **NumPy**、4.3 **Matplotlib**、4.4 **Pandas**）与第 20/21 讲《机器学习 1 & 2》，串联 Python 数据科学“==数组计算 $\to$ 可视化探索 $\to$ 表格清洗与分组聚合 $\to$ 机器学习建模与评估==”的完整工作流。重点掌握 `ndarray` 广播/索引/线性代数、`Figure/Axes` 六类常用图表、`Series/DataFrame` 索引器与缺失/重复/异常值清洗、机器学习范式与评价指标，以及 **KNN、K-Means、线性回归与多层感知机（MLP）** 的原理与 `scikit-learn` 标准接口。

```mermaid
flowchart LR
    NP["NumPy (同构多维数组 / 广播 / 线代)"] --> PD["Pandas (表格清洗 / 索引 / 分组统计)"]
    NP --> MPL["Matplotlib (6 类 2D 可视化图表)"]
    PD --> MPL
    PD --> ML["Scikit-Learn (KNN / K-Means / 回归 / MLP)"]
```

> [!tip]- 本节四大库高频 API 速查
> | 库与别名 | 核心对象 | 最常考接口与易错区别 |
> | :--- | :--- | :--- |
> | **NumPy** (`import numpy as np`) | `ndarray`（同构多维数组） | `arange` 左闭右开 vs `linspace` ==闭区间==；数组条件组合必须用 `&` / `\|` 不能用 `and` / `or`；`b = a.copy()` 才独立 |
> | **Matplotlib** (`import matplotlib.pyplot as plt`) | `Figure`（画布）、`Axes`（子图） | 中文显示设 `plt.rcParams['font.sans-serif']=['STSong']`；6 类图：`scatter / plot / bar / hist / pie / boxplot` |
> | **Pandas** (`import pandas as pd`) | `Series`（1D）、`DataFrame`（2D） | `loc`（标签，==闭区间==，可增行）vs `iloc`（位置，左闭右开，不可增行）；`read_csv(..., index_col=0)` 消 `Unnamed: 0` |
> | **Scikit-Learn** (`sklearn`) | Estimator（`.fit` / `.predict` / `.score`） | `train_test_split(..., stratify=y)`；分类看 `P/R/F1`，回归看 `MSE / R²`；`KMeans` 无需标签 |

---

## 一、NumPy：高性能多维数组与科学计算

**NumPy** 是 Python 科学计算与数据分析生态的底层基石（Pandas、Matplotlib、Scikit-Learn 均构建于其上），核心数据结构是==同类型元素构成的多维数组 `ndarray`==（1D 向量、2D 矩阵、3D 彩色图像三通道等）。

### 1. 创建数组、数据类型与形状变换

| 创建方式 | 语法与示例 | 关键细节 |
| :--- | :--- | :--- |
| 列表转换 | `np.array([[1, 2], [3, 4]], dtype='float32')` | 缺省自动推断统一类型（含一个浮点则全转 `float64`） |
| 步长序列 | `np.arange(0, 1, 0.1)` | **左闭右开** `[start, stop)`，支持浮点步长 |
| 等距点数 | `np.linspace(0, 1, 5)` $\to$ `[0., 0.25, 0.5, 0.75, 1.]` | **闭区间** `[start, stop]`，第 3 参数是==样本点数== |
| 特殊矩阵 | `np.zeros((2, 3))`、`np.ones((2, 3))`、`np.identity(3)` | `np.diag(v)`：1D 变对角阵，2D 提取主对角元 |
| 随机数组 | `np.random.rand(3, 4)`、`randint(0, 100, size=(2, 4))`、`normal(loc=0, scale=1, size=(2, 4))` | `np.random.seed(2023)` 固定随机种子以复现结果 |

- **核心属性与不可变返回 vs 原地修改**：
  - `a.shape`（元组形状，如 `(3,)`、`(2, 3)`）、`a.dtype`（数据类型，如 `int32`, `float64`, `bool_`）。
  - **修改数据类型**：`c = b.astype('int32')` ==返回新数组，不改变原数组 `b`==。
  - **修改形状**：
    - `a.shape = (2, 6)` 或 `a.shape = (-1, 6)`：**原地修改** `a` 的形状（`-1` 自动推导该维长度）；
    - `b = a.reshape(-1, 6)`：返回新形状数组，不改 `a.shape`；
    - `b.flatten()`：展平为一维数组返回，不改原数组。

### 2. 索引、切片、布尔筛选与数组拼接/拆分

- **复制陷阱**：`b = a` 仅复制引用（改 `a` 同步改 `b`），必须用 **`b = a.copy()`** 创建独立副本！
- **多维索引与高级筛选**：
  ```python
  a = np.arange(10, 30).reshape(4, 5)
  a[1, 2]            # 第 1 行第 2 列元素 -> 17
  a[0:2, 1:3]        # 切片子块 -> array([[11, 12], [16, 17]])
  a[[0, 2], [1, 3]]  # 花式坐标索引：取 (0,1) 与 (2,3) -> array([11, 23])
  a[a % 2 == 0]      # 布尔掩码筛选全部偶数（展平为 1D）
  a[a > 20] = 100    # 条件批量原地赋值
  a * (a % 2 == 0)   # 利用布尔转 0/1 保留偶数、其余置 0
  ```
- **拼接与拆分**：
  - `np.hstack((a, b))`（沿水平方向拼接，**行数须相同**）；`np.vstack((a, b))`（沿垂直方向堆叠，**列数须相同**）。
  - `np.hsplit(a, 3)` / `np.split(a, [2, 4], axis=1)`（横向按列拆分为 `[:2], [2:4], [4:]`）；`np.vsplit(a, 2)` / `np.split(a, 2, axis=0)`（纵向按行拆）。

### 3. ufunc 逐元素运算、广播机制与线性代数

- **ufunc（通用函数）**：对数组逐元素执行 `+ - * / // % **`、比较 `== != < >` 以及 `np.power / exp / log / sin / sqrt`。
  > [!warning] NumPy 布尔条件组合高频陷阱
  > 逻辑关键字 `and` / `or` 不支持多元素数组（写 `(a >= 0) and (b >= 0)` 会抛出 `ValueError: The truth value of an array with more than one element is ambiguous`），**必须改用按位运算符并加括号**：`(a >= 0) & (b >= 0)`、`(a < 0) | (b < 0)`、`~(a >= 0)`！
- **广播机制（Broadcasting）**：当两个参与 ufunc 运算的数组形状不同时，NumPy 自动执行两条规则：① **维数较少的数组在形状左侧补 `1`**（如 `(3,)` 补为 `(1, 3)`）；② **长度为 `1` 的轴沿另一数组对应轴的长度自动复制扩展**（如 `(1, 3)` 与 `(2, 3)` 相加时扩展为 `(2, 3)`；标量 `2` 扩展为同形状常量阵）。
- **矩阵运算与 `np.linalg`**：
  - 转置：`a.T` 或 `a.transpose()`；
  - 1D 内积：`np.dot(a, b)` 或 `np.inner(a, b)`；向量外积：`np.outer(a, b)`（$c_{ij} = a_i b_j$）；
  - 矩阵乘法：`np.dot(A, B)` 或 **`A @ B`**（注意 `A * B` 是逐元素乘！）；
  - 解线性方程组 $Ax = b$：`x = np.linalg.solve(A, b)`；
  - 线性最小二乘拟合 $\min \|Ax - b\|_2^2$：`x, residuals, rank, s = np.linalg.lstsq(A, b, rcond=None)`（课堂案例：用单价与销量拟合 $y = -95.6x + 781.8$）。

### 4. 排序、统计与文本文件读写

- **排序与轴向（`axis`）记忆**：`np.sort(a, axis=1)` 返回排序后的**新数组**，`a.sort()` **原地修改**；`np.argsort(a)` 返回从小到大排序后的**原下标索引**（KNN 距离排序核心！）。
  - 在二维数组中：**`axis=0` 沿行方向跨行聚合（对每一列运算）**；**`axis=1` 沿列方向跨列聚合（对每一行运算）**。
- **统计函数**：`max / min / sum / mean / average(a, axis, weights=[0.4, 0.6])`（加权平均）、`median`、`var(ddof=0)`（总体方差）、`std(ddof=0)`、`percentile(a, 25)`（百分位数 $q \in [0, 100]$）、`quantile(a, 0.25)`（分位数 $q \in [0, 1]$）、`cov(m)`（协方差矩阵，每行一变量）、`corrcoef(x)`（相关系数矩阵）、`histogram(a, bins=10)`。
- **文本读写**：
  ```python
  np.savetxt("b.txt", data, fmt="%.2f", delimiter=",", header="考试成绩", comments="@", encoding="gbk")
  data = np.loadtxt("b.txt", dtype="float32", delimiter=",", comments="@",
                    skiprows=3, usecols=[0, 1], unpack=False, encoding="gbk", max_rows=5)
  ```

---

## 二、Matplotlib：2D 数据可视化基础

### 1. 绘图层次结构与中文显示配置

Matplotlib 常用 `import matplotlib.pyplot as plt` 导入，提供两套接口：面向对象的 **`Figure + Axes`**（多子图精细控制）与快捷状态机 **`plt.*`**（单图快速绘制）。

```mermaid
flowchart LR
    FIG["Figure 画布 (plt.figure(figsize, dpi, facecolor))"] --> AX["Axes 子图/坐标系 (fig.subplots(2,2) / add_subplot)"]
    AX --> ELEM["图形元素 (plot/scatter/bar/hist/pie/boxplot)"]
    AX --> META["辅助信息 (set_title / set_xlabel / set_xticks / legend / text)"]
```

- **中文字体防方块乱码（两种方案）**：
  1. **全局配置（最常用）**：`plt.rcParams['font.sans-serif'] = ['STSong']`（可选 `'STKaiti'`、`'SimHei'`、`'STFangsong'`，负号异常时补 `plt.rcParams['axes.unicode_minus'] = False`）。
  2. **局部独立字体**：`from matplotlib.font_manager import FontProperties`，创建 `font1 = FontProperties(fname=r'C:\Windows\Fonts\simkai.ttf', size=14)` 后传入 `ax.set_title('标题', font=font1)` 或 `fontproperties=font1`。
- **常用辅助方法**：`fig.suptitle()`（画布总标题）、`ax.set_title()`（子图标题）、`ax.set_xlim/ylim(l, r)`、`ax.set_xlabel/ylabel()`、`ax.set_xticks(ticks, labels=..., rotation=-30)`、`ax.legend()`（自动收集 `label=` 或显式传 `([line1, line2], ['标签1', '标签2'])`）、`ax.text(x, y, s)`、`plt.savefig('out.png')`、`plt.show()`。
- **颜色格式**：RGB/RGBA `[0,1]` 元组、十六进制 `'#0f0f0f'`、单字符缩写（`b/g/r/c/m/y/k/w`）、X11 名称（`'cyan'`, `'orange'`）或数值映射 `cmap='viridis'`。

### 2. 六大常用统计图表 API 速查

| 图表类型 | 核心函数与关键参数 | 典型适用场景与技巧 |
| :--- | :--- | :--- |
| **散点图** | `ax.scatter(x, y, s=大小, c=颜色/数组, marker='o')` | 观察两变量分布与相关性；`s` 与 `c` 可映射第 3/4 维特征 |
| **折线图** | `ax.plot(x, y, fmt='[marker][line][color]', label, linewidth)` | 观察因变量随自变量变化趋势（如 `'s--r'` 红虚线方块、`'o-.b'` 蓝点划线圆点） |
| **条形图** | `ax.bar(x, height, width=0.8, bottom=None, color, align='center')` | 分类指标对比；**并列**靠 `x - w/2` 与 `x + w/2` 错开；**堆叠**靠 `bottom=y1`；数值标注用 `ax.bar_label(container, label_type='center')` |
| **直方图** | `height, bins, patches = ax.hist(x, bins=10, range, density=False)` | 观察连续数据频数/概率密度分布；`bins=[1,2,3,4]` 构成 `[1,2), [2,3), [3,4]`（末箱闭区间） |
| **饼图** | `wedges, texts, autotexts = ax.pie(x, explode, labels, autopct='%.2f%%', startangle=0)` | 展示各部分占比构成；`explode` 抽离突出某扇形（逆时针排布） |
| **箱线图** | `box_dict = ax.boxplot(x, labels=...)` | 展示四分位数分布与离群点；须线边界 $[Q_1 - 1.5\text{IQR},\; Q_3 + 1.5\text{IQR}]$，超界即 `fliers` 异常点 |

---

## 三、Pandas：结构化数据分析与清洗

**Pandas**（`import pandas as pd`）以 NumPy 为底层，提供专为表格数据设计的两大结构：**`Series`**（带索引标签的一维数组）与 **`DataFrame`**（带行列标签的二维异构表格，各列数据类型可不同）。

### 1. 创建与核心索引器辨析（高频考点）

- **创建 `Series`**：`pd.Series(data, index=...)`——传入字典时键自动成索引（若额外指定 `index` 则按该索引抽取，缺键补 `NaN`）；传入标量须配 `index` 并自动广播填充。
- **创建 `DataFrame`**：可由嵌套列表、`ndarray`、等长列表字典或 `Series` 字典（按行索引自动对齐，缺项补 `NaN`）创建，常用属性：`T`, `values`, `index`, `columns`, `dtypes`, `shape`, `size`, `ndim`。
- **四大索引器对比（务必分清！）**：

| 索引器 | 定位方式 | 切片端点规则 | 读写范围与增行特性 |
| :--- | :--- | :--- | :--- |
| **`df.at[行标签, 列标签]`** | 标量标签 | 不支持切片 | 高速读写**单个元素** |
| **`df.iat[行号, 列号]`** | 标量整数下标 | 不支持切片 | 高速读写**单个元素** |
| **`df.loc[行标签, 列标签]`** | 行/列标签或布尔数组 | ==左闭右闭（包含终点！）== | 读写子区域；**支持新增一行** `df.loc['7.26'] = [33, 36]` |
| **`df.iloc[行号, 列号]`** | 整数位置下标（支持负下标） | ==左闭右开（不含终点）== | 读写子区域；**不能用于新增行**（`df.iloc[3] = ...` 报错） |

- **行列增删**：新增列 `df['new_col'] = [...]`；删除列 `del df['col']`（原地）；删除行或列 `df.drop(index=[...], columns=[...])`（==默认返回新对象，不改变原 `df`==）。

### 2. 合并、拆分与 CSV / Excel 读写

- **合并 `pd.concat(objs, axis=0, join='outer', ignore_index=False)`**：
  - `axis=0`（默认）：上下堆叠行；`axis=1`：左右拼接列。
  - `join='outer'`（默认并集，缺失补 `NaN`）vs `join='inner'`（交集，仅保留共有列名或共有行索引）。
  - `ignore_index=True` 丢弃原索引并重新生成 `0..n-1` 连续整数索引。
- **拆分**：按行用切片 `df[:3]` / `df.iloc[3:]`；按列用 `df.loc[:, ['name', 'age']]` 或 `df.iloc[:, [0, 2]]`。
- **CSV 与 Excel 读写陷阱**：
  ```python
  df.to_csv("score.csv", sep=",", index=True, encoding="utf-8")
  df = pd.read_csv("score.csv", sep=",", index_col=0, encoding="utf-8")  # 不设 index_col=0 会多出 Unnamed: 0 列！

  df.to_excel("score.xlsx", sheet_name="score", index=True)
  df = pd.read_excel("score.xlsx", sheet_name="score", index_col=0)
  ```

### 3. 数据清洗（缺失值、重复值、异常值）与统计分组

1. **快速数据探索**：`df.info()`（查看行列数、数据类型与各列 `Non-Null Count` 定位缺失）；`df.describe()`（输出数值列的 `count / mean / std / min / 25% / 50% / 75% / max`）。
2. **缺失值（`NaN`）处理**：
   - 检出：`df.loc[df['笔试成绩'].isnull() | df['综合成绩'].isnull()]`
   - 删除：`df.dropna()`（删除含缺失值的行，返回新对象）
   - 填充：`df.fillna(0)`、`df['列'].fillna(df['列'].mean())`、`df.fillna(method='ffill')`（前向填充）/ `'bfill'`（后向填充）、按列字典填充 `df.fillna(value={'A': 0, 'B': 1})` 或按另一 `DataFrame` 对应位置填充。
3. **重复值处理**：`df.duplicated()` 返回布尔序列，`df.duplicated().sum() > 0` 说明存在重复行；`df.drop_duplicates()` 返回去重后的新 `DataFrame`（不改原 `df`）。
4. **异常值检测两大核心方法**：
   - **$3\sigma$ 法**：对于近似正态分布的数据，约 **99.7%** 落在 $[\mu - 3\sigma,\; \mu + 3\sigma]$ 内，超界即判为异常：`(series - mu).abs() > 3 * sigma`。
     > [!warning] 课堂重点提醒（第 16 讲 p61–62）
     > $\mu$ 和 $\sigma$ 必须基于==大量正常参考样本==统计得出！若直接拿混入了极端异常值（如血糖 `101`）的小样本自身算 `mean()` 和 `std()`，会被异常值严重拉偏导致漏检！
   - **箱线图法（IQR 四分位距法）**：计算 $Q_1 = \text{quantile}(0.25)$、$Q_3 = \text{quantile}(0.75)$、$\text{IQR} = Q_3 - Q_1$，正常区间为 $[Q_1 - 1.5\text{IQR},\; Q_3 + 1.5\text{IQR}]$，之外即为异常值（对极端值比 $3\sigma$ 法更稳健）。
5. **排序、统计量与分组汇总（`groupby`）**：
   - 排序：`sort_index(axis=0/1, ascending=True, na_position='last')`；`sort_values(by=['A', 'C'], ascending=True)`（默认不改原对象，设 `inplace=True` 才原地改）。
   - 统计量：`mean / sum / count / min / max / median / mode / quantile / var / std / sem / cov`（默认 `axis=0` 按列统计、`skipna=True` 忽略缺失、==`var/std` 默认 `ddof=1` 样本无偏估计==，区别于 NumPy 默认 `ddof=0`！）。
   - 分组聚合：`df.groupby(by='班级').mean()`、`df.groupby(by=['b'], dropna=False).sum()`（先分组返回 `DataFrameGroupBy` 对象，再链式调用 `count/mean/sum/max/min/std/var`）。

---

## 四、机器学习入门与 `scikit-learn` 实战

### 1. 核心概念、学习范式与标准流程

- **包含关系**：$\text{人工智能（AI）} \supset \text{机器学习（ML）} \supset \text{深度学习（DL）}$；经典哲学思辨：**图灵测试（1950）**与希尔勒**中文屋实验（1980）**。
- **机器学习定义（Tom Mitchell）**：程序针对任务 $T$ 用性能指标 $P$ 衡量，通过经验 $E$（数据）自我改进模型参数（$y = f(a; x)$）。
- **五类学习范式对比**：

| 学习方式 | 数据特征 | 核心任务与典型算法 |
| :--- | :--- | :--- |
| **监督学习（Supervised）** | 特征 + ==人工标注标签== | **分类**（离散标签：KNN、决策树、感知机、逻辑回归、SVM、朴素贝叶斯）<br>**回归**（连续标签：线性回归、多项式回归） |
| **无监督学习（Unsupervised）** | 仅有特征、==无标签== | **聚类**（事先不知有哪些类：K-Means、DBSCAN）、**降维**（PCA、t-SNE）、关联分析 |
| **半监督学习** | 少量有标签 + 大量无标签 | 先用有标签训练模型 $\to$ 给无标签打**伪标签（pseudo label）** $\to$ 筛选加入训练集迭代 |
| **深度学习（DL）** | 大规模数据 + 多层神经网络 | 自动端到端提取特征（MLP、CNN、Transformer / GPT 等） |
| **强化学习（RL）** | 无需预设静态数据集 | **智能体（Agent）**与环境交互，依状态 $s$ 做动作 $a$ 获取奖励/惩罚 $r$，最大化长期累积奖励 |

- **标准流程与数据集划分**：
  `数据采集与标注` $\to$ `数据清洗` $\to$ `特征选择（如 PCA）` $\to$ `模型选择` $\to$ `训练与测试` $\to$ `性能评估优化` $\to$ `保存部署`。
  - **训练集 / 验证集（调超参，可选）/ 测试集（评估泛化能力）**：
    - **留出法**：中小数据常按 `6:2:2` 或 `8:2` / `7:3`；海量数据可 `98:1:1`；分类任务推荐**分层采样**（`train_test_split(..., stratify=y)`）保持各类比例一致。
    - **$K$ 折交叉验证（常用 $K=10$）**：保留独立测试集，将训练集均分 $K$ 份，轮流用 1 份做验证集、$K-1$ 份做训练集，选出最优超参后用全部训练数据重训最终模型。

### 2. 过拟合、欠拟合与模型评估指标

- **训练误差（经验误差）vs 泛化误差**：泛化能力强（在新样本上误差低）才是好模型。

| 问题 | 表现特征 | 根本原因 | 典型解决措施 |
| :--- | :--- | :--- | :--- |
| **过拟合（Overfitting）** | 训练集极好、测试集很差 | 模型过于复杂、特征冗余、样本过少 | 扩充数据/数据增强、特征选择、==正则化（限制复杂度）==、交叉验证、提前停止（Early Stopping） |
| **欠拟合（Underfitting）** | 训练集和测试集都差 | 模型过于简单、特征不足 | 增加有效特征、提高模型复杂度、减小正则化惩罚、增加训练轮数、集成学习 |

#### （1）二分类混淆矩阵与评价指标（核心计算）

| 真实 \ 预测 | 预测为正例（Positive） | 预测为反例（Negative） |
| :--- | :---: | :---: |
| **真实为正例** | **TP**（真正例） | **FN**（假反例） |
| **真实为反例** | **FP**（假正例） | **TN**（真反例） |

- **精度（Accuracy）**：$\text{Acc} = \frac{TP + TN}{TP + TN + FP + FN}$，**错误率** $e = 1 - \text{Acc}$。
- **查准率（Precision，精确率）**：预测为正例中真正是正例的比例，$P = \frac{TP}{TP + FP}$。
- **查全率（Recall，召回率）**：所有真实正例中被成功检出的比例，$R = \frac{TP}{TP + FN}$。
- **$F_1$ 分数**（$P$ 与 $R$ 的调和平均）：$F_1 = \frac{2 P R}{P + R} = \frac{2 TP}{\text{样本总数} + TP - TN}$。

#### （2）回归评价指标与三类函数辨析
- **MAE**：$\frac{1}{m}\sum_{i=1}^m \lvert y_i - \hat{y}_i \rvert$；**MSE**：$\frac{1}{m}\sum_{i=1}^m (y_i - \hat{y}_i)^2$；**RMSE**：$\sqrt{\text{MSE}}$。
- **决定系数 $R^2$**：$R^2 = 1 - \frac{SS_{\text{res}}}{SS_{\text{tot}}} = 1 - \frac{\sum (y_i - \hat{y}_i)^2}{\sum (y_i - \bar{y})^2}$（越接近 $1$ 拟合越好）。
- **三类函数区分**：**损失函数（Loss）**定义在单个样本上；**代价函数（Cost）**是整个训练集损失的平均；**目标函数（Objective）** = 代价函数 + 正则化惩罚项（如岭回归 $\min_w \|Xw - y\|_2^2 + \alpha \|w\|_2^2$）。

### 3. 核心算法与 `scikit-learn` 实战模板

#### （1）距离度量与 K 近邻算法（KNN）
- **常用距离**：
  - 闵可夫斯基距离：$d_p(x, y) = \left(\sum_{i=1}^n \lvert x_i - y_i \rvert^p\right)^{1/p}$——$p=1$ 为**曼哈顿距离**、$p=2$ 为**欧氏距离**、$p\to\infty$ 为**切比雪夫距离** $\max_i \lvert x_i - y_i \rvert$。
  - **余弦相似度**：$\cos\theta = \frac{x \cdot y}{\|x\|\|y\|}$（只关注方向、忽略幅值，常用于文本/推荐高维空间）。
  - **汉明距离**（二进制串不同位数）；**Jaccard 距离**：$1 - \frac{\lvert x \cap y \rvert}{\lvert x \cup y \rvert}$。
- **KNN 五步流程**：算距离 $\to$ 递增排序 $\to$ 取最近 $K$ 个训练样本 $\to$ 统计类别频次 $\to$ 多数表决。KNN 属于==懒惰学习（Lazy Learning）==，训练期仅存样本、预测时才算距离，大样本实时场景开销高。

#### （2）K-Means 聚类（无监督）
- **四步迭代**：① 预先指定簇数 $K$ 并随机初始化 $K$ 个质心；② 将每个样本归入距离最近的质心所属簇；③ 重新计算每簇均值作为新质心；④ 重复 ②–③ 直至质心基本不再变化。
- **三大局限**：必须预先指定类别数 $K$；对初始聚类中心敏感；不适用于非球形/复杂交错簇。

#### （3）线性回归、逻辑回归与决策树概览
- **线性回归**：设 $\hat{y} = w^T x + b$，最小化均方误差求解析闭式解或迭代优化（一元闭式解 $w = \frac{\sum y_i(x_i - \bar{x})}{\sum x_i^2 - \frac{1}{m}(\sum x_i)^2},\; b = \frac{1}{m}\sum(y_i - w x_i)$）。
- **逻辑回归（Logistic Regression）**：在线性模型输出外嵌套 Sigmoid 函数 $\sigma(z) = \frac{1}{1+e^{-z}}$ 映射至 $(0, 1)$ 概率空间，用于二分类任务。
- **决策树（Decision Tree）**：监督分类/回归代表算法，按信息增益或基尼系数递归选取最优特征划分树节点，可解释性强。

#### （4）人工神经网络（ANN）与多层感知机（MLP）
- **生物启发与 M-P 感知机（McCulloch & Pitts, 1943）**：树突接收输入 $\to$ 细胞体加权整合 $\to$ 轴突输出：
  $$y = f\!\left(\sum_{i=1}^n w_i x_i + b\right)$$
  其中 $b$ 为偏置项，$f(\cdot)$ 为**激活函数**（核心作用：==引入非线性因素，提升模型表达能力==）。
- **常用激活函数**：阈值函数、阶跃函数、线性函数 $f(t)=t$、**ReLU** $f(t)=\max(0, t)$、**Sigmoid** $f(t)=\frac{1}{1+e^{-t}}$、**tanh** $f(t)=\frac{1-e^{-2t}}{1+e^{-2t}}$。
- **网络架构与训练**：由**输入层、隐藏层、输出层**构成，通过**前向传播**算预测与误差、**反向传播（BP）**逐层修正权值 $w$ 与偏置 $b$；处理图像常用卷积神经网络（**CNN**）。

> [!example]- `scikit-learn` 核心任务标准代码速查（KNN / K-Means / 线性回归 / MLP）
> ```python
> import numpy as np
> from sklearn.datasets import make_blobs, load_wine
> from sklearn.model_selection import train_test_split
> from sklearn.preprocessing import LabelEncoder
> from sklearn.neighbors import KNeighborsClassifier
> from sklearn.cluster import KMeans
> from sklearn.linear_model import LinearRegression
> from sklearn.neural_network import MLPRegressor, MLPClassifier
> from sklearn.metrics import (accuracy_score, precision_score, recall_score,
>                              f1_score, confusion_matrix, mean_squared_error, r2_score)
>
> # 1. KNN 分类（含数据生成/分层划分/评估）
> X, y = make_blobs(n_samples=100, centers=2, random_state=8)
> X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.25, random_state=1, stratify=y)
> knn = KNeighborsClassifier(n_neighbors=5, metric='minkowski', p=2)
> knn.fit(X_train, y_train)
> y_pred = knn.predict(X_test)
> print("Acc:", knn.score(X_test, y_test), "F1:", f1_score(y_test, y_pred))
>
> # 2. 无监督 K-Means 聚类
> km = KMeans(n_clusters=4, random_state=0).fit(X)
> labels, centers = km.labels_, km.cluster_centers_
>
> # 3. 线性回归
> lr = LinearRegression().fit(X_train, y_train)
> print("coef:", lr.coef_, "intercept:", lr.intercept_, "R2:", r2_score(y_test, lr.predict(X_test)))
>
> # 4. 多层感知机分类 / 回归
> mlp_clf = MLPClassifier(hidden_layer_sizes=(5,), solver='lbfgs', alpha=1e-5, random_state=1)
> mlp_clf.fit(X_train, y_train)
> print("MLP score:", mlp_clf.score(X_test, y_test))
> ```
