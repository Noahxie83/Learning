---
title: "A Gentle Introduction to Graph Neural Networks"
short_name: "GNN"
year: 2021
venue: "Distill 2021"
category: "Foundations"
topics:
  - 图神经网络
  - 消息传递
  - 教学综述
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 待确认
repro_status: 未复现
tags:
  - 类型/论文精读
  - 论文/经典基础
  - 论文/图神经网络
---

# A Gentle Introduction to Graph Neural Networks

# First Time

## 1.Title & Authors
<font color="#ff0000">原标题与自然译法：</font> *A Gentle Introduction to Graph Neural Networks*（《图神经网络浅析》或《图神经网络温和导论》）。标题明确将本文定位为一篇面向广义机器学习读者的交互式教学综述（tutorial/expository review），而非提出单一新算法的实验研究论文。研究对象为图结构数据（graphs）与在其上运行的图神经网络（Graph Neural Networks, GNNs）；核心任务是通过循序渐进的组件拆解与交互实验，说明如何将神经网络适配到图结构上，并阐明关键架构设计选择的动机与经验规律。标题中的“Gentle Introduction”界定了本文的定位边界：优先建立直观几何、张量表示与架构演进脉络，不追求对谱图理论或表达力定理（如 Weisfeiler-Lehman 同构测试）的形式化证明。
<font color="#ff0000">发表版本与姊妹篇：</font> 本文发表于交互式机器学习期刊 *Distill*（2021 年 9 月 2 日，DOI: `10.23915/distill.00033`），权威分析依据为本地 PDF 原文及配套离线 HTML。开篇明确指出本文是 Distill 同期两篇 GNN 出版物之一，姊妹篇为 Daigavane、Ravindran 与 Aggarwal（2021）的 *Understanding Convolutions on Graphs*（DOI: `10.23915/distill.00032`），后者侧重从图像卷积自然推广到图卷积，而本文侧重以消息传递神经网络（MPNN）与 Graph Nets 图示框架从零构建现代 GNN 并讨论设计空间。
<font color="#ff0000">作者与可核实贡献：</font> 原文署名共 4 位作者，均隶属 Google Research（2021 年发表时单位，原文未标注等贡献或随机排序脚注）：Benjamin Sanchez-Lengeling、Emily Reif、Adam Pearce、Alexander B. Wiltschko。依据文末 *Author Contributions* 声明：全部作者均参与正文撰写；Adam Pearce 与 Emily Reif 负责构建交互式图表并制定视觉规范；Benjamin Sanchez-Lengeling 与 Emily Reif 负责部分初始图示草图；Alexander B. Wiltschko 提供编辑与写作指导。此外，作者团队此前在分子气味预测领域的工作（Sanchez-Lengeling 等 2019、2020 年关于 Leffingwell Odor Dataset 与图神经网络归因评测的研究）直接构成了本文实证交互任务与归因讨论的一手来源。

## 2.Abstract
<font color="#ff0000">结构说明：</font> Distill 文章未设立名为 `Abstract` 的独立标题段，而是由标题正下方两句导语（subtitle lead）与作者栏后的开篇两段总览共同承担摘要功能。以下按原文顺序逐句精读这两部分事实摘要，随后提取四要素。
- <font color="#ff0000">导语第 1 句（背景与主旨）：</font> “Neural networks have been adapted to leverage the structure and properties of graphs.” — 点明领域主线：深度学习模型已通过结构适配来直接利用图的拓扑连接与属性特征，而不再局限于规则网格或序列。
- <font color="#ff0000">导语第 2 句（本文目标）：</font> “We explore the components needed for building a graph neural network - and motivate the design choices behind them.” — 交代本文双重任务：既拆解构建 GNN 所需的各个核心组件，也从动机层面解释每项设计决策为何存在。
- <font color="#ff0000">开篇第 1 句（图数据的普遍性）：</font> “Graphs are all around us; real world objects are often defined in terms of their connections to other things.” — 从现象切入，强调现实对象往往依赖彼此间的关系来定义，引出关系建模的必要性。
- <font color="#ff0000">开篇第 2 句（抽象桥梁）：</font> “A set of objects, and the connections between them, are naturally expressed as a graph.” — 将“对象集合 + 连接关系”正式映射到图这一数据结构，与上一句形成从现象到形式抽象的递进。
- <font color="#ff0000">开篇第 3 句（领域历史）：</font> “Researchers have developed neural networks that operate on graph data (called graph neural networks, or GNNs) for over a decade [2].” — 引入核心术语 GNN 并追溯至 Scarselli 等（2009），说明图神经网络并非全新概念，而是已有十余年演进脉络。
- <font color="#ff0000">开篇第 4–5 句（近期进展与应用证据）：</font> “Recent developments have increased their capabilities and expressive power. We are starting to see practical applications in areas such as antibacterial discovery [3], physics simulations [4], fake news detection [5], traffic prediction [6] and recommendation systems [7].” — 以五类代表性落地领域（抗生素发现、物理模拟、假新闻检测、交通预测与推荐系统）佐证近年 GNN 能力与表达力提升所带来的实际价值；此处为引用既有文献的成果汇总，并非本文新验证的实验结果。
- <font color="#ff0000">总览第 1–2 句（全篇结构与第一部分）：</font> “This article explores and explains modern graph neural networks. We divide this work into four parts. First, we look at what kind of data is most naturally phrased as a graph, and some common examples.” — 明确全文四大主干的第一环：识别哪些数据适合建模为图，涵盖规则数据（图像、文本）与真实异质图（分子、社交网络、引文网络等）。
- <font color="#ff0000">总览第 3 句（第二部分）：</font> “Second, we explore what makes graphs different from other types of data, and some of the specialized choices we have to make when using graphs.” — 对应图任务分类与机器学习建模障碍（稀疏性、变长邻域、节点置换不变性与邻接表张量表示）。
- <font color="#ff0000">总览第 4–5 句（第三部分）：</font> “Third, we build a modern GNN, walking through each of the parts of the model, starting with historic modeling innovations in the field. We move gradually from a bare-bones implementation to a state-of-the-art GNN model.” — 揭示本文核心教学路径：沿“图独立最简层 → 跨属性池化 → 节点消息传递（GCN）→ 边表示联合更新（MPNN / Weave）→ 全局主节点（Graph Nets）”逐级叠加组件，还原现代架构的演化逻辑。
- <font color="#ff0000">总览第 6 句（第四部分与交互直觉）：</font> “Fourth and finally, we provide a GNN playground where you can play around with a real-word task and dataset to build a stronger intuition of how each component of a GNN model contributes to the predictions it makes.” — 说明本文附带浏览器端实时运行的 GNN playground（基于 Leffingwell 分子气味数据集的刺激性气味二分类任务），用来直观检验不同组件对预测与性能的贡献。（注：原文此处存在拼写笔误 `real-word`，实指 `real-world`。）

| 要素 | 核心内容与证据边界 |
|---|---|
| 问题 | 现实世界大量对象由不规则连接关系定义，无法直接套用常规面向矩形网格（图像）或固定序列（文本）的深度学习输入与操作；同时，现代 GNN 的组件繁多，初学者难以理解稀疏表示、置换不变性、消息传递、边更新与全局表示各自解决什么瓶颈。 |
| 方法 | 本文不提出新架构或新理论，而是整合 Gilmer 等（2017）的 MPNN 框架与 Battaglia 等（2018）的 Graph Nets 图示体系，自底向上组装 GNN 模块：从无拓扑交互的图独立 MLP 层起步，依次引入池化预测、1-跳邻域消息传递、节点-边双向/交织更新与全局主节点条件化，并辅以浏览器端 TensorFlow.js 交互沙盒和 10 个进阶专题（`Into the Weeds`）。 |
| 结果 | 在 Leffingwell 分子气味数据集（`pungent` 二分类，指标 `test AUC (pungent)`）的架构设计空间探索中，本文以实证散点图与箱线图展示了参数量、嵌入维度、层数（1–4）、聚合函数（`max`/`mean`/`sum`）及 8 种消息传递组合对测试集 AUC 的影响：更多图属性参与通信平均表现更高，而参数量、维度与层数呈现均值上升但存在低复杂度高分反例与 4 层下界下降的现象。 |
| 意义 | 作者主张这种“组件级渐进构建 + 交互实证”路径能帮助读者建立对图结构数据、关系归纳偏置与 GNN 设计权衡的直觉；同时该经验规律仅来源于单一小分子二分类数据集，能否迁移到大规模社交网或引文网仍受限于任务与图构造方式（作者在设计经验小节亦明确提示答案依赖数据与特征化）。 |

## 3.Conclusion
<font color="#ff0000">替代结论适配说明：</font> 原文未设名为 `Conclusion` 的章节，而以正文末尾的 `Final thoughts` 作为收束总结节。按结构适配规则，本节直接对 `Final thoughts` 进行逐句精读，并核对其与前文摘要及实证证据的一致性。
- <font color="#ff0000">第 1 句（数据特性重申）：</font> “Graphs are a powerful and rich structured data type that have strengths and challenges that are very different from those of images and text.” — 呼应全篇开端与第二部分，强调图数据兼具高表达力与独特挑战（变长邻域、稀疏性、置换对称性），区别于规则网格图像与一维序列文本。
- <font color="#ff0000">第 2 句（方法演进回顾）：</font> “In this article, we have outlined some of the milestones that researchers have come up with in building neural network based models that process graphs.” — 概括本文第三部分及 `Into the Weeds` 的核心工作：串联了从最简独立层、GCN、MPNN、Weave、Graph Nets 到 GAT、子图逼近、图采样、可解释性与图生成等代表性里程碑。该主张与正文覆盖范围一致。
- <font color="#ff0000">第 3 句（设计选择与实证直觉）：</font> “We have walked through some of the important design choices that must be made when using these architectures, and hopefully the GNN playground can give an intuition on what the empirical results of these design choices are.” — 准确界定了实证部分的证据强度：作者明确将 `GNN playground` 定位为提供“经验直觉（intuition）”的交互演示，而非放之四海皆准的通用超参定论。
- <font color="#ff0000">第 4 句（领域展望）：</font> “The success of GNNs in recent years creates a great opportunity for a wide range of new problems, and we are excited to see what the field will bring.” — 对领域应用前景作出乐观展望，属于作者观点性收尾，未新增超越摘要的定量承诺。
<font color="#ff0000">摘要与结论核对及局限缺失说明：</font> 与事实摘要相比，`Final thoughts` 没有夸大或新增未经检验的定量主张，整体语调克制。不过，该收尾段仅有一段四句，并未在结论位置集中总结本文或 GNN 方法自身的系统性局限（如过平滑/信息稀释、1-WL 表达力上限、大规模图采样偏差、构图特征化敏感性以及本文经验评测仅覆盖单一小分子二分类数据集等）；这些限制在正文 `Some empirical GNN design lessons` 与 `Into the Weeds` 各小节中零散提及，需要在后续精读与通篇总结中显式汇总。
<font color="#ff0000">生活比喻与边界说明：</font> 可以将现代 GNN 的演进类比为“社区情报网络的信息汇总机制”。最简 GNN 如同社区里每户居民（节点）和每条街道（边）各自关起门写自己的档案（独立 MLP），互相不打听，只在最后投票前临时把邻居意见收拢一次（预测期池化）；引入消息传递（GCN / MPNN）后，每轮开会每户都会听取直接相邻住户与相连街道的汇报，经过三轮（3 层）就能把三条街外的情况逐级传进来；再加入全局表示（Graph Nets 的主节点）就像设立了全社区共享的广播站，任何两户相距极远的居民不必靠十几轮口耳相传，只要通过广播站就能在单轮内交换全局态势。该类比的适用边界在于：真实 GNN 的所有汇总（如求和、均值、最大值）必须满足与汇报先后顺序无关（置换不变性），且轮数过多时邻居信息反复平均会导致各户意见趋同失真（信息稀释），这不同于人类交流中可选择性记忆特定源头的语义理解。

# Second Time

## 1.Introduction and Graph Definition
<font color="#ff0000">本节职责与结构定位：</font> 原文开篇未设正式节标题（位于作者栏之后、`Graphs and where to find them` 之前），承担常规论文的引言与基础概念定义功能，用来确立“图是什么”以及“为何需要专门面向图的神经网络”，并为全篇四部分路线定调。
<font color="#ff0000">论证链与背景展开：</font> 作者首先在标题下方以逐层信息汇聚示意图展示了 GNN 的核心直觉：节点在 `Layer 0` 到 `Layer 3` 的逐层计算中不断融合周边邻域的信息（见 [Fig1 精读](#fig1)）。紧接开篇指出，现实世界中的对象常由它们与其他对象的连接关系所定义，因此“对象集合 + 连接关系”天然构成图（graph）。操作图数据的图神经网络（GNNs）已由学界研究了十余年（追溯至 Scarselli 等 [2]），而近年的架构突破显著提升了 GNN 的表达力与实用性，已在抗菌药物发现 [3]、物理仿真 [4]、假新闻检测 [5]、交通预测 [6] 和推荐系统 [7] 等领域展现应用潜力。同时，作者声明本文与同期 Distill 文章 *Understanding Convolutions on Graphs* [1] 构成姊妹篇：前者从图像卷积视角推广图卷积，本文则以组件拆解、设计动机与交互沙盒为主线。
<font color="#ff0000">图的形式化组成与属性层次：</font> 为避免抽象空谈，作者将图定义为表示一组实体（nodes / vertices）及其之间关系（edges / links）的数据结构，并划分出三类可存储标量或向量嵌入信息的图属性（见 [Fig2 精读](#fig2) 与 [Fig3 精读](#fig3)）：
- <font color="#ff0000">顶点/节点属性</font> $V$：描述单个实体的特征，例如节点身份（node identity）或邻居数量；
- <font color="#ff0000">边/连接属性与方向</font> $E$：描述关系本身的特征，例如边身份、边权重或化学键类型；
- <font color="#ff0000">全局/主节点属性</font> $U$：描述整张图的上下文特征，例如节点总数或最长路径。
<font color="#ff0000">边的方向性约定：</font> 图进一步按边是否具方向性分为有向图与无向图（见 [Fig4 精读](#fig4)）。在有向边中，边 $e$ 具有源节点 $v_{src}$ 与目标节点 $v_{dst}$，信息沿 $v_{src} \to v_{dst}$ 单向流动；在无向边中，不存在源与目标之分，信息双向流动。作者给出关键等价关系：单条无向边在信息流意义上等价于两条反向的有向边（一条自 $v_{src}$ 指向 $v_{dst}$，另一条自 $v_{dst}$ 指向 $v_{src}$）。这一约定使后续统一用有向消息传递处理无向图成为可能。
<font color="#ff0000">证据边界与承上启下：</font> 本节关于应用落地的叙述均为引用文献事实而非本文实证；关于多重图、超图等更复杂图属性的讨论被明确推迟至 `Into the Weeds` 的 `Other types of graphs` 小节。本节确立的 $V, E, U$ 三元属性骨架将贯穿全文全部架构设计，下一节随即通过具体数据实例将这一抽象具象化。

## 2.Graphs and Where to Find Them
<font color="#ff0000">本节职责与结构定位：</font> 对应原文 `Graphs and where to find them`（含 `Images as graphs`、`Text as graphs` 与 `Graph-valued data in the wild` 三小节），旨在将抽象的图定义落到具体数据形态上：先以读者熟悉的规则数据（图像、文本）建立“网格/序列只是图的特例”的直觉，再过渡到邻域大小可变、难以用其他数据结构表达的真实异质图，揭示真实图数据集在规模和度数上的巨大跨度。
<font color="#ff0000">规则数据的图视角（图像与文本）：</font>
- <font color="#ff0000">图像作为规则网格图（Images as graphs）：</font> 图像常规上表示为矩形多通道数组（例如 $244 \times 244 \times 3$ 浮点数），但也可等价看作规则结构图：每个像素是一个节点，节点属性为 3 维 RGB 向量，每个非边界像素固定通过边与周围 8 个相邻像素相连。作者以一个 $5 \times 5$ 笑脸图像（25 个像素）为例，展示同一数据在“像素网格—$n_{nodes} \times n_{nodes}$ 邻接矩阵—图结构”三种视图间的等价转换（见 [Fig5 精读](#fig5)）。由于所有像素按网格规则相连，图像的邻接矩阵呈现出高度规律的带状结构（banded structure）。
- <font color="#ff0000">文本作为有向链式图（Text as graphs）：</font> 将字符、词或 token 数字化为索引序列后，每个元素成为一个节点，并通过有向边连向紧随其后的下一个节点，形成一条简单有向链（见 [Fig6 精读](#fig6)）。其邻接矩阵仅退化为一条紧贴主对角线的次对角线。原文侧注进一步补充了模型视角差异：这种链式序列表示对应 RNN 处理文本的方式，而 Transformer 等架构可视为将文本视为全连接图，并通过注意力学习任意 token 对之间的关系（后文 `Graph Attention Networks` 小节会展开该联系）。
- <font color="#ff0000">工程适用边界：</font> 作者主动点明，实际应用中通常不会把图像或文本真的按通用图编码——正因为所有图像、所有文本共享高度规则且固定的拓扑，用通用邻接矩阵表达它们是冗余的；将它们视作图的教学价值在于帮助读者理解对称性与结构，为非网格异质图打基础。
<font color="#ff0000">真实世界异质图数据（Graph-valued data in the wild）：</font> 脱离规则网格后，真实图的核心特征是每个节点的邻居数目可变（variable neighborhood size），难以用固定尺寸数组表达：
- <font color="#ff0000">分子作为图（Molecules as graphs）：</font> 分子由三维空间中的原子与电子组成；当一对原子保持稳定距离时形成共价键（单键、双键等键长各异）。将原子抽象为节点、共价键抽象为边是一种经典表示（引用 Duvenaud 等 [8]）。原文给出香茅醛（Citronellal）与咖啡因（Caffeine）两个分子的三维模型、邻接矩阵与图表示对照（见 [Fig7 精读](#fig7) 与 [Fig8 精读](#fig8)）。讲解者补充：这一抽象忽略了三维连续空间坐标与立体构象细节（如键角、手性），需在边特征或专用聚合算子中额外补回。
- <font color="#ff0000">社交网络作为图（Social networks as graphs）：</font> 以个体为节点、人际互动为边，用于研究人群、机构与组织的集体行为模式。与图像和文本不同，不同社交网络不存在统一固定的邻接矩阵形态。原文展示莎士比亚戏剧《奥赛罗》（Othello）人物互动图与空手道俱乐部成员互动图（见 [Fig9 精读](#fig9) 与 [Fig10 精读](#fig10)）。
- <font color="#ff0000">引文网络与其他图示例（Citation networks & Other examples）：</font> 学术引文网络中每篇论文为节点、引用关系为有向边，节点可附加论文摘要的词嵌入特征（引用 Word2Vec [9]、BERT [10]、GloVe [11]）。其他典型应用包括：计算机视觉中将场景检测出的物体作为节点、物体间关系作为边；以及将机器学习计算图、程序代码 [12] 和数学方程 [13] 抽象为数据流图（dataflow graph），以变量为节点、以输入输出变量间的运算为边。
<font color="#ff0000">真实图尺度与度数异质性：</font> 本节末尾以真实图数据集统计表（引用 KONECT [14]，见 [Table1 精读](#table1)）直观展示跨越多个数量级的结构差异：既有 `qm9`（$134\text{k}$ 张小分子图、单图最多 9 节点、平均度 2、最大度 5），也有单张巨型图如 `Cora`（$23,166$ 节点、$91,500$ 边、最大度 379）乃至 `Wikipedia links, English`（$12\text{M}$ 节点、$378\text{M}$ 边、平均度 $62.24$、最大度达 $1\text{M}$）。作者同时注明表内具体数值依赖特征化决策（featurization decisions）。这些统计直接引出两项后续问题：图上要解决哪些任务，以及如何用神经网络表示如此稀疏且变长的数据。

## 3.What Types of Problems Have Graph Structured Data?
<font color="#ff0000">本节职责与结构定位：</font> 对应原文 `What types of problems have graph structured data?`，将图上的监督预测问题系统归纳为图级、节点级与边级三类，并与读者熟悉的图像和文本任务建立类比，阐明“单一模型家族（GNN）可统一求解三类不同粒度预测任务”的设计目标。原文侧注亦标明范围边界：除预测任务外，图生成（generating graphs）与图预测可解释性（explaining predictions）同样是活跃方向，将在 `Into the Weeds` 中专门讨论。
<font color="#ff0000">三类图预测任务的机制与实例：</font>
- <font color="#ff0000">图级任务（Graph-level task）：</font> 目标是对整张图输出单个属性预测，例如预测分子的气味感知、判断是否与致病受体结合，或判断分子图是否包含两个环结构（见 [Fig11 精读](#fig11)）。它直接类比图像领域的 MNIST / CIFAR 整图分类，以及文本领域的整句情感分析。
- <font color="#ff0000">节点级任务（Node-level task）：</font> 目标是预测图中每个节点的身份或角色。作者以经典的 Zachary 空手道俱乐部（[15]）为例：该单图社交网络记录了俱乐部因教练 Mr. Hi 与管理者 John H（注：原文正文写作 John H，而对应图 `Fig12` 标签与图例写作 John A）产生矛盾分裂前成员在课外的社交往来；节点为成员、边为课外互动，任务是预测分裂后每位成员效忠哪一方（见 [Fig12 精读](#fig12)）。作者指出在此例中节点到两位核心人物的图距离与标签高度相关，且该数据集也可用于无监督学习。此类任务对应图像领域的语义分割（逐像素分类）与文本领域的词性标注（逐词标注名词、动词、副词等）。
- <font color="#ff0000">边级任务（Edge-level task）：</font> 目标是预测边的存在性或边上的属性/关系标签。作者以图像场景理解为例：在先将原始图像分割为 5 个实体节点（两位选手 Johnny 与 Daniel、裁判 referee、观众 audience 与垫子 mat）之后，边级分类预测实体间的语义关系（如 `fighting`、`watching`、`standing on`，见 [Fig13 精读](#fig13)）。若任务旨在从无先验连接的实体集合中发现稀疏关系图，可将初始图设为全连接图（所有节点对均连边），随后依据模型预测的边值剪枝（prune）掉冗余边得到稀疏图（见 [Fig14 精读](#fig14)）。
<font color="#ff0000">承上启下：</font> 本节明确了 GNN 需适配的三种输出粒度（整图、逐节点、逐边）。然而在构建能够同时应对三类任务的模型之前，必须先解决图数据如何无歧义、低开销地送入神经网络这一前置瓶颈，进入下一章讨论。

## 4.The Challenges of Using Graphs in Machine Learning
<font color="#ff0000">本节职责与结构定位：</font> 对应原文 `The challenges of using graphs in machine learning`，剖析为什么常规面向矩形或网格数组的深度学习模型无法直接处理图，重点解剖邻接矩阵的两大固有缺陷，并提出面向深度学习的稀疏邻接表与向量张量表示方案。
<font color="#ff0000">图的四类信息与核心瓶颈：</font> 一张图最多包含四类预测所需信息：节点特征、边特征、全局上下文与连接性（connectivity）。前三类相对直接：以节点为例，只需为每个节点分配索引 $i$，将 $node_i$ 的特征存入节点特征矩阵 $N$ 即可；尽管不同图具有可变样本行数，它们无需特殊技巧即可逐行处理。真正的难题在于第四类——<font color="#ff0000">连接性表示</font>。
<font color="#ff0000">邻接矩阵的两大缺陷：</font> 最直观的可张量化选择是邻接矩阵，但它存在两项严重短板：
- <font color="#ff0000">极度稀疏导致空间与计算低效：</font> 结合 [Table1 精读](#table1)，真实图的节点数可达数百万级且节点度数高度可变，导致 $n_{nodes} \times n_{nodes}$ 的邻接矩阵几乎全为零，存储和遍历零元素代价高昂。
- <font color="#ff0000">缺乏置换不变性（not permutation invariant）：</font> 同一张图的连接关系可因节点编号顺序不同而对应多种截然不同的邻接矩阵，普通深度神经网络无法保证对同一图的不同矩阵排列给出相同输出。作者先用《奥赛罗》互动图展示两张外观迥异却等价的邻接矩阵（见 [Fig15 精读](#fig15)），再用 4 节点小图（A、B、C、D）穷举出全部 $4! = 24$ 种等价邻接矩阵（见 [Fig16 精读](#fig16)），说明对于 Othello 等大图而言，排列组合数量彻底不可承受。原文侧注补充：如何直接学习置换不变算子也是近年研究热点（引用 Gumbel-Sinkhorn Networks [16] 与 Janossy Pooling [17]）。
<font color="#ff0000">稀疏邻接表与张量规格：</font> 为克服邻接矩阵的平方级存储瓶颈，作者引入稀疏矩阵的高效表示——<font color="#ff0000">邻接表（adjacency list）</font>：将连接节点 $n_i$ 与 $n_j$ 的第 $k$ 条边 $e_k$ 记录在邻接表的第 $k$ 项二元组 $(i, j)$ 中。由于真实图边数远小于邻接矩阵元素总数 $n_{nodes}^2$，该表示避免了在不连通节点对上的计算与存储；原文侧注以大 $O$ 记号进一步阐明：存储与计算开销从 $O(n_{nodes}^2)$ 降至 $O(n_{edges})$。作者用一张包含 8 个节点、7 条边和 1 个全局值的具体小图演示了节点数组、边数组、邻接表与全局标量的完整张量映射（见 [Fig17 精读](#fig17)），并明确指出工程推广：示意图为直观起见对每个属性使用标量，即节点张量尺寸为 $[n_{nodes}]$，而实际深度学习模型对每个节点、边和全局上下文都使用特征向量，因此节点张量尺寸为 $[n_{nodes}, node_{dim}]$，边与全局属性依此类推。
<font color="#ff0000">严谨性核对（讲解者补充）：</font> 下一章开头作者称图描述现已处于“置换不变的矩阵格式”，需加以精确限定：邻接表（存索引对 $(i, j)$）解决了 $O(n_{nodes}^2)$ 稀疏存储问题，但其数值条目仍随节点重排而变化；真正使整个模型满足置换不变性（图级输出不变）或置换等变性（节点/边输出随输入同步重排）的，是后续 GNN 层中在所有节点/边上参数共享的逐元素映射以及与顺序无关的聚合池化算子，而非邻接表数据结构本身。

## <font color="#ff0000">5.Graph Neural Networks</font>
<font color="#ff0000">本节职责与核心定义：</font> 对应原文全篇核心方法章 `Graph Neural Networks`（涵盖 5 个递进小节），实现从“最简独立层”到“现代完整 Graph Nets 层”的组件级搭建。作者首先给出 GNN 的正式定义：<font color="#ff0000">GNN 是作用于图全部属性（节点、边、全局上下文）且保持图对称性（置换不变性）的可优化变换</font>。实现上融合 Gilmer 等（2017）的“消息传递神经网络（MPNN）”框架 [18] 与 Battaglia 等（2018）的 Graph Nets 架构图示 [19]，严格遵循“图入、图出（graph-in, graph-out）”范式——输入携带节点、边与全局信息的图，经多层 GNN 逐步变换各属性嵌入，而<font color="#ff0000">不改变输入图的拓扑连接（邻接表与向量数量保持不变）</font>。
<font color="#ff0000">一、最简 GNN：图独立层（The simplest GNN）：</font> 在将标量替换为特征向量后（原文侧注提醒实践中使用向量嵌入），最简 GNN 暂不利用图的连接拓扑，仅在每一层中为三类图属性分别配备独立的多层感知机（MLP，或任意可微模型）作为更新函数 $f_{V_n}$、$f_{E_n}$ 与 $f_{U_n}$（见 [Fig18 精读](#fig18)）。具体而言：每个节点向量经共享参数的 $f_{V_n}$ 得到新节点嵌入，每条边向量经 $f_{E_n}$ 得到新边嵌入，全局向量经 $f_{U_n}$ 得到新全局嵌入。原文侧注指出，由于单个“GNN layer”内部常含多个子操作或子层（类似 ResNet block），亦可称之为 GNN block。多层堆叠后，输出图与输入图拥有完全相同的邻接表与实体数量，仅嵌入内容被更新。
<font color="#ff0000">二、通过池化做出预测（GNN Predictions by Pooling Information）：</font> 以二分类为例（可直接推广至多分类广义线性模型或回归，且分类器 $c$ 可替换为任意可微模型），作者区分两种信息完备情形：
- <font color="#ff0000">同属性直接预测：</font> 若待预测目标（如节点二分类）所在的属性已有特征嵌入，只需对每个节点嵌入直接施加线性分类器（图中记为 $c_{V_{Ln}}$）即可输出节点预测（见 [Fig19 精读](#fig19)）。
- <font color="#ff0000">跨属性池化路由（Pooling）：</font> 现实中特征往往与预测目标位于不同属性上（原文侧注举例：在匿名社交网络中不保留用户节点特征，仅凭互动边数据预测节点阵营，如空手道俱乐部仅凭会面次数判别忠于 Mr. Hi 或 John H）。为此引入两步<font color="#ff0000">池化操作</font> $\rho$：第 1 步，针对每个目标实体，收集（gather）全部相关源实体的嵌入并拼接为矩阵；第 2 步，对收集到的矩阵执行聚合（aggregate），默认采用求和（原文侧注引导至 `Comparing aggregation operations` 深入讨论）。原文文本将“边到节点”池化写作 $p_{E_n \to V_n}$（而架构图统一用希腊字母 $\rho_{E_n \to V_n}$）。由此派生三类典型跨属性预测路由：
  1. <font color="#ff0000">仅有边特征预测节点：</font> 汇聚目标节点的邻接边嵌入（[Fig20 精读](#fig20)），经 $\rho_{E_n \to V_n}$ 路由至节点后再由 $c_{V_n}$ 分类（[Fig21 精读](#fig21)）；
  2. <font color="#ff0000">仅有节点特征预测边：</font> 如视觉场景图中由识别出的实体节点预测关系边（原文侧注），经 $\rho_{V_n \to E_n}$ 汇总端点信息至边后再由 $c_{E_n}$ 分类（[Fig22 精读](#fig22)）；
  3. <font color="#ff0000">仅有节点特征预测全局属性：</font> 如依据原子特征与连接性预测分子毒性或玫瑰气味（原文侧注），经 $\rho_{V_n \to U_n}$ 汇总全图所有节点嵌入后再由 $c_{U_n}$ 预测，机制类似 CNN 的全局平均池化（Global Average Pooling），边到全局同理（[Fig23 精读](#fig23)）。
最终将多层 GNN 模块与末端分类层串联即构成端到端 GNN 预测流水线（见 [Fig24 精读](#fig24)）。作者随即点出该最简公式的关键局限：在所有 GNN 层内部完全没有使用图拓扑，每个节点、边与全局向量都是独立变换的，拓扑连接仅在最终预测池化一步才被用到。
<font color="#ff0000">三、在图内部传递消息（Passing messages between parts of the graph）：</font> 为使每一层学到的嵌入都感知图拓扑，作者将池化移入 GNN 层内部，引入 Gilmer 等 [18] 的<font color="#ff0000">消息传递（message passing）</font>机制，由三步构成（见 [Fig25 精读](#fig25)）：
1. 对图中每个节点，利用聚集函数 $g$ 收集（gather）其全部相邻节点的嵌入（即消息）；
2. 通过聚合函数（如求和）将所有消息合并；
3. 将汇总后的消息送入可学习更新函数（通常为神经网络 $f$）完成变换并写回新图。
原文侧注补充了基于 Deep Sets [20] 的等价顺序：也可先 1) 收集消息、再 3) 独立变换每条消息、最后 2) 聚合，同样严格保持置换不变性。作者将消息传递与标准图像卷积对比：两者本质上都是聚合邻居信息以更新中心元素，区别仅在于图像像素拥有固定数量邻居，而图节点的邻居数可变。多层堆叠消息传递层可扩展感受野：经过 3 层后，单个节点即可融合距离其 3 跳以内节点的特征。在节点通道内部加入 1-跳邻居池化 $\rho_{V_n \to V_n}$ 后，图独立层即升级为图卷积层（GCN 架构示意，见 [Fig26 精读](#fig26)）。
<font color="#ff0000">四、学习边表示与节点-边协同更新（Learning edge representations）：</font> 类似节点间传递消息，层内也可在节点与边之间双向传递信息，而不必等到末层预测再路由。此时面临一项维度对齐问题：节点嵌入与边嵌入的向量维度或形状未必一致，无法直接相加。作者给出两种标准组合方式：（1）学习从边空间到节点空间（以及反向）的线性映射后再融合；（2）直接将双方嵌入拼接（concatenate）后送入更新函数。更进一步，层内“先更新节点还是先更新边”构成开放设计空间：在典型消息传递层（Message Passing Layer，[Fig27 精读](#fig27)）中，先由 $\rho_{V_n \to E_n}$ 结合边及其相连端点“准备”消息并更新边，再由 $\rho_{E_n \to V_n}$ 将消息传回节点；此外还有“先节点后边（Node Then Edge）”、“先边后节点（Edge Then Node）”，以及 Kearnes 等 [21] 提出的交织式更新（Weave Layer）：同步计算四路映射——节点到节点（线性）、边到边（线性）、节点到边（边层）、边到节点（节点层）——再合并为新的节点与边表示（见 [Fig28 精读](#fig28)）。
<font color="#ff0000">五、引入全局表示（Adding global representations）：</font> 上述局部消息传递网络存在一项结构性短板：若网络深度为 $k$ 层，单个节点的信息最多传播 $k$ 跳，相距较远的节点或子图难以高效通信。若通过添加连接所有节点对的“虚拟边（virtual edges）”[18] 实现全连接通信，虽在小分子图上可行，但在大图上计算与显存开销迅速爆炸（$O(n_{nodes}^2)$）。为此，作者引入图的全局表示 $U$（亦称主节点 master node [19, 18] 或上下文向量 context vector）：$U$ 与全图所有节点和边均相连，充当跨远距实体交换信息的桥梁，同时累积整图级别的综合表示（即完整 Graph Nets Layer，见核心重点图 [Fig29 精读](#fig29)）。在所有属性均具备学习嵌入的视图下，更新任一属性时均可将其余相关属性作为条件输入：以节点更新为例，可将节点自身嵌入、邻接节点嵌入、邻接边嵌入与全局嵌入送入条件化算子 $\text{cond}(x \mid z)$（支持直接拼接、线性映射后相加，或采用 Dumoulin 等 [22] 的特征级调制层 FiLM，后者可视作一种特征级注意力机制），再经 $f_{V_n}$ 输出更新后的节点嵌入（见 [Fig30 精读](#fig30)）。
<font color="#ff0000">实验章边界与图表跳转说明：</font> 原文在 `Adding global representations` 之后进入实证交互实验章 `GNN playground`（含子节 `Some empirical GNN design lessons`），在 Leffingwell 分子气味数据集上以二分类任务 `pungent` 探索深度、嵌入维度、聚合函数与消息传递方式四类超参的测试集 AUC 表现。按本次阅读范围要求，本笔记跳过该实验章的剩余非图表实验文字，不单设剩余阅读章节，但已将该章全部 6 张图表完整纳入 `## 7.Figure & Table` 进行六步精读：[Fig31 精读](#fig31)、[Fig32 精读](#fig32)、[Fig33 精读](#fig33)、[Fig34 精读](#fig34)、[Fig35 精读](#fig35)、[Fig36 精读](#fig36)。跳过独立实验正文后，直接按原文顺序继续精读后续非实验核心理论与拓展章 `Into the Weeds`。

## <font color="#ff0000">6.Into the Weeds</font>
<font color="#ff0000">本节职责与结构定位：</font> 对应原文实验章之后的 10 个核心进阶专题（总标题 `Into the Weeds`），补充回答了支撑现代 GNN 理论理解与工程落地的关键问题：从广义图结构、大图采样批处理、关系归纳偏置、聚合表达力边界、子图函数逼近与对偶图视角，到<font color="#ff0000">矩阵乘法与图游走的显式数学推导（Eq1–Eq4）</font>、图注意力机制（Eq5）与 Transformer 统一关系、图可解释性归因以及图生成模型。本节同时覆盖全篇全部 5 条独立数学关系的六步详推。
<font color="#ff0000">一、其他类型的图（Other types of graphs）：</font> 现实图远不止单边无层次的简单向量属性图，而消息传递框架的灵活性在于只需为新增图属性定义传递与更新规则即可扩展：
- <font color="#ff0000">多重图（multigraphs [32]）：</font> 一对节点之间可存在多种类型的边（例如社交网中的熟人、朋友、家人，含无向或有向边），GNN 可为每种边类型设置独立的消息传递步骤；
- <font color="#ff0000">嵌套图 / 超节点图（nested graphs / hypernode graphs [33]）：</font> 单个节点本身代表一张子图，适合层次结构建模。原文举例分子反应网络 [34, 35]——每个节点是一个分子图，边表示两分子间的化学反应转化；训练时可配备分子级与反应网络级两个 GNN 交替更新；
- <font color="#ff0000">超图（hypergraphs [36]）：</font> 单条超边（hyper-edge）可同时连接两个以上节点，例如先识别社区再为同一社区所有节点赋予一条共享超边。
原文结合双重示意图直观对比多重图与三层层次超节点图（见 [Fig37 精读](#fig37)），并指出如何设计训练多属性图 GNN 仍是开放研究方向（引用 HyperGCN [37] 与层次消息传递 GNN [38]）。
<font color="#ff0000">二、图采样与批处理（Sampling Graphs and Batching in GNNs）：</font> 深度学习常规依赖固定批量大小（batch size）的随机小批量（mini-batch）计算梯度，但图数据的节点数与邻接边数高度可变，无法直接切出定长 batch。核心思路是采样子图以保留原图的关键性质，但这高度依赖领域语境（引用 Little Ball of Fur [39]）：在引文网络中采样子图合理，而在分子图中截断子图却会变成另一种截然不同的小分子。作者介绍典型邻域采样方法（见 [Fig38 精读](#fig38)）：先均匀随机抽取初始节点集（node-set），再扩展其 $k$-跳邻居与连边 [40]，每个邻域视为独立子图成批训练，同时<font color="#ff0000">必须对损失函数加掩码（mask）仅计算初始 node-set 的损失</font>，因为外围邻居节点的邻域是不完整的。更高效的变体包括：先单抽一个节点并扩展至 $k$-跳再从扩展集合中抽取其余节点，按节点/边/子图上限终止；或在语境允许时通过随机子采样、随机游走或 Metropolis 算法 [41] 构造固定规模邻域。当大图无法装入内存时，图采样尤为关键，直接催生了 Cluster-GCN [42] 与 GraphSAINT [43] 等可扩展架构与训练策略。
<font color="#ff0000">三、归纳偏置（Inductive biases）：</font> 将数据的对称性与规律显式编码进模型结构，往往能带来更优预测精度、更短训练时间、更少参数量与更强泛化。作者横向对比三类模态的归纳偏置：图像因平移不变性（狗在左上或右下仍是狗）采用卷积；文本因词序关键而使用 RNN 顺序处理，又因远距否定词（如 `not`）改变句意而需 BERT、GPT-3 等 Transformer 的全局注意力；图数据核心在于节点、边、全局之间的交互，因此需要 Battaglia 等 [19] 提出的<font color="#ff0000">关系归纳偏置（relational inductive bias）</font>——显式保留实体间邻接关系并保持置换不变性，具体落地为对变长集合执行与输入顺序无关的变换。
<font color="#ff0000">四、比较聚合操作（Comparing aggregation operations）：</font> 邻域池化要求运算平滑可微、对输入顺序不变且支持变长邻居数（引用 GIN [44]）。理想聚合应满足“相似输入产生相似输出，反之亦然”。三种基础置换不变操作（求和 sum、均值 mean、最大值 max；方差等统计量亦可行）各有取舍，不存在全局最优解：
- <font color="#ff0000">均值（mean）：</font> 适合节点度数差异极大或需要局部邻域特征归一化视图的场景；
- <font color="#ff0000">最大值（max）：</font> 适合突出局部邻域中单个最显著特征的场景；
- <font color="#ff0000">求和（sum）：</font> 在两者间取得平衡，保留局部特征分布与邻域规模的快照，但因未归一化也易放大异常值；实践中 `sum` 最常用。
作者用简洁数值反例展示没有哪种单一简单池化能区分所有图对（见 [Fig39 精读](#fig39)），并指出聚合设计属于集合机器学习交叉前沿 [45]，举出两类进阶方向：一是 Principal Neighborhood Aggregation（PNA [27]），通过拼接多种聚合算子并乘以依赖节点连接度的缩放函数来增强判别力；二是领域专用聚合算子，如针对分子三维立体异构的“四面体手性（Tetrahedral Chirality）”聚合算子 [46]。
<font color="#ff0000">五、GCN 作为子图函数逼近器（GCN as subgraph function approximators）：</font> 另一种等价视角是将使用 1-跳邻居查找的 $k$ 层 GCN（及 MPNN）理解为在长度为 $k$ 的局部子图嵌入上运行的神经网络（引用 N-Gram Graph [47] 与 GIN [44]，见 [Fig40 精读](#fig40)）。聚焦单一节点或单条边时，经 $k$ 层消息传递后的表示拥有以该实体为中心、半径至多 $k$ 跳的有限视野，本质上即一个 $k$-子图表示。由于可能子图的数量随规模组合爆炸，预先显式枚举所有 $k$-子图往往不可行，而 GCN 在前向传播中动态构建并压缩这些子图表示，避开了组合枚举瓶颈。
<font color="#ff0000">六、边与图的对偶（Edges and the Graph Dual）：</font> 表面上节点预测与边预测分属两类任务，但在图论结构上常可相互归约：图 $G$ 上的边级预测问题可以等价改写为 $G$ 的对偶图（$G$'s dual）上的节点级预测问题。构造对偶图的方法是将原图的节点转为边、原图的边转为节点。原图与其对偶图承载完全相同的信息，只是表达视角不同（作者类比时域与傅里叶频域转换，有时某一表示下问题更易求解）。因此在 $G$ 上做边分类可视为在 $G$ 的对偶图上做图卷积（等价于在 $G$ 上学习边表示），这一思想已被发展为 Dual-Primal Graph Convolutional Networks [48]。
<font color="#ff0000">七、图卷积作为矩阵乘法及矩阵乘法作为图游走（Graph convolutions as matrix multiplications, and matrix multiplications as walks on a graph）：</font> 本小节给出全篇最核心的代数实现与理论桥梁，包含 4 条独立数学公式（`Eq1`–`Eq4`），以下逐一执行六步严谨推导。
- <font color="#ff0000">Eq1（无编号公式第 1 项 — 矩阵乘法形式的基础消息传递定义式）：</font>
$$
B = AX
$$
  1. <font color="#ff0000">定位与目的：</font> 位于 `Into the Weeds` 的矩阵乘法与图游走小节第 1 段，用于回答“图卷积和求和消息传递在实践中如何用线性代数实现”。
  2. <font color="#ff0000">直觉与变量设定：</font> 直觉上，用邻接矩阵左乘节点特征矩阵相当于让每个节点一次性把所有相连邻居的特征向量按维相加。其中 $A$ 为形状 $n_{nodes} \times n_{nodes}$ 的输入邻接矩阵（常量拓扑输入，此处假设为二值邻接矩阵），$X$ 为形状 $n_{nodes} \times node_{dim}$ 的节点特征矩阵（输入特征或前一层隐表示），输出 $B$ 同样为形状 $n_{nodes} \times node_{dim}$ 的聚合后节点特征矩阵。此式不含可学习参数，仅实现单步聚合。
  3. <font color="#ff0000">定义依据与结构说明：</font> 本式为矩阵乘法定义式（非待证定理），其左乘结构由行指标对齐目标节点、列指标对齐特征维决定；严格等价于将 `Eq2` 推广到所有行 $i$ 与所有特征列 $j$。
  4. <font color="#ff0000">维度、边界与隐藏假设：</font> 乘法要求 $A$ 的列数与 $X$ 的行数均为 $n_{nodes}$；隐含假设图节点顺序在 $A$ 与 $X$ 中完全一致。此外，若 $A$ 不含自环（对角元全 0），则 $B$ 仅聚合严格邻居而不包含节点自身旧特征；若需保留自身特征，通常需对 $A$ 加单位阵（原文未显式写出自环项，属隐藏细节）。
  5. <font color="#ff0000">模型用途：</font> 作者明确指出 $B = AX$ 仅完成邻居特征池化（pooling），未对特征做可学习变换；在训练与推理中，只需在矩阵乘之前或之后对 $X$ 施加可微变换（如 MLP）即可构成完整的图卷积层。
  6. <font color="#ff0000">证据边界：</font> 该定义严格成立，但直接按稠密矩阵执行 $AX$ 会产生 $O(n_{nodes}^2 \cdot node_{dim})$ 浮点开销，因此在稀疏图实际实现中作者随即用 `Eq2` 说明应转向基于索引收集的邻接表实现。
- <font color="#ff0000">Eq2（无编号公式第 2 项 — 单元素内积展开与邻域求和等价推导）：</font> 原文 PDF 与离线 HTML 记为（注：原文将点乘符号误排为 `\dot X`，导致 PDF 中一个小圆点落在 $X$ 上方；下文保留原文完整表达式并按行向量与列向量内积还原推导）：
$$
<A_{row_i} \dot X_{column_j}> = A_{i,1}X_{1,j} + A_{i,2}X_{2,j} + \dots + A_{i,n}X_{n,j} = \sum_{A_{i,k}>0} X_{k,j}
$$
  1. <font color="#ff0000">定位与目的：</font> 紧接 `Eq1`，用于证明矩阵乘积 $B = AX$ 的任意元素 $B_{ij}$ 精确等价于“收集 $node_i$ 所有邻居在第 $j$ 维的特征并求和”。
  2. <font color="#ff0000">直觉与符号解释：</font> 取邻接矩阵第 $i$ 行 $A_{row_i}$（指示哪些节点与 $node_i$ 相连，形状 $1 \times n_{nodes}$）和特征矩阵第 $j$ 列 $X_{column_j}$（所有节点在第 $j$ 维上的取值，形状 $n_{nodes} \times 1$）做内积，相当于用 $A$ 的二值条目作为开关筛选邻居特征。局部求和上限 $n$ 即 $n_{nodes}$，局部索引 $k$ 遍历节点编号，第 $k$ 项系数 $A_{i,k}$ 表示 $node_i$ 与 $node_k$ 间是否存在边，$X_{k,j}$ 为 $node_k$ 的第 $j$ 维特征。
  3. <font color="#ff0000">逐步严谨推导：</font>
     - 起点：由 `Eq1`（$B = AX$）及标准矩阵乘法定义，结果矩阵第 $i$ 行第 $j$ 列元素 $B_{ij}$ 等于 $A$ 的第 $i$ 行向量 $A_{row_i}$ 与 $X$ 的第 $j$ 列向量 $X_{column_j}$ 的内积，展开为逐项乘积之和：$A_{i,1}X_{1,j} + A_{i,2}X_{2,j} + \dots + A_{i,n}X_{n,j}$（精确等式，对任意实矩阵成立）；
     - 代入二值邻接假设：原文明确条件“$A_{i,k}$ 为二值条目（binary entries），仅当 $node_i$ 与 $node_k$ 之间存在边时非零”，即 $A_{i,k} \in \{0, 1\}$；
     - 零项消除与系数化简：所有满足 $A_{i,k} = 0$ 的乘积项 $A_{i,k}X_{k,j} = 0$ 全部消去；所有满足 $A_{i,k} > 0$ 的项必有 $A_{i,k} = 1$，因此 $A_{i,k}X_{k,j} = 1 \cdot X_{k,j} = X_{k,j}$；
     - 归并得到精确等式：$B_{ij} = \sum_{A_{i,k} > 0} X_{k,j}$。
  4. <font color="#ff0000">维度、条件与原文缺口核查：</font> 等式两边均为标量，适用于全部 $i \in \{1, \dots, n_{nodes}\}$ 与 $j \in \{1, \dots, node_{dim}\}$。<font color="#ff0000">关键隐含条件：</font> 最后一步把 $A_{i,k}X_{k,j}$ 写成 $\sum_{A_{i,k}>0} X_{k,j}$ 严格依赖 $A_{i,k}$ 为严格 0/1 二值矩阵；若图边带有一般正实权重（$A_{i,k} \neq 1$），则该式应为 $\sum_{A_{i,k}>0} A_{i,k}X_{k,j}$ 而非无权求和！另外在有向图中，$A_{i,k} = 1$ 究竟代表边 $node_i \to node_k$ 还是 $node_k \to node_i$ 决定消息沿出边还是入边聚集，原文此处按无向对称语境叙述而未区分方向转置。同时记录两处原文印刷细节：`\dot X` 实为内积分隔符号笔误，正文紧随其后的 `dimension j”` 多出半个右引号。
  5. <font color="#ff0000">工程用途（为何转向邻接表）：</font> 由末项 $\sum_{A_{i,k}>0} X_{k,j}$ 直接可见，当 $A$ 高度稀疏时无需对所有 $A_{i,j} = 0$ 的项做无用乘加；只要框架提供按索引收集（index gather）正条目的算子，即可在邻接表上以 $O(n_{edges})$ 代价完成同等功能，而且这一免矩阵乘方案同时解放了聚合算子，不再局限于求和（可自由切换 `mean`、`max` 等）。
  6. <font color="#ff0000">结论与边界：</font> 本推导在二值无权图下完全严谨，直观打通了“稀疏图邻域消息传递”与“稠密线性代数矩阵乘”两种等价视角。
- <font color="#ff0000">Eq3（无编号公式第 3 项 — 邻接矩阵平方计数长度为 2 的游走）：</font> 原文 PDF 与离线 HTML 记为（注：原文末项因漏写下划线 `A{n,j}` 导致 PDF 渲染成 $A_{i,n} A n, j$，此处按标准下标复原为 $A_{i,n}A_{n,j}$ 并标注该排版笔误）：
$$
A^2_{ij} = \langle A_{row_i}, A_{column_j} \rangle = A_{i,1}A_{1,j} + A_{i,2}A_{2,j} + \dots + A_{i,n}A_{n,j}
$$
  1. <font color="#ff0000">定位与目的：</font> 位于矩阵乘法小节第 3 段，用于说明重复执行邻接矩阵乘法（取幂次 $A^K$）如何等价于在图上沿边多步游走（traversing / walks on a graph），从而解释堆叠多层消息传递扩大感受野的代数本质。
  2. <font color="#ff0000">直觉与符号解释：</font> $A^2 = A \cdot A$ 形状仍为 $n_{nodes} \times n_{nodes}$，其第 $(i, j)$ 项 $A^2_{ij}$ 计数从 $node_i$ 出发经过恰好 2 条边抵达 $node_j$ 的全部游走数量。$A_{row_i}$ 表示 $node_i$ 的全部一步可达邻接关系，$A_{column_j}$ 表示能够一步抵达 $node_j$ 的全部前驱邻接关系（原文解释首项时将大写 $A_{i,1}A_{1,j}$ 局部写作小写 $a_{i,1}a_{1,j}$，实指同一标量乘积）。
  3. <font color="#ff0000">逐步严谨推导：</font>
     - 起点：由矩阵乘法定义，$A^2 = A A$ 的第 $(i, j)$ 元素为 $A$ 的第 $i$ 行与第 $j$ 列的内积，即 $A^2_{ij} = \langle A_{row_i}, A_{column_j} \rangle = A_{i,1}A_{1,j} + A_{i,2}A_{2,j} + \dots + A_{i,n}A_{n,j}$（精确等式）；
     - 分析首项与通项：在二值邻接矩阵 $A_{i,k} \in \{0, 1\}$ 条件下，首项 $a_{i,1}a_{1,j} = A_{i,1}A_{1,j}$ 为正（且严格等于 1）当且仅当同时满足 $A_{i,1} = 1$（存在连接 $node_i$ 到 $node_1$ 的边）与 $A_{1,j} = 1$（存在连接 $node_1$ 到 $node_j$ 的边），亦即这两条边拼接出一条经由 $node_1$ 从 $node_i$ 到 $node_j$ 的长度为 2 的游走；否则该乘积为 0；
     - 推广至全部中间节点：同理，对所有中间节点 $node_1, \dots, node_n$，每出现一个满足“$node_i \to node_k \to node_j$”的中间枢纽就向总和贡献 1；
     - 归并求和：因此总和 $A^2_{ij}$ 精确等于从 $node_i$ 到 $node_j$ 的所有长度为 2 的游走总数。
  4. <font color="#ff0000">维度、边界与严谨限定：</font> 维度为 $n_{nodes} \times n_{nodes}$ 矩阵中的标量元素。需明确两项边界：（1）若为无向无自环图，当 $i = j$ 时 $A^2_{ii}$ 等于 $node_i$ 的度数（每条邻接边都贡献一条“出去再立即原路返回”的长度 2 游走），这说明计数对象是允许重复经过顶点与边的<font color="#ff0000">游走（walk）</font>，而非原文紧随其后口语化表述的“path（简单路径）”，讲解者需在此严格区分图论术语；（2）同样依赖 $A$ 为 0/1 二值矩阵（非 0/1 加权矩阵给出的是游走边权乘积之和而非纯计数）。
  5. <font color="#ff0000">模型作用：</font> 当在无非线性简化的情形下连续执行两次邻域聚合 $A(AX) = A^2 X$ 时，节点 $node_j$ 的特征传递到 $node_i$ 的权重正好等于两者间长度 2 游走的条数 $A^2_{ij}$，直接揭示了多层消息传递中多跳路径汇流与高连通节点权重放大的机制。
  6. <font color="#ff0000">证据边界：</font> 本式为标准代数图论精确结论（原文引用 [49, 50, 51]），严格对应无非线性与无归一化时的线性传播骨架；实际 GNN 引入非线性激活与度归一化后会改变各游走的权重分配，但拓扑可达支持集仍由 $A^k$ 的非零项界定。
- <font color="#ff0000">Eq4（无编号公式第 4 项 — 高阶幂次递推与</font> $k$<font color="#ff0000">-步游走推广）：</font> 原文 PDF 与离线 HTML 记为（注：HTML MathJax 写作 `A^3 = A \matrix A^2`，PDF 渲染为 $A^3 = A A^2$，进而推广至 $A^k$）：
$$
A^3 = A A^2
$$
  1. <font color="#ff0000">定位与目的：</font> 紧接 `Eq3`，用于将长度 2 游走计数归纳递推到长度 3 及任意长度 $k$（即 $A^k$），完成“$k$ 层消息传递对应图上 $k$-步游走”的完整论证。
  2. <font color="#ff0000">直觉与符号解释：</font> 一条从 $node_i$ 到 $node_j$ 长度为 3 的游走，可以唯一拆解为“先从 $node_i$ 走 1 步到某个中间邻居（由 $A$ 记录），再从该中间节点走 2 步抵达 $node_j$（由 $A^2$ 记录）”。符号 $A^3$、$A^2$、$A^k$ 均为 $n_{nodes} \times n_{nodes}$ 矩阵。
  3. <font color="#ff0000">逐步补推（基于原文递推关系与标准矩阵乘法归纳法）：</font>
     - 起点：以 `Eq3` 为归纳基础（$A^2$ 的每个元素计数长度 2 游走）与矩阵幂次定义 $A^3 = A A^2$；
     - 展开单个元素（补推依据：标准矩阵乘法定义）：将 $A^3$ 的第 $(i, j)$ 项展开为 $A$ 的第 $i$ 行与 $A^2$ 的第 $j$ 列的内积，即 $A_{i,1}A^2_{1,j} + A_{i,2}A^2_{2,j} + \dots + A_{i,n}A^2_{n,j}$；
     - 组合意义验证：在二值图 $A_{i,k} \in \{0, 1\}$ 下，第 $k$ 项 $A_{i,k}A^2_{k,j}$ 仅当 $node_i$ 与 $node_k$ 间有边时非零，且此时取值等于从 $node_k$ 到 $node_j$ 的长度 2 游走条数 $A^2_{k,j}$；把所有一步可达邻居对应的长度 2 游走条数相加，恰好无重无漏地计数了所有从 $node_i$ 到 $node_j$ 长度为 3 的游走；
     - 归纳至一般 $A^k$：对任意正整数步数，重复左乘 $A$ 得到 $A^k = A A^{k-1}$，同理可知 $A^k$ 的第 $(i, j)$ 项精确计数从 $node_i$ 到 $node_j$ 长度为 $k$ 的全部游走条数。
  4. <font color="#ff0000">维度、边界与条件核查：</font> 矩阵乘法结合律保证 $A A^2 = A^2 A = A^3$，即先拆第一步或先拆最后一步计数等价。同样依赖 0/1 二值邻接假设，且计数对象严格为可重复访问节点的游走（walks）。
  5. <font color="#ff0000">模型意义与局限联系：</font> 该递推从代数层面同时解释了两件事：正向看，堆叠 $k$ 层 1-跳 GNN 等价于聚合半径至多 $k$ 跳内的全部游走信息；反向看，随着 $k$ 增大，高阶幂次 $A^k$ 在连通非二分图上快速向主特征向量方向收敛，这也为 `GNN playground` 中观察到的“4 层模型下界下降、信息稀释（过平滑）”提供了线性代数直觉线索（注：此处过平滑联系为讲解者基于 `Eq4` 与原文第 4 层讨论的补充分析，原文未做谱收敛证明）。
  6. <font color="#ff0000">证据边界：</font> 原文仅写出 $A^3 = A A^2$ 并以“and so on to $A^k$”一笔带过，上述单元素归纳展开为依据标准矩阵乘法与 `Eq3` 完成的严格补推。
<font color="#ff0000">八、图注意力网络（Graph Attention Networks）：</font> 除均等求和外，还可对 1-跳邻居执行<font color="#ff0000">加权求和（weighted sum）</font>，核心难点在于以置换不变方式分配边权（引用 Transformer [52]、GAT [53] 与 Set Transformers [54]）。以下对文中显式定义的成对打分函数执行六步解析：
- <font color="#ff0000">Eq5（无编号函数定义第 1 项 — 节点对置换不变注意力打分函数）：</font>
$$
f(node_i, node_j)
$$
  1. <font color="#ff0000">定位与目的：</font> 位于 `Into the Weeds` 的 `Graph Attention Networks` 小节第 1 段，用于取代各向同性的等权求和，让中心节点按任务相关性自适应区分不同邻居的重要程度（对应架构图见 [Fig41 精读](#fig41)）。
  2. <font color="#ff0000">直觉与定义域：</font> $f(node_i, node_j)$ 是一个标量打分函数，输入一对节点（中心节点 $node_i$ 与相邻节点 $node_j$ 的嵌入向量），输出一个实数交互得分，衡量邻居 $node_j$ 相对于中心节点 $node_i$ 的相关度。作者同时指出，常见实现是先用线性映射把节点变换为 query 与 key 向量，再以两者内积作为打分函数以增强表达力。
  3. <font color="#ff0000">置换不变性依据与后续归一化流程：</font> 为什么该函数能保持置换不变性？因为打分严格只依赖成对节点的特征，与节点在邻接表或特征矩阵中的排列下标无关；随后在中心节点的所有邻接边上对成对得分做归一化（原文举例 `softmax`），得到归一化权重（在 `Fig41` 中记作 $w_1, w_2, w_3, w_4$），最后对邻居值向量（Values）执行加权求和。由于乘法与加法对邻居枚举顺序对称，整套注意力聚合严格满足置换不变性。
  4. <font color="#ff0000">条件与原文省略项：</font> 原文仅给出抽象形式 $f(node_i, node_j)$ 及“线性投影为 query/key 后做内积 + softmax 归一化”的常见实现说明，未写出缩放因子（如除以维度平方根）、多头注意力（multi-head）、LeakyReLU 拼接版原始 GAT [53] 参数化细节或权重矩阵维度。此外，是否包含中心节点自身（自环）决定了自身嵌入是否参与 $w_1 \dots w_4$ 竞争（`Fig41` 左侧图示包含中心节点自身与 3 个邻居共 4 路权重）。
  5. <font color="#ff0000">训练/推理用途与 Transformer 统一视角：</font> 训练与推理阶段均动态计算每条边的注意力权重，从而使同一模型能适应任意拓扑与变长邻域。更重要的是，作者引用 Joshi [55] 指出 <font color="#ff0000">Transformer 可直接视为带注意力机制的 GNN</font>：Transformer 把输入元素（如字符/词 token）视作全连接图上的节点，注意力机制实质上在每一对节点间动态生成边嵌入并计算边权；两者的根本区别在于预设的连接先验——GNN 假设稀疏图结构，而 Transformer 对所有节点对全连接建模。
  6. <font color="#ff0000">可解释性边界：</font> 原文提到注意力权重在可解释性上“可用作边相对于任务重要性的度量”；讲解者需按证据边界注明：注意力权重反映的是前向聚合中的加权系数，并非因果重要性的充分证明，需结合下游归因或反事实扰动评测验证。
<font color="#ff0000">九、图可解释性与归因（Graph explanations and attributions）：</font> 在真实场景部署 GNN 时，可解释性关乎建立可信度、模型调试与科学发现。作者指出不同领域关心的图概念截然不同：分子领域关注特定功能子图的有无 [56]，而引文网络可能更关注论文的连接度。原文概括两类代表方法（见 [Fig42 精读](#fig42)）：一是 GNNExplainer [57]，直接把解释问题建模为提取对任务预测最相关的关键子图；二是归因技术（attribution techniques [58]），为图中节点或边赋予排序后的重要性分值，再据此抽取出相关连通子图。此外，作者引用本团队工作 [59] 指出，由于可以合成真实且具挑战性的图基准问题，GNN 非常适合作为严格、可重复的归因方法评测平台。
<font color="#ff0000">十、图生成建模（Generative modelling）：</font> 除判别预测外，图生成模型旨在从学到的分布中采样全新图，或基于给定起点补全图结构（典型应用如面向特定药理性质的新药分子设计）。其核心难点在于建模规模剧烈变化且包含 $N_{nodes}^2$ 个潜在连接条目的图拓扑。作者归纳两类主流路线：
- <font color="#ff0000">基于自编码器的邻接矩阵建模：</font> 将邻接矩阵类比为图像送入自编码器（引用 Variational Graph Auto-Encoders / GraphVAE [60]），将每条边的存在与否视为二分类问题。为规避完整的 $N_{nodes}^2$ 计算项，训练时仅预测已知正边与一部分抽样负边，从而学习连接与非连接模式。
- <font color="#ff0000">序贯离散构建与文法序列：</font> 从空图或初始图出发，迭代执行增删节点与边的离散动作；因离散动作不可微，可借助策略梯度（policy gradient）在自回归模型（如 GraphRNN [61]）或强化学习框架（如分子优化 [62]）下训练。此外，部分工作将图直接编码为带文法约束的序列进行建模（如 100% 合法的分子字符串 SELFIES [63] 与领域无关的 GraphGen [64]）。
<font color="#ff0000">结论回指与算法节说明：</font> 原文在 `Generative modelling` 之后即以 `Final thoughts` 收束全篇；该节已在 `# First Time` 的 `## 3.Conclusion` 中逐句精读，经过上述正文与 5 条数学关系核对后确认，结论对本文覆盖里程碑与实证直觉边界的表述与正文一致。另经逐页核查本地 PDF 与离线 HTML 全文，本文作为交互教学综述，<font color="#ff0000">正文未包含任何 Algorithm 框或实质性伪代码</font>（Pooling 两步与 Message Passing 三步均为正文自然语言分点叙述），因此按规范不设 `Algorithms` 小节，下一步进入正文全部 43 项图表的全量六步精读。

## 7.Figure & Table
本文作为 Distill 交互式教学综述，正文全部 42 张技术示意图/实证图表与 1 张数据集统计表均无原编号。以下按本地 PDF 与离线 HTML 版面顺序统一从 1 补号（共 43 项，包含实验章 `GNN playground` 与 `Some empirical GNN design lessons` 中的全部 6 张图表 `Fig31`–`Fig36`），按原序逐项执行六步精读。其中 [Fig29 精读](#fig29) 被选为全篇最核心架构图并标红，它完整收束了全篇从图独立层到引入全局主节点的 Graph Nets 统一演进主线。
<a id="fig1"></a>
#### Fig1:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于开篇标题与作者信息栏之间，原图注为“Hover over a node in the diagram below to see how it accumulates information from nodes around it through the layers of the network.”。作者用它在读者接触任何公式之前先建立 GNN 逐层汇聚邻域信息的核心直觉。
2. <font color="#ff0000">读法：</font> 横向并列 4 个倾斜平面，从左至右标记为 `Layer 0`、`Layer 1`、`Layer 2` 与 `Layer 3`。每个平面内绘制完全相同的 5 节点 6 边图拓扑，节点圆圈的填充色深度表征当前层节点特征的融合状态；在交互网页版中悬停任意节点可追溯其信息来源轨迹，静态 PDF 呈现默认全局色彩演化状态。
3. <font color="#ff0000">逐面板展开：</font>
   - `Layer 0`：5 个节点呈差异明显的明黄、浅黄、橙黄与深棕黄色，代表未经拓扑交互的初始独立节点特征；
   - `Layer 1`：节点间首次经 1-跳邻居汇总，浅黄色与亮橙色开始向中间棕褐色靠拢，相邻节点色彩差异收窄；
   - `Layer 2`：经两跳信息扩散，各节点色差进一步缩小，大部分节点趋向相近的深橄榄棕色；
   - `Layer 3`：三层迭代后，全图 5 个节点几乎都呈现高度相近的深褐/灰褐色。
4. <font color="#ff0000">趋势与潜在现象：</font> 一方面，从 `Layer 0` 到 `Layer 3` 直观体现了“拓扑结构保持不变、节点嵌入逐层融合更大范围邻居信息”的 graph-in, graph-out 范式；另一方面，静态快照中节点颜色到第 3 层已高度趋同，恰巧预先暴露了深层 GNN 中节点表示因多轮平均/混合而被“稀释”（过平滑）的风险。
5. <font color="#ff0000">正文对应：</font> 与 `## 5.Graph Neural Networks` 中“堆叠 3 层消息传递层使节点感知 3 跳邻居”及 `Fig34` 中 4 层下界下降的现象首尾呼应。
6. <font color="#ff0000">结论与边界：</font> 该图成功建立多层局部感受野扩展直觉，但仅展示节点颜色混合的示意效果，不展示具体聚合公式、边特征或全局特征更新，也不代表具体数据集上的实证精度。
<a id="fig2"></a>
#### Fig2:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于开篇图定义处，原图注为“Three types of attributes we might find in a graph, hover over to highlight each attribute. Other types of graphs and attributes are explored in the Other types of graphs section.”，旨在把抽象图拆解为三类明确的信息载体。
2. <font color="#ff0000">读法：</font> 左侧虚线圆角矩形框内画有一张 5 节点无向图（节点为空心圆、边为细灰线、虚线外框象征整图上下文）；右侧列出三项符号与释义：`V`（Vertex or node attributes，如 node identity、number of neighbors）、`E`（Edge or link attributes and directions，如 edge identity、edge weight）、`U`（Global or master node attributes，如 number of nodes、longest path）。
3. <font color="#ff0000">逐项展开：</font> 静态快照中三类元素均以中性浅灰展示，在网页端悬停右侧任一文字行时左侧对应部位（圆点、连线或虚线外框）会同步高亮，将抽象符号 $V, E, U$ 与几何对象一一绑定。
4. <font color="#ff0000">关键区分：</font> 作者刻意把全局属性 $U$ 放在与 $V, E$ 并列的一级位置，并提前引入“master node”别名，打破“图只有节点和边”的狭隘认知，为后文 Graph Nets 架构埋下伏笔。
5. <font color="#ff0000">正文对应：</font> 直接对应 `## 1.Introduction and Graph Definition` 的图三元属性定义，同时通过图注指明多重图、超图等扩展见 `Fig37`。
6. <font color="#ff0000">结论与边界：</font> 本图界定了全文标准简单图的三类核心属性，不涵盖多类型边或层次化超节点结构。
<a id="fig3"></a>
#### Fig3:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 紧接 `Fig2`，原图注为“Information in the form of scalars or embeddings can be stored at each graph node (left) or edge (right).”，用于把 `Fig2` 的抽象属性具象为计算机可存储的数值向量（嵌入）。
2. <font color="#ff0000">读法：</font> 左侧同一张 5 节点图用三种颜色分别高亮三类载体——底部 1 个节点描粗芥末黄边、右侧 1 条边加粗钢蓝色、整图外框以珊瑚红粗虚线包裹；右侧对应画出三组长度不同的柱状条（正负/大小各异的实数维度）：黄条标注 `Vertex (or node) embedding`、蓝条标注 `Edge (or link) attributes and embedding`、红条标注 `Global (or master node) embedding`。
3. <font color="#ff0000">逐项展开：</font> 视觉上刻意让三组条形图具有不同的柱子数量（节点约 6 格、边约 8 格、全局约 5 格），直观暗示节点、边与全局嵌入可以拥有完全不同的特征维度。
4. <font color="#ff0000">细节核对与微小不一致：</font> 原图注文字仅提及“stored at each graph node (left) or edge (right)”而漏提图上实际已用珊瑚红画出的全局嵌入（且左右位置并非左节点右边的二分版面，而是左图右向量），此处应以图像视觉信息与紧邻正文“each node, edge or the entire graph”为准。
5. <font color="#ff0000">正文对应：</font> 奠定 `## 5` 张量维度 `[n_{nodes}, node_{dim}]` 与 `## 6` 中边/节点维度不等需线性投影或拼接的视觉共识。
6. <font color="#ff0000">结论与边界：</font> 阐明图的三类构件均可承载高维向量嵌入，但不说明初始特征如何人工构造或端到端编码。
<a id="fig4"></a>
#### Fig4:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于开篇图定义末尾，原图注阐述有向边 $e$ 的源节点 $v_{src}$ 与目标节点 $v_{dst}$ 及无向边等价性，旨在界定图上的信息流方向规则。
2. <font color="#ff0000">读法：</font> 并列左右两面板，均包含两个空心灰圆节点与中间连线。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板 `Undirected edge`：两节点以无箭头直线相连，表示无源/目标区分、信息双向对称流动；
   - 右面板 `Directed edge`：两节点以左向右黑色实心箭头相连，明确左端点为源节点 $v_{src}$、右端点为目标节点 $v_{dst}$，信息单向由 $v_{src}$ 流向 $v_{dst}$。
4. <font color="#ff0000">核心等价规律：</font> 结合图注，一条无向边在消息传递语义下完全等价于一条 $v_{src} \to v_{dst}$ 有向边加一条 $v_{dst} \to v_{src}$ 有向边。
5. <font color="#ff0000">正文对应：</font> 对应 `## 2` 边方向性说明，并支撑后续 `Fig6`（有向文本链）与 `Fig37`（含定向边的多重图）的理解。
6. <font color="#ff0000">结论与边界：</font> 清晰区分有向与无向语义，但未涉及自环边（self-loop）或平行多边情形。
<a id="fig5"></a>
#### Fig5:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Graphs and where to find them` / `Images as graphs`，原图注为“Click on an image pixel to toggle its value, and see how the graph representation changes.”，证明规则二维图像与图及邻接矩阵三者完全等价。
2. <font color="#ff0000">读法：</font> 自左向右三面板同步展示同一幅 $5 \times 5$ 二值笑脸图案（像素坐标按列-行编号 `0-0` 至 `4-4` 共 25 像素，其中笑脸眼睛 `1-0, 3-0`、鼻子 `2-2`、嘴巴 `0-3, 4-3, 1-4, 2-4, 3-4` 为深橄榄色，其余浅米色），并高亮演示像素 `2-0` 与 `3-1` 之间的一条对角邻接边。
3. <font color="#ff0000">逐子图展开：</font>
   - `Image Pixels`：$5 \times 5$ 网格，黑色短线连接 `2-0` 与 `3-1`；
   - `Adjacency Matrix`：$25 \times 25$ 稀疏矩阵（行列均按 `0-0` 到 `4-4` 排列），蓝色方格代表存在邻接边，呈现清晰的沿主对角线平行的多条斜带（banded structure），并在 `(2-0, 3-1)` 与 `(3-1, 2-0)` 处以深黑蓝方格高亮对应关系；
   - `Graph`：25 个带像素色彩的圆节点与代表 8-邻域（上下左右及 4 个对角线）的蓝色连线，其中 `2-0` 与 `3-1` 节点及连线加粗高亮（注：PDF 右边缘略微裁切最右一列 `4-0` 至 `4-4` 节点）。
4. <font color="#ff0000">结构观察：</font> 每个非边界像素度数恒为 8，边界非角像素为 5，四角像素为 3；邻接矩阵严格对称（无向连接）且非零元素集中在固定偏置的斜带上，呈现高度规则性。
5. <font color="#ff0000">正文对应：</font> 直接支撑 `## 3`“图像邻接矩阵呈带状、因结构过于规则故实际中不需通用图编码”的论断。
6. <font color="#ff0000">结论与边界：</font> 该图证明网格数据是图的特例，但仅展示 $5 \times 5$ 单通道灰度/二值像素，真实 RGB 图像节点需存 3 维向量且 $244 \times 244$ 图像邻接矩阵规模将达 $59,536 \times 59,536$。
<a id="fig6"></a>
#### Fig6:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Text as graphs`，图注为“Edit the text above to see how the graph representation changes.”，展示一维文本序列如何映射为有向链式图。
2. <font color="#ff0000">读法：</font> 5 个填充深浅不同黄褐色的圆角椭圆节点依次写有英文单词 `Graphs`、`are`、`all`、`around`、`us`，相邻词之间由左向右的蓝色单向箭头连接。
3. <font color="#ff0000">逐项展开：</font> 图中每个词作为一个节点（颜色深浅象征词嵌入/索引差异），仅存在 $i \to i+1$ 的顺序有向边（共 5 节点 4 条有向边），无反向边也无跨词长程边。
4. <font color="#ff0000">结构观察与正文差异核对：</font> 正文说“each word only connects to the prior word, and to the next one”并称其邻接矩阵是一条对角线，而图示绘制的是单向箭头（仅连向下一词，对应单条次对角线；若连向前词与后词则对应上下两条次对角线）。
5. <font color="#ff0000">正文对应：</font> 对应 `## 3` `Text as graphs` 及其侧注：单向链式图对应 RNN 序列视图，而 Transformer 将文本视为全连接图（衔接 `Fig41`）。
6. <font color="#ff0000">结论与边界：</font> 直观说明序列是极度规则的稀疏有向图，但不反映句法依存树或 Transformer 稠密注意力拓扑。
<a id="fig7"></a>
#### Fig7:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Graph-valued data in the wild` 的 `Molecules as graphs`，原图注为“(Left) 3d representation of the Citronellal molecule (Center) Adjacency matrix of the bonds in the molecule (Right) Graph representation of the molecule.”，展示首个非网格真实异质图案例。
2. <font color="#ff0000">读法：</font> 左中右三联视图，展示香茅醛（Citronellal）重原子骨架（共 11 个非氢重原子，编号 `0` 至 `10`）。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：三维球棍模型（青蓝色碳原子、红色氧原子、浅灰氢原子及空间共价键）；
   - 中面板：$11 \times 11$ 对称二值邻接矩阵，蓝色方格代表两重原子间存在共价键，呈稀疏、近链状伴局部支链的非均匀分布；
   - 右面板：11 个空心圆节点与 10 条蓝边组成的树状无环图（无环分子骨架，节点度数在 1 至 3 之间变化）。
4. <font color="#ff0000">结构观察与特征化细节：</font> 对比左图与中/右图可见，氢原子在图表示中被隐式省略（仅保留 10 个碳 + 1 个氧共 11 个重原子），且单键与碳氧双键在二值邻接矩阵中均被画作同色单格（未区分键级与三维键角）。
5. <font color="#ff0000">正文对应：</font> 佐证 `## 3`“分子可抽象为原子节点与共价键边，且节点邻居数可变”的观点，并印证 `Table1` 注脚“数值依赖特征化决策”（是否显式含氢原子）。
6. <font color="#ff0000">结论与边界：</font> 直观建立分子到图的映射，但二值无权骨架图丢失了原子元素种类、键级和三维空间构象，实际建模需存入节点/边特征向量。
<a id="fig8"></a>
#### Fig8:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 紧接 `Fig7`，原图注为“(Left) 3d representation of the Caffeine molecule (Center) Adjacency matrix of the bonds in the molecule (Right) Graph representation of the molecule.”，展示含稠合双环（五元环 + 六元环）的复杂分子图。
2. <font color="#ff0000">读法：</font> 同 `Fig7` 的左中右三联布局，呈现咖啡因（Caffeine）的 14 个非氢重原子（编号 `0` 至 `13`：8 碳、4 氮、2 氧）。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：3D 球棍模型（青蓝碳、深蓝氮、红氧、灰白氢），清晰展示两个稠合杂环与三个甲基支链；
   - 中面板：$14 \times 14$ 对称邻接矩阵，除了主对角附近连接外，在远离主对角位置出现闭合环边块（如 `(0,5)`、`(4,11)`、`(6,8)`、`(8,13)`），彻底打破图像的规则带状结构；
   - 右面板：14 节点图清晰呈现稠合五元环与六元环及外伸支链。
4. <font color="#ff0000">趋势与对比：</font> 与链状无环的 Citronellal（`Fig7`）相比，Caffeine 的环结构导致邻接矩阵出现远距非对角条目，节点度同样在 1 至 3 间不规则变化，凸显分子拓扑的多样性。
5. <font color="#ff0000">正文对应：</font> 支撑 `## 3` 异质真实图论述，并预告 `Fig11`（识别分子图是否含两个环）与 `Fig31`（分子气味预测）任务。
6. <font color="#ff0000">结论与边界：</font> 同样采用去氢重原子骨架与二值无权矩阵，需附加原子/键类型独热编码才能支持化学性质预测。
<a id="fig9"></a>
#### Fig9:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Social networks as graphs`，原图注为“(Left) Image of a scene from the play 'Othello'. (Center) Adjacency matrix of the interaction between characters in the play. (Right) Graph representation of these interactions.”，演示人文/社交网络如何抽象为图。
2. <font color="#ff0000">读法：</font> 左中右三联布局，涵盖剧作《奥赛罗》24 名角色（按字母序排列，从 `Bianca` 到 `Senator.2`）。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：《奥赛罗》剧照，提供真实情境；
   - 中面板：$24 \times 24$ 对称邻接矩阵，蓝格表示两角色存在互动；可见 `Othello`、`Iago`、`Cassio`、`Desdemona`、`Lodovico`、`Montano`、`Roderigo` 对应极密集的蓝行/蓝列，而 `Clown`、`Musician.1`、`Sailor` 等边缘人物仅有极少连边；
   - 右面板：力导向布局互动图，核心主角团聚于稠密中心，次要人物游离在外围（注：PDF 右侧略微裁切最右两个边缘节点）。
4. <font color="#ff0000">结构观察：</font> 相比分子图（最大度仅 3–4），社交网络呈现出显著的度数长尾/枢纽节点（hub）现象，且邻接矩阵完全无规则带状模式。
5. <font color="#ff0000">正文对应：</font> 对应 `## 3` 社交网络建模，并直接作为后文 `Fig15` 演示节点置换不变性难题的同一源图。
6. <font color="#ff0000">结论与边界：</font> 该二值无向矩阵将同场互动简化为有无边，未刻画互动频次、情感极性或对话方向。
<a id="fig10"></a>
#### Fig10:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 紧接 `Fig9`，原图注为“(Left) Image of karate tournament. (Center) Adjacency matrix of the interaction between people in a karate club. (Right) Graph representation of these interactions.”，以图学习经典基准 Zachary 空手道俱乐部说明不同社交网络拓扑迥异。
2. <font color="#ff0000">读法：</font> 左中右三联视图，包含 34 名成员（首行为 `Mr. Hi`，中间为 `student 1` 至 `student 32`，末行为 `John H.`）。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：空手道比赛照片；
   - 中面板：$34 \times 34$ 对称邻接矩阵，明显比 `Fig9` 更稀疏，蓝色方块高度集中在首行/首列（`Mr. Hi`）与末行/末列（`John H.`）以及少量局部簇中；
   - 右面板：34 节点网络呈现以两个高连接度中心为极点的双核社区结构（PDF 右缘略裁切最右 1 节点）。
4. <font color="#ff0000">对比发现：</font> 对比 `Fig9`（高度稠密单核主导）与 `Fig10`（较稀疏双核分化），直观证明正文论断“不同社交网络不存在相同的邻接矩阵结构”。
5. <font color="#ff0000">正文对应：</font> 与 `Table1` 首行 `karate club`（34 节点、78 边、平均度 4.5、最大度 17）及 `Fig12` 节点分类任务直接对应。
6. <font color="#ff0000">结论与边界：</font> 仅展现无权互动拓扑，尚未附带分裂后的阵营标签（阵营标签在 `Fig12` 引入）。
<a id="table1"></a>
#### Table1:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Graphs and where to find them` 末尾，原表注为“Summary statistics on graphs found in the real world. Numbers are dependent on featurization decisions. More useful statistics and graphs can be found in KONECT [14]”。作者用它定量证明真实图数据集在图数量、单图规模和节点度数分布上跨越多个数量级。
2. <font color="#ff0000">读法与表头结构：</font> 共 8 列、4 行数据；右侧 3 列上方有一个合并跨列二级表头 `Edges per node (degree)`，下辖 `min`、`mean`、`max` 三列；左侧 5 列依次为 `Dataset`、`Domain`、`graphs`（数据集内图的数量）、`nodes`（单图节点数）、`edges`（单图边数）。注意 `karate club` 与 `Wikipedia links, English` 两行的 `min` 列刻意留空（原文未填最小值，不代表 0 或继承上一行数值，应按缺失值解读）。
3. <font color="#ff0000">逐行关键数据展开（不复刻原表）：</font>
   - `karate club`（Social network）：1 张图，34 个节点，78 条边；度分布 `min` 空白、`mean` 为 4.5、`max` 为 17；
   - `qm9`（Small molecules）：$134\text{k}$ 张图，单图节点数 $\le 9$，边数 $\le 26$；度分布 `min` 为 1、`mean` 为 2、`max` 为 5；
   - `Cora`（Citation network）：1 张图，$23,166$ 个节点，$91,500$ 条边；度分布 `min` 为 1、`mean` 为 7.8、`max` 为 379；
   - `Wikipedia links, English`（Knowledge graph）：1 张图，$12\text{M}$ 个节点，$378\text{M}$ 条边；度分布 `min` 空白、`mean` 为 62.24、`max` 为 $1\text{M}$。
4. <font color="#ff0000">趋势与核对异常：</font>
   - 尺度鸿沟：既存在“海量极小图”范式（`qm9` 含 13.4 万张 $\le 9$ 节点小图，天然易于常规按图组批），也存在“单张超大图”范式（维基百科千万级节点、3.78 亿边，邻接矩阵元素数达 $1.44 \times 10^{14}$ 而非零占比极低）；
   - 度数偏斜：分子图最大度仅 5，而引文网最大度达 379、维基百科最大度达 $1\text{M}$（比均值 62.24 高出 4 个数量级），说明真实大图中高度枢纽节点极端不均衡；
   - 数值口径核查：对于无向 34 节点 78 边图，`karate club` 精确平均度为 $2 \times 78 / 34 \approx 4.59$（表中截断记为 4.5）；`Cora` 此处列出 $23,166$ 节点系 KONECT 完整版 Cora，而非图学习论文中常用的 2,708 节点 Planetoid 子集；`qm9` 节点数 $\le 9$ 是去氢重原子计数，而边数 $\le 26$ 实为有向边计数（9 节点小分子无向共价键远少于 26 条，反向双边或含氢计数会导致差异），印证了表注所言“数值依赖特征化决策”。
5. <font color="#ff0000">正文对应：</font> 直接支撑 `## 5` 关于“邻接矩阵极度稀疏、空间低效”与 `## 7` 关于“超大图无法装入内存必须做图采样”的论证。
6. <font color="#ff0000">结论与边界：</font> 本表成功建立了图数据极端异质性的定量认知，但未给出节点/边特征维度与任务标签统计，且各数据集统计口径随特征化定义浮动。
<a id="fig11"></a>
#### Fig11:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `What types of problems have graph structured data?` / `Graph-level task`（原文无独立 figcaption，仅在两面板下方有标签），直观展示图级分类任务的输入输出形态。
2. <font color="#ff0000">读法：</font> 左右双面板对照，左下方标 `Input: graphs`，右下方标 `Output: labels for each graph, (e.g., "does the graph contain two rings?")`（注：本地 PDF 右缘把 `rings?")` 略微裁切为 `ring`，经核对离线 HTML 原文确认完整文本为 `"does the graph contain two rings?"`）。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板 `Input: graphs`：呈现 4 张彼此独立的无标注分子骨架图（左上 1 环、右上 2 个稠合环、左下 2 个分离环、右下 1 环）；
   - 右面板 `Output`：对每张图分别套上彩色圆角标签框——含两个环的右上图与左下图套橙红框（正类），仅含一个环的左上图与右下图套灰蓝框（负类）。
4. <font color="#ff0000">结构观察：</font> 图级任务的特点在于，尽管 4 张输入图的节点数、环拓扑（稠合 vs 分离）和连接方式各不相同，模型必须对整张图输出单个全局标量类别标签。
5. <font color="#ff0000">正文对应：</font> 对应 `## 4` 图级任务类比（如 MNIST/CIFAR 图像分类、情感分析）及后文 `Fig23` 全局池化预测、`Fig31` 分子气味分类。
6. <font color="#ff0000">结论与边界：</font> 明确定义了“多图输入 → 单图一标签”的映射格式，未涉及多标签或连续值图回归任务。
<a id="fig12"></a>
#### Fig12:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Node-level task`，原图注为“On the left we have the initial conditions of the problem, on the right we have a possible solution, where each node has been classified based on the alliance. The dataset can be used in other graph problems like unsupervised learning.”，以空手道俱乐部演示节点级分类。
2. <font color="#ff0000">读法：</font> 左右双面板中间以右箭头连接，左标注 `Input: graph with unlabled nodes`（注：原文图内存在拼写笔误 `unlabled`），右标注 `Output: graph node labels`，左下角图例以浅灰蓝代表 `Allegiance to John A`、以红色代表 `Allegiance to Mr. Hi`。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：34 个白色空心无标注节点与 78 条无向灰边构成的拓扑图；
   - 右面板：拓扑完全不变，但全部节点被涂成两色，左半簇以 `John A` 为中心呈灰蓝色，右半簇以 `Mr. Hi` 为中心呈红色，仅中部少数跨社区连接节点落在边界。
4. <font color="#ff0000">观察与文本核对：</font> 视觉上两阵营在图空间中高度聚类，直接印证正文“节点到两位核心的距离与标签高度相关”。同时核对发现原文内部命名不统一：正文称管理员为 `John H`，而本图节点标示与图例均写作 `John A`（历史上 Zachary 1977 原论文中为 John A.）。
5. <font color="#ff0000">正文对应：</font> 对应 `## 4` 节点级任务（类比图像分割、词性标注）与 `## 6` 侧注中“无节点特征仅靠互动边预测阵营”的池化场景。
6. <font color="#ff0000">结论与边界：</font> 清楚区分图拓扑保持不变与节点标签赋值，但仅展示单图转导/分类结果示意，未展示半监督训练中已知标签节点的划分比例。
<a id="fig13"></a>
#### Fig13:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Edge-level task`，原图注为“In (b), above, the original image (a) has been segmented into five entities: each of the fighters, the referee, the audience and the mat. (C) shows the relationships between these entities.”，说明现实图像如何转化为带语义关系边的场景图。
2. <font color="#ff0000">读法：</font> 上下两层共含 3 个子面板：上左 `(a)` 为空手道打斗原图、上右 `(b)` 为彩色语义分割掩码图、下方 `(c)` 为提取出的实体关系图（注：图注中将 `(c)` 大写为 `(C)`）。
3. <font color="#ff0000">逐子图展开：</font>
   - `(a)` 原始视频帧：两名空手道选手在红垫上对打，右侧有裁判，背景为观众席；
   - `(b)` 五实体分割图：分别以青蓝（左侧选手 Johnny）、黄（右侧飞踢选手 Daniel）、绿（裁判 referee）、深紫（观众 audience）和红（垫子 mat）分割出 5 个对象；
   - `(c)` 实体关系图：5 个分割剪影以带方向箭头相连并标注语义边标签——`Johnny` 与 `Daniel` 互指 `fighting`，`Johnny` 和 `Daniel` 分别指向 `mat` 标注 `standing on`，`referee` 指向两选手标注 `watching`，`audience` 指向两选手标注 `watching`。
4. <font color="#ff0000">结构观察：</font> 本例清晰展示关系边兼具方向性（如 `audience -> Daniel` 为 `watching`，反向则不成立）与多分类语义属性，且实体对之间并非两两都有有意义的交互（如 `mat` 与 `audience` 无边）。
5. <font color="#ff0000">正文对应：</font> 为紧随其后的 `Fig14`（抽象全连接图剪枝为稀疏场景图）提供具体视觉来源，并呼应 `## 6` 侧注“由节点预测边”。
6. <font color="#ff0000">结论与边界：</font> 展示了视觉场景图构建的目标形态，前提是上游目标检测/实例分割已完成且实体集合已固定。
<a id="fig14"></a>
#### Fig14:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 紧接 `Fig13`，原图注为“On the left we have an initial graph built from the previous visual scene. On the right is a possible edge-labeling of this graph when some connections were pruned based on the model's output.”，将视觉关系抽取形式化为“完全图输入 → 边分类与剪枝”。
2. <font color="#ff0000">读法：</font> 左右双面板以右箭头相连：左标 `Input: fully connected graph, unlabeled edges`，右标 `Output: labels for edges`。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：将 `Fig13` 的 5 个实体抽象为 5 个黑色圆点，所有 $\binom{5}{2} = 10$ 对节点之间全部连上细灰无标注边（完全图）；
   - 右面板：模型预测后剪去无实质关系的边（如左下与右下、右上与左下间部分边消失或淡化），保留下来的 7 条有效关系边以蓝/红/灰三色区分关系类别并标注 `fighting`、`watching`（3 条红边）与 `standing on`（2 条蓝边）。
4. <font color="#ff0000">关键建模洞察：</font> 揭示边级任务的实用策略——当不知道哪些实体之间存在连接时，先构造全连接候选图，再把“边存在检测 + 关系分类”转化为统一的边级预测与剪枝。
5. <font color="#ff0000">正文对应：</font> 对应 `## 4` `Edge-level task` 的剪枝思路，并与 `Fig22`（利用节点嵌入池化至边进行边预测）直接衔接。
6. <font color="#ff0000">结论与边界：</font> 全连接初始化仅适用于实体数极少的图（如 5 个场景物体）；对数万节点大图构造完全图会产生 $O(n_{nodes}^2)$ 边而不可行，需配合候选采样或负采样。
<a id="fig15"></a>
#### Fig15:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `The challenges of using graphs in machine learning`，原图注为“Two adjacency matrices representing the same graph.”，用于直观揭露邻接矩阵不具置换不变性。
2. <font color="#ff0000">读法：</font> 左右并列两张 $24 \times 24$ 蓝色二值热力矩阵，均表示 `Fig9` 的《奥赛罗》人物互动图，区别仅在于行列角色的排序顺序不同。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：角色按打乱的任意顺序排列（从 `Gentleman.2`、`Sailor`、`Gratiano` 起至 `Cassio` 止），蓝色方块呈高度分散的斑块状；
   - 右面板：角色按字母顺序排列（从 `Bianca`、`Brabantio`、`Cassio` 起至 `Senator.2` 止，同 `Fig9` 中面板），蓝色条带集中在中部和右下角块状区域。
4. <font color="#ff0000">视觉与算法冲击：</font> 两张矩阵的像素级视觉图案大相径庭，若直接当作 $24 \times 24$ 图像送入普通 CNN 或 MLP，网络会将它们视作完全不同的输入并输出不一致的结果，尽管它们描述的是数学上同构的同一张图。
5. <font color="#ff0000">正文对应：</font> 支撑 `## 5` 关于“同一连通性对应多种等价邻接矩阵、常规网络缺乏置换不变性”的核心论点。
6. <font color="#ff0000">结论与边界：</font> 展示置换敏感性，但仅给出 24 节点图众多排列中的 2 种；排列规模的组合爆炸由下一图 `Fig16` 穷举揭示。
<a id="fig16"></a>
#### Fig16:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 紧接 `Fig15`（在 PDF 中跨页排布：上方 4 节点图与下方 24 矩阵网格在 HTML 中属同一交互 `<figure>`），原图注为“All of these adjacency matrices represent the same graph. Click on an edge to remove it on a 'virtual edge' to add it and the matrices will update accordingly.”（注：图注中 `on a 'virtual edge'` 疑似 `or a 'virtual edge'` 笔误），旨在直观展示等价邻接矩阵数量的阶乘爆炸。
2. <font color="#ff0000">读法：</font> 上部展示含 4 个节点 `A`、`B`、`C`、`D` 的无向图（包含 4 条蓝边：`A-B`、`B-C`、`C-D`、`A-D`，构成一个 4-环）；下部以 3 行 × 8 列排布全部 $4! = 24$ 个 $4 \times 4$ 邻接矩阵，每个矩阵主对角线上标有该排列对应的节点顺序（如 `A,B,C,D` 到 `D,C,B,A`），蓝格表示有边、白格表示无边。
3. <font color="#ff0000">逐面板展开：</font>
   - 4 节点图面板：展示最小规模的环状 4 节点拓扑，网页端可点击边实时增删；
   - 24 矩阵网格：完整穷举 `A,B,C,D` 的全部 24 种全排列对应的对称 $4 \times 4$ 矩阵，可见虽然部分排列（如顺时针旋转或翻转对称的 `A,B,C,D` 与 `B,C,D,A`）会产生相同矩阵图案，但整体仍产生多种截然不同的非零块排布（例如蓝格位置在对角两侧与边角间剧烈切换）。
4. <font color="#ff0000">组合尺度含义：</font> 仅 4 个节点就对应 24 种节点排序；按阶乘增长，24 节点的 Othello 图对应 $24! \approx 6.2 \times 10^{23}$ 种排列，靠数据增强穷举排列来训练普通神经网络彻底不可行。
5. <font color="#ff0000">正文对应：</font> 佐证 `## 5` 关于“必须从架构与算子层面内建置换不变性，而不能依赖固定排序的邻接矩阵”的动机。
6. <font color="#ff0000">结论与边界：</font> 严谨呈现置换等价类的直观规模；对于具高度自同构对称性的图（如本例 4-环有 8 个自同构），24 种排列实际折叠为 $24 / 8 = 3$ 种不同矩阵外观，但对一般非对称大图绝大多数排列都会产生不同矩阵。
<a id="fig17"></a>
#### Fig17:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `The challenges of using graphs in machine learning` 末尾，原图注为“Hover and click on the edges, nodes, and global graph marker to view and change attribute representations. On one side we have a small graph and on the other the information of the graph in a tensor representation.”（PDF 右缘略裁切图注末句，经离线 HTML 补全核实），用于把邻接表与张量表示具体化为可读数值数组。
2. <font color="#ff0000">读法：</font> 左右双面板对照，左为图可视化，右为四段数组文本：`Nodes`、`Edges`、`Adjacency List`、`Global`。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板：红色虚线圆形边界代表全局属性（取标量 `0`），内部有 8 个黄褐色/亮黄色节点（对应 0 或 1 标量特征）与 7 条深蓝/浅蓝边（对应 1 或 2 标量特征）；
   - 右面板张量数据：`Nodes` 为长度 8 的数组 `[0, 1, 1, 0, 0, 1, 1, 1]`；`Edges` 为长度 7 的数组 `[2, 1, 1, 1, 2, 1, 1]`；`Adjacency List` 为 7 个二元组 `[[1, 0], [2, 0], [4, 3], [6, 2], [7, 3], [7, 4], [7, 5]]`（第 $k$ 项与 `Edges` 第 $k$ 项一一对齐）；`Global` 为单个标量 `0`。
4. <font color="#ff0000">数据核对与结构观察：</font> 这张 8 节点图实际上包含两个连通分量（节点 `{0, 1, 2, 6}` 与节点 `{3, 4, 5, 7}` 各自连通但互不相连），说明邻接表天然支持非连通图！若改用稠密邻接矩阵需存 $8 \times 8 = 64$ 个条目（其中仅 14 个有向非零项），而邻接表仅存 7 对索引，直观兑现了 $O(n_{edges})$ 相对 $O(n_{nodes}^2)$ 的存储优势。
5. <font color="#ff0000">正文对应：</font> 紧接其后正文明确指出本图仅用标量示意（节点张量 `[n_{nodes}]`），实际 GNN 使用向量嵌入（`[n_{nodes}, node_{dim}]`），作为下一章 `Fig18` 的直接输入规格。
6. <font color="#ff0000">结论与边界：</font> 清晰展示了稀疏图张量存储格式，但该静态快照未体现多图拼接成 batch 时所需的图归属索引数组（batch index）。
<a id="fig18"></a>
#### Fig18:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Graph Neural Networks` / `The simplest GNN`，原图注为“A single layer of a simple GNN. A graph is the input, and each component (V,E,U) gets updated by a MLP to produce a new graph. Each function subscript indicates a separate function for a different graph attribute at the n-th layer of a GNN model.”，确立全篇后续所有 GNN 架构图的视觉语法基线。
2. <font color="#ff0000">读法：</font> 自左向右流式架构图：最左为输入图 `Layer N (graph in)`（亮黄节点、浅蓝边），大括号拆解出三条水平并行通道 $U_n$（全局）、$V_n$（节点）与 $E_n$（边）；中部灰色竖框标 `Graph Independent Layer`，三条虚线通道各自穿过独立的更新函数 $f_{U_n}$、$f_{V_n}$、$f_{E_n}$（底部图例标 `update function` $f =$ 浅灰 MLP 图标）；右侧输出更新后的 $U_{n+1}$、$V_{n+1}$、$E_{n+1}$，合拢成深色描边的 `Layer N+1 (graph out)`。
3. <font color="#ff0000">逐通道数据流核查：</font>
   - 全局通道：$U_n \xrightarrow{f_{U_n}} U_{n+1}$，单图仅 1 个全局向量经专属可训练 MLP 变换；
   - 节点通道：$V_n \xrightarrow{f_{V_n}} V_{n+1}$，同一套可训练参数 $f_{V_n}$ 并行共享作用于全部 $n_{nodes}$ 个节点向量；
   - 边通道：$E_n \xrightarrow{f_{E_n}} E_{n+1}$，同一套可训练参数 $f_{E_n}$ 并行共享作用于全部 $n_{edges}$ 条边向量。
4. <font color="#ff0000">结构特点与缺失项：</font> 三条虚线之间没有任何竖向或交叉连线，表明层内完全不使用图连接拓扑；输入图与输出图节点/边数目及连接关系一模一样（仅颜色由浅变深代表嵌入已更新）。图中未标出具体激活函数、归一化层、残差连接或具体向量维度（在 `GNN playground` 中才具体化为 1 层 MLP + ReLU + LayerNorm）。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 第一小节 `The simplest GNN`，同时也是 `Fig36` 实证消融中的 `None`（无消息传递）基线。
6. <font color="#ff0000">结论与边界：</font> 本图奠定了“graph-in, graph-out”三通道图示范式，但该层本质上只是三个独立特征投影器，无法感知任何邻居或图结构信息。
<a id="fig19"></a>
#### Fig19:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `GNN Predictions by Pooling Information` 开头（无 figcaption），展示“目标属性本身已携带特征”时最直接的预测输出方式。
2. <font color="#ff0000">读法：</font> 左侧标 `Final Layer (Node embeddings)`（5 节点图仅高亮节点，边呈细灰），经单条水平虚线通道 $V_n$ 穿过分类模型 $c_{V_{Ln}}$（图例 `final classification` $c =$ 线性/神经网络图标），右侧输出 `Node Predictions`（同拓扑图上 5 个节点被分为红圈与青绿圈两类二分类结果）。
3. <font color="#ff0000">数据流核查：</font> 本模块仅发生在堆叠完所有 GNN 层之后的最终预测阶段；分类器 $c_{V_{Ln}}$（可训练参数，二分类默认线性层）对末层每个节点嵌入逐一独立共享作用，不涉及邻居池化。
4. <font color="#ff0000">符号细节核对：</font> 图中分类器下标写作 $c_{V_{Ln}}$（表示末层 $L$ 的节点通道），而后续 `Fig21`–`Fig23` 简化写作 $c_{V_n}, c_{E_n}, c_{U_n}$，两者功能一致。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 第二小节最简情形——当图已有节点信息且任务为节点二分类时直接应用线性分类器。
6. <font color="#ff0000">结论与边界：</font> 仅适用于输入/末层已经具备对应粒度特征的场景；若仅有边特征而需预测节点，则必须转向下一图引入池化路由。
<a id="fig20"></a>
#### Fig20:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `GNN Predictions by Pooling Information`，原图注为“Hover over a node (black node) to visualize which edges are gathered and aggregated to produce an embedding for that target node.”，微观拆解“边到节点”池化的两步计算细节。
2. <font color="#ff0000">读法：</font> 左上 5 节点无向图中，右侧 1 个目标节点描粗黑圈，与其直接相连的 3 条邻接边加粗为深芥末黄（其余 3 条不相邻边为浅橙黄）；虚线箭头从目标节点指向右侧水平堆叠的 3 条 7 维彩色条形向量，左侧标 `+` 号、下方横线下方汇出 1 条求和后的新条形向量，底部标注 `Aggregate information from adjacent edges`。
3. <font color="#ff0000">两步机制核查：</font>
   - 第 1 步（gather）：识别出黑色目标节点的全部 3 条关联边，提取它们的向量嵌入并按行拼接成矩阵（图中横向并排的 3 组条形）；
   - 第 2 步（aggregate）：按列逐维执行求和 `+`（无额外可训练权重），输出单个与边嵌入同维的聚合向量赋予目标节点。
4. <font color="#ff0000">关键特性：</font> 无论该节点连有 2 条、3 条还是 100 条边，逐维求和都能把变长邻接边集合压缩为固定维度向量，且结果完全与 3 条边的收集先后顺序无关（置换不变）。
5. <font color="#ff0000">正文对应：</font> 精确视觉化 `## 6` 池化两步定义，是紧随其后 `Fig21` 中黑点池化算子 $\rho_{E_n \to V_n}$ 的内部放大视图。
6. <font color="#ff0000">结论与边界：</font> 此处仅展示无向图邻接边求和池化；若用于有向图需进一步区分入边与出边，若用 `mean`/`max` 则将 `+` 换为逐维均值或最大值。
<a id="fig21"></a>
#### Fig21:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 紧接 `Fig20`（空 figcaption），展示“仅有边嵌入、无节点特征却要做节点二分类”时的跨属性池化预测架构。
2. <font color="#ff0000">读法：</font> 左侧 `Final Layer (Edge embeddings)`（图中仅边描蓝、节点空心）引出 $V_n$ 与 $E_n$ 两通道；虚线从 $E_n$ 向上弯折汇入 $V_n$ 通道上的黑色圆点池化算子 $\rho_{E_n \to V_n}$，随后经分类器 $c_{V_n}$ 输出右侧 `Node Predictions`（5 节点着红/青双色）。底部图例明确写出 `pooling function` $\rho$ 与 `final classification` $c$。
3. <font color="#ff0000">数据流核查：</font> 信息严格自 $E_n$ 流向 $V_n$：对每个节点聚集关联边向量经 $\rho_{E_n \to V_n}$ 聚合得到临时节点表示，再经共享可训练分类器 $c_{V_n}$ 输出每个节点的二分类预测；输入端 $V_n$ 无传入连线，体现节点本身无初始信息。
4. <font color="#ff0000">符号核对：</font> 本图使用希腊字母 $\rho_{E_n \to V_n}$，与上方正文排印的拉丁字母 $p_{E_n \to V_n}$ 指向同一算子。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 侧注案例——在匿名社交网络或空手道俱乐部中不存用户属性，仅靠边上互动信息预测节点阵营。
6. <font color="#ff0000">结论与边界：</font> 展示了末端池化的路由灵活性，但此路由仅聚合 1-跳直接相连边的特征，无法利用更远多跳拓扑。
<a id="fig22"></a>
#### Fig22:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `GNN Predictions by Pooling Information`（无 figcaption），与 `Fig21` 对偶，展示“仅有节点特征却要做边二分类”时的池化路由架构。
2. <font color="#ff0000">读法：</font> 左侧 `Final Layer (Node Embeddings)`（仅节点描黄、边细灰）引出 $V_n$ 与 $E_n$ 两通道；虚线自 $V_n$ 向下弯折汇入 $E_n$ 通道上的黑点池化算子 $\rho_{V_n \to E_n}$，再经边分类器 $c_{E_n}$ 输出右侧 `Edge Predictions`（6 条边着红/青双色）。
3. <font color="#ff0000">数据流核查：</font> 对图中每条边，池化算子 $\rho_{V_n \to E_n}$ 聚集该边两个端点的节点嵌入并置换不变聚合（如求和），生成边级表征后送入可训练分类器 $c_{E_n}$ 输出边预测。
4. <font color="#ff0000">关键边界观察：</font> 若边是有向关系（如 `Fig13` 中谁在看谁），纯对称求和 $\rho_{V_n \to E_n}$ 会抹除源节点与目标节点的顺序差异，因此有向边分类在实践中常需区分 $v_{src}$ 与 $v_{dst}$ 顺序拼接（原文此处仅讨论基础无向对称情形）。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 侧注中引用 `Edge-level task` 的视觉场景关系预测实例。
6. <font color="#ff0000">结论与边界：</font> 证明无需初始边特征即可由节点嵌入预测边属性，但对称聚合丢失方向性。
<a id="fig23"></a>
#### Fig23:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `GNN Predictions by Pooling Information`（无 figcaption），展示“由节点（或边）嵌入汇聚为整图全局预测”的池化架构。
2. <font color="#ff0000">读法：</font> 左侧标 `Final Layer (Node and Edge Embeddings)`（图中节点描黄、边描蓝），引出 $U_n$ 与 $V_n$ 两通道；虚线自 $V_n$ 向上弯折汇入 $U_n$ 通道上的黑点池化算子 $\rho_{V_n \to U_n}$，随后经全局分类器 $c_{U_n}$ 输出右侧 `Global Prediction`（整张图外围套上醒目红色圆角框，代表单个全局二分类标签）。
3. <font color="#ff0000">数据流核查：</font> $\rho_{V_n \to U_n}$ 收集全图全部 $n_{nodes}$ 个节点嵌入聚合成单一全局向量，送入 $c_{U_n}$ 产出整图预测；正文紧接着说明对边嵌入做同类汇聚（$\rho_{E_n \to U_n}$）亦完全同理。
4. <font color="#ff0000">视觉细节核对：</font> 左侧图题虽写 `Node and Edge Embeddings` 且输入图同时高亮了黄节点与蓝边，但中间路由线仅画出 $V_n \to U_n$ 单路汇聚（未画出 $E_n$ 通道与 $\rho_{E_n \to U_n}$），这与正文先讲节点全局池化、再补一句“The same can be done for edges”一致。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 中与 CNN 全局平均池化（Global Average Pooling）的类比及分子毒性/玫瑰气味预测案例（侧注）。
6. <font color="#ff0000">结论与边界：</font> 全局读出（readout）池化将变长图压缩为定长向量，是图级预测的核心接口，但也可能因一步全局求和丢失精细局部子结构信息。
<a id="fig24"></a>
#### Fig24:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `GNN Predictions by Pooling Information` 末尾，原图注为“An end-to-end prediction task with a GNN model.”，把多层 GNN 模块与末端分类层拼成完整的端到端预测管线。
2. <font color="#ff0000">读法：</font> 自左向右 5 个串联阶段，由水平虚线箭头依次连接：`Input Graph` → `GNN blocks`（3 层叠放的灰色块，箭头指示层内多通道并行处理）→ `Transformed Graph`（相同拓扑但节点与边颜色显著加深，表示嵌入已被深度变换）→ `Classification layer`（多层感知机/分类头图标）→ `Prediction` $Y$（副标 `node, edge, or global predictions`）。
3. <font color="#ff0000">架构流核查：</font> 输入为携带初始特征的图；中间可堆叠任意层数（图中示意 3 层）`GNN blocks`，每一块都保持图拓扑不变并输出同构更新图；末段 `Classification layer`（包含 `Fig19`–`Fig23` 的直接分类或池化后分类）将 `Transformed Graph` 映射到任务目标空间 $Y$。整个流水线端到端可微，可反向传播联合优化全部 GNN 层与分类头。
4. <font color="#ff0000">设计统一性：</font> 无论最终 $Y$ 是节点标签、边标签还是全局图标签，前半段表征学习主干（`GNN blocks`）结构完全通用，只需替换末端读出与分类头即可适配三类图任务。
5. <font color="#ff0000">正文对应：</font> 承上总结最简 GNN 预测框架，启下引出作者关键反思——在最简版中 `GNN blocks` 内部仍未利用连接拓扑，必须升级层内结构。
6. <font color="#ff0000">结论与边界：</font> 本图高度概括了判别式 GNN 的标准前向框架，但未展示训练损失函数、图批处理方式或残差/跳连结构。
<a id="fig25"></a>
#### Fig25:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Passing messages between parts of the graph`，原图注为“Hover over a node, to highlight adjacent nodes and visualize the adjacent embedding that would be pooled, updated and stored.”，微观拆解 GNN 层内“节点间消息传递”的完整三步操作。
2. <font color="#ff0000">读法：</font> 自左向右三阶段：左侧 `Layer N` 图高亮 1 个实心深黄目标节点及其 3 个亮黄描边 1-跳邻接节点（其余 1 个 2-跳节点暗淡）；3 个邻接节点与目标节点（共 4 条 7 维橙黄条形向量）经虚线弧箭头汇入 `+` 聚合区（下方标 `Aggregate information from adjacent nodes`）；聚合后的单条向量经右箭头穿过更新函数 $f$（下方标 `Transform information`）；变换后的深棕新向量再经弧箭头写回右侧 `Layer N + 1` 图的对应目标节点（下方标 `Update graph with new information`）。
3. <font color="#ff0000">逐步骤细查：</font>
   - 收集与聚合：注意图中 `+` 上方共堆叠了 4 行条形向量（3 个 1-跳邻居 + 目标节点自身，隐含包含自环/自身嵌入），逐维相加产出 1 条聚合向量；
   - 非线性变换：聚合向量送入可学习更新函数 $f$（如 MLP）；
   - 写回更新：新向量替换目标节点在 `Layer N + 1` 中的嵌入，全图所有节点并行同步执行上述三步。
4. <font color="#ff0000">与 Fig20 的关键对比：</font> `Fig20` 仅在预测末端将邻接边做一次性无参数求和池化；本图将池化嵌入每一层内部并紧接可学习变换 $f$，使节点表示在多层传播中持续融入多跳邻居上下文。
5. <font color="#ff0000">正文对应：</font> 直接对应 `## 6` 第三小节消息传递三步骤及与图像卷积的对比（像素固定邻域 vs 图节点可变邻域）。
6. <font color="#ff0000">结论与边界：</font> 直观展示最简节点消息传递，但本图仅汇聚节点特征，尚未把边特征或全局上下文纳入消息计算。
<a id="fig26"></a>
#### Fig26:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Passing messages between parts of the graph` 末尾，原图注为“Schematic for a GCN architecture, which updates node representations of a graph by pooling neighboring nodes at a distance of one degree.”，将 `Fig25` 的局部节点消息传递嵌入三通道总架构图，完成从图独立层向图卷积层（GCN）的第一次架构跃迁。
2. <font color="#ff0000">读法：</font> 沿用 `Fig18` 的 `Layer N` → 灰色块 → `Layer N+1` 三通道框架，灰框更名为 `Graph Convolutional Layer`；与 `Fig18` 唯一且决定性的结构差异出现在中间 $V_n$ 通道：在进入 $f_{V_n}$ 之前新增了一个带 1-跳自环虚线圆圈（圆圈下方标小号 `1` 表示 1-degree 邻域）的黑点池化算子 $\rho_{V_n \to V_n}$。
3. <font color="#ff0000">三通道数据流核查：</font>
   - $U_n \xrightarrow{f_{U_n}} U_{n+1}$ 与 $E_n \xrightarrow{f_{E_n}} E_{n+1}$：仍保持各自独立更新，未与节点交互；
   - $V_n \xrightarrow{\rho_{V_n \to V_n}} \xrightarrow{f_{V_n}} V_{n+1}$：每个节点先聚合距离 1 跳的相邻节点嵌入，再由共享可训练更新函数 $f_{V_n}$ 映射为新节点嵌入。
4. <font color="#ff0000">架构演进对比与文献核查：</font> 本图以极简增量（仅在 $V_n$ 通道添加一个 $\rho_{V_n \to V_n}$）即把无拓扑网络升级为感知图结构的 GCN。讲解者补充：经典 Kipf & Welling GCN 还会按节点度数做对称归一化，并常省略 $U_n, E_n$ 通道；此处按 Graph Nets 统一视图保留 $U_n, E_n$ 以便后续逐级点亮跨通道连线。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 第三小节末尾与 `## 7` 矩阵乘法视角（`Eq1`–`Eq2`）及子图视角（`Fig40`）。
6. <font color="#ff0000">结论与边界：</font> 本架构仍无法利用边特征来调制消息，也无法将节点信息写入边表示，因此催生下一图 `Fig27` 的边-节点消息传递层。
<a id="fig27"></a>
#### Fig27:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Learning edge representations`，原图注为“Architecture schematic for Message Passing layer. The first step 'prepares' a message composed of information from an edge and it's connected nodes and then 'passes' the message to the node.”，展示如何在层内同步学习边表示并让边与节点双向交换信息。
2. <font color="#ff0000">读法：</font> 灰框命名为 `Message Passing Layer`。在 $U_n, V_n, E_n$ 三通道中：先有一条虚线弧从 $V_n$ 向下汇入 $E_n$ 通道上的黑点 $\rho_{V_n \to E_n}$；随后再有一条虚线弧从该融合后的 $E_n$ 向上汇入 $V_n$ 通道上的黑点 $\rho_{E_n \to V_n}$；最后 $U_n, V_n, E_n$ 各自经过 $f_{U_n}, f_{V_n}, f_{E_n}$ 输出 $U_{n+1}, V_{n+1}, E_{n+1}$。
3. <font color="#ff0000">数据流顺序核查：</font>
   - 第 1 步（消息准备）：每条边利用 $\rho_{V_n \to E_n}$ 收集其相连端点节点信息并与自身边特征结合；
   - 第 2 步（消息传递）：每个节点利用 $\rho_{E_n \to V_n}$ 聚合所有邻接边上已准备好的消息并与自身节点信息结合；
   - 第 3 步（特征更新）：节点与边分别通过 $f_{V_n}$ 与 $f_{E_n}$ 完成非线性变换（$U_n$ 仍独立经 $f_{U_n}$ 更新）。
4. <font color="#ff0000">关键细节与维度约束：</font> 正如正文指出，因为节点嵌入和边嵌入维度往往不同，跨通道汇聚点 $\rho_{V_n \to E_n}$ 和 $\rho_{E_n \to V_n}$ 处无法盲目相加，必须先通过线性映射投影到同一维度，或采用特征拼接后再送入后续更新函数。此外，相比 `Fig26`，此处消息由“边 + 端点”共同构造，显著增强了关系敏感表达力。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 第四小节 `Learning edge representations` 及 Gilmer 等 [18] MPNN 框架。
6. <font color="#ff0000">结论与边界：</font> 打通了局部节点-边双向交互，但层内更新顺序只是众多设计之一（下一图 `Fig28` 对比三种顺序），且仍缺乏跨远距离节点的全局通信渠道。
<a id="fig28"></a>
#### Fig28:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Learning edge representations` 末尾，原图注为“Some of the different ways we might combine edge and node representation in a GNN layer.”，通过三面板对比层内节点与边信息流的不同编排顺序。
2. <font color="#ff0000">读法：</font> 上排并列两块局部模块示意图，下排展示带完整输入/输出图的第三种架构，均沿用三通道（$U_n, V_n, E_n$）、黑点池化与更新函数 $f_{U_n}, f_{V_n}, f_{E_n}$ 记号。
3. <font color="#ff0000">逐子图展开：</font>
   - 上左 `Node Then Edge Learning`：先由 $E_n$ 向上汇聚到 $V_n$（更新节点所需融合信息），再由节点信息向下汇聚到 $E_n$，最后送入各自 $f$ 更新——对应“先更新节点，再更新边”；
   - 上右 `Edge Then Node Learning`：先由 $V_n$ 向下汇聚到 $E_n$，再由边汇聚到 $V_n$（与 `Fig27` 同序），最后分别经 $f$ 更新——对应“先更新边，再更新节点”；
   - 下方 `Weave Layer`：同时在 $V_n$ 与 $E_n$ 上布设两级交叉路由：节点先经线性通道保留自身并同时交叉送入边通道，边先经线性通道保留自身并同时交叉送入节点通道，形成对称的“X”型交织流（四路更新表示：node-to-node 线性、edge-to-edge 线性、node-to-edge 边层、edge-to-node 节点层），最后再分别经 $f_{V_n}$ 与 $f_{E_n}$ 输出 $V_{n+1}, E_{n+1}$（引用 Kearnes 等 [21]）。
4. <font color="#ff0000">结构比较与取舍：</font> 串行方案（Node Then Edge / Edge Then Node）存在先后依赖，后更新的属性立即用到了前一步已融合的新特征；而 `Weave Layer` 对节点与边完全对称并行交互，消除了先后顺序偏置，代价是单层参数与四路交叉变换开销更大。三种方案中全局通道 $U_n$ 均尚未接入跨属性连线。
5. <font color="#ff0000">正文对应：</font> 直接对应 `## 6` 第四小节关于更新顺序开放设计空间与 Weave 四路更新的阐述。
6. <font color="#ff0000">结论与边界：</font> 揭示了局部层内数据流编排的多样性，但原文未在后续实验中单独消融这三种顺序之间的性能差异。
<a id="fig29"></a>
#### <font color="#ff0000">Fig29:</font>
1. <font color="#ff0000">位置与目的（导读补号；全篇最核心标红架构图）：</font> 位于 `Adding global representations`，原图注为“Schematic of a Graph Nets architecture leveraging global representations.”。本图是全篇第三部分“从最简图独立层逐步演化至现代 SOTA GNN”的终极集大成架构图。
   - <font color="#ff0000">选作全篇最核心图的理由与回看重点：</font> 本文核心叙事是以组件递增方式推导现代 GNN；只有到了本图，全篇自开篇确立的 $U, V, E$ 三类图属性才首次全部打通并形成完整双向信息闭环，直接统一了前文 `Fig18`（Graph Independent）、`Fig26`（GCN）、`Fig27`（MPNN）以及后文 `Fig36` 中性能最优的 `nodes & edges & globals` 全通道模型（开启全部消息传递开关即还原本图）。回看本图时应重点盯住三点：（1）$U_n$ 如何充当连接全图所有节点与边的全局桥梁以打破 $k$-跳感受野限制；（2）三通道内部汇聚点各自接收哪些来源；（3）如何通过关闭部分连线退化为前述所有经典 GNN 变体。
2. <font color="#ff0000">读法：</font> 沿用标准 `Layer N (graph in)` → 灰框 `Graph Nets Layer` → `Layer N+1 (graph out)` 三通道格式，包含 $U_n, V_n, E_n$、多层跨通道虚线弧、黑点池化算子 $\rho$ 及三组独立可训练更新函数 $f_{U_n}, f_{V_n}, f_{E_n}$。
3. <font color="#ff0000">全三通道数据流逐项展开：</font>
   - <font color="#ff0000">边更新通道（最底行</font> $E_n \to E_{n+1}$<font color="#ff0000">）：</font> 首先整合自身边嵌入 $E_n$、相连端点节点信息（来自 $V_n$ 的向下虚线弧）以及当前全局上下文（来自 $U_n$ 跨过 $V_n$ 直达 $E_n$ 的长虚线弧），随后经 $f_{E_n}$ 输出更新后的边嵌入 $E_{n+1}$；
   - <font color="#ff0000">节点更新通道（中间行</font> $V_n \to V_{n+1}$<font color="#ff0000">）：</font> 在汇聚黑点处同步接收节点自身、1-跳邻接节点、融合后的邻接边信息（来自 $E_n$ 向上弧）以及全局主节点信息（来自 $U_n$ 向下弧），经条件化融合（细部见 [Fig30 精读](#fig30)）后送入 $f_{V_n}$ 输出 $V_{n+1}$；
   - <font color="#ff0000">全局更新通道（最顶行</font> $U_n \to U_{n+1}$<font color="#ff0000">）：</font> 在汇聚黑点处汇总旧全局表示 $U_n$、全图节点聚合信息（来自 $V_n$ 向上弧）与全图边聚合信息（来自 $E_n$ 向上长弧），再经 $f_{U_n}$ 输出新版全局表示 $U_{n+1}$。
4. <font color="#ff0000">架构演进优势与计算权衡：</font> 通过全局主节点 $U_n$ 与全部节点/边互联，任意相距很远的两个节点只需经过“节点 → 全局 → 节点”即可在 1–2 层内完成跨图通信，计算复杂度维持在 $O(n_{nodes} + n_{edges})$ 而避免了“虚拟边（virtual edges）”带来的 $O(n_{nodes}^2)$ 全连接爆炸；同时它天然把 `Fig18`、`Fig26`、`Fig27` 收纳为关闭相应连线的特例。
5. <font color="#ff0000">正文对应：</font> 完整对应 `## 6` 第五小节 `Adding global representations`、Battaglia 等 [19] 的 Graph Nets 通用块以及 `Fig36` 实证评测中中位数与上限均领跑的 `nodes & edges & globals` 配置。
6. <font color="#ff0000">结论与边界：</font> 本图确立了全文最通用、最完整的现代消息传递 GNN 蓝图；但需注意，在节点数极多且任务仅依赖局部特征的超大图上，单一全局向量 $U$ 可能成为信息瓶颈（所有节点信息被强行压缩进一个定长向量），且实际部署需为每条跨属性汇入选择具体池化算子与特征条件化方式（见下一图）。
<a id="fig30"></a>
#### Fig30:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 紧接 `Fig29`，原图注为“Schematic for conditioning the information of one node based on three other embeddings (adjacent nodes, adjacent edges, global). This step corresponds to the node operations in the Graph Nets Layer.”，将 `Fig29` 节点通道上的单个汇聚黑点放大，解释不同维度、不同来源的四路信息如何融合成单一更新输入。
2. <font color="#ff0000">读法：</font> 左侧局部图高亮 1 个橙黄描边目标节点、2 个亮黄邻接节点、2 条加粗蓝边与灰色全局背景；中部深灰大框标注 $\text{cond}(x \mid z)$，框内左侧放目标节点自身条形嵌入（`node embedding`），右侧自上而下叠放三路条件嵌入：`Adjacent nodes embedding`（2 条浅黄条形聚合）、`Adjacent edges embedding`（2 条浅蓝条形聚合）与 `Global embedding`（1 条浅红条形）；大框输出穿过可训练更新函数 $f_{V_n}$ 得到最右侧深棕色 `Updated node embedding`。右下角列出条件化算子三种常见实现：`conditioning function = Concatenation, Linear Layer and Add, FiLM Layer..`。
3. <font color="#ff0000">逐路融合机制核查：</font>
   - 输入四要素：目标节点当前嵌入 $x$，以及由邻接节点池化向量、邻接边池化向量、全局向量组成的三路上下文条件 $z$（注意图中三路条件向量条形长度各异，明确提示维度不必相同）；
   - 三种条件化策略：（1）`Concatenation`：把四路向量首尾拼接成更长向量再喂给 $f_{V_n}$；（2）`Linear Layer and Add`：先用线性层把各路映射到同一维度再相加；（3）`FiLM Layer`（Feature-wise Linear Modulation [22]）：用条件向量生成逐通道缩放与平移参数对节点特征做仿射调制，等价于一种特征级注意力机制；
   - 更新输出：经 $f_{V_n}$ 输出更新后的节点向量。
4. <font color="#ff0000">关键区分：</font> 本图填补了“池化之后如何融合多源异构嵌入”的工程关键细节，使读者清楚 `Fig29` 的黑点并非简单的无脑直接相加。
5. <font color="#ff0000">正文对应：</font> 对应 `## 6` 第五小节末尾关于节点条件化与 Dumoulin 等 [22] 特征级调制的阐述。
6. <font color="#ff0000">结论与边界：</font> 仅展开了节点通道的条件化细节，边通道与全局通道的条件化可同理构造；原文未在后续 `GNN playground` 中实证比较 `Concatenation`、`Linear Layer and Add` 与 `FiLM Layer` 三者的优劣。
<a id="fig31"></a>
#### Fig31:
1. <font color="#ff0000">位置与目的（导读补号；实验章图表）：</font> 位于实证实验章 `GNN playground`，原图注为“Edit the molecule to see how the prediction changes, or change the model params to load a different model. Select a different molecule in the scatter plot.”。该交互界面在浏览器端通过 TensorFlow.js 实时运行，旨在让读者在真实分子气味二分类任务（Leffingwell Odor Dataset [23, 24] 预测分子是否具有刺激性气味 `pungent`）上直观感受修改分子图拓扑或切换 GNN 超参如何改变预测与倒数第二层表征。
2. <font color="#ff0000">读法与截断核对：</font> 界面分顶栏控制区与下栏左右双视窗。经联合核对本地 PDF 与离线 HTML 完整内容：
   - 顶栏左区 `TASK`：说明本任务为图级预测，每个散点代表一张分子图，目标是预测该分子是否具有 `pungent` 气味；
   - 顶栏中区 `MODEL OPTIONS`：提供 5 个可调杠杆——`Depth`（可选 `1/2/3/4 layers`，当前快照选 `3 layers`）、`Aggregation function`（可选 `Mean/Sum/Max`，当前选 `Sum`）、以及带布尔复选框（控制消息传递开关）与维度下拉框的 `Node embedding size`（可选 `25/50/100`，当前勾选且选 `50`）、`Edge embedding size`（可选 `5/10/20`，当前勾选且选 `10`）、`Global embedding size`（可选 `25/50/100`，当前勾选且选 `50`）；
   - 顶栏右区（PDF 右缘截断为 `MOD` 与 `0.`，经离线 HTML 核实完整标签为 `Model AUC` 与数值 `0.75`）：展示当前所选预训练架构在测试集上的 ROC AUC 得分（越高越好）；
   - 下左面板：交互式分子图编辑器，左下角图例标明 4 种原子颜色（绿 `Carbon`、蓝 `Nitrogen`、红 `Oxygen`、黄 `Sulphur`）与 4 种化学键线型（`Single Bond`、`Double Bond`、`Triple Bond`、`Aromatic Bond`）；中部显示当前选中分子的模型预测 `14% pungent` 与真实标签 `not pungent`；
   - 下右面板：倒数第二层图嵌入经 PCA 降维后的 2D 散点图（每个点对应一个测试集分子；经 HTML 核实截断图例：填充色渐变从灰青 `0%` 到鲜红 `100%` 表示 `Model Prediction` 预测概率，点外圈描边颜色表示 `Ground Truth` 真实标签是否 `pungent`），底部时间轴滑块定格在 `epoch: 50`。
3. <font color="#ff0000">逐面板观察：</font>
   - 当前快照展示的是全开启消息传递（GraphNets 架构，3 层、Sum、节点 50 / 边 10 / 全局 50）模型，AUC 达到 `0.75`；选中的非刺激性含氧有机分子预测概率为 `14%`（分类正确）；
   - 右侧 2D PCA 投影中，多数非刺激性分子（灰青点）聚集在中上部主团块，而红圈标注的真实 `pungent` 分子及高预测概率红点明显向右下角偏移，但仍有相当数量红圈点混杂在主团块内（边界未完全线性可分）。
4. <font color="#ff0000">细节差异核查：</font> 核对 `GNN playground` 正文与本图/实验图发现两处微小出入：（1）正文写原子独热编码含 `Carbon, Nitrogen, Oxygen, Fluorine`，而本图左下角实际图例为 `Carbon, Nitrogen, Oxygen, Sulphur`（硫而非氟）；（2）本图界面 `Node embedding size` 下拉项为 `25, 50, 100`，而下方经验实验图 `Fig33` 的横轴 `node dim` 为 `12, 25, 50`。
5. <font color="#ff0000">正文对应：</font> 对应 `GNN playground` 对四类设计杠杆及倒数第二层 PCA 可视化的设定，作者特意提醒 2D PCA 降维加上模型本身不完美会使真实决策边界比高维空间中更模糊。
6. <font color="#ff0000">结论与边界：</font> 本界面提供了极佳的互动教学直觉，但仅展示单一模型快照（`AUC = 0.75`）与二维线性降维投影，PCA 散点中的团簇重叠不能直接等同于高维嵌入空间不可分，且跨架构的系统性能对比需依赖随后五张全空间统计图（`Fig32`–`Fig36`）。
<a id="fig32"></a>
#### Fig32:
1. <font color="#ff0000">位置与目的（导读补号；实验章图表）：</font> 位于 `Some empirical GNN design lessons`，原图注为“Scatterplot of each model's performance vs its number of trainable variables. Hover over a point to see the GNN architecture parameters.”，总览整个设计空间内全部已训练 GNN 模型在 `pungent` 气味二分类上的测试性能与参数规模关系。
2. <font color="#ff0000">读法：</font> 图题为 `Number of Parameters vs Performance`，由左右两子图组成：
   - 左子图（散点图）：横轴 `Number of parameters` 为**对数刻度**（范围 $100$ 至 $1,000,000$，实际模型点集中在约 $400$ 至 $110,000$ 之间），纵轴 `test AUC (pungent)` 为线性刻度（范围 $0.50$ 至 $0.90$，数值越高越好，0.50 对应随机猜测）；每个圆点代表设计空间中的一个完整训练模型，填充色随纵轴 `test AUC (pungent)` 从深紫（0.50）过渡至亮黄绿（0.90）；
   - 右子图（总体箱线图）：展示全部模型 `test AUC (pungent)` 的汇总分布（蓝色箱体标注四分位距约 $0.65$–$0.76$，中位数白线约 $0.725$，须线范围约 $0.56$–$0.84$）。
3. <font color="#ff0000">逐面板趋势展开：</font>
   - 左面板呈现明显的右上方正相关斜带：参数量低于 $1,000$ 的模型 AUC 多落在 $0.56$–$0.73$；随着参数量增至 $10,000$–$100,000$，主云团整体抬升至 $0.73$–$0.82$；
   - 然而在 $1,000$–$50,000$ 参数区间内存在显著的**上下双层分叉结构**：下方有一条顽固停留在 $0.60$–$0.66$ 的深蓝低分带（即使参数增至 $40,000$ 以上也几乎不提升），上方则是攀升至 $0.75$–$0.84$ 的翠绿高分带；
   - 极值点观测：全场最高点位于约 $11,000$ 参数处（AUC 约 $0.838$），而约 $3,000$ 参数处即已出现 AUC 接近 $0.78$–$0.80$ 的高参数效率模型。
4. <font color="#ff0000">异常点与关键洞见：</font> 下方 $0.60$–$0.66$ 低分带证明“单纯堆参数并不能保证提升性能”——参数量高达 $50,000$ 的糟糕架构（后文 `Fig36` 揭晓正是 `None` 与仅 `edges` 消息传递模型）仍大幅落后于仅 $3,000$ 参数的优良架构。
5. <font color="#ff0000">正文对应：</font> 对应作者两条总结：较高参数量与更高性能总体正相关，但 GNN 极具参数效率，小至约 `3k` 参数即可找到高性能模型。
6. <font color="#ff0000">结论与边界：</font> 本图确立了参数量与 AUC 的整体相关性，但所有架构维度混在一起，尚未说明导致上下双层分叉的根因；同时图中未展示重复随机种子误差条，且结论限于 Leffingwell `pungent` 单一二分类小分子任务。
<a id="fig33"></a>
#### Fig33:
1. <font color="#ff0000">位置与目的（导读补号；实验章图表）：</font> 位于 `Some empirical GNN design lessons`，原图注为“Aggregate performance of models across varying node, edge, and global dimensions.”，拆解节点、边与全局三类嵌入维度各自对测试集 AUC 分布的影响。
2. <font color="#ff0000">读法：</font> 图题 `Performance based on embedding dimension`，并列 3 个箱线子图，纵轴均为 `test AUC (pungent)`（虽省略数字刻度，但 4 个等距水平网格大格与 `Fig32`、`Fig34` 完全对齐，自下而上依次对应 $0.50, 0.60, 0.70, 0.80, 0.90$）：
   - 左面板 `node dim`：横轴三组维度 `12`（红）、`25`（绿）、`50`（黄）；
   - 中面板 `edge dim`：横轴三组维度 `5`（蓝）、`10`（橙）、`20`（青）；
   - 右面板 `globals dim`：横轴三组维度 `25`（绿）、`50`（黄）、`100`（紫）。
3. <font color="#ff0000">逐子图定量趋势展开：</font>
   - `node dim`（12 / 25 / 50）：中位数白线从约 $0.71$ 稳步升至约 $0.725$ 与 $0.735$，下须线（最差下界）从约 $0.56$ 显著抬高至约 $0.60$；但最高上须线出现在中等维度 `25`（约 $0.84$），高于最大维度 `50`（约 $0.82$）；
   - `edge dim`（5 / 10 / 20）：三组中位数非常接近（约 $0.72$–$0.735$），下须线随维度增大由约 $0.56$ 渐升至约 $0.605$，上须线在 `20` 略达最高（约 $0.84$）；
   - `globals dim`（25 / 50 / 100）：中位数从 `25`（约 $0.71$）升至 `50`（约 $0.73$），在 `100` 处基本持平（约 $0.735$）；而最高上须线反而出现在最小维度 `25`（约 $0.84$），且 `100` 的下须线比 `50` 略有回落。
4. <font color="#ff0000">趋势与反例：</font> 三组维度均呈现一致规律——更高维度通常会提高整体均值/中位数与下界，但**对最优上限并不单调**：表现最顶尖的模型往往落在较小或中等维度（如 `node dim = 25`、`globals dim = 25`）。此外，增加维度同时增加了参数量，因此均值上升趋势与 `Fig32` 高度耦合。
5. <font color="#ff0000">正文对应：</font> 精确印证作者论述：“higher dimensionality tend to have better mean and lower bound performance but the same trend is not found for the maximum.”。
6. <font color="#ff0000">结论与边界：</font> 本图说明增大嵌入维度可稳健托底但未必突破上限；由于每个箱体聚合了不同层数、聚合与消息传递方式，维度效应与参数量效应并未完全解耦，且小分子图的低特征复杂度可能限制了高维嵌入的边际收益。
<a id="fig34"></a>
#### Fig34:
1. <font color="#ff0000">位置与目的（导读补号；实验章图表）：</font> 位于 `Some empirical GNN design lessons`，原图注为“Chart of number of layers vs model performance, and scatterplot of model performance vs number of parameters. Each point is colored by the number of layers.”，检验增加 GNN 深度（1 至 4 层）是否稳定提升分子预测精度。
2. <font color="#ff0000">读法：</font> 图题 `Architectures colored by number of layers`，双面板布局：
   - 左面板：同 `Fig32` 的对数参数量 vs `test AUC (pungent)` 散点图，圆点按 `n layers` 着 4 色——`1`（红）、`2`（蓝）、`3`（绿）、`4`（紫）；
   - 右面板：按 `n layers`（1, 2, 3, 4）分组的四条箱线图，纵轴与左图共享 $0.50$–$0.90$。
3. <font color="#ff0000">逐面板定量展开：</font>
   - 左面板空间分布：随着层数从 1 增至 4，点云整体自左向右移动（层数越多参数量越大：1 层红点集中在 $400$–$20,000$，4 层紫点集中在 $8,000$–$110,000$）；但在高分区（AUC $> 0.80$）中，2 层蓝点与 3 层绿点占据最高位置（全场最高约 $0.838$ 为 2 层蓝点）；
   - 右面板箱线图：
     - 1 层（红）：中位数明显最低（约 $0.68$），四分位箱体约 $0.655$–$0.74$，下须线约 $0.56$，上须线约 $0.815$；
     - 2 层（蓝）：中位数大幅跃升至约 $0.722$，取得**全场最高上限**（约 $0.838$），下须线抬高至约 $0.60$；
     - 3 层（绿）：中位数继续微升至约 $0.73$，下须线维持约 $0.60$，但上须线略降至约 $0.82$；
     - 4 层（紫）：中位数略升至最高（约 $0.737$），但**下须线明显回落至约** $0.58$（低于 2 层与 3 层），且上限未超过 2 层。
4. <font color="#ff0000">关键现象与机制归因：</font> 出现典型的“均值微涨但最优点在浅层、深层下界恶化”现象。作者引用 PNA [27] 将 4 层下界下降归因于深层 GNN 的**信息稀释（over-smoothing / diluted representations）**：层数过多时节点在多轮迭代中向过远距离广播信息，导致不同节点的表示趋于同质化。
5. <font color="#ff0000">正文对应：</font> 对应 `Some empirical GNN design lessons` 关于层数的实证分析，并与 `Fig1`（3 层后节点颜色高度趋近）及 `Eq4`（高阶矩阵幂 $A^k$ 混合）前后呼应。
6. <font color="#ff0000">结论与边界：</font> 在小分子图上（直径通常仅几跳，参见 `Table1` 中 `qm9` 节点 $\le 9$），2 层即足以覆盖关键局部化学基团并拿到最高 AUC；但该深度最优点受图直径与是否使用残差/跳连强烈影响，不可盲目推广到超大直径图或带 Jumping Knowledge [30] 的深层架构。
<a id="fig35"></a>
#### Fig35:
1. <font color="#ff0000">位置与目的（导读补号；实验章图表）：</font> 位于 `Some empirical GNN design lessons`，原图注为“Chart of aggregation type vs model performance, and scatterplot of model performance vs number of parameters. Each point is colored by aggregation type.”，检验 `max`、`mean`、`sum` 三种聚合函数在真实任务上的实证差距。
2. <font color="#ff0000">读法：</font> 图题 `Architectures colored by type of Aggregation`，左为按聚合类型着色的参数量-AUC 散点图，右为三组分组箱线图；图例三色分别为 `max`（青绿）、`mean`（浅黄）、`sum`（淡紫）。
3. <font color="#ff0000">逐面板展开：</font>
   - 左面板散点图：三种颜色的圆点在整个参数量与 AUC 平面上几乎完全均匀混杂，高分区（$> 0.80$）与低分带（$0.60$–$0.66$）内均可见青绿、浅黄、淡紫三色交错；
   - 右面板箱线图：三条箱体的形状与范围高度一致——下须线均在约 $0.56$–$0.60$，四分位箱体均覆盖约 $0.65$–$0.76$，上须线全部逼近约 $0.835$–$0.84$；仅中位数白线显示 `sum`（约 $0.728$）较 `max`（约 $0.722$）和 `mean`（约 $0.720$）有极微弱的优势。
4. <font color="#ff0000">理论与实证对照：</font> 尽管 `Fig39` 从理论上证明 `sum` 的多重集判别力严格强于 `max` 与 `mean`，但在本分子气味数据集上三者几乎打成平手——说明理论表达力优势在具体有限噪声任务中未必转化为大幅实证差距。
5. <font color="#ff0000">正文对应：</font> 对应作者谨慎评价：“sum has a very slight improvement on the mean performance, but max or mean can give equally good models”，并主动链接至 `Comparing aggregation operations`（`Fig39`）做理论语境补充。
6. <font color="#ff0000">结论与边界：</font> 本图表明在原子度数普遍很低且分布紧凑（1–4 度）的小分子图上，聚合函数并非主要性能瓶颈；但在度数跨越数个数量级的社交或知识图谱（如 `Table1` 中 `Cora` 和 `Wikipedia`）上，`sum` 与 `mean` 的量纲稳定性差异会大得多。
<a id="fig36"></a>
#### Fig36:
1. <font color="#ff0000">位置与目的（导读补号；实验章图表）：</font> 位于 `Some empirical GNN design lessons` 末尾，原图注为“Chart of message passing vs model performance, and scatterplot of model performance vs number of parameters. Each point is colored by message passing.”，揭晓 `Fig32` 上下双层分叉的真正根因——**哪些图属性参与了层内消息传递**。
2. <font color="#ff0000">读法与原图图例核实：</font> 图题 `Architectures colored by style of Message passing`，左为散点图、右为 8 组并列箱线图（纵轴 `test AUC (pungent)` $0.50$–$0.90$）。注：PDF 打印页面右侧裁切了图例文本，经提取 PDF 内部完整嵌入原图核实，8 种颜色自上而下（同时对应右图箱线图自左向右 8 列）精确为：
   1. `None`（蓝绿）：全关消息传递（图独立层）；
   2. `edges`（橙红）：仅边通道消息传递；
   3. `nodes`（蓝紫）：仅节点通道消息传递；
   4. `globals`（粉红）：仅全局通道消息传递；
   5. `edges & globals`（浅绿）：边与全局通信；
   6. `nodes & edges`（黄色）：节点与边通信（MPNN）；
   7. `nodes & globals`（浅棕/米色）：节点与全局通信；
   8. `nodes & edges & globals`（灰色）：全三属性通信（完整 Graph Nets）。
3. <font color="#ff0000">逐组阶梯分布展开（右面板箱线图自左至右）：</font>
   - `None`（蓝绿）：中位数仅约 $0.626$，整体区间 $0.59$–$0.66$（含下方异常圆圈最低至约 $0.557$），彻底解释了 `Fig32` 底部低分带的来源；
   - `edges`（橙红）：中位数约 $0.636$，上限仅约 $0.663$，几乎与无消息传递持平；
   - `nodes`（蓝紫）：中位数跃升至约 $0.695$，上限跳至约 $0.79$，首次跨入中高分区；
   - `globals`（粉红）：中位数继续跳升至约 $0.735$（箱体极紧凑，集中在 $0.72$–$0.75$，含 3 个约 $0.67$ 离群点），表现甚至在均值上超过单开 `nodes`；
   - `edges & globals`（浅绿）：中位数约 $0.742$，上限达约 $0.82$；
   - `nodes & edges`（黄色）：中位数约 $0.716$，方差很大（从约 $0.602$ 跨到约 $0.816$），虽上限高但中位数反低于带 `globals` 的组合；
   - `nodes & globals`（浅棕）：中位数大幅升至约 $0.765$，下须线抬高至约 $0.70$，上限约 $0.815$；
   - `nodes & edges & globals`（灰色）：**全场全面领跑**，中位数高达约 $0.778$，四分位箱体约 $0.755$–$0.792$，上须线触及全场极值约 $0.838$（仅 3 个约 $0.67$–$0.695$ 离群点）。
4. <font color="#ff0000">核心趋势与关键归因：</font> 与 `Fig32`–`Fig35` 中充满反例的模糊趋势截然不同，本图呈现出**极其清晰的单调阶梯规律**：参与通信的图属性种类越多，平均性能越强。进一步拆解可见两条细粒度规律：（1）由于任务是图级全局预测（气味分类），显式开启 `globals` 对提升中位数与压缩下界收益最为显著（凡含 `globals` 的 4 组中位数均居前列）；（2）`nodes` 贡献显著高于 `edges`（`nodes` 中位数 $0.695$ vs `edges` $0.636$），作者归因于分子图中节点属性（原子种类）携带的初始信息量比边属性（键型）更丰富。
5. <font color="#ff0000">正文对应：</font> 本图直接为全篇方法主线（`Fig18` → `Fig26` → `Fig27` → `Fig29`）提供了最强有力的实证闭环——从 `None` 到完整 Graph Nets（`nodes & edges & globals`），测试集 AUC 中位数从约 $0.626$ 提升至约 $0.778$（净增约 15.2 个百分点）。
6. <font color="#ff0000">结论与边界：</font> 本图有力支持“丰富的跨属性消息传递（特别是引入全局表示）对图级分子任务至关重要”，但也明确受任务粒度制约：在节点级或边级任务上，显式 `globals` 通道的相对增益可能不如本图级任务显著，且图本身若能进一步构造空间关系边或子图关系（作者在段末指出的构图前沿）可能带来比改网络结构更大的收益。
<a id="fig37"></a>
#### Fig37:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Into the Weeds` / `Other types of graphs (multigraphs, hypergraphs, hypernodes, hierarchical graphs)`，原图注为“Schematic of more complex graphs. On the left we have an example of a multigraph with three edge types, including a directed edge. On the right we have a three-level hierarchical graph, the intermediate level nodes are hypernodes.”，展示超越标准简单图的广义图结构扩展。
2. <font color="#ff0000">读法：</font> 左右双面板并列：
   - 左面板 `Multigraph`：底框图例 `Edge types` 列出三种边——蓝无向边、红无向边与带箭头的绿有向边；
   - 右面板三层层次图：左侧标注三层级 `Nodes`（底层）、`Hypernodes`（中层）、`Global node`（顶层），右侧虚线图例标注 `Node to hypernode edges`（点划线）与 `hypernode to global edges`（虚线）。
3. <font color="#ff0000">逐子图展开：</font>
   - 左面板 `Multigraph`：节点间共享多条异构边，同一节点对之间可同时存在蓝边、红边或绿色有向边，要求消息传递按边类型分别定义参数或路径；
   - 右面板三层层次图：底层 10 个普通节点划分为 3 个带彩底的局部社区/子图（浅黄、浅绿、浅紫）；每个子图经点划线向上汇聚到中层对应的 1 个超节点（共 3 个粗圈超节点，彼此间连成中层关系图）；3 个超节点再经灰色虚线向上汇总到顶层单一 `Global node`。
4. <font color="#ff0000">结构联系：</font> 右面板展示的层次超节点图直接推广了 `Fig29` 的“节点—全局”两层结构，在局部节点与全图主节点之间插入了可表达分子子结构或反应网络的中层超节点。
5. <font color="#ff0000">正文对应：</font> 对应 `## 7` 第一小节多重图 [32] 与嵌套/超节点图 [33, 34, 35]；注意正文同时介绍了超图（hypergraph [36]，一条超边连多节点），但本图未单独绘制超图面板。
6. <font color="#ff0000">结论与边界：</font> 证明消息传递范式可自然拓展至多关系与多层级图，但如何在这种异构多属性图上设计高效联合训练方案仍是开放问题（引用 [37, 38]）。
<a id="fig38"></a>
#### Fig38:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Into the Weeds` / `Sampling Graphs and Batching in GNNs`，原图注为“Four different ways of sampling the same graph. Choice of sampling strategy depends highly on context since they will generate different distributions of graph statistics (# nodes, #edges, etc.). For highly connected graphs, edges can be also subsampled.”，直观对比不同图采样策略如何从同一母图中切出截然不同的子图结构。
2. <font color="#ff0000">读法：</font> $2 \times 2$ 四联图，四个面板使用完全相同的 18 节点灰色无向母图；被采样保留的边以蓝色加粗显示，节点着色由各面板内置图例标示。
3. <font color="#ff0000">逐子图展开：</font>
   - 左上 `Random node sampling`：黄色为随机抽中的 `Sampled nodes`（3 个分散种子节点），橙色为与之相连的 `1-Degree neighbor`（共 7 个）；生成的子图由 3 个离散星形邻域拼成，局部覆盖广但连通度碎裂；
   - 右上 `Random walk sampling`：黄色标示沿随机游走路径依次访问的 `Visited nodes`（8 个），构成一条连通的蛇形路径子图，保持了长程连贯性但舍弃了路径旁侧分支；
   - 左下 `Random walk with neighborhood`：在随机游走 `Visited nodes`（黄色）基础上，额外纳入它们的 `1-Degree neighbor`（橙色），既保留长程游走主干又补全沿线 1-跳局部结构，但子图节点与边数显著膨胀；
   - 右下 `Diffusion Sampling`：从单一黄色 `Root node` 出发向外扩散得到棕色 `Diffused node`（7 个），抽取出围绕单中心的紧凑连通团块。
4. <font color="#ff0000">统计偏差观察：</font> 即使源自同一母图、抽取相近数量节点，四种策略得到的子图在连通分量个数、直径、节点度数分布与环路保留率上差异巨大；此外，处于子图边缘的邻居节点天然缺少外部连边，印证了正文“对边缘邻居必须屏蔽损失（mask loss）”的训练要求。
5. <font color="#ff0000">正文对应：</font> 对应 `## 7` 第二小节邻域扩展采样 [40]、随机游走/Metropolis 采样 [41] 以及超大图批处理框架 Cluster-GCN [42] 与 GraphSAINT [43]。
6. <font color="#ff0000">结论与边界：</font> 采样策略无绝对优劣，必须结合下游任务与图密度选择；对高稠密图还需额外对边子采样，而在分子等小图场景中通常按整图成批而不拆分子图。
<a id="fig39"></a>
#### Fig39:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Into the Weeds` / `Comparing aggregation operations`，原图注为“No pooling type can always distinguish between graph pairs such as max pooling on the left and sum / mean pooling on the right.”，以极简数值反例揭示单一基础聚合函数的表达力盲区。
2. <font color="#ff0000">读法：</font> 框内并列左右两组“图对”比较（共 4 个局部聚合星形子图，顶部输入邻居标量特征经箭头汇聚到底部目标节点 `?`），下方三行依次列出 `Max`、`Mean`、`Sum` 三种聚合的输出圆圈值，出现不可区分（两图输出完全相同）的行用粉红底条高亮警示。
3. <font color="#ff0000">逐组数值反例展开：</font>
   - 左组对比（邻居特征集 $\{2, 4\}$ vs $\{4, 4\}$）：
     - `Max`：左得 `4`、右得 `4`（粉红高亮失效——无法区分 $\{2, 4\}$ 与 $\{4, 4\}$）；
     - `Mean`：左得 `3`、右得 `4`（可区分）；
     - `Sum`：左得 `6`、右得 `8`（可区分）；
   - 右组对比（邻居特征集 $\{3, 3\}$ vs $\{3\}$，特征值相同但邻居个数不同）：
     - `Max`：左得 `3`、右得 `3`（粉红高亮失效）；
     - `Mean`：左得 `3`、右得 `3`（粉红高亮失效——因归一化抹除了邻居数量信息）；
     - `Sum`：左得 `6`、右得 `3`（唯一可区分）。
4. <font color="#ff0000">关键表达力洞见与严谨核对：</font>
   - `Max` 仅保留集合去重后的极值，既丢失多重度也丢失非极大值；`Mean` 保留了特征比例分布，但丢失邻域基数（度数规模）；`Sum` 同时保留了分布与基数信息，在这两对反例上均成功区分；
   - <font color="#ff0000">图注严谨性核对：</font> 观察原图注措辞“such as max pooling on the left and sum / mean pooling on the right”，此处存在明显笔误——右组图中粉红失效的是 `Max` 与 `Mean`（两者皆输出 `3`），而 `Sum` 分别输出 `6` 与 `3` 反而成功区分了右图对！不过从广义数学上讲，若构造 $\{2, 4\}$ 与 $\{3, 3\}$ 或 $\{6\}$，单一标量 `Sum` 同样存在不可区分图对（总和皆为 6），因此图注前半句“No pooling type can always distinguish between graph pairs”在一般意义下成立，但右图示例对应的失效项确为 `Max / Mean` 而非 `Sum / Mean`。
5. <font color="#ff0000">正文对应：</font> 对应 `## 7` 第四小节 `Comparing aggregation operations`（引用 GIN [44] 与 PNA [27]），并与 `Fig35` 实证微弱差异形成“理论判别上限 vs 单数据集实证”对照。
6. <font color="#ff0000">结论与边界：</font> 该反例直观说明为何实践中常用 `Sum` 或多聚合拼接缩放（如 PNA），但仅展示了 1 维标量单步聚合，高维连续向量经非线性映射后的单射性条件（如 GIN 定理）需进一步借助多重集理论分析。
<a id="fig40"></a>
#### Fig40:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Into the Weeds` / `GCN as subgraph function approximators`（空 figcaption），用架构示意图将 $k$ 层 1-跳 GCN 重新诠释为“$k$-子图词袋（Bag of k-subgraphs）”函数逼近器。
2. <font color="#ff0000">读法：</font> 自左向右流式结构，顶部灰标 `n-gram GNN`：最左为一张完整输入图（含双环与支链的橙色分子骨架）；大括号将其展开为中间一列标有 `Bag of k-subgraphs` 的 6 张重叠局部 $k$-跳子图（以各局部节点为视角截取）；随后经复合算子 $f \circ g_{V_k, E_k}$ 映射为右侧 6 条 `Subgraph Embeddings`（深浅橙棕条形向量）；最后再经子图级聚合函数 $g_{\text{subgraphs}}$ 汇总为单个输出 $y$。右下角图例注明 `update function` $f =$ 神经网络图标、`aggregation function` $g$。
3. <font color="#ff0000">数据流核查：</font>
   - 视角等价：左侧从整图抽取出所有半径 $k$ 的局部子图，对应现实中堆叠 $k$ 层 1-跳邻域查找后每个中心节点获得的 $k$-跳感受野；
   - 子图编码：$f \circ g_{V_k, E_k}$ 对每个 $k$-子图的节点集合 $V_k$ 与边集合 $E_k$ 执行聚合与非线性变换，生成对应的 `Subgraph Embeddings`；
   - 全局读出：$g_{\text{subgraphs}}$ 对全部子图嵌入再次执行置换不变聚合，得到整图预测 $y$。
4. <font color="#ff0000">计算复杂度对比：</font> 图中仅画出 6 个子图作示意，正如正文警示：实际图上显式枚举全部 `Bag of k-subgraphs` 会因组合爆炸而开销失控，而多层 GCN 在前向传播中通过共享中间节点表示动态隐式完成同样的局部子图逼近。
5. <font color="#ff0000">正文对应：</font> 对应 `## 7` 第五小节引用 N-Gram Graph [47] 与 GIN [44] 的理论视角，并呼应 `Fig1` 的 $k$-跳感受野扩展。
6. <font color="#ff0000">结论与边界：</font> 清晰架起了 GNN 与传统图核/子图计数方法的概念桥梁，但 GCN 的局部聚合实际形成的是“计算树（rooted subtree）”而非严格意义下区分所有同构子图（如环长计数）的精确子图嵌入。
<a id="fig41"></a>
#### Fig41:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Into the Weeds` / `Graph Attention Networks`，原图注为“Schematic of attention over one node with respect to it's adjacent nodes. For each edge an interaction score is computed, normalized and used to weight node embeddings.”，完整可视化图注意力机制（GAT）在单节点上的加权消息聚合流程。
2. <font color="#ff0000">读法：</font> 左右联动双模块架构：
   - 右模块（注意力得分计算）：底部绿框 `Keys` 展示当前中心节点（实心黄圆）的键向量，上方红框 `Queries` 并列展示中心节点自身及 3 个 1-跳邻居（1 实心黄圆 + 3 棕色/橙色/浅灰描边圆）的查询向量；两者交叉形成 4 个蓝色深浅各异的方格即 `Pairwise interaction scores`（方格越深代表成对得分越高）；随后向左经箭头 `Normalization (softmax)` 输出 4 个归一化标量权重 $w_1, w_2, w_3, w_4$；
   - 左模块（加权值聚合）：最左 5 节点图中从中心节点自身及 3 个 1-跳邻居引出 4 条带箭头的弧线，指向中部 `Values` 灰框内的 4 条对应条形向量，右侧分别乘以来自 softmax 的权重 $w_1, w_2, w_3, w_4$（注意权重文字颜色与方格深浅呼应，第 3 项与第 2 项较深，第 1 与第 4 项较浅）；随后向下经 `Aggregation` 汇总输出底部的 `Updated node`。
3. <font color="#ff0000">逐步骤与维度核查：</font>
   - 成对打分：对中心节点与包含自身在内的 4 个参与节点两两应用标量打分函数 $f(node_i, node_j)$（常见为线性投影至 query/key 后内积，见 `Eq5`）；
   - 归一化：经 softmax 将 4 个交互得分转为和为 1 的正权重 $w_1, w_2, w_3, w_4$，使模型将注意力聚焦在任务最相关邻居上；
   - 加权聚合：用 $w_1 \dots w_4$ 对 4 条 `Values` 向量加权求和得到更新后的中心节点向量，全图所有节点并行执行。
4. <font color="#ff0000">细节核对：</font> 观察右模块 `Keys` 与 `Queries` 的标签放置：通常以中心节点作 Query 去查询全部邻居 Keys，本图将单中心节点标为 `Keys`、将 4 个待权衡邻域节点标为 `Queries`；由于对称内积下两角色在单次标量计算中对称，该命名调换不影响加权求和的置换不变性，但在对照标准 Transformer/GAT 文献实现时需留意角色对应。另图中包含中心节点自身（自环）作为 4 个参与项之一。
5. <font color="#ff0000">正文对应：</font> 对应 `## 7` 第八小节 `Eq5`、GAT [53]、Set Transformers [54] 及“Transformer 等于全连接图上的 GAT [55]”的统一观点。
6. <font color="#ff0000">结论与边界：</font> 本图准确呈现了单头图注意力的核心机制，未画出多头注意力（multi-head）拼接/平均、边特征参与打分或缩放因子细节；注意力权重 $w_1 \dots w_4$ 反映聚合系数大小，用作因果解释时须结合专门归因评测验证。
<a id="fig42"></a>
#### Fig42:
1. <font color="#ff0000">位置与目的（导读补号）：</font> 位于 `Into the Weeds` / `Graph explanations and attributions`，原图注为“Schematic of some explanability techniques on graphs. Attributions assign ranked values to graph attributes. Rankings can be used as a basis to extract connected subgraphs that might be relevant to a task.”，展示节点归因、边归因与关键子图提取三类图可解释性输出的关系。
2. <font color="#ff0000">读法：</font> 呈倒三角三面板布局，均基于同一张含六元环与支链的 11 节点分子样图：上左 `Attribution over nodes`、上右 `Attribution over edges`，两者下方均以宽灰箭头汇向底部 `Relevant subgraph extraction`。
3. <font color="#ff0000">逐子图展开：</font>
   - 上左 `Attribution over nodes`：所有边保持黑色细线，各个节点按归因重要性排序填充不同深浅的绿色——左侧六元环全部 6 个节点及右下端 1 个节点呈深绿高亮，其余支链节点呈浅绿或白色；
   - 上右 `Attribution over edges`：所有节点保持空心白色，各条边按重要性涂成不同深浅绿色——左侧六元环周围 6 条边及右侧两条连边被显著高亮；
   - 下中 `Relevant subgraph extraction`：基于上述节点或边重要性排序筛选连通高分区域，最终抽取出左侧完整的深绿六元环作为驱动模型预测的关键子图（对应 GNNExplainer [57] 等方法目标）。
4. <font color="#ff0000">方法差异对比：</font> 节点归因与边归因在细粒度上可能突出零散高分元素（如上左图右下角孤立的深绿节点与上右图右上侧短边），而子图提取进一步施加连通性或稀疏性约束，过滤零散噪声并输出人类化学/领域专家可直接判读的完整功能基团（六元环）。
5. <font color="#ff0000">正文对应：</font> 对应 `## 7` 第九小节化学分子功能子图归因 [56]、GNNExplainer [57]、GCN 可解释性方法 [58] 及作者团队的合成图归因基准工作 [59]。
6. <font color="#ff0000">结论与边界：</font> 本图清晰区分了属性级排序归因与连通子图提取，但归因高亮仅代表某一解释算法估计的局部敏感度，不自动证明模型学到了真实因果机制，必须通过可重复的基准评测（如 [59]）检验解释方法自身的保真度。
# Overall Review

<font color="#ff0000">阅读范围与证据核查声明：</font> 本篇严格执行指定阅读范围——精读了全部非实验正文（开篇导论、`Graphs and where to find them`、`What types of problems have graph structured data?`、`The challenges of using graphs in machine learning`、`Graph Neural Networks`、`Into the Weeds` 与替代结论 `Final thoughts`）、全部 5 条正文数学关系（`Eq1`–`Eq5`），以及全部 43 项正文图表（`Fig1`–`Fig42` 与 `Table1`，完整覆盖实验章的 `Fig31`–`Fig36`）；按要求跳过了独立实验章 `GNN playground`（含 `Some empirical GNN design lessons`）的剩余非图表文字以及文末附录区（致谢、评审链接、参考文献全文与版权条款）。以下六项通篇评价已回查本地 PDF 与离线 HTML 全部可访问实证证据、代数推导与边界限制。
- <font color="#ff0000">主要贡献：</font> 作为 Distill 交互式教学综述，本文不以提出新算法或刷新公开榜单 SOTA 为目标，核心贡献体现在两点：（1）**组件化渐进架构地图**：整合 Gilmer 等（2017）的 MPNN 与 Battaglia 等（2018）的 Graph Nets 图示体系，沿着“图属性 $V, E, U$ 与稀疏邻接表 $O(n_{edges})$ → 图独立层（`Fig18`）→ 预测池化路由（`Fig19`–`Fig24`）→ 1-跳节点消息传递 GCN（`Fig26`）→ 边表示联合更新 MPNN / Weave（`Fig27`–`Fig28`）→ 全局主节点 Graph Nets 与节点条件化（`Fig29`–`Fig30`）”一步步拆清各模块解决的具体瓶颈，并配合 10 个 `Into the Weeds` 专题串联起矩阵乘法/图游走（`Eq1`–`Eq4`）、GAT 与 Transformer 统一视角（`Eq5`、`Fig41`）、聚合表达力（`Fig39`）、大图采样（`Fig38`）、可解释性（`Fig42`）与图生成等现代全景；（2）**可交互设计空间实证直觉**：在 Leffingwell 分子气味数据集（`pungent` 二分类）上构建浏览器端 TensorFlow.js 交互沙盒（`Fig31`）与多维设计空间统计图表（`Fig32`–`Fig36`），实证揭示了小分子图级任务中“跨属性消息传递丰富度（尤其开启全局主节点 `globals`）对测试集 AUC 中位数提升最显著（从 `None` 约 $0.626$ 升至全开约 $0.778$）”、“高参数效率（约 $3\text{k}$ 参数即可达高分）”、“2 层触顶而 4 层下界因信息稀释回落”以及“`sum`/`mean`/`max` 差距微弱”等一手经验现象。
- <font color="#ff0000">技术优点：</font> 第一，**视觉与代数双线对齐极强**：全篇从 `Fig18` 开始固定 $U_n, V_n, E_n$ 三通道图示语法，每次只增量点亮一条跨通道池化连线即可精准区分 Graph Independent、GCN、MPNN、Weave 与 Graph Nets，同时用 `Eq1`–`Eq4` 把稀疏邻域消息传递精确落到二值矩阵乘法 $B = AX$ 与 $k$-步游走计数 $A^k$ 上，消除了工程实现与图论直觉之间的割裂。第二，**克制诚实的实证呈现**：在 `Fig32`–`Fig36` 中同时展示个体模型散点与分组箱线图，正面暴露反例（小参数、小维度、2 层反而拿到全场最高 AUC 约 $0.838$）与下界恶化现象，且不把单一小分子数据集的规律吹嘘为普适定论，明确提醒设计选择依赖数据与图构造方式。第三，**多模态横向类比清晰**：将图像网格、文本链/Transformer 全连接图、CNN 全局平均池化与图的关系归纳偏置并置对照，显著降低了跨领域读者的迁移理解成本。
- <font color="#ff0000">潜在不足：</font> 按证据来源区分四类限制：（1）**作者明确指出的领域瓶颈**：未在简单消息传递框架下解决的开放问题包括非局部路径/结构概念的表达困难、构图特征化（加入空间关系或子图关系）、超大图采样引入的统计分布偏差与内存瓶颈、无通用最优聚合函数以及多属性图训练；（2）**实验范围与设计局限（基于可访问原文与 `Fig31`–`Fig36` 核查）**：全部实证评估仅基于单一小分子二分类数据集（Leffingwell `pungent` 气味预测），缺乏节点级（如引文网）与边级（如链接预测/场景图）的对应设计空间对照，亦未报告多种子方差、显著性检验、训练耗时或对 `Concatenation`/`Linear+Add`/`FiLM`（`Fig30`）与 `Weave`/`Node-Then-Edge`/`Edge-Then-Node`（`Fig28`）的消融对比；（3）**理论深度与数学严谨度边界**：省略了谱图卷积与拉普拉斯特征分解（委托给姊妹篇 [1]）、未形式化陈述 1-WL 同构测试与过平滑谱收敛定理，且在局部存在若干印刷或表述不严谨处（核查发现：`Eq2` 误排 `\dot X`、`Eq3` 末项漏下划线且把游走 walk 混称为 path、正文写 $p_{E_n \to V_n}$ 与图用 $\rho_{E_n \to V_n}$ 不一致、`Fig12` 称 `John A` 而正文称 `John H`、Playground 正文列 `Fluorine` 而 `Fig31` 图例为 `Sulphur` 且节点维度下拉框与 `Fig33` 横轴略有差异、`Fig39` 图注将右图失效的 `Max/Mean` 误写作 `sum/mean`）；（4）**架构表述留白**：正文虽把邻接表承接为“置换不变格式”，但未显式区分图级**置换不变性**与节点/边级**置换等变性**，亦未写明训练损失、优化器与自环/度归一化细节。
- <font color="#ff0000">相关工作定位：</font> 本文在图深度学习文献谱系中扮演“空间域消息传递全景入口”角色：上游直接承袭 Scarselli 等（2009）[2] 的早期 GNN 概念、Gilmer 等（2017）[18] 的 MPNN 框架、Kearnes 等（2016）[21] 的 Weave 分子图卷积与 Battaglia 等（2018）[19] 的 Graph Nets 关系归纳偏置统一理论；横向与同期 Distill 姊妹篇 *Understanding Convolutions on Graphs* [1]（偏重图像卷积向图谱/空域卷积推广）形成互补，并与 Dwivedi 等（2020）[25] 及 You 等（2020）[26] 的 GNN 基准与设计空间实证研究相呼应；在 `Into the Weeds` 中精准锚定了表达力理论（GIN [44]、PNA [27]、N-Gram Graph [47]）、可扩展训练（Cluster-GCN [42]、GraphSAINT [43]）、注意力与 Transformer 统一（GAT [53]、Set Transformer [54]、Joshi [55]）、可解释性（GNNExplainer [57]、归因评测 [59]）及图生成（GraphVAE [60]、GraphRNN [61]、SELFIES [63]）等关键支脉。
- <font color="#ff0000">启发与延伸：</font> 基于本文实证与机制分析，有四条有明确依据的延伸研究与实践方向：（1）**以图构造（Graph Construction）为核心的建模杠杆**：如作者在 `Fig36` 后强调，相比反复微调层数或聚合算子，向图中注入更有信息量的显式边/空间关系/超节点或跨子图连接，往往能从根本上提升消息传递上限；（2）**面向大直径图的远距通信与防稀释设计**：小分子 2 层即触顶、4 层下界已现稀释，对长程依赖或大直径图应结合全局主节点（`Fig29`）、残差/跳跃知识连接（Jumping Knowledge [30]）或稀疏-全连接混合图注意力（Graph Transformer 路线）缓解信息压缩瓶颈；（3）**跨任务粒度的公平设计空间复验**：在节点级（高偏斜度数社交/引文网）与边级任务上复现类似 `Fig32`–`Fig36` 的系统消融，验证 `globals` 主节点与 `sum`/`mean`/`max` 的收益是否随任务粒度与度分布发生反转；（4）**把可解释性归因作为模型调试闭环**：借助 `Fig42` 所示的合成图基准与子图提取检验 GNN 是否真正利用了因果化学/拓扑结构，而非依赖节点度数等数据集伪相关。
- <font color="#ff0000">适合谁读：</font> 本篇非常适合具备基础神经网络直觉（了解 MLP、CNN、RNN、Transformer 与基本矩阵乘法）但刚接触图学习的机器学习研究者、研究生及工程师作为第一篇 GNN 精读入口，尤其适合希望快速打通“稀疏图张量表示 → GCN / MPNN / Graph Nets / GAT 统一关系 → 实战超参直觉”的读者；对已经熟悉谱图理论、1-WL 表达力证明或前沿 Equivariant GNN / Graph Transformer 的资深研究者而言，本文不含新理论定理与完整工程复现代码，主要价值在于作为清晰的结构化知识索引、教学可视化范本及审视早期 MPNN/Graph Nets 演进脉络的参考锚点。
