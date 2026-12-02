---
title: "Attention Is All You Need"
short_name: "Transformer"
year: 2017
venue: "NeurIPS 2017"
arxiv: "1706.03762"
category: "Foundations"
topics:
  - Transformer
  - 注意力机制
  - 序列建模
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 待确认
repro_status: 未复现
tags:
  - 类型/论文精读
  - 论文/经典基础
  - 论文/序列与语言
---

# Attention Is All You Need

# First Time

## 1.Title & Authors
标题原文：Attention Is All You Need。
自然中文译法：注意力机制就是全部所需（中文学界常直译为“注意力就是你所需要的一切”）。
研究对象与任务：本研究面向神经序列转换（sequence transduction），实证评测聚焦英语到德语与英语到法语的神经机器翻译任务，核心目标是设计替代循环神经网络（RNN）与卷积神经网络（CNN）的通用序列建模架构。
关键词解析：“Attention”指向将查询与键值对映射为加权值输出的注意力计算机制；“Is All You Need”构成鲜明的架构主张，宣称仅依靠注意力机制（搭配逐位置前馈网络、残差连接、层归一化与位置编码）即可完成编码器—解码器序列转换，彻底取消时间步循环与卷积算子。
核心主张：<font color="#ff0000">标题主张完全以自注意力与交叉注意力取代循环和卷积，在提升机器翻译质量的同时大幅增强训练并行度并压缩训练算力开销。</font>在本文实验语境中，该主张仅在 WMT 2014 英德、英法机器翻译基准上得到直接实证；非文本模态、超长序列处理与非自回归解码均留在结论展望，尚未在正文验证。
作者、署名顺序与贡献分工：本篇对应第 31 届神经信息处理系统大会正式会议论文集版本（NIPS 2017）。八位作者依次为 Ashish Vaswani（Google Brain）、Noam Shazeer（Google Brain）、Niki Parmar（Google Research）、Jakob Uszkoreit（Google Research）、Llion Jones（Google Research）、Aidan N. Gomez（University of Toronto，研究工作完成于 Google Brain 期间）、Łukasz Kaiser（Google Brain）、Illia Polosukhin（研究工作完成于 Google Research 期间）。原文脚注明确声明八位作者同等贡献且署名顺序随机排列，不可按先后排位推断贡献权重，并逐一记载具体分工：
- Jakob Uszkoreit 首先提出以自注意力取代 RNN 的设想，并发起验证工作。
- Ashish Vaswani 与 Illia Polosukhin 共同设计并实现首批 Transformer 模型，Ashish 深度参与研究各方面。
- Noam Shazeer 提出缩放点积注意力、多头注意力与无参数位置表示，参与几乎全部核心细节。
- Niki Parmar 在早期代码库与 `tensor2tensor` 中设计、实现、调优并评测大量模型变体。
- Llion Jones 实验多种新颖变体，负责早期代码库、高效推理与可视化工作。
- Łukasz Kaiser 与 Aidan N. Gomez 负责设计并实现 `tensor2tensor` 框架，替代早期代码库，显著改善实验结果并加速研究迭代。
由本文引文可核实，团队此前已围绕相关技术路线发表可分解注意力模型（Parikh 等，Jakob Uszkoreit 为共同作者）、稀疏门控混合专家层（Shazeer 等）与 Neural GPU / Extended Neural GPU（Kaiser 等），本文是将全注意力思路与大规模工程基础设施结合的成果。

## <font color="#ff0000">2.Abstract</font>
按原文 6 句顺序逐句精读摘要：
句 1（研究背景）：当时占据主导地位的序列转换模型普遍构建在复杂的循环神经网络（RNN）或卷积神经网络（CNN）之上，并包含编码器（encoder）与解码器（decoder）两部分。该句界定论文要挑战的既有主流范式。
句 2（既有机制线索）：紧承句 1，指出当时表现最好的序列转换模型通常还会通过注意力机制连接编码器与解码器。这说明注意力已被验证为提升翻译质量的关键桥梁，但在既有体系中仍附属在循环或卷积主干之上。
句 3（核心方法提出）：<font color="#ff0000">针对前两句呈现的复杂结构依赖，作者提出简洁的新网络架构 Transformer，完全基于注意力机制，彻底摒弃循环与卷积。</font>此处明确将注意力从辅助组件提升为整个编码器与解码器的唯一序列交互骨架。
句 4（综合实证结论）：在两项机器翻译任务上的实验表明，Transformer 在翻译质量上更优，同时具备更高并行度且所需训练时间显著减少。该句给出质量与效率同步改善的定性判断，具体比较对象与硬件条件需对照正文第 5 节与第 6 节核实。
句 5（WMT 2014 英德量化结果）：模型在 WMT 2014 英德翻译任务上取得 28.4 BLEU，较此前已知最佳结果（包含多模型集成 ensembles）高出超过 2 BLEU。对照正文 Table2，此前最强单模型 MoE 为 26.03 BLEU，此前最强集成模型 ConvS2S Ensemble 为 26.36 BLEU，Transformer (big) 单模型净胜最强集成模型 2.04 BLEU。
句 6（WMT 2014 英法量化结果与算力成本）：在 WMT 2014 英法翻译任务上，模型在 8 块 GPU 上训练 3.5 天后达到 41.0 BLEU，刷新单模型最优纪录，而其训练算力仅为文献中最佳模型的一小部分。对照正文 Table2 与第 6.1 节，该 41.0 BLEU 高于所有已发表单模型（此前最高 MoE 为 40.56），对应估算训练成本为 $2.3 \cdot 10^{19}$ FLOPs，不足此前单模型最优基线四分之一；但低于此前两项多模型集成（GNMT + RL Ensemble 41.16、ConvS2S Ensemble 41.29），且摘要未披露训练所用 GPU 型号（正文第 5.2 节写明为 8 块 NVIDIA P100）与评估时的检查点平均策略（正文第 6.1 节写明取最后 20 个检查点平均）。
摘要四要素提炼：

| 要素 | 内容 |
|---|---|
| 问题 | 主流序列转换模型依赖复杂的 RNN 或 CNN 编码器—解码器结构，存在训练时序串行受限或长距离依赖建模成本高的问题。 |
| 方法 | 提出仅基于注意力机制的编码器—解码器架构 Transformer，完全移除循环与卷积结构，组合缩放点积多头注意力、逐位置前馈网络、残差层归一化与正弦余弦位置编码。 |
| 结果 | 在 WMT 2014 `newstest2014` 英德任务上达 28.4 BLEU（超越既有全部单模型与集成模型逾 2 BLEU）；在 WMT 2014 英法任务上用 8 块 GPU 训练 3.5 天达 41.0 BLEU（单模型最优，训练算力远低于文献最佳模型）。 |
| 意义 | 证明在神经机器翻译上无需循环或卷积即可凭纯注意力机制同时刷新单模型精度与训练效率；由此可推断纯注意力骨架具备向其他序列与跨模态任务泛化的潜力，但本文仅在两项文本翻译基准完成实证。 |

## <font color="#ff0000">3.Conclusion</font>
原文设有独立结论节 `7 Conclusion`，位于 `6 Results` 之后、`Acknowledgements` 与 `References` 之前，共四段，按段拆解如下：
第 1 段（方法定位总结）：重申本文提出 Transformer，作为首个完全基于注意力的序列转换模型，用多头自注意力替代编码器—解码器架构中最常用的循环层。
第 2 段（性能与速度总结）：<font color="#ff0000">概括 Transformer 在翻译任务上比循环与卷积架构训练显著更快，并在 WMT 2014 英德与英法两项任务均取得新的最优水平，其中在英德任务上最佳单模型超越此前报道的全部集成模型。</font>核对摘要与 Table2 可见，此处对英法任务的措辞略有放宽：摘要明确限定为“单模型最优（single-model state-of-the-art）”41.0 BLEU，Table2 显示多模型集成 ConvS2S Ensemble（41.29）与 GNMT + RL Ensemble（41.16）仍高于 Transformer (big) 的 41.0，而结论中仅点明英德任务超越全部集成，未再次写出英法任务的“单模型”限定词。
第 3 段（未来研究方向与隐含局限）：作者规划三条后续方向，同时反向暴露出当前架构的两类结构边界。其一，将 Transformer 推广至文本以外的输入输出模态（图像、音频、视频）；其二，研究局部受限注意力（local, restricted attention）以高效处理超大规模输入输出，反映标准全局自注意力在极长序列下计算开销过高；其三，探索降低生成过程串行度的方法，对应本文解码器推理阶段仍为逐词元自回归生成的客观限制。
第 4 段（开源实现）：给出训练与评测代码仓库地址 `https://github.com/tensorflow/tensor2tensor`。
方法局限性：结论未专设局限性小节，未在结论中讨论位置编码外推假设尚未实证验证、训练对学习率预热与正则化超参数敏感以及 NIPS 2017 正式版正文未附注意力可视化附录等问题。

## 4.Analogy
可将 Transformer 的序列转换过程类比为“多人并行圆桌翻译工作坊”，对照传统 RNN 的“接力传话流水线”：
场景中的困难（对应研究问题）：在接力传话流水线（RNN）中，译员必须按词顺序把第一个词的笔记传给第二位、再传给第三位，前一位没算完后一位只能空等（时序串行依赖导致训练难以并行）；如果一句长话首尾存在语法呼应，信息必须经过几十次转手才会衰减失真（最大路径长度为 $O(n)$）。改用局部窗口扫描（CNN）虽然能同时开多台机器，但每次只能看相邻几个词，远隔句首和句尾的词仍要叠很多层才能接上线。
场景中的新做法（对应核心机制）：<font color="#ff0000">Transformer 把整句源文一次性摊在圆桌上，让每个词同时环视全桌所有词并按相关性汇总信息（自注意力），且同时派出 8 位分工不同的专员（多头注意力）各自关注指代、动词搭配、长距离修饰等不同子空间。</font>因为桌上的词同时入座没有先后顺序，先给每个词贴上一张带波形刻度的座位号牌（正弦余弦位置编码）；进入翻译起草区（解码器）时，在草稿纸右侧立一块遮挡板（因果掩码），保证写第 $i$ 个译词时只能看已写完的前文以及圆桌上完整的源文笔记（编码器—解码器交叉注意力）。
场景中的改善（对应实验结果）：训练阶段整句所有位置可一次性并行处理，8 块 P100 GPU 上 12 小时训完基础版、3.5 天训完大型版，同时把 WMT 2014 英德推到 28.4 BLEU、英法推到 41.0 BLEU。
补充说明：圆桌并行对应编码器前向计算与解码器训练期（教师强制并行）；推理生成译文时解码器仍逐词自回归生成。此外，两两注意力计算的开销随序列长度平方增长，超长输入仍受算力与显存制约。

# Second Time

## 1.Introduction
原文第 `1 Introduction` 节聚焦神经序列建模与序列转换的核心瓶颈，为取消循环结构建立动机。
问题背景与循环模型瓶颈：RNN（尤其是 LSTM 与门控循环网络 GRU）已确立为语言建模与机器翻译等序列转换任务的主流框架，主流系统普遍采用循环编码器—解码器结构。循环模型沿输入与输出符号位置分解计算，将位置直接对齐到计算时间步，按位置 $t$ 依次以先前隐状态 $h_{t-1}$ 与当前位置输入计算当前隐状态 $h_t$。这种内生串行性导致单个训练样本内部无法并行计算；当序列变长时，显存约束又会限制跨样本批处理规模，训练吞吐受阻。即便前人通过分解技巧或条件计算（如 MoE）提升了计算效率并改善了性能，串行计算的根本约束依然未解除。
既有注意力机制的局限：注意力机制已成为多种序列建模与转换模型的核心组件，能够无视输入或输出序列中的距离建立依赖关系。但在几乎所有既有工作中（除极少数如可分解注意力外），注意力机制仍与循环网络绑定使用，未能摆脱循环主干的并行瓶颈。
本文方案与效率主张：<font color="#ff0000">作者提出 Transformer，彻底摒弃循环结构，完全依靠注意力机制刻画输入与输出之间的全局依赖。</font>由此换来显著更高的并行度，仅在 8 块 P100 GPU 上训练最短 12 小时（即 base 模型的 100,000 步）即可在 WMT 2014 英德翻译上超越全部既往模型并刷新纪录。本章将问题收束到“如何在保持全局依赖建模能力的同时消除序列内串行计算”，下一节随即梳理卷积并行方案与既有自注意力工作，明确本文的定位。

## 2.Background
原文第 `2 Background` 节把 Transformer 放入“降低串行计算”与“自注意力”两条既有研究脉络中对比定位。
与卷积序列模型的路径长度对比：Extended Neural GPU、ByteNet 与 ConvS2S 同样以减少串行计算为目标，采用 CNN 作为基础模块对所有输入输出位置并行计算隐表示。但卷积核视野受限，连接任意两个位置所需的操作步数随距离增长——ConvS2S 呈线性增长，ByteNet（借助空洞卷积）呈对数增长，从而增加了学习远距离依赖的难度。Transformer 将任意两位置交互的操作步数压缩至常数 $O(1)$；作者同时坦承其代价是注意力加权平均会降低有效分辨率（effective resolution），并预告将在第 3.2 节通过多头注意力抵消该效应。
自注意力与记忆网络的前置脉络：自注意力（self-attention，又称 intra-attention）在同一序列内部关联不同位置以计算序列表示，此前已在阅读理解、抽取/抽象式摘要、文本蕴涵与任务无关句子表示上取得成功。端到端记忆网络（End-to-end memory networks）则采用循环注意力而非与序列对齐的循环结构，在简单语言问答与语言建模上表现良好。
本文的差异化定位：<font color="#ff0000">据作者所知，Transformer 是首个完全依赖自注意力计算输入与输出表示、且完全不使用序列对齐 RNN 或卷积的序列转换模型。</font>此处明确区分了“在特定理解任务中局部引入自注意力”与“构建端到端全注意力编码器—解码器转换架构”的界限，顺势引出第 3 节的完整架构设计。

## <font color="#ff0000">3.Model Architecture</font>
原文第 `3 Model Architecture` 节完整定义 Transformer 的宏观编码器—解码器框架与五大核心组件（第 3.1 至 3.5 节）。
整体输入输出与自回归协议：遵循主流序列转换范式，编码器将输入符号表示序列 $(x_1, \dots, x_n)$ 映射为等长连续表示序列 $\mathbf{z} = (z_1, \dots, z_n)$；给定 $\mathbf{z}$，解码器每次生成一个符号，逐步产出输出序列 $(y_1, \dots, y_m)$。在每一步生成中模型均为自回归（auto-regressive），把此前已生成的符号作为额外输入预测下一个符号。Transformer 的编码器与解码器均由堆叠的自注意力层与逐位置全连接前馈层组成，整体拓扑见 [Fig1 精读](#fig1)，核心注意力模块内部结构见 [Fig2 精读](#fig2)。
第 3.1 节（Encoder and Decoder Stacks）：编码器由 $N = 6$ 个结构完全相同、参数独立的层堆叠而成，每层包含两个子层：第一子层为多头自注意力机制，第二子层为逐位置全连接前馈网络。解码器同样由 $N = 6$ 个相同层堆叠而成，在编码器两个子层之间插入第三个子层，对编码器栈输出 $\mathbf{z}$ 执行多头交叉注意力；同时修改解码器自注意力子层，阻止任意位置关注其后续位置。该掩码配合“输出嵌入右移一位（offset by one position）”的输入构造，严格保证位置 $i$ 的预测只能依赖严格小于 $i$ 的已知输出。
公式推导 1（第 3.1 节无编号式，子层残差与层归一化）：
$$
\mathrm{LayerNorm}(x + \mathrm{Sublayer}(x))
$$
1. 定位与目的：第 3.1 节定义编码器与解码器中每个子层的统一包装形式，用于稳定深层残差栈的梯度传播与特征尺度。
2. 直觉与变量属性：$x$ 为进入该子层的表示向量（维度 $d_{\mathrm{model}} = 512$），$\mathrm{Sublayer}(x)$ 为多头注意力或逐位置前馈网络本身的输出（训练期经第 5.4 节残差 Dropout 后再与 $x$ 相加）。
3. 运算步骤与结构含义：先将子层变换结果与恒等输入 $x$ 逐元素相加形成残差连接，再对相加结果施加层归一化 $\mathrm{LayerNorm}(\cdot)$（属于 Post-LN 结构）。
4. 维度与边界条件：残差相加要求输入 $x$ 与输出 $\mathrm{Sublayer}(x)$ 维度完全相等，因此正文规定模型中所有子层以及词嵌入层均输出 $d_{\mathrm{model}} = 512$（big 模型为 $1024$）。原文引用 Ba 等人的 Layer Normalization 论文，未在正文展开均值、方差与可学习仿射参数细节。
5. 训练与推理作用：残差捷径缓解深层堆叠中的梯度衰减，层归一化抑制激活幅值漂移；配合第 5.3 节学习率预热保证 Post-LN 结构稳定收敛。
6. 设计说明：该式采用 Post-LN 残差归一化结构，正文未提供 Post-LN 与 Pre-LN 的对照消融。
第 3.2.1 节（Scaled Dot-Product Attention）：注意力函数将查询向量与一组键值对映射为输出向量，输出是对所有值的加权和，权重由查询与对应键的兼容性函数计算。实际计算中将多组查询、键、值分别打包为矩阵 $Q$、$K$、$V$，并行求得输出矩阵。
公式推导 2（第 3.2.1 节 Eq. (1)，缩放点积注意力）：
$$
\mathrm{Attention}(Q, K, V) = \mathrm{softmax}\left(\frac{QK^T}{\sqrt{d_k}}\right)V
$$
1. 定位与目的：第 3.2.1 节 Eq. (1) 是 Transformer 的核心算子，同时承担编码器自注意力、解码器掩码自注意力与编解码器交叉注意力，对应 [Fig2 精读](#fig2) 左图。
2. 直觉与变量属性：$Q$ 的每一行是维度为 $d_k$ 的查询向量，$K$ 的每一行是维度为 $d_k$ 的键向量，$V$ 的每一行是维度为 $d_v$ 的值向量；$QK^T$ 逐对计算所有查询与所有键的内积相似度，除以 $\sqrt{d_k}$ 抑制幅值膨胀，沿每行施加 $\mathrm{softmax}$ 得到非负且和为 $1$ 的注意力权重矩阵，再右乘 $V$ 完成对值向量的加权聚合。
3. 运算分解与掩码机制：在编码器自注意力中，查询数与键数均为序列长度 $n$；在编码器—解码器交叉注意力中，查询数为当前目标序列长度，键数与值数为编码器输出长度 $n$。据此，$Q$ 形状为（查询数 $\times d_k$），$K^T$ 形状为（$d_k \times$ 键数），$QK^T / \sqrt{d_k}$ 形状为（查询数 $\times$ 键数），与 $V$（键数 $\times d_v$）相乘得输出形状（查询数 $\times d_v$）。在解码器自注意力中（第 3.2.3 节），在送入 $\mathrm{softmax}$ 前将所有对应非法未来连接的分数置为 $-\infty$，由于 $\exp(-\infty) = 0$，非法位置权重严格归零且合法位置间的相对比例不变。
4. 与加性注意力的比较条件：点积注意力与加性注意力（用单隐藏层前馈网络计算兼容性）理论复杂度同阶，但点积注意力可直接调用高度优化的矩阵乘法库，在实际运行速度与显存占用上显著更优。
5. 训练与推理作用：训练期对整句矩阵 $Q, K, V$ 一次性并行计算全部位置输出；推理期解码器仅对新生成位置的查询（或已生成前缀）与历史键值计算，实现跨任意距离一步信息聚合。
6. 设计说明：缩放因子 $1/\sqrt{d_k}$ 针对大 $d_k$ 下无缩放点积落后于加性注意力的现象提出，其方差解释见紧随其后的脚注 4 推导。
公式推导 3（第 3.2.1 节脚注 4，点积方差随 $d_k$ 增长与缩放依据）：
$$
q \cdot k = \sum_{i=1}^{d_k} q_i k_i
$$
1. 定位与目的：第 3.2.1 节脚注 4 解释为何 $d_k$ 较大时未缩放点积会把 $\mathrm{softmax}$ 推入极小梯度饱和区，以及为何缩放系数恰取 $1/\sqrt{d_k}$ 而非 $1/d_k$。
2. 假设与变量属性：设查询向量 $q$ 与键向量 $k$ 的各分量 $q_i, k_i$（$i = 1, \dots, d_k$）为相互独立的随机变量，且满足 $\mathbb{E}[q_i] = \mathbb{E}[k_i] = 0$、$\mathrm{Var}(q_i) = \mathrm{Var}(k_i) = 1$。
3. 逐步严格推导（保留原记号）：
   第一步，求单分量乘积与点积的期望。由 $q_i$ 与 $k_i$ 独立，得 $\mathbb{E}[q_i k_i] = \mathbb{E}[q_i]\mathbb{E}[k_i] = 0$；再由期望线性性得：
   $$
   \mathbb{E}[q \cdot k] = \sum_{i=1}^{d_k} \mathbb{E}[q_i k_i] = 0
   $$
   第二步，求单分量乘积方差。利用方差定义及独立性得：
   $$
   \mathrm{Var}(q_i k_i) = \mathbb{E}[(q_i k_i)^2] - (\mathbb{E}[q_i k_i])^2 = \mathbb{E}[q_i^2]\mathbb{E}[k_i^2] - 0 = (\mathrm{Var}(q_i) + (\mathbb{E}[q_i])^2)(\mathrm{Var}(k_i) + (\mathbb{E}[k_i])^2) = 1 \cdot 1 = 1
   $$
   第三步，求点积总方差。因各项 $q_i k_i$ 随索引 $i$ 相互独立，方差可加：
   $$
   \mathrm{Var}(q \cdot k) = \sum_{i=1}^{d_k} \mathrm{Var}(q_i k_i) = \sum_{i=1}^{d_k} 1 = d_k
   $$
   第四步，施加 $1/\sqrt{d_k}$ 缩放后的分布：
   $$
   \mathbb{E}\left[\frac{q \cdot k}{\sqrt{d_k}}\right] = 0, \qquad \mathrm{Var}\left(\frac{q \cdot k}{\sqrt{d_k}}\right) = \frac{1}{d_k}\mathrm{Var}(q \cdot k) = 1
   $$
4. 边界条件与隐含假设：上述推导严格依赖各分量零均值、单位方差与相互独立。若改用 $1/d_k$ 缩放，方差将收缩为 $1/d_k$，随 $d_k$ 增大反而导致注意力权重过度趋近均匀分布；取 $1/\sqrt{d_k}$ 使标准差恒为 $1$，与 $d_k$ 解耦。
5. 对优化的作用：当 $q \cdot k$ 标准差为 $\sqrt{d_k}$ 时，较大 $d_k$ 会令最大输入分量远大于其余分量，使 $\mathrm{softmax}$ 输出趋近独热分布、雅可比矩阵元素逼近 $0$ 从而梯度消失；缩放至单位方差使梯度保持在有效区间。
6. 适用条件：训练过程中学习得到的 $q$ 与 $k$ 并不严格满足独立同分布与零均值单位方差假设，该推导提供一阶方差尺度直觉。
第 3.2.2 节（Multi-Head Attention）：作者发现与其在完整的 $d_{\mathrm{model}}$ 维上只做一次注意力，不如用 $h$ 组不同的可学习线性投影分别将查询、键、值映射至 $d_k$、$d_k$、$d_v$ 维，在各投影子空间并行执行缩放点积注意力，最后将各头输出拼接并经线性投影合并，对应 [Fig2 精读](#fig2) 右图。<font color="#ff0000">多头注意力的核心价值在于允许模型在单层内同时从不同位置的不同表示子空间汇总信息，克服单头加权平均造成的有效分辨率下降。</font>
公式推导 4（第 3.2.2 节无编号式，多头注意力）：
$$
\mathrm{MultiHead}(Q, K, V) = \mathrm{Concat}(\mathrm{head}_1, \dots, \mathrm{head}_h)W^O
$$
$$
\mathrm{where}\ \mathrm{head}_i = \mathrm{Attention}(QW_i^Q, KW_i^K, VW_i^V)
$$
1. 定位与目的：第 3.2.2 节定义多头注意力封装结构，替代单一高维注意力以增强多子空间并行建模能力。
2. 变量与参数维度：投影参数矩阵满足 $W_i^Q \in \mathbb{R}^{d_{\mathrm{model}} \times d_k}$、$W_i^K \in \mathbb{R}^{d_{\mathrm{model}} \times d_k}$、$W_i^V \in \mathbb{R}^{d_{\mathrm{model}} \times d_v}$ 以及 $W^O \in \mathbb{R}^{h d_v \times d_{\mathrm{model}}}$。正文默认取 $h = 8$ 且 $d_k = d_v = d_{\mathrm{model}} / h = 64$。
3. 维度演化与等算力验证：每个头输入 $Q, K, V$ 的特征维均为 $d_{\mathrm{model}}$，线性投影后维度降至 $d_k$ 或 $d_v$，经 Eq. (1) 输出单头特征维 $d_v$；将 $h$ 个头沿特征维拼接得宽度 $h d_v$，再右乘 $W^O$ 融合所有子空间并恢复至 $d_{\mathrm{model}}$ 维。当 $d_k = d_v = d_{\mathrm{model}} / h$ 时，四个投影矩阵的总参数量为 $h(d_{\mathrm{model}} d_k + d_{\mathrm{model}} d_k + d_{\mathrm{model}} d_v) + h d_v d_{\mathrm{model}} = 4 d_{\mathrm{model}}^2$（与 $h$ 无关）；对长度为 $n$ 的序列，所有 $h$ 个头执行 $QK^T$ 与加权和 $V$ 的总乘加量正比于 $h \cdot n^2 d_k + h \cdot n^2 d_v = 2 n^2 d_{\mathrm{model}}$，与单头全维（$d_k = d_v = d_{\mathrm{model}}$）处于同等计算量级。
4. 边界条件与失效区间：当 $h$ 过大（如 Table 3 (A) 中 $h = 32, d_k = 16$）时，单头键维 $d_k$ 过窄会削弱兼容性判别能力，质量反而下降；当 $h = 1$ 时退化为单头平均，同样损失 0.9 BLEU。
5. 训练与推理作用：各头并行映射可合并为大批量矩阵乘法执行，既不增加额外串行步数，又使不同头自发分化出不同语法或语义关注模式。
6. 实验支撑：Table 3 行 (A) 与行 (B) 在 `newstest2013` 上验证了多头优于单头，以及过小 $d_k$ 会损害翻译质量。
第 3.2.3 节（Applications of Attention in our Model）：多头注意力在 Transformer 中承担三类角色：
- 编码器—解码器注意力（encoder-decoder attention）：查询 $Q$ 来自上一解码器层，记忆键 $K$ 与值 $V$ 来自编码器栈最终输出 $\mathbf{z}$，使解码器每个位置都能关注输入序列的全部位置，承接传统序列到序列模型的跨序列对齐机制。
- 编码器自注意力（encoder self-attention）：$Q$、$K$、$V$ 全部来自同一处（编码器上一层输出），每个位置均可关注上一层的所有位置，实现双向全局上下文融合。
- 解码器掩码自注意力（decoder masked self-attention）：$Q$、$K$、$V$ 均来自解码器上一层，但每个位置仅可关注截至自身及之前的位置；为保持自回归性质、阻断向左的信息泄漏，在缩放点积注意力的 $\mathrm{softmax}$ 输入中将所有非法未来连接置为 $-\infty$。
第 3.3 节（Position-wise Feed-Forward Networks）：编码器与解码器的每一层除注意力子层外，均包含一个逐位置独立且相同地施加于每个位置的全连接前馈网络。
公式推导 5（第 3.3 节 Eq. (2)，逐位置前馈网络）：
$$
\mathrm{FFN}(x) = \max(0, xW_1 + b_1)W_2 + b_2
$$
1. 定位与目的：第 3.3 节 Eq. (2) 为每层提供非线性特征变换与通道间混合能力，弥补注意力子层本质上仍是值向量线性加权和的表达限制。
2. 变量与参数维度：输入与输出向量 $x$ 维度为 $d_{\mathrm{model}} = 512$，中间隐藏层维度 $d_{ff} = 2048$；故 $W_1 \in \mathbb{R}^{d_{\mathrm{model}} \times d_{ff}}$、$b_1 \in \mathbb{R}^{d_{ff}}$、$W_2 \in \mathbb{R}^{d_{ff} \times d_{\mathrm{model}}}$、$b_2 \in \mathbb{R}^{d_{\mathrm{model}}}$。
3. 运算与等价描述：先经 $xW_1 + b_1$ 将通道升维至 4 倍（$512 \to 2048$），施加 ReLU 非线性 $\max(0, \cdot)$，再经 $W_2, b_2$ 投影回 $d_{\mathrm{model}}$。同一层内所有序列位置共享 $(W_1, b_1, W_2, b_2)$，跨层参数独立；正文指出其等价于两层卷积核尺寸为 $1$ 的一维卷积。
4. 边界条件：该子层不在不同序列位置之间交换信息，全部跨位置交互均由注意力子层承担。
5. 训练与推理作用：单层参数量为 $2 d_{\mathrm{model}} d_{ff} + d_{ff} + d_{\mathrm{model}}$（base 每层约 210 万参数），承担模型相当比例的容量；Table 3 行 (C) 显示将 $d_{ff}$ 从 $2048$ 扩至 $4096$ 可使 dev BLEU 从 $25.8$ 提至 $26.2$。
6. 设计说明：前馈网络采用两层线性变换加 ReLU 激活，正文未对其他激活函数作消融比较。
第 3.4 节（Embeddings and Softmax）：模型使用可学习的词嵌入层将输入与输出词元映射为 $d_{\mathrm{model}}$ 维向量，并在解码器顶端用线性变换与 $\mathrm{softmax}$ 预测下一词元概率。<font color="#ff0000">作者在输入词嵌入层、输出词嵌入层与 pre-softmax 线性变换三处共享同一权重矩阵（参考 Press & Wolf），并在词嵌入层中将该共享权重乘以</font> $\sqrt{d_{\mathrm{model}}}$。该缩放项用于平衡词嵌入向量幅值与第 3.5 节固定在 $[-1, 1]$ 范围内的位置编码幅值，防止位置信号在相加时淹没语义嵌入（此处动机解释属于结合第 3.5 节的机理补充，原文仅陈述乘以 $\sqrt{d_{\mathrm{model}}}$ 的做法）。
第 3.5 节（Positional Encoding）：由于架构不含循环与卷积，注意力本身对序列置换具有等变性，必须显式注入词元的相对或绝对位置信息。作者在编码器与解码器栈底端将维度同为 $d_{\mathrm{model}}$ 的位置编码直接加到输入词嵌入上，采用不同频率的正弦与余弦函数。
公式推导 6（第 3.5 节无编号式，正弦余弦位置编码与相对位移线性性证明）：
$$
PE_{(pos,2i)} = \sin(pos/10000^{2i/d_{\mathrm{model}}})
$$
$$
PE_{(pos,2i+1)} = \cos(pos/10000^{2i/d_{\mathrm{model}}})
$$
1. 定位与目的：第 3.5 节定义无参数位置编码，为纯注意力网络提供可区分顺序的几何坐标，并支持以线性变换表达固定相对位移。
2. 变量属性与频率几何级数：$pos$ 为词元位置索引，$i$ 为维度对索引（偶数维 $2i$ 用正弦，奇数维 $2i+1$ 用余弦，$0 \le 2i < d_{\mathrm{model}}$）。第 $i$ 对维度对应正弦波的波长为 $2\pi \cdot 10000^{2i/d_{\mathrm{model}}}$，随 $2i$ 从 $0$ 增至 $d_{\mathrm{model}}$ 构成从 $2\pi$ 到 $10000 \cdot 2\pi$ 的几何级数，兼具高频细粒度近邻分辨与低频长程位置区分能力。
3. 相对位移线性表示的逐步推导（严格沿用原记号）：对任意固定偏移量 $k$，将 $pos + k$ 代入上述定义并应用三角函数和角公式：
   $$
   PE_{(pos+k,2i)} = \sin\left(\frac{pos+k}{10000^{2i/d_{\mathrm{model}}}}\right) = \sin\left(\frac{pos}{10000^{2i/d_{\mathrm{model}}}}\right)\cos\left(\frac{k}{10000^{2i/d_{\mathrm{model}}}}\right) + \cos\left(\frac{pos}{10000^{2i/d_{\mathrm{model}}}}\right)\sin\left(\frac{k}{10000^{2i/d_{\mathrm{model}}}}\right)
   $$
   $$
   PE_{(pos+k,2i+1)} = \cos\left(\frac{pos+k}{10000^{2i/d_{\mathrm{model}}}}\right) = \cos\left(\frac{pos}{10000^{2i/d_{\mathrm{model}}}}\right)\cos\left(\frac{k}{10000^{2i/d_{\mathrm{model}}}}\right) - \sin\left(\frac{pos}{10000^{2i/d_{\mathrm{model}}}}\right)\sin\left(\frac{k}{10000^{2i/d_{\mathrm{model}}}}\right)
   $$
   将 $PE_{(pos,2i)}$ 与 $PE_{(pos,2i+1)}$ 的原定义代回右端，写成二维矩阵形式：
   $$
   \begin{bmatrix} PE_{(pos+k,2i)} \\ PE_{(pos+k,2i+1)} \end{bmatrix} = \begin{bmatrix} \cos(k/10000^{2i/d_{\mathrm{model}}}) & \sin(k/10000^{2i/d_{\mathrm{model}}}) \\ -\sin(k/10000^{2i/d_{\mathrm{model}}}) & \cos(k/10000^{2i/d_{\mathrm{model}}}) \end{bmatrix} \begin{bmatrix} PE_{(pos,2i)} \\ PE_{(pos,2i+1)} \end{bmatrix}
   $$
   右端 $2 \times 2$ 正交旋转矩阵的所有元素仅依赖固定偏移 $k$ 与维度索引 $i$，完全不依赖绝对位置 $pos$。将各维度对 $i$ 沿对角块拼装，即可得完整向量 $PE_{pos+k}$ 是 $PE_{pos}$ 的严格线性函数。
4. 边界条件与正交性质：每个 $2 \times 2$ 旋转块行列式为 $\cos^2(k/10000^{2i/d_{\mathrm{model}}}) + \sin^2(k/10000^{2i/d_{\mathrm{model}}}) = 1$，保持欧氏范数不变，从而不随位置偏移发生幅值爆炸或衰减。
5. 训练与推理作用：零额外可学习参数，对任意长度序列均可直接解析计算；作者据此假设模型更易学习按相对位置进行注意，并具备向超出训练长度的序列外推的潜力。
6. 实验与局限：Table 3 行 (E) 证实可学习位置嵌入与正弦位置编码在 `newstest2013` 上效果几乎无差别（PPL 同为 4.92，BLEU 为 25.7 对比 25.8）；正弦编码的长度外推潜力在本文中尚未通过超长测试集验证。

## 4.Why Self-Attention
原文第 `4 Why Self-Attention` 节围绕“将等长变长序列 $(x_1, \dots, x_n)$ 映射为 $(z_1, \dots, z_n)$（其中 $x_i, z_i \in \mathbb{R}^d$）”这一核心层操作，从三项准则系统对比自注意力层、循环层与卷积层，汇总对比见 [Table1 精读](#table1)。
三项评价准则：其一为单层总计算复杂度（Complexity per Layer）；其二为可并行计算程度，以所需最少串行操作数（Sequential Operations）衡量；其三为网络中任意两个输入与输出位置之间的最大路径长度（Maximum Path Length），因为前向与反向信号穿越的路径越短，越容易学习长程依赖（引用 Hochreiter 等）。
公式推导 7（第 4 节 Table 1 与正文，四类序列层的复杂度与路径长度推导）：
- 自注意力层（Self-Attention）：计算 $QK^T$ 需对 $n \times d$ 与 $d \times n$ 矩阵相乘，开销 $O(n^2 \cdot d)$；权重矩阵（$n \times n$）乘以 $V$（$n \times d$）同为 $O(n^2 \cdot d)$；所有位置两两直接一步相连，故串行操作数与最大路径长度均为 $O(1)$。
- 循环层（Recurrent）：每个时间步对维度 $d$ 的隐状态做线性变换（$d \times d$ 矩阵乘向量）耗费 $O(d^2)$，共串行执行 $n$ 步，故总复杂度 $O(n \cdot d^2)$，最少串行操作数与最大路径长度均为 $O(n)$。
- 卷积层（Convolutional）：核宽 $k < n$ 的标准一维卷积在每个位置对 $k \cdot d$ 个输入通道映射到 $d$ 个输出通道，单层开销 $O(k \cdot n \cdot d^2)$，各位置可并行故串行操作数为 $O(1)$。单层无法连接所有位置对：若使用连续卷积核，感受野随层数线性扩张，覆盖长度 $n$ 需堆叠 $O(n/k)$ 层；若使用空洞卷积（如 ByteNet），感受野按 $k$ 的幂指数扩张，最大路径长度降至 $O(\log_k(n))$。
- 深度可分离卷积（Separable Convolutions）：正文指出可分离卷积将每层复杂度降至 $O(k \cdot n \cdot d + n \cdot d^2)$；即使取极限 $k = n$，其复杂度 $O(n^2 \cdot d + n \cdot d^2)$ 也恰好等于 Transformer 中一层自注意力（$O(n^2 \cdot d)$）与一层逐位置前馈网络（$O(n \cdot d^2)$）的复杂度之和。
- 受限自注意力（Self-Attention restricted）：当序列极长（$n \gg d$）时，将每个输出位置仅限制在以自身为中心、宽度为 $r$ 的输入邻域内计算注意力，单层复杂度降至 $O(r \cdot n \cdot d)$，串行操作保持 $O(1)$，但跨全序列的最长路径上升至 $O(n/r)$。
适用条件与可解释性：<font color="#ff0000">比较</font> $O(n^2 \cdot d)$ <font color="#ff0000">与</font> $O(n \cdot d^2)$ <font color="#ff0000">可知，自注意力在单层计算量上快于循环层的充要条件是序列长度小于表示维度，即</font> $n < d$。在机器翻译常用的子词（word-piece、BPE）句子表示中，单句长度 $n$ 通常远小于 $d = 512$，这一条件天然成立；但一旦进入极长文档、高分辨率像素或音频帧场景（$n \gg d$），全局自注意力将劣于循环或受限注意力（作者将受限注意力列为未来工作，正文未做实测）。本节末段提及自注意力附带可解释性优势，称在附录中展示并讨论了单个注意力头呈现句法与语义分工的实例；需明确指出，本 NIPS 2017 正式会议版 PDF 在 `References` 后直接结束，并未包含该附录，因此可视化例证在此版本中属于不可核实项。

## 5.Training
原文第 `5 Training` 节交代训练数据、批处理策略、硬件算力、优化器学习率调度与正则化配置（第 5.1 至 5.4 节）。
第 5.1 节（Training Data and Batching）：英德任务采用标准 WMT 2014 English-German 数据集，约 450 万句对，采用字节对编码（BPE）构建约 37,000 词元的源—目标共享词表；英法任务采用更大规模的 WMT 2014 English-French 数据集，共 3,600 万句对，切分为 32,000 词元的 word-piece 词表。训练样本按近似序列长度分桶组批，减少填充浪费；每个训练批次包含约 25,000 个源端词元与 25,000 个目标端词元（属于按词元数而非按句子数定批的动态批策略）。
第 5.2 节（Hardware and Schedule）：所有模型在单机 8 块 NVIDIA P100 GPU 上训练。base 模型每步约 0.4 秒，共训练 100,000 步（约 12 小时）；big 模型（完整配置见 Table 3 末行）每步 1.0 秒，共训练 300,000 步（约 3.5 天）。
第 5.3 节（Optimizer）：采用 Adam 优化器，设置 $\beta_1 = 0.9$、$\beta_2 = 0.98$ 与 $\epsilon = 10^{-9}$（较常见默认 $\beta_2 = 0.999$ 更小，使二阶矩估计更快适应梯度变化），并按公式动态调整学习率。
公式推导 8（第 5.3 节 Eq. (3)，预热与逆平方根学习率调度，学界通称 Noam Schedule）：
$$
lrate = d_{\mathrm{model}}^{-0.5} \cdot \min(step\_num^{-0.5}, step\_num \cdot warmup\_steps^{-1.5})
$$
1. 定位与目的：第 5.3 节 Eq. (3) 定义贯穿整个训练期的学习率调度函数，正文取 $warmup\_steps = 4000$，用于在训练初期避免 Post-LN 架构因大梯度发散，在后期平滑衰减以精细收敛。
2. 变量与约束：$d_{\mathrm{model}} > 0$ 为模型维度常数，$step\_num \ge 1$ 为当前训练步数，$warmup\_steps > 0$ 为预热步数阈值。
3. 阶段拐点与峰值推导：令 $\min(\cdot)$ 内的两项相等以求切换步数：
   $$
   step\_num^{-0.5} = step\_num \cdot warmup\_steps^{-1.5} \iff step\_num^{1.5} = warmup\_steps^{1.5} \iff step\_num = warmup\_steps
   $$
   当 $1 \le step\_num \le warmup\_steps$ 时，$step\_num^{1.5} \le warmup\_steps^{1.5}$，故第二项更小，学习率按恒定斜率线性上升：
   $$
   lrate = d_{\mathrm{model}}^{-0.5} \cdot warmup\_steps^{-1.5} \cdot step\_num
   $$
   当 $step\_num > warmup\_steps$ 时，第一项更小，学习率按步数的逆平方根单调衰减：
   $$
   lrate = d_{\mathrm{model}}^{-0.5} \cdot step\_num^{-0.5}
   $$
   在拐点 $step\_num = warmup\_steps = 4000$ 处达到峰值：对 base（$d_{\mathrm{model}} = 512$），峰值为 $512^{-0.5} \cdot 4000^{-0.5} \approx 6.99 \times 10^{-4}$；对 big（$d_{\mathrm{model}} = 1024$），峰值为 $1024^{-0.5} \cdot 4000^{-0.5} \approx 4.94 \times 10^{-4}$；训练至 100,000 步（base）与 300,000 步（big）末期分别衰减至约 $1.40 \times 10^{-4}$ 与 $5.70 \times 10^{-5}$。
4. 边界条件与隐含特性：在 $step\_num = warmup\_steps$ 处函数连续但一阶导数不连续（尖峰转折）；因子 $d_{\mathrm{model}}^{-0.5}$ 在模型加宽时自动等比压低学习率，降低不同规模模型的调参成本。
5. 训练与推理作用：仅用于训练期参数更新，推理期不涉及；与大批次（每批约 50,000 总词元）配合决定了整体收敛速度。
6. 设计说明：该式为经验设计的预热与逆平方根衰减调度，正文未对 $warmup\_steps$ 取值给出消融对照。
第 5.4 节（Regularization）：原文首句写明训练期间采用“三种正则化（three types of regularization）”，但紧随其后的正文中实际仅列出两项并分别说明（属于 NIPS 2017 原文行文疏漏，第三项未在正文写出）：
- 残差 Dropout（Residual Dropout）：对每个子层的输出在送入残差相加与层归一化之前施加 Dropout；同时对编码器与解码器栈底端的“词嵌入与位置编码之和”施加 Dropout。base 模型统一取 $P_{drop} = 0.1$；big 模型在英德任务取 $P_{drop} = 0.3$（Table 3 末行），在数据量更大的英法任务降回 $P_{drop} = 0.1$（第 6.1 节）。
- 标签平滑（Label Smoothing）：训练期采用 $\epsilon_{ls} = 0.1$ 的标签平滑。作者明确指出其权衡效应——这会损害困惑度（perplexity），因为模型被迫降低对单一真实标签的置信度，但能提升预测准确率与最终 BLEU 分数（该现象在 Table 3 行 (D) 中得到直接验证）。

## 6.Results
原文第 `6 Results` 节由 `6.1 Machine Translation` 与 `6.2 Model Variations` 两小节组成，完整呈现机器翻译主实验与架构消融分析，核心量化结果分别汇总于 [Table2 精读](#table2) 与 [Table3 精读](#table3)。
第 6.1 节（Machine Translation）：在 WMT 2014 英德（`newstest2014`）任务上，Transformer (big) 在 8 块 P100 上训练 3.5 天达到 28.4 BLEU，较既有全部报道模型（含多模型集成）高出超过 2.0 BLEU；即便是仅训练 12 小时的 Transformer (base model) 也取得 27.3 BLEU，同样超越所有已发表单模型与集成模型。在 WMT 2014 英法任务上，Transformer (big) 达到 41.0 BLEU，超越全部已发表单模型且估算训练成本不足此前最强单模型的四分之一；作者专门注明英法 big 模型将 Dropout 降至 $P_{drop} = 0.1$（而非英德的 $0.3$），反映数据量扩大 8 倍（3,600 万句对对比 450 万句对）后过拟合风险减轻。
推理与评测协议：base 模型对每隔 10 分钟保存的最后 5 个检查点做权重平均得到单模型；big 模型对最后 20 个检查点做平均。解码采用束宽（beam size）为 $4$、长度惩罚 $\alpha = 0.6$ 的束搜索（超参数在开发集上选定），最大输出长度设为“输入长度 $+ 50$”并允许提前终止。训练算力（FLOPs）估算公式为“训练时间 $\times$ GPU 数量 $\times$ 单卡持续单精度算力估值”，正文脚注 5 给出的持续算力假设为 K80 $2.8$、K40 $3.7$、M40 $6.0$、P100 $9.5$ TFLOPS。
第 6.2 节（Model Variations）：作者在 WMT 2014 英德开发集 `newstest2013` 上对 base 模型做单变量或分组改动以检验各组件贡献；评测沿用相同束搜索参数，但取消检查点平均。五组变体分别验证：行 (A) 保持总计算量不变调整头数 $h$ 与维度 $d_k, d_v$，证明单头比最优设置低 0.9 BLEU，过多头数同样退化；行 (B) 单独缩小键维 $d_k$ 会损害质量，提示点积兼容性建模不易，更精细的兼容性函数可能有益；行 (C) 与行 (D) 证实增大模型容量整体有利且 Dropout 对防过拟合至关重要；行 (E) 用可学习位置嵌入替换正弦位置编码，结果与 base 几乎一致。
正文收尾与材料说明：第 `7 Conclusion` 节已在首次阅读完整精读，结合第 6 节可见——结论对英德“超越全部集成”的表述与 Table 2 严格吻合，而对英法未重复“单模型”限定词，实际英法 41.0 低于两项多模型集成基线（41.16 与 41.29）。此外，本 NIPS 2017 正式会议版全文不含独立 Algorithm 算法框，亦未收录第 4 节正文中提及的注意力可视化附录，故不存在正文算法清单项，附录可视化例证在本版本中不可核实。

## 7.Figure & Table
本节按原文版面顺序逐项精读正文全部 2 张图与 3 张表（共 5 项，已覆盖全部子图与数据分组）。其中 <font color="#ff0000">Fig1</font> 为全文最核心的架构总览图，将编码器栈、解码器栈、残差层归一化、三种注意力角色、位置编码与输出头整合于单一视图，串联第 3 节全部子组件与第 5 节正则化落点，回看时重点核对解码器中“掩码自注意力 → 交叉注意力（接收编码器记忆）→ 前馈网络”的串联顺序及残差支路与 `Add & Norm` 的位置。
<a id="fig1"></a>
#### <font color="#ff0000">Fig1:</font>
位置与目的：原文第 3 节 `Figure 1: The Transformer - model architecture.`，给出整个编码器—解码器模型的端到端结构蓝图，回答“脱离循环与卷积后，全注意力序列转换网络如何完整组织数据流”的核心问题。选定为全文最重要图示的理由在于它一次性确立了本文提出的新架构骨架、模块堆叠方式与编解码跨层耦合关系，后续 Fig2 与全部消融实验（Table 3）均围绕图中对应方块展开。
读法说明：图分左右两半，左半为编码器（Encoder），右半为解码器（Decoder），底部为输入，自下而上沿箭头推进，外侧标注 `N×` 表示将虚线/实线灰框内的层结构堆叠 $N = 6$ 次。粉色方框为词嵌入（`Input Embedding` / `Output Embedding`），波浪圆圈与加号圆圈表示逐元素相加正弦位置编码（`Positional Encoding`），橙色方框为多头注意力子层，浅蓝方框为逐位置前馈网络（`Feed Forward`），浅黄方框为 `Add & Norm`（残差相加后接层归一化），顶部灰色与绿色方框分别为 `Linear` 与 `Softmax`。
逐模块数据流展开：
- 左半编码器路径：`Inputs` 经 `Input Embedding` 转为 $d_{\mathrm{model}}$ 维向量并与 `Positional Encoding` 相加，进入由 `N×` 包裹的编码器层；层内先经 `Multi-Head Attention`（三条并行分叉箭头同时进入，表示同一输入充当 $Q, K, V$ 的自注意力），经跨层残差箭与 `Add & Norm` 输出，再经 `Feed Forward` 及其残差与 `Add & Norm`；重复 6 层后产生编码器最终输出。
- 右半解码器路径：`Outputs (shifted right)`（右移一位的目标序列）经 `Output Embedding` 并加 `Positional Encoding`，进入由 `N×` 包裹的解码器层；第一子层为 `Masked Multi-Head Attention`（三条同源输入箭 + 因果掩码）与 `Add & Norm`；第二子层为 `Multi-Head Attention`（左侧两条输入箭来自编码器栈顶输出充当 $K, V$，右侧一条输入箭来自当前解码器前一层 `Add & Norm` 充当 $Q$）与 `Add & Norm`；第三子层为 `Feed Forward` 与 `Add & Norm`；经 6 层堆叠后，顶部接 `Linear` 与 `Softmax` 输出 `Output Probabilities`。
关键细节：图中所有残差跳连均绕过单个子层并汇入其后的 `Add & Norm`，直观体现 Post-LN 结构；图中未显式绘出三项正文重要实现细节——嵌入层乘以 $\sqrt{d_{\mathrm{model}}}$ 的缩放、输入/输出嵌入与顶部 `Linear` 三者权重共享、以及子层输出和嵌入和处的 Residual Dropout（第 3.4、5.4 节）。另外，`Outputs (shifted right)` 在训练期一次性并行送入完整真实目标序列，而在推理期需逐步把已生成词元追加回底端自回归迭代，图中未区分训练与推理的循环控制差异。
正文对应与小结：与第 3.1 节、第 3.2.3 节与第 3.4 节完全一致。该图清晰传达了信息流与层间耦合关系，但本身不包含张量形状、超参数数值及实证效果，需配合 Fig2、Table 2 与 Table 3 共同验证设计有效性。
<a id="fig2"></a>
#### Fig2:
位置与目的：原文第 3.2.1 节与第 3.2.2 节 `Figure 2: (left) Scaled Dot-Product Attention. (right) Multi-Head Attention consists of several attention layers running in parallel.`，将 Fig1 中的橙色注意力方块打开，分别阐明单头缩放点积运算与多头并行投影融合机制。
读法与子图展开：
- 左子图（Scaled Dot-Product Attention）：底端输入矩阵 `Q`、`K`、`V`。`Q` 与 `K` 先汇入紫色 `MatMul` 计算 $QK^T$；随后进入黄色 `Scale` 除以 $\sqrt{d_k}$；接着进入粉色 `Mask (opt.)`（标注 `opt.` 表明为可选项，仅在解码器掩码自注意力中启用，将非法未来位置置为 $-\infty$）；再经绿色 `SoftMax` 沿键维度归一化为注意力权重；最后该权重与右侧直通而上的 `V` 共同送入顶部紫色 `MatMul` 乘得输出，严格对应 Eq. (1)。
- 右子图（Multi-Head Attention）：底端输入 `V`、`K`、`Q`（注意图示从左到右排列顺序为 `V`、`K`、`Q`，与左图 `Q`、`K`、`V` 顺序相反，读图时需留意对应关系）。三路输入各自穿过灰色 `Linear` 投影框并沿深度方向叠出 `h` 层阴影，代表 $h$ 组独立的线性投影矩阵 $W_i^V, W_i^K, W_i^Q$；投影后的 $h$ 组三元组并行送入紫色 `Scaled Dot-Product Attention`（右侧标注括号 `h` 表示并行执行 $h$ 次）；随后 `h` 路输出汇入黄色 `Concat` 拼接，最后经顶部灰色 `Linear`（即 $W^O$）输出融合表示，严格对应第 3.2.2 节公式。
趋势与正文对应：两张子图精准呈现了第 3.2.1 节与第 3.2.2 节的代数定义，凸显点积注意力可通过高度优化的矩阵乘法（`MatMul`）与批量并行（`h` 个头）高效执行。图中未标出各矩阵具体维度（$d_{\mathrm{model}}, d_k, d_v$）及 `MatMul` 中对 $K$ 的转置操作，需结合正文 Eq. (1) 与第 3.2.2 节维度声明核对。
<a id="table1"></a>
#### Table1:
位置与目的：原文第 4 节 `Table 1: Maximum path lengths, per-layer complexity and minimum number of sequential operations for different layer types.`，从计算复杂度、并行度与长程路径三个理论维度对比四种序列建模层，为“为何用自注意力取代 RNN 与 CNN”提供理论支撑。
读法与列含义：共 4 列——层类型（`Layer Type`）、单层复杂度（`Complexity per Layer`，越低越好）、最少串行操作数（`Sequential Operations`，越低并行度越高）与最大路径长度（`Maximum Path Length`，越短越利于长程依赖学习）。变量定义见表题：$n$ 为序列长度，$d$ 为表示维度，$k$ 为卷积核宽度，$r$ 为受限自注意力邻域尺寸。
逐行比较与关键差距：
- `Self-Attention`：复杂度 $O(n^2 \cdot d)$，串行操作 $O(1)$，最大路径 $O(1)$。在并行度与路径长度两项上同时达到常数阶最优；计算量在 $n < d$ 时优于循环层，但在 $n > d$ 时劣于循环层。
- `Recurrent`：复杂度 $O(n \cdot d^2)$，串行操作 $O(n)$，最大路径 $O(n)$。当 $n \gg d$ 时单层复杂度具优势，但串行操作与路径长度均随序列长度线性恶化。
- `Convolutional`：复杂度 $O(k \cdot n \cdot d^2)$，串行操作 $O(1)$，最大路径 $O(\log_k(n))$。注意此处最大路径 $O(\log_k(n))$ 对应空洞卷积情形（如 ByteNet）；正文补充说明连续卷积核实为 $O(n/k)$，且标准卷积每层计算量比循环层高出 $k$ 倍。
- `Self-Attention (restricted)`：复杂度 $O(r \cdot n \cdot d)$，串行操作 $O(1)$，最大路径 $O(n/r)$。通过将视野限定在局部窗口 $r$ 把关于 $n$ 的复杂度从平方压至线性，代价是最大路径长度从 $O(1)$ 退化为 $O(n/r)$。
正文对应：该表仅反映渐近阶（大 $O$ 复杂度），未计入常数因子、显存带宽（注意力矩阵需 $O(n^2)$ 空间）、逐位置 FFN 的 $O(n \cdot d^2)$ 开销以及解码器推理期的自回归串行步数；且第 4 行受限自注意力在本文并未给出任何实证结果。
<a id="table2"></a>
#### Table2:
位置与目的：原文第 6.1 节 `Table 2: The Transformer achieves better BLEU scores than previous state-of-the-art models on the English-to-German and English-to-French newstest2014 tests at a fraction of the training cost.`，汇总 WMT 2014 英德（EN-DE）与英法（EN-FR）`newstest2014` 测试集上的翻译质量（BLEU，越高越好）与估算训练算力（Training Cost in FLOPs，越低越好）。
读法、分组与排版说明：表格按横线分为三大组——上组 5 行为既往单模型基线（ByteNet、Deep-Att + PosUnk、GNMT + RL、ConvS2S、MoE），中组 3 行为既往多模型集成基线（Deep-Att + PosUnk Ensemble、GNMT + RL Ensemble、ConvS2S Ensemble），下组 2 行为本文单模型（Transformer base model 与 Transformer big）。需特别留意两处排版特征：其一，最下两行的训练成本（$3.3 \cdot 10^{18}$ 与 $2.3 \cdot 10^{19}$）跨列居中横跨 EN-DE 与 EN-FR 两列，表示 base 与 big 在两个语向均采用相同步数预算对应的算力估值；其二，EN-FR BLEU 列中同时加粗了 ConvS2S Ensemble 的 41.29（全局最高，含集成）与 Transformer (big) 的 41.0（单模型最高），EN-DE BLEU 列加粗了 Transformer (big) 的 28.4，成本列加粗了最低项 base 的 $3.3 \cdot 10^{18}$。空白单元格表示原文献未报告该语向指标或训练成本（如 ByteNet 未报 EN-FR 与 FLOPs，Deep-Att + PosUnk 未报 EN-DE）。
关键对比与例外观察：
- 英德（EN-DE）全面领先：Transformer (big) 达 28.4 BLEU，较最强单模型 MoE（26.03）高 2.37 BLEU，较最强集成 ConvS2S Ensemble（26.36）高 2.04 BLEU；且 $2.3 \cdot 10^{19}$ FLOPs 仅为 ConvS2S Ensemble（$7.7 \cdot 10^{19}$）的约 30% 与 GNMT + RL Ensemble（$1.8 \cdot 10^{20}$）的约 13%。base 模型（27.3 BLEU，$3.3 \cdot 10^{18}$ FLOPs）单靠 12 小时训练即超越所有既有单模型和集成模型。
- 英法（EN-FR）单模型领先但存在两项例外：Transformer (big) 以 41.0 BLEU 超越所有既有单模型（高于 MoE 40.56、ConvS2S 40.46、GNMT + RL 39.92、Deep-Att + PosUnk 39.2），训练成本 $2.3 \cdot 10^{19}$ FLOPs 不到最省单模型基线（$1.0 \cdot 10^{20}$）的四分之一；但它仍低于两项高耗能集成模型（GNMT + RL Ensemble 41.16 耗 $1.1 \cdot 10^{21}$、ConvS2S Ensemble 41.29 耗 $1.2 \cdot 10^{21}$）。此外，Transformer (base model) 在 EN-FR 上仅得 38.1 BLEU，低于全部四项单模型基线，说明在 3,600 万句对的超大规模数据上，base 仅训练 100K 步与 65M 参数存在明显欠拟合，尽管其算力成本（$3.3 \cdot 10^{18}$）仅为竞争单模型的 1/30 至 1/45。
正文对应与协议：所有 Transformer 结果均基于单模型检查点平均（base 平均最后 5 个、big 平均最后 20 个）加束宽 4 束搜索；FLOPs 为基于 GPU 持续单精度峰值假设（脚注 5）的粗略估算，并非实际硬件计数器测得的精确浮点运算数，各基线因硬件平台与评测实现差异存在一定估算误差。
<a id="table3"></a>
#### Table3:
位置与目的：原文第 6.2 节 `Table 3: Variations on the Transformer architecture.`，在 WMT 2014 英德开发集 `newstest2013` 上系统评估注意力头数、键维、层深、隐藏宽、前馈宽、Dropout、标签平滑与位置编码形式对困惑度（PPL，越低越好）、BLEU（越高越好）及参数量（$\times 10^6$）的影响。
读法与协议说明：首行 `base` 给出完整基准配置（$N=6, d_{\mathrm{model}}=512, d_{ff}=2048, h=8, d_k=64, d_v=64, P_{drop}=0.1, \epsilon_{ls}=0.1$，训练步数 100K，dev PPL 4.92，dev BLEU 25.8，参数量 65M）。其余行中空白单元格全部继承 `base` 行的对应设定；末行 `big`（$N=6, d_{\mathrm{model}}=1024, d_{ff}=4096, h=16, P_{drop}=0.3$，训练步数 300K，未列出的 $d_k=64, d_v=64, \epsilon_{ls}=0.1$ 继承 `base`）加粗全场最优指标（PPL 4.33、BLEU 26.4、参数量 213M）。表题明确警告：所列 PPL 为基于 BPE 词片计数的 per-wordpiece 困惑度，不可直接与按词计数的 per-word 困惑度比较；且第 6.2 节说明本表所有实验均未启用检查点平均。
分组逐项展开与异常观察：
- 组 (A) 多头配置消融（保持 $h \cdot d_k = h \cdot d_v = 512$ 总算力恒定）：$h=1$（$d_k=d_v=512$）时 PPL 升至 5.29、BLEU 跌至 24.9（较最佳低 0.9 BLEU）；$h=4$（$d_k=d_v=128$）为 5.00 / 25.5；$h=8$（base，$d_k=d_v=64$）与 $h=16$（$d_k=d_v=32$）并列最高 BLEU 25.8（PPL 分别为 4.92 与 4.91）；当 $h=32$（$d_k=d_v=16$）时反升至 5.01、BLEU 跌至 25.4，呈倒 U 形趋势，说明头数过多挤压单头维度反而损害表示质量。
- 组 (B) 单独缩减键维 $d_k$（固定 $h=8, d_v=64$）：$d_k=16$（58M）得 5.16 / 25.1，$d_k=32$（60M）得 5.01 / 25.4，均显著弱于 base 的 $d_k=64$（4.92 / 25.8），证实键空间维度直接限制查询—键兼容性判别能力。
- 组 (C) 模型规模消融（分别改变 $N$、$d_{\mathrm{model}}$ 与 $d_{ff}$）：层数从 $N=2$（6.11 / 23.7 / 36M）增至 $N=4$（5.19 / 25.3 / 50M）再到 $N=6$（4.92 / 25.8 / 65M）持续改善，但例外是 $N=8$（80M）虽然把 PPL 进一步降至 4.88，dev BLEU 却回落至 25.5（低于 base 的 25.8），表明单纯加深 Post-LN 网络在固定 100K 步和 $P_{drop}=0.1$ 下并非单调提升翻译质量。宽度方向上，$d_{\mathrm{model}}=256$（28M）降至 5.75 / 24.5，$d_{\mathrm{model}}=1024$（$d_k=d_v=128$，168M）升至 4.66 / 26.0；前馈宽度方向上，$d_{ff}=1024$（53M）为 5.12 / 25.4，而 $d_{ff}=4096$（仅 90M 参数）即达 4.75 / 26.2，以远少于 $d_{\mathrm{model}}=1024$（168M）的参数量获得更高的 dev BLEU，凸显 FFN 中间层容量的高性价比。
- 组 (D) 正则化消融：关闭 Dropout（$P_{drop}=0.0$）导致灾难性退化（PPL 5.77、BLEU 24.6，骤降 1.2 BLEU）；提高至 $P_{drop}=0.2$ 得 4.95 / 25.5，略逊于 0.1。关闭标签平滑（$\epsilon_{ls}=0.0$）得到 base 量级最低的 PPL（4.67），但 BLEU 反而跌至 25.3（降 0.5 BLEU）；增至 $\epsilon_{ls}=0.2$ 时 PPL 恶化至 5.47 而 BLEU 保持 25.7，精准印证第 5.4 节“标签平滑损害 PPL 但提升 BLEU”的论断。
- 组 (E) 位置表示对照：用可学习位置嵌入替换正弦余弦位置编码，PPL 为 4.92（与 base 相同）、BLEU 为 25.7（仅差 0.1），证明在标准句长翻译上二者性能近乎等价。
核心结论：Table 3 扎实支撑了多头设计、足够键维、模型扩容与正则化的必要性，但所有消融均仅在单一语向单次运行的开发集（`newstest2013`）上报告，未给出多次随机种子方差，且未包含无缩放 $1/\sqrt{d_k}$、无残差/层归一化或超长句外推的消融对照。
# Overall Review

- <font color="#ff0000">主要贡献：</font> 提出完全摒弃循环与卷积、仅以注意力为核心序列交互算子的编码器—解码器架构 Transformer（第 3 节、Fig1、Fig2），组合缩放点积注意力、多头子空间并行投影、逐位置前馈网络、Post-LN 残差连接与正弦余弦位置编码，在 WMT 2014 `newstest2014` 英德（28.4 BLEU，超越全部既有单模型与集成）和英法（41.0 BLEU，单模型最优）两项基准上同时刷新质量与训练效率（Table 2）。
- <font color="#ff0000">技术优点：</font> 第一，自注意力将任意两位置间最少串行操作与最大路径长度同时压至 $O(1)$（Table 1），彻底解除训练期序列内串行瓶颈，8 块 P100 上 base 仅 12 小时、big 仅 3.5 天即可收敛，FLOPs 较既有顶尖模型降低数倍至数十倍（Table 2）；第二，通过 $1/\sqrt{d_k}$ 缩放稳住点积方差（第 3.2.1 节脚注 4）并以 $h$ 个降维头并行计算，在总算力与单头全维持平的前提下恢复多子空间表示分辨率（Table 3 行 A）；第三，残差层归一化、权重共享（嵌入与 pre-softmax）、Noam 预热调度与标签平滑形成高度协同的训练配方（第 3.4、5.3、5.4 节及 Table 3 行 D）。
- <font color="#ff0000">潜在不足：</font> 第一，作者已承认的结构限制包括全局自注意力计算与显存随序列长度 $n$ 呈 $O(n^2)$ 增长（$n > d$ 时劣于循环层，Table 1）以及推理期仍为逐词元自回归串行生成（第 3、7 节）；第二，若干关键设计缺少正文直接实验验证，包括正弦位置编码的长度外推假设（第 3.5 节）、局部受限自注意力（第 4 节、Table 1）、$1/\sqrt{d_k}$ 缩放与学习率预热的独立消融；第三，NIPS 2017 正式版实证仅覆盖两项机器翻译数据集（未含英文句法分析等跨任务验证），Table 3 未报告多种子不确定性，且正文第 4 节提及的注意力可视化附录在本版本 PDF 中缺失、第 5.4 节“三种正则化”表述与正文仅列两项存在行文不一致。
- <font color="#ff0000">相关工作定位：</font> 承接神经机器翻译中的编码器—解码器框架（Sutskever 等、Cho 等）与 Bahdanau / Luong 注意力对齐机制，借鉴 Press & Wolf 嵌入权重共享、He 等残差连接与 Ba 等层归一化；相较于同样追求并行化的卷积序列模型（ByteNet、ConvS2S、Extended Neural GPU），将长程交互路径从 $O(\log_k(n))$ 或 $O(n/k)$ 缩短至 $O(1)$；相较于此前仅在理解任务局部采用自注意力的工作（Parikh 等、Lin 等），首次构建端到端纯注意力序列转换架构。
- <font color="#ff0000">启发与延伸：</font> 一是针对全局自注意力在超长序列与非文本模态（图像、音频、视频）中的二次复杂度瓶颈，发展稀疏、局部或线性复杂度注意力机制（呼应第 4、7 节）；二是针对推理期逐词元自回归瓶颈，探索非自回归并行解码或推测解码（呼应第 7 节）；三是围绕 Table 3 行 (C) 中 $N=8$ 时 Post-LN 的 BLEU 回落与无预热稳定性问题，研究 Pre-LN 与更优初始化/位置编码方案以支撑更深层与更长上下文扩展。
- <font color="#ff0000">适合谁读：</font> 适合所有学习深度学习、自然语言处理与现代生成模型架构的研究者与工程师作为必读基石文献；需要具备矩阵运算、基础概率（期望与方差）和神经序列建模基本概念。阅读目标应聚焦掌握缩放点积与多头注意力的维度流、自回归因果掩码机制、位置编码的线性相对位移性质以及 Table 1 与 Table 3 揭示的架构权衡。
