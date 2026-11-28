---
title: "Hybrid-Domain Posterior Sampling for Inverse Problems via Latent Flow Matching"
short_name: "HDPS"
year: 2026
venue: "arXiv"
arxiv: "2608.00537"
category: "Generative-Models/Inverse-Problems"
topics:
  - 生成模型
  - 逆问题求解
  - 后验采样
  - Latent-Flow-Matching
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 阅读中
status_note: "当前学习主线（2026-11-03 用户确认），不推断已完成"
repro_status: 待确认
tags:
  - 类型/论文精读
  - 论文/生成模型
  - 论文/逆问题求解
---

# Hybrid-Domain Posterior Sampling for Inverse Problems via Latent Flow Matching

# First Time

## 1.Title & Authors
原题名为 *Hybrid-Domain Posterior Sampling for Inverse Problems via Latent Flow Matching*，可自然译为《基于潜空间流匹配的逆问题混合域后验采样》。题名属于典型的方法提出型标题，直接锁定四个研究要素：研究对象为<font color="#ff0000">预训练潜空间流匹配模型（Latent Flow Matching）</font>；任务为<font color="#ff0000">图像逆问题求解（Inverse Problems）</font>；核心方法为<font color="#ff0000">混合域后验采样（Hybrid-Domain Posterior Sampling，HDPS）</font>；关键立场是在像素域与潜空间之间显式解耦物理测量一致性与语义先验建模。正文实验聚焦于五类已知线性退化算子与加性高斯噪声下的高分辨率图像复原，非线性退化仅在 Appendix D.4 作形式化扩展讨论，未在当前实验中实证。论文关键词为 Inverse problems、Latent flow models、Hybrid-domain inference 与 Posterior sampling。
本文录用于 ACM MM 2026（Proceedings of the 34th ACM International Conference on Multimedia, Nov 10–14, 2026, Rio de Janeiro, Brazil，DOI: `10.1145/3767308.3835243`），当前锁定版本为 `arXiv:2608.00537v1`（2026 年 8 月 1 日），与本地 PDF 及源码核对完全一致，作者公开代码仓库为 `https://github.com/74587887/HDPS`。
作者列表按原文署名顺序列出如下，所有作者均隶属于四川大学计算机学院（College of Computer Science, Sichuan University, Chengdu, China）：
- **Hongjie Wu**（标注 `*`，共同第一作者）：按原文参考文献可核实的同作者前期工作，作者团队此前已在 ACM MM 2024 提出扩散后验近端采样方法 DPPS（参考文献 `[40]`），并在 ACM MM 2025 提出面向图像复原的扩散梯度管理稳定化方法（参考文献 `[41]`），本文延续其在扩散/流模型逆问题采样稳定性与梯度动力学方向的研究主线。
- **Yiping Xie**（标注 `*`，共同第一作者）：与 Hongjie Wu 并列承担同等贡献，原文未提供额外分工细则。
- **Jiancheng Lv**（标注 `†`，通讯作者）：团队负责人，与上述 ACM MM 2024/2025 逆问题系列工作一脉相承；致谢显示本研究受国家自然科学基金国家重大科研仪器研制项目（62427820）、四川省自然科学基金创新研究群体项目（2024NSFTD0035）及教育部机器学习与工业智能应用工程研究中心指导项目（SCU2024D013）资助。

## 2.Abstract
摘要按原文顺序共七个核心语义单元，完整勾勒出“现象困境 $\to$ 几何归因 $\to$ 混合域解耦框架 $\to$ 潜空间对齐滤波 $\to$ 实验主张与开源”的论证链条。
1. **背景与问题引入**：“Latent Flow Models have revolutionized compressed-space image synthesis, yet their application to high-fidelity inverse problems remains bottlenecked.” 句首肯定潜空间流模型（LFMs，如 Stable Diffusion 3 与 FLUX）在压缩空间图像合成中的突破，随即转折指出其在高保真逆问题复原中仍存在根本瓶颈。
2. **核心诊断与概念命名**：“In this paper, we trace this dilemma to a fundamental geometric limitation of pre-trained autoencoders, which we term *First-Order Manifold Blindness*.” 作者将上述瓶颈归因于预训练自编码器的固有几何局限，并正式命名为<font color="#ff0000">一阶流形盲区（First-Order Manifold Blindness）</font>，承接上一句的困境并锁定问题根源在自编码器几何而非单纯调参不足。
3. **几何机制解释**：“Severe decoder compression (e.g., retaining only $\sim 2\%$ of the original degrees of freedom) produces a rank-deficient Jacobian, rendering high-frequency measurement residuals in its orthogonal complement invisible to latent gradients even when the decoder can represent the target image.” 该句给出“一阶流形盲区”的数学原因：解码器剧烈压缩（示例称仅保留约 $2\%$ 原始自由度，正文 Sec. 3.2 以 $4$ 通道、$8\times$ 空间下采样为例推出 $d = n/48 \approx 2.1\%$）导致解码器雅可比矩阵严重秩亏，使落在雅可比列空间正交补中的高频测量残差对潜空间一阶梯度完全不可见——即便解码器本身具备表达目标图像的容量，基于一阶潜空间梯度的优化仍会停滞。
4. **提出总体框架**：“To overcome this bottleneck, we propose Hybrid-Domain Posterior Sampling (HDPS), a decoupled inference framework that disentangles physical measurement consistency from semantic prior modeling.” 针对上述几何瓶颈，作者提出无需重训的推理框架 HDPS，核心思想是<font color="#ff0000">将物理测量一致性与语义先验建模在空间域上严格解耦</font>。
5. **像素域校正与流形回投**：“HDPS diverges into the pixel space, leveraging Langevin dynamics to absorb precise orthogonal measurement gradients, and subsequently projects these structural corrections back onto the generative manifold.” 说明混合域交替机制：先解码进入未压缩的像素空间，利用朗之万动力学（Langevin dynamics）吸收完整的正交测量梯度以恢复高频细节，再把修正后的结构投影回生成流形。
6. **优化式潜空间对齐**：“An optimization-based latent alignment is introduced to filter pixel-space artifacts while avoiding the semantic drift of direct encoding.” 点出回投阶段的关键设计选择：不直接调用编码器 $E$ 编码，而是通过基于优化的潜空间对齐（解码器反演）过滤像素域校正引入的伪影，避免直接编码造成的语义漂移。
7. **实验结果与代码发布**：“Extensive experiments on diverse inverse problems demonstrate that HDPS establishes a new state-of-the-art, successfully recovering the high-frequency structural precision that latent-only solvers inherently discard. The code is available at https://github.com/74587887/HDPS.” 给出作者对实验结果的总体主张（摘要未列出具体数据集、任务数量、分辨率或指标数值，仅给出定性结论与代码链接）。

| 要素 | 摘要提取与边界核对 |
|---|---|
| 问题 | 如何用预训练潜空间流模型高精度求解图像逆问题？现有潜空间求解器通过解码器反向传播测量损失，但解码器严重压缩导致雅可比秩亏（仅约 $2\%$ 自由度），引发“一阶流形盲区”，使正交高频残差对潜空间一阶梯度不可见。 |
| 方法 | 提出解耦推理框架 HDPS：保留已有预训练潜空间流模型与 VAE 解码器作为生成先验，借用退火像素域朗之万动力学（已有组件思想）在像素域执行全秩测量校正，并组合以“基于优化的潜空间对齐（解码器反演）”过滤像素伪影后回投至潜空间轨迹。 |
| 结果 | 摘要仅定性宣称在多种逆问题上建立新 SOTA 并恢复纯潜空间求解器丢弃的高频结构精度；具体任务（五类线性逆问题）、数据（FFHQ、AFHQ、DIV2K，$768\times 768$）与数值指标留待正文 Sec. 5 与 Table 1 验证。 |
| 意义 | 作者指出单域潜空间优化存在先验域与似然域错配，证明通过像素域物理校正配合解码器反演可在不重训骨干的前提下绕过一阶雅可比秩亏；该意义目前建立在已知线性正向算子与高斯测量噪声的基准设定之上。 |

## 3.Conclusion
论文 Sec. 6 为独立结论节，包含成果总结与“Limitations and future work”两段。
1. **核心成果与主张核对**（第一段）：作者回顾全文主线——识别由解码器雅可比秩亏导致的 *First-Order Manifold Blindness*；提出将测量一致性交由像素空间、语义先验交由潜空间、并以优化式潜空间对齐衔接的 HDPS 框架；声称在三个数据集的五类线性逆问题上取得 SOTA，且相对最强基线提升超过 $2\text{ dB}$。对照摘要可见，结论明确补齐了<font color="#ff0000">“五类线性逆问题、三个数据集、超过 2 dB 增益”</font>的量化与适用边界，缩小了摘要中“diverse inverse problems”的宽泛表述。进一步回查正文 Table 1 可知，超过 $2\text{ dB}$ 的增益主要出现在 FFHQ 运动去模糊（相对 FLAIR 提升 $+2.27\text{ dB}$），并非在全部任务上均超过 $2\text{ dB}$（如 FFHQ 随机修复为 $+1.88\text{ dB}$，而 $12\times$ 平均池化超分上 HDPS 的 PSNR 略低于 FlowDPS 约 $0.03\text{–}0.12\text{ dB}$，优势体现在 LPIPS）。
2. **作者承认的局限与未来工作**（第二段）：作者坦承两点局限，其一是交替像素—潜空间优化引入了内循环计算开销（$N_x$ 步朗之万迭代与 $N_z$ 步解码器反演），同时辩称在同等重建质量下其耗时与既有方法相当（对应 Sec. 5.5 与 Appendix C.1 的实证）；其二是方法性能上限受限于预训练解码器 $D$ 本身的表达能力。未来工作包括两项作者计划：接入更快的像素域求解器（例如一致性模型 consistency models）以压缩像素校正耗时，以及将混合域解耦范式推广至正向算子 $\mathcal{A}$ 未知的盲逆问题（blind inverse problems）。此外，结论未提及但正文/附录显露的边界还包括：仅依赖文本提示与单一 SD3 Medium 骨干、尚缺乏多样本后验多样性与不确定性校准评估（见 Appendix D.3）、以及内循环步长 $\eta_x, \eta_z$ 未在论文中完整披露。
3. **直觉类比与适用边界**：可以把纯潜空间优化比作“隔着只有少数粗调旋钮的遥控面板去修复一幅高精油画”——即便画师本人画功足够（解码器容量足够），遥控旋钮在当前位置能推动画笔移动的局部方向（切空间 $\mathcal{R}(J_D)$）太少，画面上垂直于这些方向的细微裂纹与纹理误差（正交残差 $\boldsymbol{g}_\perp$）无法被旋钮指令感知，修复便停滞不前。HDPS 的做法相当于每推进一小步，就先把当前草稿从遥控系统里取出来放到实体画架（像素空间），按真实物理参照直接手工补刻高频细节（朗之万像素校正），但手工修补难免留下粗粝笔触或噪点；如果用自动扫描仪强行转回草稿参数（直接编码 $E(\hat{\boldsymbol{x}})$），扫描仪会把笔触噪点误判为画风变化导致语义走样；因此 HDPS 改为让画师以原草稿参数为起点做少量局部微调，找到最贴近修补后画面、同时仍遵守原有画风规范的新参数（优化式潜空间对齐），再继续下一轮创作。该类比的边界在于：它能直观说明“秩亏切空间盲区、像素直修与反演滤波”的三步逻辑，但无法精确刻画解码器非线性曲率 $\mathcal{H}_D$ 带来的二阶几何耦合（Theorem 4.1）、朗之万随机噪声 $\boldsymbol{\xi}_j$ 与状态更新扰动 $\boldsymbol{\epsilon}'$ 的采样探索作用，以及早停步数 $N_z$ 的隐式正则效应。

# Second Time

## 1.Introduction
本节建立全篇的问题动机与贡献主线，将“潜空间流模型求解逆问题的保真瓶颈”定位到自编码器解码器的几何秩亏，并引出像素域与潜空间职责分离的设计原则。
1. **背景与问题提出**：图像生成建模已从像素空间扩散模型（DDPM `[14]`、Score-SDE `[35]`、Improved DDPM `[25]`）全面转向潜空间架构（LSGM `[37]`、LDM `[29]`、ControlNet `[46]`）。Stable Diffusion 3（SD3 `[12]`）、SD3.5 `[3]` 与 FLUX `[21]` 等主流大模型在压缩潜空间引入流匹配（Flow Matching，FM `[22–24]`），兼具低计算成本与更平直的生成轨迹 `[28]`。受此推动，利用预训练潜空间流模型（LFMs）零样本求解逆问题（从噪声/退化观测 $\boldsymbol{y}$ 复原干净图像 $\boldsymbol{x}$）迅速兴起，FlowDPS `[19]`、FLAIR `[11]`、FlowLPS `[26]` 等方法在高分辨率图像复原基准上持续刷新记录。
2. **核心缺口与几何诊断**：现有潜空间求解器普遍依靠潜空间优化施加数据一致性，即搜索潜编码 $\boldsymbol{z}$ 以最小化测量损失 $\mathcal{L}(\boldsymbol{z}) = \|\mathcal{A}(D(\boldsymbol{z})) - \boldsymbol{y}\|^2$，隐含假设物理测量约束能够经由预训练解码器 $D$ 有效反向传播回潜空间。作者指出这一假设在几何上存在根本缺陷：潜空间维度 $d$ 远小于图像像素维度 $n$（典型压缩仅保留约 $2\%$ 原始自由度），致使解码器雅可比矩阵 $J_D \in \mathbb{R}^{n\times d}$ 严重秩亏。凡是落在 $J_D$ 列空间正交补中的测量梯度分量——通常对应决定复原清晰度的高频残差——对潜空间一阶更新在数学上完全不可见。作者将此现象正式命名为<font color="#ff0000">一阶流形盲区（First-Order Manifold Blindness）</font>（详见 Sec. 3.2）：即便解码器理论上具备表达目标图像的能力，一阶梯度优化仍会过早停滞。结合梯度范数演化与可视化实验（[Fig1 精读](#fig1)），作者进一步说明潜空间梯度出现过早衰减并迫使结果走向过度平滑或几何错位。
3. **域错配洞察与方法概览**：上述分析揭示了潜空间逆问题求解的本质域错配——<font color="#ff0000">生成先验天然存在于潜空间，而物理测量似然定义在像素空间</font>。强行让像素级物理约束穿过压缩瓶颈会从根源损害保真度。由此导出本文的核心设计原则：“让每个空间各司其职”（像素空间负责测量一致性，潜空间负责先验建模），并据此提出混合域后验采样（HDPS）框架。在每个采样步中，HDPS 先离开压缩潜空间进入未压缩像素空间，通过朗之万动力学吸收精确的正交测量梯度以恢复高频细节；针对直接编码 $\boldsymbol{z} = E(\boldsymbol{x})$ 会将像素域非高斯伪影映射为失真潜特征并引发不可控语义漂移的问题，HDPS 采用优化式潜空间对齐（解码器反演）将修正结构回投至生成流形并滤除离流形噪声。作者同时预告 Theorem 4.1 的理论解释：该“离流形校正再投影”的两步机制通过二阶项隐式利用解码器的非线性曲率来打破一阶流形盲区。
4. **四项主要贡献与证据对应**：作者将本文贡献归纳为四点：（1）形式化识别并数学证明潜空间求解器中复合反向传播 $\mathcal{A}\circ D$ 的固有局限（对应 Proposition 3.1 与 [Fig1 精读](#fig1)）；（2）提出严格解耦物理测量一致性（像素域朗之万动力学）与语义先验演化（潜空间流匹配）的新算法 HDPS（对应 Sec. 4 与 [Algorithm1 精读](#algorithm1)）；（3）证明基于解码器反演优化的潜空间投影显著优于直接编码，能充当滤除离流形像素伪影且不引发语义漂移的结构滤波器（对应 Sec. 4.3、Sec. 5.3 消融与 [Table2 精读](#table2)、[Fig4 精读](#fig4)）；（4）在五类逆问题基准上大幅超越现有潜空间及基线解耦求解器（对应 Sec. 5.2 与 [Table1 精读](#table1)）。需要区分的是，引言第一、二点由理论分析与对比实验支撑，而对“不同高分辨率潜空间骨干的普适性”仅在 SD3 Medium 上完成验证，尚未在 FLUX 或其他架构上测试。本节自然过渡至 Sec. 2 的相关工作梳理，以定位 HDPS 在像素域与潜空间两条路线间的独特位置。

## 2.Related Work
本节将既有生成式逆问题求解器划分为像素空间与潜空间两类，交代本文所继承的技术谱系与要解决的共性短板。
1. **像素空间逆问题算法**：第一代生成式逆问题求解器完全在像素空间运行（`[8, 9, 38, 40]`）。代表方法包括：DPS `[7]` 将无条件得分与似然梯度结合以近似后验得分；DDRM `[18]` 利用正向算子的奇异值分解（SVD）构造闭式条件更新；$\Pi$GDM `[33]` 借伪逆投影改进似然梯度；即插即用（Plug-and-Play）方法 `[48, 50]` 通过 ADMM 耦合退化物理算子与预训练去噪器；DAPS `[45]` 提出退火解耦策略，将先验得分与似然梯度解耦，并在每个噪声水平上执行朗之万采样。作者评价该路线享有像素空间中良定义的测量似然 `[41, 43]`，但在高分辨率下计算代价高昂；更重要的是，社区主流高分辨率先验已转向潜空间架构 `[10, 49]`，使得像素空间模型在复杂高分辨率图像的语义表达能力上处于劣势。此处应注意区分事实与主张：作者在 Appendix D.1 专门补充了 $256\times 256$ 分辨率下与像素域 DPS、DAPS 的对照，确认 $768\times 768$ 主表未纳入像素域基线源于缺少同等级公开高分辨率像素先验，而非否定低分辨率像素扩散模型在特定任务上的竞争力。
2. **潜空间逆问题方法**：近期研究将后验采样迁移至潜扩散模型 `[2, 30, 51]` 与潜空间流模型 `[4, 44]`。在潜扩散分支中，PSLD `[31]` 在反向扩散期间优化中间潜变量以满足数据一致性；ReSample `[32]` 通过优化施加硬数据一致性，再经随机重采样拉回带噪流形。在流匹配范式 `[22, 23]` 下，FlowChef `[27]` 利用矫正流（rectified flow）的平直轨迹，通过梯度跳步实现免反向传播的向量场引导；FlowDPS `[19]` 推导流版本的 Tweedie 公式，将似然梯度融入流 ODE；FLAIR `[11]` 提出免训练的变分框架与确定性轨迹调节。作者指出，尽管这些方法继承了 SD3 `[12]` 与 FLUX `[21]` 等模型的效率与语义强度，却共享同一关键缺陷：施加测量一致性必须通过复合算子 $\mathcal{A}\circ D$ 反向传播梯度，而解码器非线性与压缩瓶颈使该复合映射严重病态。
3. **与本文的继承与差异小结**：HDPS 在技术谱系上处于像素域与潜空间方法的交汇点——它直接借鉴 DAPS `[45]` 的退火像素域朗之万采样思想，但将其改造成嵌入潜空间流匹配主干（SD3 Medium）内部的中间校正层，并用仅通过 $D$ 的解码器反演替代复合 $\mathcal{A}\circ D$ 反向传播。下一节 Sec. 3 将形式化这一预备知识，并从线性代数与实证两方面剖析潜空间优化的几何失效机制。

## 3.Preliminaries and Motivation
本节分为问题设定与潜空间流匹配基础（Sec. 3.1）、潜空间优化为何失效（Sec. 3.2）两部分，为 Sec. 4 的 HDPS 算法构造建立数学基础与实验动机。以下对本节全部 8 项独立数学关系（Eq. (1)–(5)、2 项无编号核心关系与 Proposition 3.1）逐一执行六步推导。
1. **正向退化与测量模型（Sec. 3.1 Eq. (1)）**：本式为逆问题的观测模型定义，用于刻画退化过程并导出似然项。直觉上，观测图像 $\boldsymbol{y}$ 是未知干净图像 $\boldsymbol{x}$ 经过已知物理退化 $\mathcal{A}$ 并叠加零均值各向同性高斯传感器噪声 $\boldsymbol{\epsilon}$ 的结果。
$$
\boldsymbol{y} = \mathcal{A}\boldsymbol{x} + \boldsymbol{\epsilon}, \quad \boldsymbol{\epsilon} \sim \mathcal{N}(\boldsymbol{0}, \sigma_y^2 \boldsymbol{I})
$$
该式为定义式（记为 Eq. (1)）：未知信号 $\boldsymbol{x} \in \mathbb{R}^n$ 为待恢复的像素向量，$n = 3HW$（三通道图像）；$\mathcal{A}$ 为已知正向退化算子（在正文实验中为线性算子，将像素空间 $\mathbb{R}^n$ 映射至观测空间，例如模糊卷积、下采样或随机掩码）；$\boldsymbol{\epsilon}$ 为观测空间中的加性独立同分布高斯噪声，方差为 $\sigma_y^2$（实验章节与表格中同义记为 $\sigma_n$），$\boldsymbol{I}$ 为与观测 $\boldsymbol{y}$ 同维的单位阵。维数核对要求 $\mathcal{A}\boldsymbol{x}$ 与 $\boldsymbol{y}, \boldsymbol{\epsilon}$ 维数一致（修复与去模糊时与像素维数 $n$ 相同，超分时低于 $n$）。该模型仅用于推理阶段的似然计算，不涉及先验网络重训；其适用边界是正向算子 $\mathcal{A}$ 与噪声水平 $\sigma_y$ 精确已知且噪声服从独立同分布高斯假设，盲逆问题与非高斯真实噪声超出当前公式覆盖范围。
2. **贝叶斯后验与高斯似然（Sec. 3.1 无编号公式第 1 项）**：紧接 Eq. (1)，作者从贝叶斯视角写出后验分布分解与似然函数形式，作为后文像素域朗之万采样（Eq. (7)–(8)）的概率依据。直觉上，后验采样要在“贴合观测物理约束（似然）”与“符合自然图像分布（先验）”之间求平衡。
$$
p(\boldsymbol{x} \mid \boldsymbol{y}) \propto p(\boldsymbol{y} \mid \boldsymbol{x})\, p(\boldsymbol{x}), \quad p(\boldsymbol{y} \mid \boldsymbol{x}) \propto \exp\!\left(-\frac{1}{2\sigma_y^2}\|\mathcal{A}\boldsymbol{x} - \boldsymbol{y}\|^2\right)
$$
起点为贝叶斯定理 $p(\boldsymbol{x} \mid \boldsymbol{y}) = \frac{p(\boldsymbol{y} \mid \boldsymbol{x})p(\boldsymbol{x})}{p(\boldsymbol{y})}$ 与 Eq. (1) 的噪声分布 $\boldsymbol{\epsilon} = \boldsymbol{y} - \mathcal{A}\boldsymbol{x} \sim \mathcal{N}(\boldsymbol{0}, \sigma_y^2\boldsymbol{I})$。在给定 $\boldsymbol{x}$ 且 $\mathcal{A}, \sigma_y$ 固定为已知常量的条件下，多元各向同性高斯条件密度正比于 $\exp\!\left(-\frac{1}{2\sigma_y^2}\|\boldsymbol{y} - \mathcal{A}\boldsymbol{x}\|^2\right)$；舍去仅依赖 $\sigma_y$ 与观测维数的归一化常数及证据分母 $p(\boldsymbol{y})$，并利用二范数平方对称性 $\|\boldsymbol{y} - \mathcal{A}\boldsymbol{x}\|^2 = \|\mathcal{A}\boldsymbol{x} - \boldsymbol{y}\|^2$，即得精确比例关系。其中 $\|\cdot\|$ 为欧几里得 $L_2$ 范数，要求 $\sigma_y > 0$（无噪极限 $\sigma_y \to 0$ 退化为硬约束 $\mathcal{A}\boldsymbol{x} = \boldsymbol{y}$）。该式明确表明似然天然定义于像素空间 $\mathbb{R}^n$，而后续先验 $p(\boldsymbol{x})$ 则借由预训练 VAE 的编码器 $E\colon \mathbb{R}^n \to \mathbb{R}^d$ 与解码器 $D\colon \mathbb{R}^d \to \mathbb{R}^n$（$d \ll n$）在压缩潜空间 $\mathcal{Z} = \mathbb{R}^d$ 中间接建模。
3. **潜空间流匹配生成 ODE（Sec. 3.1 Eq. (2)）**：本式定义预训练潜空间流匹配模型的生成动力学，用于从标准高斯噪声生成自然图像潜编码。直觉上，速度场 $v_\theta(\boldsymbol{z}_t, t)$ 在潜空间中指明粒子沿时间流动的方向，把简单的高斯噪声分布平滑搬运至复杂的图像潜分布。
$$
\frac{\mathrm{d}\boldsymbol{z}_t}{\mathrm{d}t} = v_\theta(\boldsymbol{z}_t, t), \quad \boldsymbol{z}_1 \sim p_1
$$
该式为定义式（记为 Eq. (2)）：状态变量 $\boldsymbol{z}_t \in \mathcal{Z} = \mathbb{R}^d$，时间标量 $t \in [0, 1]$，速度场网络 $v_\theta\colon \mathbb{R}^d \times [0, 1] \to \mathbb{R}^d$ 为已预训练且在 HDPS 推理期完全冻结的参数化模型；边界分布 $p_1 = \mathcal{N}(\boldsymbol{0}, \boldsymbol{I})$ 为潜空间标准高斯先验，目标潜数据分布为推送测度（pushforward measure）$p_0 = E_\# p_{\text{data}}$。原文明确约定时间方向为从 $t = 1$（纯噪声）<font color="#ff0000">反向积分</font>至 $t = 0$（干净数据），因此离散推理步长为负增量 $-\Delta t$（对应 Eq. (6) 中沿负速度方向由 $\boldsymbol{z}_t$ 反推 $\boldsymbol{z}_{0|t}$ 的负号）。维数核对：左右两端均为 $\mathbb{R}^d$ 向量；存在唯一解需满足标准 ODE 正则条件（如 $v_\theta$ 关于 $\boldsymbol{z}$ 局部 Lipschitz 连续），原文作为预训练流匹配背景直接引用 Lipman 等 `[22]` 而不重证。
4. **线性条件插值路径与目标速度（Sec. 3.1 Eq. (3)）**：本式定义流匹配训练期连接干净潜变量与噪声潜变量的直路径，并导出条件目标速度，解释了流模型轨迹平直及 Sec. 4.1 一步锚定预测的数学来源。直觉上，它在任意样本 $\boldsymbol{z}_0$ 与噪声 $\boldsymbol{z}_1$ 之间连一条匀速直线。
$$
\boldsymbol{z}_t = (1 - t)\boldsymbol{z}_0 + t\boldsymbol{z}_1, \quad \dot{\boldsymbol{z}}_t = \boldsymbol{z}_1 - \boldsymbol{z}_0
$$
起点为配对随机变量 $\boldsymbol{z}_0 \sim p_0$ 与 $\boldsymbol{z}_1 \sim p_1$（通常独立采样）及时间 $t \in [0, 1]$。对线性组合 $\boldsymbol{z}_t = (1 - t)\boldsymbol{z}_0 + t\boldsymbol{z}_1$ 关于标量时间 $t$ 直接求全导数（将 $\boldsymbol{z}_0, \boldsymbol{z}_1$ 视为与 $t$ 无关的端点），立即得到恒定目标速度 $\dot{\boldsymbol{z}}_t = \frac{\mathrm{d}\boldsymbol{z}_t}{\mathrm{d}t} = -\boldsymbol{z}_0 + \boldsymbol{z}_1 = \boldsymbol{z}_1 - \boldsymbol{z}_0$，为精确等式。边界核对：$t = 0$ 时 $\boldsymbol{z}_0 = \boldsymbol{z}_0$，$t = 1$ 时 $\boldsymbol{z}_1 = \boldsymbol{z}_1$；各项均为 $\mathbb{R}^d$ 向量。该直线插值既决定了下式 Eq. (4) 的训练回归目标，也是 Sec. 4.1 一步预测干净锚点 $\boldsymbol{z}_{0|t}$（在 $\sigma_t = t$ 下由 $\boldsymbol{z}_t - t\dot{\boldsymbol{z}}_t = \boldsymbol{z}_0$ 精确反解）与 Sec. 4.4 状态插值更新 Eq. (11) 的结构原型。
5. **流匹配回归损失（Sec. 3.1 Eq. (4)）**：本式给出预训练速度场网络 $v_\theta$ 的训练目标，用于说明骨干模型先验的来源（HDPS 推理期冻结 $\theta$，不优化此损失）。直觉上，网络只需在随机插值点 $\boldsymbol{z}_t$ 处回归条件直线速度 $\boldsymbol{z}_1 - \boldsymbol{z}_0$，其期望最小化解即等于边际概率流速度场。
$$
\mathcal{L}_{\text{FM}}(\theta) = \mathbb{E}_{t, \boldsymbol{z}_0, \boldsymbol{z}_1}\!\left[\|v_\theta(\boldsymbol{z}_t, t) - (\boldsymbol{z}_1 - \boldsymbol{z}_0)\|^2\right]
$$
起点为 Eq. (3) 的插值路径 $\boldsymbol{z}_t$ 与目标速度 $\boldsymbol{z}_1 - \boldsymbol{z}_0$，外层期望对时间分布 $t$（原文未写具体采样分布，常见为 $[0, 1]$ 均匀分布或 SD3 的 logit-normal 分布，此处仅按原文标注为未指定细节）、$\boldsymbol{z}_0 \sim p_0$ 与 $\boldsymbol{z}_1 \sim p_1$ 取期望；输出为标量损失，用于预训练阶段更新网络参数 $\theta$。由条件流匹配理论 `[22]`（原文直接引用，未在文中展开证明），平方误差下对给定 $(\boldsymbol{z}_t, t)$ 的最优速度场满足条件期望 $\mathbb{E}[\boldsymbol{z}_1 - \boldsymbol{z}_0 \mid \boldsymbol{z}_t]$，其生成的概率流精确将 $p_1$ 输运至 $p_0$。训练完毕后，反向积分 Eq. (2) 并经 $D$ 解码即构成高效无条件/文本条件生成先验。
6. **纯潜空间数据一致性优化目标（Sec. 3.2 Eq. (5)）**：从 Sec. 3.2 起，作者剖析现有潜空间逆问题求解器的核心做法。在生成先验由流轨迹隐式维持（FlowDPS `[19]`、FlowLPS `[26]`）或由显式正则项 $R(\boldsymbol{z})$ 维持（FLAIR `[11]`）的前提下，主流方法将像素观测约束直接套在解码器输出上，在潜空间最小化重建损失。
$$
\boldsymbol{z}^* = \arg\min_{\boldsymbol{z}} \mathcal{L}_{\text{rec}}(\boldsymbol{z}), \quad \mathcal{L}_{\text{rec}}(\boldsymbol{z}) = \tfrac{1}{2}\|\mathcal{A}(D(\boldsymbol{z})) - \boldsymbol{y}\|^2
$$
该式为定义式（记为 Eq. (5)）：决策变量 $\boldsymbol{z} \in \mathbb{R}^d$，$D(\boldsymbol{z}) \in \mathbb{R}^n$ 为解码像素图，$\mathcal{A}(D(\boldsymbol{z})) - \boldsymbol{y}$ 为观测空间残差，系数 $\frac{1}{2}$ 用于求导时消去二次项因子 $2$。该式是纯推理期的测试时优化子问题，也是下文推导雅可比秩亏与“一阶流形盲区”的直接起点。
7. **复合潜空间梯度与自由度压缩比（Sec. 3.2 无编号公式第 1 项）**：对 Eq. (5) 关于 $\boldsymbol{z}$ 求梯度并量化 $J_D$ 的维度压扁程度，揭示复合反向传播 $\mathcal{A}\circ D$ 的结构性瓶颈。直觉上，任何像素残差要影响潜编码 $\boldsymbol{z}$，都必须先穿过 $J_D^\top$ 这道极窄的“漏斗”。
$$
\nabla_{\boldsymbol{z}} \mathcal{L}_{\text{rec}} = J_D^\top \mathcal{A}^\top\big(\mathcal{A}(D(\boldsymbol{z})) - \boldsymbol{y}\big)
$$
推导起点为 Eq. (5) $\mathcal{L}_{\text{rec}}(\boldsymbol{z}) = \frac{1}{2}\big(\mathcal{A}D(\boldsymbol{z}) - \boldsymbol{y}\big)^\top\big(\mathcal{A}D(\boldsymbol{z}) - \boldsymbol{y}\big)$（假设 $\mathcal{A}$ 为线性算子且 $D$ 在 $\boldsymbol{z}$ 处可微）。取微元扰动 $\mathrm{d}\boldsymbol{z} \in \mathbb{R}^d$：首先由解码器雅可比定义 $J_D = \frac{\partial D(\boldsymbol{z})}{\partial \boldsymbol{z}} \in \mathbb{R}^{n\times d}$ 得一阶展开 $\mathrm{d}(D(\boldsymbol{z})) = J_D\,\mathrm{d}\boldsymbol{z}$；因 $\mathcal{A}$ 为线性算子，有 $\mathrm{d}(\mathcal{A}D(\boldsymbol{z}) - \boldsymbol{y}) = \mathcal{A}J_D\,\mathrm{d}\boldsymbol{z}$；由欧几里得内积微分法则，
$$
\mathrm{d}\mathcal{L}_{\text{rec}} = \big(\mathcal{A}D(\boldsymbol{z}) - \boldsymbol{y}\big)^\top \mathcal{A} J_D\,\mathrm{d}\boldsymbol{z} = \Big(J_D^\top \mathcal{A}^\top\big(\mathcal{A}D(\boldsymbol{z}) - \boldsymbol{y}\big)\Big)^\top \mathrm{d}\boldsymbol{z}
$$
由此精确读出梯度 $\nabla_{\boldsymbol{z}} \mathcal{L}_{\text{rec}} = J_D^\top \mathcal{A}^\top(\mathcal{A}(D(\boldsymbol{z})) - \boldsymbol{y}) \in \mathbb{R}^d$。维度核对：观测残差 $\mathcal{A}(D(\boldsymbol{z})) - \boldsymbol{y}$ 经伴随算子 $\mathcal{A}^\top$ 反投影回像素空间 $\mathbb{R}^n$，再经 $J_D^\top \in \mathbb{R}^{d\times n}$ 压缩映射至潜空间 $\mathbb{R}^d$。紧接着作者给出具体维度测算：对分辨率 $H\times W$ 的三通道图像，$n = 3HW$；在广泛使用的 $4$ 通道、$8\times$ 空间下采样 VAE 架构下，$d = 4(H/8)(W/8) = HW/16$，故 $d = n/48$，潜空间仅保留约 $2.1\%$（精确值 $1/48 \approx 2.083\%$）的原始自由度。此处补充一项版本/实现边界核对（讲解者分析）：Sec. 5.1 实际采用的 Stable Diffusion 3 Medium `[12]` 使用的是 $16$ 通道、$8\times$ 空间下采样 VAE，对应 $d = 16(H/8)(W/8) = HW/4 = n/12 \approx 8.3\%$，虽高于 $4$ 通道示例的 $2.1\%$，但依然满足 $d \ll n$ 且 $J_D$ 严重列秩亏（$\mathrm{rank}(J_D) \le d \ll n$），因此几何盲区的定性结论完全成立。
8. **Proposition 3.1：一阶流形盲区（Sec. 3.2 Proposition 3.1）**：本命题把上述秩亏现象精确刻画为正交分解下的信息归零定理，是全篇提出混合域解耦的核心理论支点。直觉上，潜空间一阶梯度只能看见像素梯度投影在解码器局部切平面里的那极小一部分，垂直于切平面的全部高频修补方向被彻底抹除。
$$
\boldsymbol{g}_{\text{pixel}} = \mathcal{A}^\top\big(\mathcal{A}(D(\boldsymbol{z})) - \boldsymbol{y}\big) = \boldsymbol{g}_\parallel + \boldsymbol{g}_\perp, \quad \boldsymbol{g}_\parallel \in \mathcal{R}(J_D), \quad \boldsymbol{g}_\perp \in \mathcal{R}(J_D)^\perp \implies \nabla_{\boldsymbol{z}} \mathcal{L}_{\text{rec}} = J_D^\top \boldsymbol{g}_\parallel
$$
证明起点为上一式的精确梯度 $\nabla_{\boldsymbol{z}} \mathcal{L}_{\text{rec}} = J_D^\top \boldsymbol{g}_{\text{pixel}}$ 与实内积空间 $\mathbb{R}^n$ 的正交直和分解 $\mathbb{R}^n = \mathcal{R}(J_D) \oplus \mathcal{R}(J_D)^\perp$（对任意矩阵 $J_D \in \mathbb{R}^{n\times d}$ 无条件成立）。由线性代数基本定理，$\mathcal{R}(J_D)^\perp = \ker(J_D^\top)$：由于 $J_D$ 的全部列向量张成 $\mathcal{R}(J_D)$，任意 $\boldsymbol{g}_\perp \in \mathcal{R}(J_D)^\perp$ 与 $J_D$ 每一列的内积均为零，即精确推得 $J_D^\top \boldsymbol{g}_\perp = \boldsymbol{0}$。将其代入线性分解即得精确等式：
$$
\nabla_{\boldsymbol{z}} \mathcal{L}_{\text{rec}} = J_D^\top(\boldsymbol{g}_\parallel + \boldsymbol{g}_\perp) = J_D^\top \boldsymbol{g}_\parallel + J_D^\top \boldsymbol{g}_\perp = J_D^\top \boldsymbol{g}_\parallel
$$
边界条件与结论含义：该命题无条件适用于任意可微解码器 $D$ 与线性算子 $\mathcal{A}$ 在任意点 $\boldsymbol{z}$ 处的一阶梯度（若 $\mathcal{A}$ 非线性，把 $\mathcal{A}^\top$ 换成 $J_{\mathcal{A}}(D(\boldsymbol{z}))^\top$ 亦同）。需要注意其“局部一阶”边界——解码器流形 $D(\mathcal{Z})$ 是弯曲的非线性子流形，目标图像可能确实位于 $D(\mathcal{Z})$ 上，但当前点处指向目标的局部高频残差若落在 $\mathcal{R}(J_D)^\perp$ 中，一阶潜空间梯度更新无法朝该方向迈出一步，进而引发优化停滞。
9. **实证佐证与承上启下**：作者随即以 [Fig1 精读](#fig1) 验证 Proposition 3.1：在四类逆问题上追踪梯度范数发现，像素梯度 $\nabla_{\boldsymbol{x}}\mathcal{L}$ 保持平稳量级，而潜空间梯度 $\nabla_{\boldsymbol{z}}\mathcal{L}$ 剧烈衰减（随机修复任务中衰减约五个数量级并在采样后期趋近消失）；空间梯度图可视化进一步显示 $\nabla_{\boldsymbol{x}}\mathcal{L}$ 与图像残差高度结构对齐，而 $\nabla_{\boldsymbol{z}}\mathcal{L}$ 呈现粗糙无结构状态。这直接导出下一节 Sec. 4 的解耦设计：在全秩、稳定的像素空间执行测量一致性校正，而在潜空间专注先验演化。

## <font color="#ff0000">4.Hybrid-Domain Posterior Sampling</font>
本节系统阐述 HDPS 的四阶段混合域交替采样架构、数学推导、理论辩护、暖启动策略与计算复杂度分析，覆盖正文 Sec. 4.1–4.6 全部 8 项独立数学关系（Eq. (6)–(12) 及 Sec. 4.4 噪声端点扰动式）。整体流程见 [Fig2 精读](#fig2)，完整伪代码见 [Algorithm1 精读](#algorithm1)。
1. **总体架构与严格串行闭环**：在每个逆向时间步 $t$，HDPS 依次执行四个职责分离的阶段：（1）生成锚定（Generation Anchoring）——流模型预测干净潜编码 $\boldsymbol{z}_{0|t}$ 并解码为像素锚点 $\boldsymbol{x}_{0|t}$；（2）像素域校正（Pixel-Space Correction）——在像素空间运行 $N_x$ 步朗之万动力学以吸收全秩测量梯度，得 $\hat{\boldsymbol{x}}_{0|t}$；（3）潜空间对齐（Latent Alignment）——通过 $N_z$ 步解码器反演将修正图像回投到解码器流形，得 $\hat{\boldsymbol{z}}_{0|t}$；（4）状态更新（State Update）——把对齐后的潜编码与随机扰动噪声端点线性插值，推进至下一潜状态 $\boldsymbol{z}_{t-\Delta t}$。作者特意强调四阶段构成<font color="#ff0000">严格串行闭环</font>，而非两条并行分支或采样结束后的事后像素精修：
$$
\boldsymbol{z}_t \xrightarrow{\mathrm{flow}} \boldsymbol{z}_{0|t} \xrightarrow{D} \boldsymbol{x}_{0|t} \xrightarrow{\mathrm{Langevin}} \hat{\boldsymbol{x}}_{0|t} \xrightarrow{\mathrm{alignment}} \hat{\boldsymbol{z}}_{0|t} \xrightarrow{\mathrm{update}} \boldsymbol{z}_{t-\Delta t}
$$
由于 $\hat{\boldsymbol{z}}_{0|t}$ 显式输入 Eq. (11)，后续每一步潜空间状态演化均直接条件化于前一步的像素域物理校正；尽管对齐目标 Eq. (9) 本身不含显式流先验罚项，但流先验通过每步的外层预测初始化 $\boldsymbol{z}_{0|t}$ 与状态更新持续发挥约束作用（全部神经网络权重 $v_\theta, E, D$ 在推理全过程冻结）。
2. **阶段 1：基于流预测的生成锚定（Sec. 4.1 Eq. (6)）**：给定当前带噪潜状态 $\boldsymbol{z}_t$，利用带分类器自由引导（CFG `[15]`）的流网络 $v_\theta$ 一步估计干净潜变量 $\boldsymbol{z}_{0|t}$，再经解码器得到像素锚点 $\boldsymbol{x}_{0|t} = D(\boldsymbol{z}_{0|t})$。直觉上，$\boldsymbol{x}_{0|t}$ 代表在尚未施加当前步物理测量校正前，流先验对干净图像的最佳估计。
$$
\boldsymbol{z}_{0|t} = \boldsymbol{z}_t - \sigma_t \left[ (1 + \lambda)v_\theta(\boldsymbol{z}_t, t, c) - \lambda v_\theta(\boldsymbol{z}_t, t, \varnothing) \right]
$$
推导起点为 Eq. (3) 的线性流路径 $\boldsymbol{z}_t = (1 - \sigma_t)\boldsymbol{z}_0 + \sigma_t \boldsymbol{z}_1$（此处用流噪声调度 $\sigma_t \in [0, 1]$ 替代无参线性时间 $t$，对标准线性调度有 $\sigma_t = t$）以及目标速度 $\dot{\boldsymbol{z}}_t = \boldsymbol{z}_1 - \boldsymbol{z}_0$。将 $\boldsymbol{z}_1 = \boldsymbol{z}_0 + \dot{\boldsymbol{z}}_t$ 代入路径方程得 $\boldsymbol{z}_t = (1-\sigma_t)\boldsymbol{z}_0 + \sigma_t(\boldsymbol{z}_0 + \dot{\boldsymbol{z}}_t) = \boldsymbol{z}_0 + \sigma_t \dot{\boldsymbol{z}}_t$，移项即得一步去噪恒等式 $\boldsymbol{z}_0 = \boldsymbol{z}_t - \sigma_t \dot{\boldsymbol{z}}_t$。以 CFG 合成速度 $(1+\lambda)v_\theta(\boldsymbol{z}_t, t, c) - \lambda v_\theta(\boldsymbol{z}_t, t, \varnothing)$ 替代真实条件速度 $\dot{\boldsymbol{z}}_t$（等价于 $v_\theta(\boldsymbol{z}_t, t, \varnothing) + (1+\lambda)[v_\theta(\boldsymbol{z}_t, t, c) - v_\theta(\boldsymbol{z}_t, t, \varnothing)]$），即得到 Eq. (6)，为近似一步预测（在轨迹完全平直且 $v_\theta$ 精确时成为精确等式）。符号与维度核对：$\boldsymbol{z}_t, \boldsymbol{z}_{0|t}, v_\theta(\cdot) \in \mathbb{R}^d$；$\sigma_t \in [0, 1]$ 为标量噪声水平；$\lambda$ 为 CFG 尺度（实验固定 $\lambda = 2.0$，Table 4）；$c$ 为可选文本条件（FFHQ/AFHQ 固定提示词或 DIV2K 的 DAPE 文本描述），$\varnothing$ 为空文本条件。该 CFG 参数化使 $\lambda = 0$ 对应纯条件预测 $v_\theta(\boldsymbol{z}_t, t, c)$，而 $\lambda = 2.0$ 对应系数 $3v_\theta(\boldsymbol{z}_t, t, c) - 2v_\theta(\boldsymbol{z}_t, t, \varnothing)$；原文未单独讨论无文本条件（纯无条件生成）下的性能变化。随后解码 $\boldsymbol{x}_{0|t} = D(\boldsymbol{z}_{0|t}) \in \mathbb{R}^n$ 进入像素域。
3. **阶段 2：像素域近似后验分布（Sec. 4.2 Eq. (7)）**：为恢复被解码器秩亏雅可比丢弃的高频细节，HDPS 在未压缩像素空间中以解码锚点 $\boldsymbol{x}_{0|t}$ 为高斯先验均值构造局部近似后验分布，作为下一步朗之万采样的目标密度。直觉上，它要求像素修正结果 $\hat{\boldsymbol{x}}_{0|t}$ 同时满足两个软约束：前向退化后贴近观测 $\boldsymbol{y}$，且不过度偏离流模型给出的语义锚点 $\boldsymbol{x}_{0|t}$。
$$
p(\hat{\boldsymbol{x}}_{0|t} \mid \boldsymbol{x}_{0|t}, \boldsymbol{y}) \propto \exp\!\left(-\frac{\|\mathcal{A}\hat{\boldsymbol{x}}_{0|t} - \boldsymbol{y}\|^2}{2\sigma_y^2}\right) \cdot \exp\!\left(-\frac{\|\hat{\boldsymbol{x}}_{0|t} - \boldsymbol{x}_{0|t}\|^2}{2\tau_t^2}\right)
$$
该式为建模定义（记为 Eq. (7)）：第一因子来自 Eq. (1) 导出的精确高斯似然 $p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})$；第二因子将复杂的条件先验 $p(\hat{\boldsymbol{x}}_{0|t} \mid \boldsymbol{z}_t)$ 近似为各向同性高斯分布 $\mathcal{N}(\hat{\boldsymbol{x}}_{0|t}; \boldsymbol{x}_{0|t}, \tau_t^2\boldsymbol{I})$。其中经验退火标准差定义为 $\tau_t = \sigma_t / \sqrt{1 + \sigma_t^2}$（引用自 `[16, 34, 45]`）：当噪声水平 $\sigma_t$ 较大（采样早期）时，$\tau_t$ 较大、先验约束较宽松，允许像素更新较大幅度地向观测靠拢；当 $t \to 0$（$\sigma_t \to 0$，采样后期）时，$\tau_t \approx \sigma_t \to 0$，先验精度 $1/\tau_t^2$ 迅速收紧，防止像素更新破坏已成形的语义结构。需明确其近似边界：将非高斯自然图像条件分布近似为各向同性高斯分布是一种工程可解的替代假设，它忽略了像素间协方差结构，因此必须依赖后续的潜空间对齐将其拉回真实数据流形。
4. **阶段 2：像素域朗之万动力学更新（Sec. 4.2 Eq. (8)）**：从 Eq. (7) 指定的局部后验出发，以解码锚点初始化 $\hat{\boldsymbol{x}}_{0|t}^{(0)} = \boldsymbol{x}_{0|t}$，执行 $N_x$ 步未调整朗之万动力学（ULA）采样得到修正像素图像 $\hat{\boldsymbol{x}}_{0|t} = \hat{\boldsymbol{x}}_{0|t}^{(N_x)}$。直觉上，每一步沿“减小观测残差”与“拉回锚点”的合力方向移动，并加入高斯探索噪声避免坍缩至单一过平滑点估计。
$$
\hat{\boldsymbol{x}}_{0|t}^{(j+1)} = \hat{\boldsymbol{x}}_{0|t}^{(j)} + \eta_x \!\left[ \frac{\mathcal{A}^\top\big(\boldsymbol{y} - \mathcal{A}\hat{\boldsymbol{x}}_{0|t}^{(j)}\big)}{\sigma_y^2} - \frac{\hat{\boldsymbol{x}}_{0|t}^{(j)} - \boldsymbol{x}_{0|t}}{\tau_t^2} \right] + \sqrt{2\eta_x}\,\boldsymbol{\xi}_j
$$
推导起点为 Eq. (7) 的对数后验密度与过阻尼朗之万动力学的离散化格式。第一步，对 Eq. (7) 两边取对数（略去与 $\hat{\boldsymbol{x}}_{0|t}$ 无关的对数归一化常数）：
$$
\log p(\hat{\boldsymbol{x}}_{0|t} \mid \boldsymbol{x}_{0|t}, \boldsymbol{y}) = -\frac{1}{2\sigma_y^2}\|\mathcal{A}\hat{\boldsymbol{x}}_{0|t} - \boldsymbol{y}\|^2 - \frac{1}{2\tau_t^2}\|\hat{\boldsymbol{x}}_{0|t} - \boldsymbol{x}_{0|t}\|^2 + \text{const.}
$$
第二步，在线性算子 $\mathcal{A}$ 假设下对 $\hat{\boldsymbol{x}}_{0|t}$ 求梯度：第一项梯度为 $-\frac{1}{\sigma_y^2}\mathcal{A}^\top(\mathcal{A}\hat{\boldsymbol{x}}_{0|t} - \boldsymbol{y}) = \frac{1}{\sigma_y^2}\mathcal{A}^\top(\boldsymbol{y} - \mathcal{A}\hat{\boldsymbol{x}}_{0|t})$；第二项梯度为 $-\frac{1}{\tau_t^2}(\hat{\boldsymbol{x}}_{0|t} - \boldsymbol{x}_{0|t})$。第三步，按步长 $\eta_x > 0$ 对过阻尼朗之万动力学执行 Euler–Maruyama 离散更新——在当前状态 $\hat{\boldsymbol{x}}_{0|t}^{(j)}$ 处加上漂移项 $\eta_x \nabla_{\hat{\boldsymbol{x}}_{0|t}} \log p(\hat{\boldsymbol{x}}_{0|t}^{(j)} \mid \boldsymbol{x}_{0|t}, \boldsymbol{y})$ 与各向同性高斯扩散噪声 $\sqrt{2\eta_x}\,\boldsymbol{\xi}_j$（其中 $\boldsymbol{\xi}_j \sim \mathcal{N}(\boldsymbol{0}, \boldsymbol{I})$ 各步独立采样），即精确得到 Eq. (8)。维度与条件核对：所有向量均在 $\mathbb{R}^n$ 中，要求 $\sigma_y > 0$、$\tau_t > 0$（注意当 $t \to 0$ 时若 $\sigma_t = 0$ 则 $\tau_t = 0$，实际离散网格最后一步需避免除零或设置下界，原文未显式交代 $\tau_t$ 的数值裁剪与步长 $\eta_x$ 的具体取值/调度）。因为似然梯度 $\mathcal{A}^\top(\boldsymbol{y} - \mathcal{A}\hat{\boldsymbol{x}}_{0|t}^{(j)})/\sigma_y^2$ 直接作用于像素空间 $\mathbb{R}^n$ 而不再左乘 $J_D^\top$，它可以自由更新 $\mathcal{R}(J_D)^\perp$ 中的正交高频方向，从根源避开 Proposition 3.1 的盲区。
作者特别以“Relation to DAPS”一段厘清创新归属：Eq. (8) 借鉴了 DAPS `[45]` 的退火朗之万策略，但定位截然不同——DAPS 中像素朗之万是完整求解器，而 HDPS 将其改造为嵌入潜空间流轨迹中的中间校正层，用解码锚点 $\boldsymbol{x}_{0|t}$ 替代像素扩散模型的去噪估计；本文的创新不在于朗之万公式本身，而在于将其与潜空间流匹配及随后的解码器反演对齐耦合。
5. **阶段 3：基于解码器反演的潜空间对齐（Sec. 4.3 Eq. (9)）**：经过朗之万采样得到的 $\hat{\boldsymbol{x}}_{0|t}$ 虽然满足观测物理约束，却不可避免携带来自有限步随机采样的离流形像素伪影。为了恢复生成一致性并把像素修正传回潜空间轨迹，HDPS 以当前流预测锚点 $\hat{\boldsymbol{z}}_{0|t}^{(0)} = \boldsymbol{z}_{0|t}$ 为起点，执行 $N_z$ 步测试时梯度下降反演解码器，输出 $\hat{\boldsymbol{z}}_{0|t} = \hat{\boldsymbol{z}}_{0|t}^{(N_z)}$。
$$
\hat{\boldsymbol{z}}_{0|t}^{(k+1)} = \hat{\boldsymbol{z}}_{0|t}^{(k)} - \eta_z\,\nabla_{\boldsymbol{z}} \|\hat{\boldsymbol{x}}_{0|t} - D(\hat{\boldsymbol{z}}_{0|t}^{(k)})\|^2
$$
推导起点为解码器流形上的欧氏最近点投影问题 $\min_{\boldsymbol{z}} \|\hat{\boldsymbol{x}}_{0|t} - D(\boldsymbol{z})\|^2$。利用链式法则展开其梯度（对可微解码器 $D$）：
$$
\nabla_{\boldsymbol{z}} \|\hat{\boldsymbol{x}}_{0|t} - D(\boldsymbol{z})\|^2 = -2 J_D(\boldsymbol{z})^\top \big(\hat{\boldsymbol{x}}_{0|t} - D(\boldsymbol{z})\big)
$$
代入梯度下降步长 $\eta_z > 0$（原文未给出 $\eta_z$ 具体数值，且未像 Eq. (5) 那样附加 $\frac{1}{2}$ 因子，常数因子 $2$ 可并入步长缩放）即得 $\hat{\boldsymbol{z}}_{0|t}^{(k+1)} = \hat{\boldsymbol{z}}_{0|t}^{(k)} + 2\eta_z J_D(\hat{\boldsymbol{z}}_{0|t}^{(k)})^\top(\hat{\boldsymbol{x}}_{0|t} - D(\hat{\boldsymbol{z}}_{0|t}^{(k)}))$。关键差异在于：反向传播图<font color="#ff0000">只经过解码器 D 而不含正向算子</font> $\mathcal{A}$，从而彻底消除复合算子 $\mathcal{A}\circ D$ 的梯度病态与深层计算图负担。
作者紧接着回答“为何不直接调用编码器 $\hat{\boldsymbol{z}} = E(\hat{\boldsymbol{x}})$”：尽管单次前向编码算力更低，但预训练编码器 $E$ 是在干净自然图像分布上训练的，对像素域朗之万引入的非高斯伪影高度敏感，极易把局部噪点映射到潜空间 $\mathcal{Z}$ 的错误语义区域，造成语义漂移。相比之下，以 $\boldsymbol{z}_{0|t}$ 为锚点做有限步解码器反演起到了<font color="#ff0000">流形滤波器（manifold filter）</font>的作用——它寻找最贴近 $\hat{\boldsymbol{x}}_{0|t}$ 有效结构的合法潜编码，同时自然拒斥解码器难以生成的离流形伪影（Sec. 5.3 的消融 [Table2 精读](#table2) 显示该设计在 FFHQ 修复上相对直接编码带来 $+3.38\text{ dB}$ 增益，正文此处四舍五入为 $+3.4\text{ dB}$；Appendix D.2 进一步阐释有限步数 $N_z$ 的早停隐式正则机理）。
6. **Theorem 4.1：流形盲区的二阶破局机制（Sec. 4.3 Eq. (10)）**：读者自然会追问：既然解码器反演 Eq. (9) 最终还是要通过 $J_D^\top$ 求梯度，为何“先像素更新、再反演投影”就能打破 Proposition 3.1 的盲区？作者给出 Theorem 4.1 加以理论解释（完整证明见 Appendix A 的 Eqs. (13)–(18)，此处先呈现定理结论与核心机制，并在附录节逐式验证并补充严格边界审视）。
定理条件：设 $\boldsymbol{x}_{0|t} = D(\boldsymbol{z}_{0|t})$，像素重建梯度 $\boldsymbol{g} = \nabla_{\boldsymbol{x}} \mathcal{L}_{\text{rec}}(\boldsymbol{x}_{0|t}) = \boldsymbol{g}_\parallel + \boldsymbol{g}_\perp$（其中 $\boldsymbol{g}_\parallel \in \mathcal{R}(J_D)$，$\boldsymbol{g}_\perp \in \mathcal{R}(J_D)^\perp$），假设 $D$ 二阶可微且海森张量为 $\mathcal{H}_D$。考虑理想化的单步确定性像素更新 $\hat{\boldsymbol{x}}_{0|t} = \boldsymbol{x}_{0|t} - \eta_x \boldsymbol{g}$ 与精确流形投影 $\hat{\boldsymbol{z}}_{0|t} = \arg\min_{\boldsymbol{z}} \|\hat{\boldsymbol{x}}_{0|t} - D(\boldsymbol{z})\|^2$，则有效图像空间增量 $\Delta \boldsymbol{x} = D(\hat{\boldsymbol{z}}_{0|t}) - \boldsymbol{x}_{0|t}$ 在正交分量 $\boldsymbol{g}_\perp$ 上的内积满足：
$$
\langle \Delta \boldsymbol{x}, \boldsymbol{g}_\perp \rangle = \tfrac{1}{2}\eta_x^2\,\boldsymbol{v}^\top \!\left(\boldsymbol{g}_\perp^\top \mathcal{H}_D\right) \boldsymbol{v} + \mathcal{O}(\eta_x^3), \quad \boldsymbol{v} = -(J_D^\top J_D)^{\dagger} J_D^\top \boldsymbol{g}_\parallel
$$
核心直觉与机制：当 $\hat{\boldsymbol{z}}_{0|t}(\eta_x)$ 围绕 $\eta_x = 0$ 做二阶泰勒展开时，一阶解码位移 $\eta_x J_D \boldsymbol{v}$ 和二阶切向位移 $\frac{1}{2}\eta_x^2 J_D \boldsymbol{w}$ 均落在切空间 $\mathcal{R}(J_D)$ 内，与 $\boldsymbol{g}_\perp$ 的内积严格为零；但解码器的非线性曲率项 $\frac{1}{2}\eta_x^2 \boldsymbol{v}^\top \mathcal{H}_D \boldsymbol{v}$ 弯曲出了切平面，从而在 $\boldsymbol{g}_\perp$ 方向产生非零二阶分量，且全程无需显式计算昂贵的海森张量 $\mathcal{H}_D$。其中符号 $\dagger$ 表示 Moore–Penrose 伪逆，$\boldsymbol{g}_\perp^\top \mathcal{H}_D \in \mathbb{R}^{d\times d}$ 表示将像素向量 $\boldsymbol{g}_\perp \in \mathbb{R}^n$ 与三阶张量 $\mathcal{H}_D \in \mathbb{R}^{n\times d\times d}$ 沿第一维缩并得到的对称矩阵（等价于标量函数 $\boldsymbol{z} \mapsto \langle \boldsymbol{g}_\perp, D(\boldsymbol{z}) \rangle$ 的海森矩阵）。
此处需给出严格的数学边界审视（讲解者分析，详见 Appendix A 复核）：第一，定理中的一阶切向向量 $\boldsymbol{v} = -(J_D^\top J_D)^\dagger J_D^\top \boldsymbol{g}_\parallel$ 仅依赖 $\boldsymbol{g}_\parallel$，若某点恰好满足 $\boldsymbol{g}_\parallel = \boldsymbol{0}$（纯正交残差），则 $\boldsymbol{v} = \boldsymbol{0}$ 会使 $\mathcal{O}(\eta_x^2)$ 项也归零，正交信息需经由更高阶展开进入；第二，Eq. (10) 只证明在 $\boldsymbol{g}_\perp^\top \mathcal{H}_D \neq \boldsymbol{0}$ 且 $\boldsymbol{v} \neq \boldsymbol{0}$ 时内积非零，但要降低测量损失需满足下降方向 $\langle \Delta \boldsymbol{x}, \boldsymbol{g}_\perp \rangle < 0$，原文并未给出该二次型恒负的条件；第三，定理假设单步无噪梯度与精确全局投影 $\arg\min$，而实际算法运行 $N_x$ 步带先验牵引的随机朗之万与 $N_z$ 步有限梯度下降；第四，原文称纯潜空间优化在各阶均满足 $\langle \Delta \boldsymbol{x}, \boldsymbol{g}_\perp \rangle = 0$ 实际上是将解码器线性化看待的结果——非线性解码器沿纯潜空间步长前移也会触发曲率偏移，但二者本质区别在于 HDPS 像素目标 $\hat{\boldsymbol{x}}_{0|t}$ 显式携带了 $\boldsymbol{g}_\perp$ 并由多步迭代不断重算新位置的切空间 $J_D(\hat{\boldsymbol{z}}^{(k)})$，而纯潜空间优化在每步起点都丢弃了 $\boldsymbol{g}_\perp$。
7. **阶段 4：噪声端点随机注入与状态推进（Sec. 4.4 无编号公式第 1 项与 Eq. (11)）**：为了保持后验采样多样性并防止确定性 ODE 因离散误差陷入局部极小，HDPS 参照 SDE 随机采样思想 `[35]`，先对当前噪声端点 $\boldsymbol{z}_{1|t}$ 注入独立高斯扰动，再与对齐后的干净潜编码 $\hat{\boldsymbol{z}}_{0|t}$ 线性插值推进至 $t - \Delta t$。
$$
\hat{\boldsymbol{z}}_{1|t} = \alpha_t \boldsymbol{z}_{1|t} + \sqrt{1 - \alpha_t^2}\,\boldsymbol{\epsilon}', \quad \alpha_t = 1 - \sigma_t, \quad \boldsymbol{\epsilon}' \sim \mathcal{N}(\boldsymbol{0}, \boldsymbol{I})
$$
$$
\boldsymbol{z}_{t - \Delta t} = (1 - \sigma_{t - \Delta t})\,\hat{\boldsymbol{z}}_{0|t} + \sigma_{t - \Delta t}\,\hat{\boldsymbol{z}}_{1|t}
$$
对第一式（Sec. 4.4 无编号公式第 1 项）执行方差守恒核对：假设噪声端点 $\boldsymbol{z}_{1|t}$ 近似服从标准高斯分布 $\mathcal{N}(\boldsymbol{0}, \boldsymbol{I})$ 且与新采样扰动 $\boldsymbol{\epsilon}' \sim \mathcal{N}(\boldsymbol{0}, \boldsymbol{I})$ 独立，因 $\alpha_t = 1 - \sigma_t \in [0, 1]$，故混合后方差满足 $\mathrm{Cov}(\hat{\boldsymbol{z}}_{1|t}) = \alpha_t^2 \boldsymbol{I} + (1 - \alpha_t^2)\boldsymbol{I} = \boldsymbol{I}$，精确保持单位协方差结构。从退火行为看：高噪声初期 $\sigma_t \to 1$ 时 $\alpha_t \to 0$，$\hat{\boldsymbol{z}}_{1|t} \approx \boldsymbol{\epsilon}'$，注入较强随机探索；临近终点 $\sigma_t \to 0$ 时 $\alpha_t \to 1$，$\hat{\boldsymbol{z}}_{1|t} \approx \boldsymbol{z}_{1|t}$，轨迹趋于确定性收敛。需要指出原文的一处定义缺口：正文直接使用符号 $\boldsymbol{z}_{1|t}$ 称其为“噪声端点”，但未写出 $\boldsymbol{z}_{1|t}$ 的显式表达式；按 Eq. (3) 线性插值关系 $\boldsymbol{z}_t = (1-\sigma_t)\boldsymbol{z}_{0|t} + \sigma_t \boldsymbol{z}_{1|t}$ 与 Eq. (6) 可核对补推得 $\boldsymbol{z}_{1|t} = \frac{\boldsymbol{z}_t - (1-\sigma_t)\boldsymbol{z}_{0|t}}{\sigma_t} = \boldsymbol{z}_t + (1-\sigma_t)[(1+\lambda)v_\theta(\boldsymbol{z}_t, t, c) - \lambda v_\theta(\boldsymbol{z}_t, t, \varnothing)]$（标明为基于 Eq. (3) 与 Eq. (6) 的可核对补推）。
对第二式 Eq. (11) 核对定义与作用：它直接复用 Eq. (3) 的线性流插值公式，把原无条件端点 $(\boldsymbol{z}_0, \boldsymbol{z}_1)$ 替换为测量对齐后的干净潜编码 $\hat{\boldsymbol{z}}_{0|t}$ 与随机扰动后的噪声端点 $\hat{\boldsymbol{z}}_{1|t}$，并在目标时刻 $t - \Delta t$ 处按调度 $\sigma_{t-\Delta t}$ 组合，从而把像素域校正无缝写回潜空间流轨迹。当到达最后一步 $\sigma_0 = 0$ 时，$(1-\sigma_0)\hat{\boldsymbol{z}}_{0|t} + \sigma_0 \hat{\boldsymbol{z}}_{1|t} = \hat{\boldsymbol{z}}_{0|t}$，纯由对齐干净潜码决定最终状态。
8. **SNR 感知混合噪声暖启动策略（Sec. 4.5 Eq. (12)）**：本式解决混合域采样在极高噪声起点（$t \to 1$，零信噪比）解码锚点混乱失效的问题。直觉上，与其从纯随机噪声盲目起步，不如借廉价伪逆 $\mathcal{A}^\dagger \boldsymbol{y}$ 给出一个粗略的几何底稿，编码后按目标时刻 $t_0 < 1$ 的信噪比混入高斯噪声作为起点。
$$
\boldsymbol{z}_{t_0} = \sigma_{t_0}\,\boldsymbol{\epsilon} + (1 - \sigma_{t_0})\,E(\mathcal{A}^\dagger \boldsymbol{y}), \quad \boldsymbol{\epsilon} \sim \mathcal{N}(\boldsymbol{0}, \boldsymbol{I})
$$
该式为定义式（记为 Eq. (12)），与 Eq. (3) 的前向线性加噪路径 $\boldsymbol{z}_{t_0} = (1-\sigma_{t_0})\boldsymbol{z}_0 + \sigma_{t_0}\boldsymbol{z}_1$ 结构完全一致，仅以粗糙伪逆的潜编码 $E(\mathcal{A}^\dagger \boldsymbol{y})$ 替代未知真实潜码 $\boldsymbol{z}_0$。默认取 $t_0 = 0.8$（消融依据见 Sec. 5.4 的 [Fig5 精读](#fig5) 与 Appendix C.3 的 [Fig7 精读](#fig7)）。维度核对：$\mathcal{A}^\dagger \boldsymbol{y} \in \mathbb{R}^n$，$E(\mathcal{A}^\dagger \boldsymbol{y}), \boldsymbol{\epsilon}, \boldsymbol{z}_{t_0} \in \mathbb{R}^d$。虽然 Sec. 4.3 排斥在中间迭代中反复使用编码器 $E$，但在 $t_0 = 0.8$ 处仅执行一次 $E(\mathcal{A}^\dagger \boldsymbol{y})$ 并叠加权重 $\sigma_{t_0}$ 的强高斯噪声，旨在提供粗略几何定位而非精细高频传输，且随后 50 步采样会持续修正初始编码偏差。原文未逐一说明五类任务中廉价伪逆 $\mathcal{A}^\dagger$ 的具体实现形式（例如掩码修复、大核模糊与 $12\times$ 超分各自采用的近似逆算子）。
9. **计算复杂度分析（Sec. 4.6）**：作者将 HDPS 每步外循环开销拆为三项：（i）速度场网络 $v_\theta$ 的两次 CFG 前向传播（与所有流匹配基线相同）；（ii）$N_x$ 步像素域朗之万更新（$x$-optimization），仅涉及正向/伴随算子运算，完全不需要神经网络反向传播；（iii）$N_z$ 步潜空间对齐（$z$-optimization），仅穿过解码器 $D$ 做反向传播。与传统潜空间优化方法（如 FlowDPS 必须穿过复合算子 $\mathcal{A}\circ D$ 反向传播）相比，HDPS 将复杂的复合梯度拆解为两个专职子任务，作者指出在同等迭代预算下两项子任务总耗时反而低于复合反向传播（详见 Sec. 5.5 的 [Table3 精读](#table3) 与 Appendix C.1 的 [Table5 精读](#table5)）。本节完整交付了 HDPS 的算法设计与理论机制，下面先集中逐行精读 Algorithm 1，再进入实验与全部图表的全面核验。

## 5.Algorithms
正文共包含 1 个独立算法框（Algorithm 1），出现在 Sec. 3.2/Sec. 4 衔接处并由 Sec. 4 与 Sec. 4.5 共同引用；附录未包含额外算法框。以下严格按五步详解指南逐行拆解。
<a id="algorithm1"></a>
#### Algorithm1:
1. **定位、题名与用途**：原题名为 *Hybrid-Domain Posterior Sampling*，对应 Sec. 4 整章（并在 Sec. 4.5 末尾总结引用）。该算法是 HDPS 的完整测试时（推理期）后验采样流程，全部神经网络权重 $v_\theta, E, D$ 均保持冻结，不执行任何模型参数训练。
2. **输入、输出与隐含参数核对**：
   - **显式输入**：带噪观测 $\boldsymbol{y}$；已知正向退化算子 $\mathcal{A}$；预训练流匹配速度场网络 $v_\theta$ 与预训练 VAE 编解码器 $(E, D)$；流噪声调度 $\sigma_t$ 与像素先验经验退火调度 $\tau_t = \sigma_t / \sqrt{1+\sigma_t^2}$；超参数初始时刻 $t_0$（默认 $0.8$）、离散时间步长 $\Delta t$（由 $\text{NFE}=50$ 决定）、像素域朗之万步数 $N_x$（默认 $20$）与潜空间对齐步数 $N_z$（默认 $15$）。
   - **显式输出**：复原像素图像 $\hat{\boldsymbol{x}}_0 \in \mathbb{R}^n$。
   - **原文伪代码省略但执行必需的隐含输入**：文本条件 $c$、CFG 尺度 $\lambda$（默认 $2.0$）、测量噪声标准差 $\sigma_y$（实验记为 $\sigma_n = 0.03$）、伪逆算子 $\mathcal{A}^\dagger$、像素域朗之万步长 $\eta_x$ 与潜空间对齐步长 $\eta_z$，以及 $\boldsymbol{z}_{1|t}$ 的计算方式。其中 $\eta_x$、$\eta_z$ 与离散 $\sigma_t$ 网格具体数值在论文正文与附录均未给出（记为原文缺失细节）。
3. **逐行步骤详解**：
   - **初始化（Line 1）**：`Initialize` $\boldsymbol{z}_{t_0} \leftarrow \sigma_{t_0}\boldsymbol{\epsilon} + (1-\sigma_{t_0})E(\mathcal{A}^\dagger \boldsymbol{y})$。读取观测 $\boldsymbol{y}$、廉价伪逆 $\mathcal{A}^\dagger$、编码器 $E$ 与新采样标准高斯噪声 $\boldsymbol{\epsilon} \sim \mathcal{N}(\boldsymbol{0}, \boldsymbol{I})$，按 Eq. (12) 构造初始带噪潜变量 $\boldsymbol{z}_{t_0}$。此步绕开 $t = 1$ 的零信噪比混乱区，为首步像素校正提供基本合理的几何锚点，并将 $\boldsymbol{z}_{t_0}$ 传入主循环。
   - **外层逆向时间循环（Line 2）**：`for` $t = t_0, t_0 - \Delta t, \dots, 0$ `do`。沿逆向时间轴由 $t_0$ 逐步退火至 $0$，控制整条生成轨迹的演进；每次迭代依次串行执行四个阶段。
   - **阶段 1：Generation Anchoring（Lines 3–4）**：先依据 Eq. (6) 通过两次 $v_\theta$ 前向推理（条件 $c$ 与空条件 $\varnothing$）计算 CFG 预测的干净潜码 $\boldsymbol{z}_{0|t}$；随后调用冻结解码器计算 $\boldsymbol{x}_{0|t} \leftarrow D(\boldsymbol{z}_{0|t})$。该步将当前潜状态翻译为像素空间语义锚点 $\boldsymbol{x}_{0|t}$，同时保留潜锚点 $\boldsymbol{z}_{0|t}$ 供阶段 3 作为反演起点。
   - **阶段 2：Pixel-Space Correction（Line 5）**：以 $\hat{\boldsymbol{x}}_{0|t}^{(0)} = \boldsymbol{x}_{0|t}$ 为起点，按 Eq. (8) 迭代执行 $N_x$ 步像素域朗之万更新，每步同时读取观测 $\boldsymbol{y}$、算子 $\mathcal{A}/\mathcal{A}^\top$、像素锚点 $\boldsymbol{x}_{0|t}$ 与独立高斯噪声 $\boldsymbol{\xi}_j$，输出满足测量约束的修正图像 $\hat{\boldsymbol{x}}_{0|t} = \hat{\boldsymbol{x}}_{0|t}^{(N_x)}$。此步置于解码之后、对齐之前，确保测量梯度在全秩像素空间中被无损吸收。
   - **阶段 3：Latent Alignment（Line 6）**：以 $\hat{\boldsymbol{z}}_{0|t}^{(0)} = \boldsymbol{z}_{0|t}$ 为起点，按 Eq. (9) 对目标 $\min_{\boldsymbol{z}} \|\hat{\boldsymbol{x}}_{0|t} - D(\boldsymbol{z})\|^2$ 执行 $N_z$ 步梯度下降，输出对齐潜编码 $\hat{\boldsymbol{z}}_{0|t} = \hat{\boldsymbol{z}}_{0|t}^{(N_z)}$。按此顺序先做有限步解码器反演再更新潜状态，可利用解码器流形过滤阶段 2 引入的离流形像素噪点并避免直接编码 $E(\hat{\boldsymbol{x}}_{0|t})$ 的语义漂移。
   - **阶段 4：State Update（Line 7）**：依据 Sec. 4.4 与 Eq. (11)，先对噪声端点 $\boldsymbol{z}_{1|t}$ 按 $\alpha_t = 1 - \sigma_t$ 混入独立高斯扰动 $\boldsymbol{\epsilon}'$ 得 $\hat{\boldsymbol{z}}_{1|t}$，再以 $\boldsymbol{z}_{t-\Delta t} = (1-\sigma_{t-\Delta t})\hat{\boldsymbol{z}}_{0|t} + \sigma_{t-\Delta t}\hat{\boldsymbol{z}}_{1|t}$ 生成下一时间步的带噪潜状态并送入下轮循环。
   - **循环终止与最终返回（Line 8）**：`return` $\hat{\boldsymbol{x}}_0 = D(\hat{\boldsymbol{z}}_0)$。循环结束后对最终对齐潜编码 $\hat{\boldsymbol{z}}_0$ 做一次解码输出最终复原图，确保交付结果严格位于预训练解码器流形上而非残留未过滤像素噪点的中间图 $\hat{\boldsymbol{x}}_{0|t}$。
4. **循环边界、随机源与符号一致性核查**：
   - **终点索引边界**：伪代码写 `for` $t = t_0, t_0 - \Delta t, \dots, 0$，但循环体末尾执行 $\boldsymbol{z}_{t-\Delta t}$ 更新——若在 $t = 0$ 处仍执行 Eq. (11)，则索引 $t - \Delta t < 0$ 越界；同时循环体内产出 $\hat{\boldsymbol{z}}_{0|t}$ 与 $\boldsymbol{z}_{t-\Delta t}$，而返回行使用记号 $\hat{\boldsymbol{z}}_0$。合理执行含义为：共执行 $\text{NFE}$ 步逆向采样，在最后一步完成对齐后直接以该步对齐潜码作为 $\hat{\boldsymbol{z}}_0$（或以 $\sigma_0 = 0$ 终止而不越界），此为伪代码简写造成的轻微记号跳变。
   - **三处随机源**：初始化噪声 $\boldsymbol{\epsilon}$（Eq. (12)）、像素朗之万噪声 $\boldsymbol{\xi}_j$（Eq. (8)，在 Fig. 2 图中记为 $\boldsymbol{\epsilon}_j$）以及状态更新噪声 $\boldsymbol{\epsilon}'$（Sec. 4.4 / Eq. (11)），共同决定采样随机性与后验探索范围（Appendix D.3）。
   - **依赖关系**：阶段 2 仅依赖 $\mathcal{A}, \mathcal{A}^\top, \boldsymbol{y}, \boldsymbol{x}_{0|t}$，不需反传神经网络；阶段 3 仅反传 $D$，不经 $\mathcal{A}$；阶段 1 与阶段 4 仅在潜空间调用 $v_\theta$ 与线性插值。
5. **输出用途、适用条件与复杂度**：输出 $\hat{\boldsymbol{x}}_0$ 直接用于 Sec. 5 的 PSNR、SSIM、LPIPS 指标评估与视觉对比。算法成立依赖于已知线性正向算子 $\mathcal{A}$（或可微非线性算子及其雅可比 $J_{\mathcal{A}}$，见 Appendix D.4）、已知高斯噪声方差 $\sigma_y^2$ 与足够表达目标图像的预训练解码器 $D$。单次采样计算量为 $\text{NFE}$ 次（2 次 $v_\theta$ 前向 + 1 次锚点解码 + $N_x$ 次像素域算子评估 + $N_z$ 次解码器前向与反传）加 1 次初始编码与 1 次终步解码；在单卡 RTX 4090 上以 $\text{NFE}=50$ 执行 FFHQ 高斯去模糊，$N_z=N_x=3$ 耗时 $6.21\text{ s}$，$N_z=N_x=15$ 耗时 $15.46\text{ s}$（[Table3 精读](#table3)），在同等 $N_z$ 下均快于复合反传基线 FlowDPS。
## 6.Experiments
本节对应原文 Sec. 5（5.1–5.6），全面覆盖实验协议、三数据集五任务主结果、解耦与对齐消融、暖启动初始化消融、运行时间分析与内循环超参数敏感性；涉及的全部正文图表均已链接至第 7 节的六步精读条目。
1. **实验设置（Sec. 5.1）**：
   - **任务与退化算子**：评测五类已知线性逆问题——（i）高斯去模糊（卷积核大小 $61$，标准差 $3.0$）；（ii）运动去模糊（卷积核大小 $61$，强度 $0.5$）；（iii）$12\times$ 双三次插值超分辨率（SR x12 Bicubic）；（iv）$12\times$ 平均池化超分辨率（SR x12 Avgpool）；（v）随机图像修复（Random Inpainting，随机遮挡 $30\%\text{–}70\%$ 像素）。所有观测均叠加标准差 $\sigma_n = 0.03$ 的加性高斯噪声。
   - **数据集与分辨率**：涵盖三组高分辨率基准——FFHQ `[17]` 验证集 $1{,}000$ 张人脸图像、AFHQ `[6]` 验证集 $1{,}000$ 张猫狗图像，以及 DIV2K `[1]` 训练集 $800$ 张通用自然图像；全部图像统一缩放至 $768\times 768$ 分辨率。
   - **基线、统一骨干与指标**：对比五个代表性潜空间求解器——潜空间退火后验采样 LatentDAPS `[45]`、潜扩散硬一致性方法 ReSample `[32]`，以及三个流匹配求解器 FlowChef `[27]`、FlowDPS `[19]` 与 FLAIR `[11]`。为保证公平，所有方法均基于同一预训练 **Stable Diffusion 3 Medium** `[12]` 骨干实现，CFG 引导尺度统一为 $\lambda = 2.0$，文本条件使用数据集特定提示词（FFHQ 用 `"a photo of a closed face"`，AFHQ 用 `"a photo of a closed face of a dog/cat"`，DIV2K 用 DAPE `[42]` 自动生成的图像描述）。评测采用双维度指标：像素与结构保真度指标 PSNR（越高越好）与 SSIM `[39]`（越高越好），以及感知质量指标 LPIPS `[47]`（越低越好）。注：正文未将像素域扩散求解器（DPS、DAPS）放入 $768\times 768$ 主表，原因是缺乏同能力公开高分辨率像素先验，相关 $256\times 256$ 补充对照见 Appendix D.1 的 [Table6 精读](#table6)。
2. **主实验定量与定性结果（Sec. 5.2）**：
   - **定量结论**（详见 [Table1 精读](#table1)）：在三组数据集的五类任务（共 $45$ 项指标单元格）中，HDPS 总体呈现领先优势，且信息损失越严重、高频结构越关键的任务增益越大。例如在 FFHQ 上，HDPS 在随机修复和运动去模糊上分别超越次优基线 FLAIR 达 $+1.88\text{ dB}$ 与 $+2.27\text{ dB}$，LPIPS 降幅最高达 $30\%$（$0.020 \to 0.014$）；AFHQ 上同类提升为 $+1.37\text{ dB}$ 与 $+1.72\text{ dB}$；在通用场景 DIV2K 上也于修复与两类去模糊全面夺冠，验证了方法不局限于特定人脸/动物先验。在高度病态的 $12\times$ 超分任务上呈现清晰的失真—感知权衡：双三次超分下 HDPS 在三数据集全部拿到最高 PSNR 与 SSIM，LPIPS 与 FlowDPS 接近或更优；平均池化超分下 FlowDPS 在三数据集略微领先 PSNR/SSIM，而 HDPS 在全部三数据集获得最优 LPIPS。
   - **视觉对比**（详见 [Fig3 精读](#fig3)）：在 $12\times$ 平均池化超分（摩天轮）上，FlowDPS 与 FlowChef 出现支架断裂和混叠，HDPS 能较完整恢复细密几何结构；在随机修复（犬类面部）和高斯去模糊（人像）上，纯潜空间方法出现“塑料感”过度平滑，ReSample 残留网格状伪影，HDPS 在毛发丝、皮肤纹理和局部 LPIPS 上表现最优。
3. **消融一：解耦框架与对齐策略（Sec. 5.3）**：在 FFHQ 的随机修复与高斯去模糊任务上对比四种变体——`Latent-Only`（经 $\mathcal{A}\circ D$ 反传）、`Pixel + Encoder`（像素朗之万后直接 $\boldsymbol{z} = E(\hat{\boldsymbol{x}})$）、`HDPS w/o Init`（像素朗之万 + 解码器反演对齐，从 $t_0=1.0$ 起步）与 `HDPS (Full)`（加入 $t_0=0.8$ 暖启动）。定量结果（[Table2 精读](#table2)）与视觉消融（[Fig4 精读](#fig4)）共同表明：`Latent-Only` 因流形盲区过早停滞且呈现色彩/频谱失真；`Pixel + Encoder` 虽改善了 LPIPS，但编码器把像素梯度噪点映射到错误的潜语义区，导致显著语义漂移并在高斯去模糊上将 SSIM 从 $0.781$ 砸低至 $0.619$；完整 `HDPS` 相对 `Pixel + Encoder` 在修复上提高 $+3.38\text{ dB}$、在高斯去模糊上提高 $+3.11\text{ dB}$ 且将 SSIM 恢复至 $0.823$，证实优化式解码器反演是充当流形滤波器的关键部件。需客观注明的是，Table 2 中 `HDPS (Full)` 的 FFHQ 数值（修复 $34.24\text{ dB}$、高斯去模糊 $30.15\text{ dB}$）与 Table 1（$34.62\text{ dB}$、$30.06\text{ dB}$）略有差异，但正文未说明 Table 2 是否采用了 FFHQ 子集或不同随机种子。
4. **消融二：暖启动初始化时间（Sec. 5.4）**：针对初始时刻 $t_0$，固定总步数 $\text{NFE}=50$，对比从 $t_0 = 1.0$ 标准高斯起步与从 $t_0 = 0.8$ 的 SNR 感知暖启动。解码轨迹可视化（[Fig5 精读](#fig5)）表明，当 $t > 0.8$ 处于极低信噪比区时，解码锚点 $D(\boldsymbol{z}_{0|t})$ 缺乏几何连贯性，像素校正反而引入持续残留的高频伪影；$t_0 = 0.8$ 从第一步即具备清晰语义定位。定量上（[Table2 精读](#table2) 第 3–4 行），暖启动在修复与高斯去模糊上分别带来 $+0.39\text{ dB}$ 与 $+0.47\text{ dB}$（文中概括为约 $+0.4\text{ dB}$）的稳定提升；$t_0 \in \{1.0, 0.9, \dots, 0.5\}$ 的完整扫描柱状图见 Appendix C.3（[Fig7 精读](#fig7)）。
5. **运行时间与效率分析（Sec. 5.5）**：在单卡 RTX 4090、$\text{NFE}=50$、FFHQ 高斯去模糊设置下对比各方法墙钟耗时与 PSNR（[Table3 精读](#table3)）。结果显示两点关键证据：其一，低预算 `HDPS`（$N_z = 3, N_x = 3$，耗时 $6.21\text{ s}$）以 $28.82\text{ dB}$ 领先高预算 `FlowDPS`（$N_z = 15$，耗时 $16.95\text{ s}$，$26.56\text{ dB}$）达 $+2.26\text{ dB}$，证明打破流形盲区远比在潜空间盲目堆叠迭代步数有效；其二，同等 $N_z$ 下 HDPS 的总时间反而略低于 FlowDPS（$6.21\text{ s}$ 对比 $6.86\text{ s}$；$15.46\text{ s}$ 对比 $16.95\text{ s}$），印证解耦避免了高开销的复合算子 $\mathcal{A}\circ D$ 反向传播链（分项耗时拆解见 Appendix C.1 [Table5 精读](#table5)）。
6. **内循环超参数敏感性（Sec. 5.6）**：分别扫描像素朗之万步数 $N_x$ 与潜对齐步数 $N_z$（取值 $\{5, 10, 15, 20, 30, 40\}$，见 [Fig6 精读](#fig6)）。增大 $N_x$ 能有效降低 LPIPS 并恢复高频细节，但在高斯去模糊上超过 $N_x = 20$ 后 PSNR 轻微回落；增大 $N_z$ 先同时提升保真度与感知质量，但超过 $N_z = 15$ 后对齐开始过拟合中间像素图 $\hat{\boldsymbol{x}}_{0|t}$ 中的噪声，使两项任务的 PSNR（及高斯去模糊的 LPIPS）显著恶化。综合质量与耗时权衡，作者选定 $N_x = 20$、$N_z = 15$ 作为全局默认配置（见 Appendix B.1 [Table4 精读](#table4)）。

## 7.Body Figures & Tables
正文共包含 9 项独立图表（6 张图、3 张表），按原文版面顺序依次为 Fig1、Fig2、Table1、Fig3、Fig4、Table2、Fig5、Table3、Fig6。本节对全部 9 项执行六步精读，并选定 **Fig2** 为全篇最核心架构图以红色标出。
<a id="fig1"></a>
#### Fig1:
1. **位置与目的**：位于 Sec. 3.2（*Why Latent-Only Optimization Fails*），原题 *Latent vs. pixel-space gradient dynamics*。作者用该图从数值稳定性与空间结构信息两方面，为 Proposition 3.1（一阶流形盲区）提供直接实证证据。
2. **读法说明**：包含左右两个子图。子图 **(a) Gradient norm evolution** 为 $2\times 2$ 折线图矩阵，对应四类逆问题（左上 `Random Inpainting`、右上 `Gaussian Deblur`、左下 `Motion Deblur`、右下 `SR Bicubic ×12`）；横轴为采样去噪步数 `Denoising Step`（$0$ 至 $50$），纵轴为对数刻度的梯度范数 `Gradient Norm`；蓝色实线表示像素域梯度 $\boldsymbol{g}_{\text{pixel}}$，红色虚线表示潜空间梯度 $\boldsymbol{g}_{\text{latent}}$。子图 **(b) Gradient visualization** 为 $3\times 4$ 视觉对比网格，三行对应采样进度 `NFE=10`、`NFE=25`、`NFE=40`，四列依次为当前图像 `Input` $\boldsymbol{x}$、像素残差图 `Residual`、像素梯度图 $\boldsymbol{g}_{\text{pixel}}$ 与潜空间梯度图 $\boldsymbol{g}_{\text{latent}}$（示例对象为一张婴儿人脸图）。
3. **逐项展开**：
   - **子图 (a) 四任务范数曲线**：在 `Random Inpainting` 中，$\boldsymbol{g}_{\text{latent}}$ 起始量级超过 $10^0$，前 $5$ 步内骤降两个多数量级至约 $2\times 10^{-3}$，随后在步数 $40\text{–}50$ 再次陡降至约 $10^{-5}$（总跨度约五个数量级），而 $\boldsymbol{g}_{\text{pixel}}$ 全程平缓保持在 $10^{-3}$ 至 $8\times 10^{-5}$ 之间。在 `Gaussian Deblur` 中，$\boldsymbol{g}_{\text{latent}}$ 在前 $40$ 步维持于 $10^{-3}\text{–}3\times 10^{-4}$，但在第 $45\text{–}50$ 步断崖式跌破 $10^{-5}$；$\boldsymbol{g}_{\text{pixel}}$ 从约 $1.5\times 10^{-4}$ 平滑下降至约 $10^{-5}$。在 `Motion Deblur` 中，$\boldsymbol{g}_{\text{latent}}$ 后期垂直坠落至 $10^{-8}$（总衰减超五个数量级，末端可见阴影区间），而 $\boldsymbol{g}_{\text{pixel}}$ 稳定维持于 $2\times 10^{-4}\text{–}2\times 10^{-5}$。在 `SR Bicubic ×12` 中，$\boldsymbol{g}_{\text{latent}}$ 同样在第 $45\text{–}50$ 步跌破 $10^{-5}$ 下探至 $10^{-6}$ 量级，而 $\boldsymbol{g}_{\text{pixel}}$ 保持在 $2\times 10^{-4}\text{–}10^{-5}$。
   - **子图 (b) 空间梯度图**：在 `NFE=10`、`25`、`40` 三个阶段，`Residual` 与 $\boldsymbol{g}_{\text{pixel}}$ 均清晰勾勒出五官轮廓、眼睑、嘴唇与衣领边缘；反观 $\boldsymbol{g}_{\text{latent}}$（最右列）充满粗糙块状纹理与斜向伪影，难以辨识精细面部边缘，尤其到 `NFE=40` 时已几乎失去与高频残差的空间对应关系。
4. **趋势与异常核查**：图像确实展示了潜空间梯度在采样后期（第 $40\text{–}50$ 步高频精修关键期）剧烈塌缩、空间方向性丧失的现象。但细读坐标还可见两点原文未展开的客观事实：第一，在前中期（步数 $0\text{–}40$），$\boldsymbol{g}_{\text{latent}}$ 的范数绝对值在四项任务上实际上均高于 $\boldsymbol{g}_{\text{pixel}}$（反映解码器反传的尺度放大与剧烈波动），直至后期才发生断崖式衰减；第二，在 `Gaussian Deblur` 末尾，$\boldsymbol{g}_{\text{pixel}}$ 自身也随着重建收敛降至约 $10^{-5}$，只是变化过程连续平滑而非骤崩。此外，图注未说明 $\boldsymbol{g}_{\text{latent}} \in \mathbb{R}^d$ 是如何被可视化成与像素图像同尺寸的灰度/彩色图的（推测为通道聚合上采样或经解码器前推投影，属原文未交代的可视化实现细节）。
5. **正文对应**：直接支撑 Sec. 1 与 Sec. 3.2 的核心论断，即纯潜空间优化在后期精细修复阶段梯度衰减至消失且丢失精细空间方向。
6. **结论与边界**：该图有力证明了潜空间梯度与像素梯度在量级稳定性和空间结构保真上的显著差距，但其测量基于单一样本/单一骨干（SD3 Medium）的梯度统计，且范数衰减本身只反映现象而非直接因果证明，需结合 Proposition 3.1 的几何分析与 Table 2 的消融结果共同闭环。
<a id="fig2"></a>
#### <font color="#ff0000">Fig2:</font>
1. **位置、目的与核心图选择理由**：位于 Sec. 4 开篇，原题 *Overview of the proposed decoupled framework*。**本文选定 Fig2 为全篇唯一标红的核心图**，原因是它以一张全景图完整串联了全篇的研究问题（潜空间与像素空间域错配）、核心机制（四阶段严格串行混合域闭环）与全部关键公式（生成锚定、像素域朗之万校正、解码器反演潜对齐与随机状态更新）；读者日后回看本论文时，对照 Fig2 与 [Algorithm1 精读](#algorithm1) 即可迅速恢复 HDPS 的完整数据流与每个公式在闭环中的位置。
2. **读法说明**：整图分为上下两条横向色带——上方浅橙色带表示 `Latent Space`（潜空间，承载生成先验演化），下方浅蓝色带表示 `Pixel Space`（像素空间，承载物理观测与高频校正）。左侧独立给出带噪模糊观测 $\boldsymbol{y}$ 及其缩略图；带箭头实线标明数据流向，三处虚线框分别圈出跨步循环中三个核心子模块及其数学更新式，右侧终止于最终解码输出 $D(\hat{\boldsymbol{z}}_0)$。
3. **逐项展开（沿箭头完整数据流）**：
   - **潜空间主轨进入**：从初始噪声状态 $\boldsymbol{z}_T$ 经省略号进入当前时刻状态 $\boldsymbol{z}_t$，经流网络一步预测得到干净潜锚点 $\boldsymbol{z}_{0|t}$。
   - **跨潜到像素（Generation Anchoring，蓝箭向下）**：标注公式 $\boldsymbol{x}_{0|t} \leftarrow D(\boldsymbol{z}_{0|t})$，将潜锚点解码为略显模糊的像素锚点人脸图 $\boldsymbol{x}_{0|t}$。
   - **像素域内精修（Pixel-Space Correction，绿箭向右）**：在像素空间以观测 $\boldsymbol{y}$ 与锚点 $\boldsymbol{x}_{0|t}$ 为条件执行朗之万迭代，图内标注 $\hat{\boldsymbol{x}}_{0|t}^{(j+1)} \leftarrow \hat{\boldsymbol{x}}_{0|t}^{(j)} + \eta_x \nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\hat{\boldsymbol{x}}_{0|t}^{(j)} \mid \boldsymbol{y}, \boldsymbol{x}_{0|t}) + \sqrt{2\eta_x}\,\boldsymbol{\epsilon}_j$，产出细节显著变锐利的修正图像 $\hat{\boldsymbol{x}}_{0|t}$。
   - **跨像素到潜（Latent Alignment，橙箭向上）**：图内标注 $\hat{\boldsymbol{z}}_{0|t}^{(k+1)} \leftarrow \hat{\boldsymbol{z}}_{0|t}^{(k)} - \eta_z \nabla_{\hat{\boldsymbol{z}}_{0|t}} \|\hat{\boldsymbol{x}}_{0|t} - D(\hat{\boldsymbol{z}}_{0|t}^{(k)})\|^2$，仅经冻结解码器 $D$ 执行优化反演，将像素修正回投为对齐潜码 $\hat{\boldsymbol{z}}_{0|t}$。
   - **潜空间状态推进与输出（State Update，潜带向右）**：标注 $\boldsymbol{z}_{t-1} \leftarrow (1-\sigma_{t-1})\hat{\boldsymbol{z}}_{0|t} + \sigma_{t-1}\hat{\boldsymbol{z}}_{1|t}$，推进至下一时间步 $\boldsymbol{z}_{t-1}$，经多步循环抵达终态 $\hat{\boldsymbol{z}}_0$，最终向下解码输出清晰重建图 $D(\hat{\boldsymbol{z}}_0)$。
4. **视觉与正文一致性核查（关键细节捕捉）**：逐项核对渲染原图与正文 Sec. 4 公式发现四处细微表述差异：（1）时间索引风格不同——Fig2 使用离散整数下标 $\boldsymbol{z}_T \to \boldsymbol{z}_t \to \boldsymbol{z}_{t-1}$ 与 $\sigma_{t-1}$，而正文 Eq. (11) 与 Algorithm 1 使用连续步长记号 $\boldsymbol{z}_{t_0} \to \boldsymbol{z}_t \to \boldsymbol{z}_{t-\Delta t}$ 与 $\sigma_{t-\Delta t}$；（2）朗之万噪声记号不同——Fig2 写为 $\boldsymbol{\epsilon}_j$，而正文 Eq. (8) 写为 $\boldsymbol{\xi}_j$；（3）图中未画出 Sec. 4.5 的 SNR 感知暖启动步骤 $E(\mathcal{A}^\dagger \boldsymbol{y})$，也未画出 $\boldsymbol{z}_{0|t}$ 作为潜对齐起点 $\hat{\boldsymbol{z}}_{0|t}^{(0)}$ 的依赖边；（4）图中未展开 $\hat{\boldsymbol{z}}_{1|t}$ 的随机注入式与 CFG 速度预测式 Eq. (6)。
5. **正文对应**：与 Sec. 4 串行链式表达式、Eq. (6)–(11) 及 Algorithm 1 形成一一映射，直观区分了 HDPS 与“仅在潜空间经 $\mathcal{A}\circ D$ 优化”以及“采样后事后像素精修”的本质差异。
6. **结论与边界**：Fig2 准确传达了“潜先验—像素校正—解码器反演回投—潜更新”的核心闭环，但阅读实现细节（特别是暖启动、对齐初始化、噪声注入及冻结权重边界）必须结合正文 Sec. 4.1–4.5 与 Algorithm 1 共同核对。
<a id="table1"></a>
#### Table1:
1. **位置与目的**：位于 Sec. 4.3/Sec. 5 排布区，由 Sec. 5.2 主结果引用，原题“Quantitative results on five linear inverse problems across three datasets at $768\times 768$ resolution”。旨在系统验证 HDPS 在高分辨率多任务、跨数据分布场景下相对主流潜空间求解器的综合重建保真度与感知优势。
2. **读法说明**：表格纵向分为三个灰色横栏数据块——`FFHQ 1k (768 × 768)`、`AFHQ 1k (768 × 768)` 与 `DIV2K 0.8k (768 × 768)`；横向按五类任务分组（`Random Inpainting`、`Gaussian Deblur`、`Motion Deblur`、`SR x12 (Bicubic)`、`SR x12 (Avgpool)`），每任务含 `PSNR↑`、`SSIM↑`、`LPIPS↓` 三列；所有测量噪声 $\sigma_n = 0.03$；**粗体**标最优，下划线标次优；对比六种方法均为同一 SD3 Medium 骨干。
3. **分组展开与关键数值**：
   - **信息缺失与大核模糊三任务（Random Inpainting、Gaussian Deblur、Motion Deblur）**：HDPS 在全部三个数据集、全部九项任务组合的共 $27$ 项指标上实现<font color="#ff0000">100% 全胜（全部最优）</font>，次优者清一色为 FLAIR。具体来看：FFHQ 上 HDPS 在 Random Inpainting 达 $34.62 / 0.923 / 0.014$（领先 FLAIR $32.74 / 0.888 / 0.020$ 达 $+1.88\text{ dB}$、LPIPS 降低 $30.0\%$），Gaussian Deblur 达 $30.06 / 0.814 / 0.070$（领先 FLAIR $28.31 / 0.768 / 0.093$ 达 $+1.75\text{ dB}$），Motion Deblur 达 $32.83 / 0.892 / 0.025$（领先 FLAIR $30.56 / 0.823 / 0.032$ 达 $+2.27\text{ dB}$）。AFHQ 上对应三任务 PSNR 分别为 $34.34$（$+1.37\text{ dB}$）、$29.63$（$+1.63\text{ dB}$）、$32.38$（$+1.72\text{ dB}$），LPIPS 分别降至 $0.016$、$0.078$、$0.030$。在多样性极高的通用图像集 DIV2K 上，HDPS 仍保持全部领先：Random Inpainting $27.90 / 0.845 / 0.015$（$+0.82\text{ dB}$），Gaussian Deblur $23.46 / 0.604 / 0.128$（$+1.20\text{ dB}$），Motion Deblur $26.33 / 0.761 / 0.036$（$+1.28\text{ dB}$）。相比之下，ReSample 与 FlowChef 在多数高分辨率任务中落后 $4\text{–}8\text{ dB}$，LatentDAPS 因在压缩潜空间运行朗之万而受限于流形盲区，落后 HDPS 达 $3.3\text{–}6.9\text{ dB}$。
   - **极病态 12× 双三次超分（SR x12 Bicubic）**：HDPS 在全部三数据集取得最高 PSNR 与 SSIM（FFHQ $27.74 / 0.790$、AFHQ $27.42 / 0.751$、DIV2K $21.60 / 0.548$），并在 AFHQ 拿到最低 LPIPS（$0.170$ 对比 FlowDPS $0.177$）；在 FFHQ（$0.154$ 对比 FlowDPS $0.152$）与 DIV2K（$0.250$ 对比 FlowDPS $0.246$）的 LPIPS 上以极微弱差距居次优。在修复与去模糊中表现强劲的 FLAIR 在 $12\times$ 超分上显著下滑（FFHQ 仅 $25.40\text{ dB}$），反由 FlowDPS 成为 HDPS 的主要竞争对手。
   - **极病态 12× 平均池化超分（SR x12 Avgpool）**：呈现明确的失真—感知分化——FlowDPS 在三数据集全部夺得最高 PSNR 与 SSIM（FFHQ $27.11 / 0.770$、AFHQ $26.96 / 0.742$、DIV2K $21.08 / 0.525$），而 HDPS 紧随其后居 PSNR/SSIM 次优（FFHQ $26.99 / 0.719$、AFHQ $26.90 / 0.697$、DIV2K $21.05 / 0.504$，PSNR 差距仅 $0.03\text{–}0.12\text{ dB}$），同时 HDPS 在全部三数据集取得<font color="#ff0000">最优 LPIPS</font>（$0.146$ 对比 $0.158$、$0.165$ 对比 $0.187$、$0.240$ 对比 $0.250$）。
4. **趋势、例外与排版异常核查**：第一，当正向算子从“观测含大量空间高频信息或清晰支撑（修复、去模糊）”变为“空间信息被 $144:1$ 极端压缩（$12\times$ 超分）”时，像素似然提供的直接高频约束大幅减弱，HDPS 相对 FlowDPS 的 PSNR 优势随之收窄，但在感知清晰度（LPIPS）上仍占上风。第二，逐格核对下划线标记发现两处原表排版疏漏：在 FFHQ `SR x12 (Bicubic)` 的 `SSIM↑` 列中，LatentDAPS 为 $0.778$，高于 FlowDPS 的 $0.770$，但原表误将 $0.770$ 标为次优下划线；在 DIV2K `SR x12 (Bicubic)` 的 `SSIM↑` 列中，LatentDAPS 为 $0.537$，高于 FlowDPS 的 $0.529$，原表同样误给 $0.529$ 加了下划线（不影响 HDPS 的最优结论，但体现出审慎核表的价值）。
5. **正文对应**：全面支撑 Sec. 5.2 的定量陈述（FFHQ $+1.88 / +2.27\text{ dB}$、AFHQ $+1.37 / +1.72\text{ dB}$、DIV2K 失真—感知均衡），并使 Sec. 6“超过 $2\text{ dB}$”的概括性表述落回具体任务边界。
6. **结论与边界**：Table 1 是全篇最强实证，证明 HDPS 在统一 SD3 骨干与文本提示设定下对线性逆问题具有显著且跨域稳健的优势；但它未报告多次运行的标准差或统计显著性检验，且未包含非高斯噪声、非线性退化或像素域基线。
<a id="fig3"></a>
#### Fig3:
1. **位置与目的**：位于 Sec. 4.5/Sec. 5.1 所在页顶部，由 Sec. 5.2 视觉对比引用，原题 *Qualitative comparison on five inverse problems*。用于直观展示 HDPS 相对基线在高频纹理、细密几何与抑制伪影上的感知优势。
2. **读法说明**：横向七列依次为 `Input`、`Resample`、`FlowChef`、`FlowDPS`、`FLAIR`、`Ours`（粗体）与 `Reference`；纵向三行分别对应 `Random Inpainting`（AFHQ 德国牧羊犬面部）、`SR x12 (Avgpool)`（DIV2K 蓝色天空下的摩天轮）与 `Gaussian Deblur`（FFHQ 女性人像）；每幅主图下方均附带两张放大局部图块（红/紫框与黄/橙框对应），并在每个算法结果图右上角叠加该单图 `LPIPS` 数值。
3. **逐项展开**：
   - **第一行（Random Inpainting，AFHQ 犬脸）**：单图 LPIPS 依次为 Resample $0.137$、FlowChef $0.475$、FlowDPS $0.290$、FLAIR $0.030$、**Ours** $0.018$。观察下方毛发与眼周放大块，FlowChef 与 FlowDPS 出现严重模糊与毛发纹理丢失，Resample 残留高频网格噪点，FLAIR 虽较清晰但毛发略显平顺，HDPS 恢复出最接近参考图的细密绒毛与色彩对比。
   - **第二行（SR x12 Avgpool，DIV2K 摩天轮）**：单图 LPIPS 依次为 Resample $0.269$、FlowChef $0.376$、FlowDPS $0.204$、FLAIR $0.247$、**Ours** $0.139$。放大天空与摩天轮辐条区域可见，Resample 与 FLAIR 带有明显背景颗粒噪点，FlowChef 出现结构扭曲与伪影，FlowDPS 的支架较粗糙且有锯齿，HDPS 的天空平滑干净且金属辐条几何笔直清晰。
   - **第三行（Gaussian Deblur，FFHQ 人像）**：单图 LPIPS 依次为 Resample $0.289$、FlowChef $0.229$、FlowDPS $0.235$、FLAIR $0.085$、**Ours** $0.059$。放大脸颊皮肤与耳廓/发际线可见，Resample 叠加了明显网格噪点，FlowChef 与 FlowDPS 呈现过度平滑的“塑料肌”且五官锐度偏弱，FLAIR 明显改善但发丝边缘仍略柔，HDPS 的眼睛高光、睫毛与发丝最逼近 Reference。
4. **趋势与异常核查**：一个明确的图文不一致点是——图题写着 *five inverse problems*，但实际排版出的 Fig3 仅包含 **3 个任务行**（缺少 `Motion Deblur` 与 `SR x12 (Bicubic)`；核对源码确认作者注释掉了这两行以适配版面，但未同步改写图题，其余两任务的视觉对比放到了 Appendix E 的 [Fig11 精读](#fig11) 与 [Fig12 精读](#fig12)）。另外，图未展示 LatentDAPS 的视觉列。
5. **正文对应**：Sec. 5.2 引用的“Row 2 摩天轮支架”与“Rows 1, 3 毛发/皮肤与塑料感平滑”均与这三行实际画面精准吻合。
6. **结论与边界**：视觉案例与单图 LPIPS 一致印证了 Table 1 的高频恢复优势，但仅展示每任务单一样本的精选图例，不能单独代表数据集整体稳定性，需与 Table 1 及 Appendix E 批量样本图联合判读。
<a id="fig4"></a>
#### Fig4:
1. **位置与目的**：位于 Sec. 5.2/5.3 页顶，由 Sec. 5.3 引用，原题 *Visual ablation*。用于直观分离“像素域校正”与“解码器反演对齐”两项核心设计的各自视觉贡献，验证直接编码导致的语义漂移。
2. **读法说明**：左右并排展示两个任务——左侧 `Random Inpainting`（戴蓝帽微笑儿童），右侧 `Gaussian Deblur`（戴眼镜男士，背景含深蓝底白色英文字符 `"ors"`）。每个任务内部均含五个编号子面板：**`(a)` Measurement**、**`(b)` Reference**、**`(c)` Latent-Only**、**`(d)` Pixel + Encoder**、**`(e)` Ours**，每面板均配套两块放大局部（儿童的牙齿与耳畔背景；男士的背景文字 `"ors"` 与眼镜框/眼部）。
3. **逐项展开**：
   - **左侧 Random Inpainting**：`(a)` 为高比例像素缺失且带噪的观测；`(c)` `Latent-Only` 虽恢复基本脸型，但放大牙齿模糊成片且整体色调发暗发紫，出现明显色偏与频谱不稳；`(d)` `Pixel + Encoder` 恢复了更清晰边缘，但牙齿形态略失真、耳边肤色与背景出现不自然伪影（体现编码器语义漂移）；`(e)` `Ours` 准确还原颗粒分明的牙齿边界、唇色与自然阴影，最贴近 `(b)` `Reference`。
   - **右侧 Gaussian Deblur**：`(a)` 严重高斯模糊使文字与镜框边缘完全糊化；`(c)` `Latent-Only` 的镜框与皮肤仍显偏软偏糊，且背景字母 `"ors"` 笔划模糊不清；`(d)` `Pixel + Encoder` 在眼周与镜片反光处出现生硬纹理漂移与伪影，背景字母笔画残缺扭曲；`(e)` `Ours` 同时恢复了锐利可读的背景文字 `"ors"`、自然眼部神态与清晰镜框高光，视觉保真度最高。
4. **趋势与异常核查**：两类退化上均呈现清晰的递进修复层次：`(c)` 盲区停滞/色偏 $\to$ `(d)` 高频恢复但漂移 $\to$ `(e)` 高频保留且流形干净。注意该图未展示 `HDPS w/o Init`（对应 Table 2 第 3 行），暖启动的视觉影响被单独拆入 Fig5。
5. **正文对应**：完全印证 Sec. 4.3 与 Sec. 5.3 关于解码器反演充当“流形滤波器”滤除离流形朗之万噪声的核心论述。
6. **结论与边界**：视觉证据直观解释了为何 `Pixel + Encoder` 在 Table 2 中高斯去模糊 SSIM 暴跌，但其代表性仍局限于两张 FFHQ 人脸样本。
<a id="table2"></a>
#### Table2:
1. **位置与目的**：位于 Sec. 5.3，同时由 Sec. 5.3 与 Sec. 5.4 引用，原题 *Ablation study of decoupling and initialization strategies on FFHQ*。用于定量剥离像素域解耦、解码器反演对齐与 $t_0=0.8$ 暖启动三项组件各自的增益。
2. **读法说明**：纵列为四种递进变体（`Latent-Only`、`Pixel + Encoder`、`HDPS w/o Init`、`HDPS (Full)`），横向为 FFHQ 上的 `Inpainting` 与 `Gaussian Deblur` 两个任务，各列 `PSNR↑`、`SSIM↑`、`LPIPS↓`，最优加粗。
3. **逐项展开**：
   - `Latent-Only`：Inpainting $27.19 / 0.683 / 0.101$，Gaussian Deblur $25.98 / 0.781 / 0.207$（整体最弱，与 Table 1 中 LatentDAPS 量级接近）。
   - `Pixel + Encoder`：Inpainting $30.86 / 0.745 / 0.036$（PSNR $+3.67\text{ dB}$，LPIPS 大幅下降），Gaussian Deblur $27.04 / 0.619 / 0.152$（PSNR 虽微涨 $+1.06\text{ dB}$，但<font color="#ff0000">SSIM 反跌 0.162</font>）。
   - `HDPS w/o Init`（引入优化式潜空间对齐，从 $t_0=1.0$ 起步）：Inpainting 跃升至 $33.85 / 0.912 / 0.021$（相对直接编码再涨 $+2.99\text{ dB}$、SSIM $+0.167$），Gaussian Deblur 跃升至 $29.68 / 0.796 / 0.068$（相对直接编码涨 $+2.64\text{ dB}$、SSIM $+0.177$、LPIPS 减半有余）。
   - `HDPS (Full)`（加入 $t_0=0.8$ 暖启动）：Inpainting 达全指标最优 $34.24 / 0.922 / 0.013$（再增 $+0.39\text{ dB}$），Gaussian Deblur 达全指标最优 $30.15 / 0.823 / 0.065$（再增 $+0.47\text{ dB}$）。
4. **趋势与异常核查**：第一，`Pixel + Encoder` 在高斯去模糊上 SSIM 暴跌（$0.781 \to 0.619$）是一个极强的反证，说明直接把带噪像素校正图送入编码器 $E$ 会严重破坏局部结构相关性，而改用解码器反演对齐后全指标实现断层式跃迁。第二，相对占比来看，解耦 + 优化对齐贡献了绝大部分收益（修复 $+6.66\text{ dB}$，去模糊 $+3.70\text{ dB}$），暖启动贡献了稳定的二次催化增益（约 $+0.4\text{ dB}$）。第三，需注明 Table 2 的 `HDPS (Full)`（$34.24$ 与 $30.15\text{ dB}$）与 Table 1 全量 FFHQ 1k 结果（$34.62$ 与 $30.06\text{ dB}$）存在小幅数值差异，说明本消融可能运行于 FFHQ 子集（正文未披露消融样本数）。
5. **正文对应**：精确验证 Sec. 5.3 的 $+3.38\text{ dB}$（$34.24 - 30.86$）和 Sec. 5.4 的约 $+0.4\text{ dB}$ 论述。
6. **结论与边界**：组件剥离逻辑严密、增益层次清晰；局限是仅在 FFHQ 的两个任务上报告，未覆盖 $12\times$ 超分或通用场景 DIV2K，且缺少 `Pixel + Alignment` 无随机噪声注入（$\boldsymbol{\epsilon}' = \boldsymbol{0}$）或不同对齐优化器的消融。
<a id="fig5"></a>
#### Fig5:
1. **位置与目的**：位于 Sec. 5.4，原题 *Trajectory evolution*。通过展示中间解码锚点 $D(\boldsymbol{z}_{0|t})$ 的演化过程，从机理上解释为何暖启动 $t_0 = 0.8$ 能稳定早期采样并提升最终重建质量。
2. **读法说明**：纵向四行分为两组 FFHQ 人像样本（前两行为戴眼镜女性，后两行为婴儿），每组上方为 `Starting at t=1`（标准纯噪声起点），下方为 `Starting at t=0.8`（SNR 感知暖启动）；横向六列依次为采样步数 `NFE=1`、`NFE=10`、`NFE=20`、`NFE=30`、`NFE=40` 与 `Result`，最右侧附两块关键细节放大图（发丝/眼眶区域）。
3. **逐项展开**：
   - **样本一（前两行）**：`Starting at t=1` 在 `NFE=1` 解码出几乎无特征的灰白人影轮廓，到 `NFE=10` 仍偏模糊且五官定位偏差较大，直至 `Result` 的右侧放大框内发丝仍较生硬、眼周略存瑕疵；`Starting at t=0.8` 在 `NFE=1` 便呈现清晰构图与准确五官方位，各步过渡平滑，最终发丝层次与眼部轮廓更细腻自然。
   - **样本二（后两行）**：`Starting at t=1` 在 `NFE=1` 为模糊暗影，`NFE=10` 额头与眼周已显轻微噪点痕迹，最终放大图可见发际与眼睑残留轻微伪影；`Starting at t=0.8` 从 `NFE=1` 起即建立完整婴儿面部几何，全轨迹稳定精修至最干净的终图。
4. **趋势与异常核查**：可视化清晰验证了“$t > 0.8$ 阶段解码锚点缺乏几何连贯性，会误导早期像素校正并造成顽固伪影”的解释；但图中未标明这两组样本所对应的具体退化任务（按背景噪声/模糊特征推测为去模糊或修复，属图注未注明的细节）。
5. **正文对应**：直接支撑 Sec. 4.5 与 Sec. 5.4 对暖启动必要性的机理阐释，并与 Appendix C.2（[Fig8 精读](#fig8) 绿色曲线前期剧烈震荡）及 Appendix C.3（[Fig7 精读](#fig7)）相互呼应。
6. **结论与边界**：该图提供了暖启动有效性的直观过程证据，但仅展示两张对齐良好的人脸图，未展示暖启动在伪逆 $\mathcal{A}^\dagger \boldsymbol{y}$ 质量极差（如极高遮挡率或严重非均匀模糊）时的退化风险。
<a id="table3"></a>
#### Table3:
1. **位置与目的**：位于 Sec. 5.5，原题 *Runtime and quality (NFE = 50, Gaussian Deblurring, FFHQ)*。用于在统一硬件（单卡 RTX 4090）与固定 NFE 预算下，评估 HDPS 相比主流基线的速度—质量帕累托优势，回应“交替优化是否拖慢推理”的质疑。
2. **读法说明**：横向对比五种方法共七列：`ReSample`、`FlowChef`、`FLAIR`，以及按蓝色（低预算 $N=3$）与红色（高预算 $N=15$）分组对比的 `FlowDPS` 与 `HDPS`；四行依次为 `NFE`、内循环步数 `Iters (N_z, +N_x)`、单图平均墙钟耗时 `Time (s)` 与 `PSNR (dB)`。
3. **逐项展开**：
   - **三组常规基线**：`ReSample`（$\text{NFE}=50$，$30$ 步，$25.25\text{ s}$，$22.47\text{ dB}$）耗时最长且质量最低；`FlowChef`（$\text{NFE}=100$，$1$ 步，$10.27\text{ s}$，$25.14\text{ dB}$）速度较快但仅 $25.14\text{ dB}$；`FLAIR`（$\text{NFE}=50$，$15$ 步，$22.13\text{ s}$，$28.33\text{ dB}$）为基线最高质量但耗时超过 $22\text{ s}$。
   - **低预算对决**（蓝色，$N=3$）：`FlowDPS`（$N_z=3$，$6.86\text{ s}$，$26.59\text{ dB}$）对比 `HDPS`（$N_z=3, N_x=3$，$6.21\text{ s}$，$28.82\text{ dB}$）——HDPS 耗时少 $9.5\%$，PSNR 暴涨 $+2.23\text{ dB}$，且已经以 $3.56\times$ 的速度优势超越 FLAIR（$+0.49\text{ dB}$）。
   - **高预算对决**（红色，$N=15$）：`FlowDPS`（$N_z=15$，$16.95\text{ s}$，$26.56\text{ dB}$）对比 `HDPS`（$N_z=15, N_x=15$，$15.46\text{ s}$，$30.18\text{ dB}$）——FlowDPS 增加 $5\times$ 潜迭代步数后 PSNR 反而微跌 $0.03\text{ dB}$，而 HDPS 不仅耗时少 $8.8\%$，PSNR 更跃升至 $30.18\text{ dB}$（超出 FlowDPS 达 $+3.62\text{ dB}$）。
4. **趋势与异常核查**：第一，FlowDPS 扩大迭代数却零收益，从侧面印证了 Proposition 3.1 的流形盲区停滞无法靠增加潜空间步数化解。第二，须注意 Table 3 中高预算 HDPS 采用的是 $N_z = 15, N_x = 15$（$15.46\text{ s}$），而全局默认超参数（Table 4）为 $N_z = 15, N_x = 20$；结合 Appendix Table 5 可知多出 $5$ 步像素更新仅增加约 $0.3\text{–}0.4\text{ s}$，不影响速度结论，但仍属设定细微差异。第三，Table 3 仅报告 PSNR 而未列 LPIPS/显存峰值（尽管源码注释中曾提及降低峰值显存，最终定稿正文未给出显存实测数）。
5. **正文对应**：精确核对 Sec. 5.5 的 $+2.26\text{ dB}$（$28.82 - 26.56$）与 $6.21\text{ s}$ vs. $6.86\text{ s}$ 论断，并与 Appendix C.1（[Table5 精读](#table5)）的分项计时闭环。
6. **结论与边界**：Table 3 证明 HDPS 在单卡 RTX 4090 上实现了质量与速度的双重帕累托支配，但耗时实测仅覆盖高斯去模糊这一种线性算子，若未来换成更耗时的正向算子（如三维断层投影或神经代理算子），$x$-optimization 的时间占比将上升。
<a id="fig6"></a>
#### Fig6:
1. **位置与目的**：位于 Sec. 5.6，原题 *Sensitivity to inner-loop iterations*。用于系统检验 HDPS 对两个核心内循环步数（像素朗之万步数 $N_x$ 与潜对齐步数 $N_z$）的敏感度，为默认超参数 $N_x = 20, N_z = 15$ 提供实证依据。
2. **读法说明**：上下两行分别对应 **(a) Effect of pixel-space iterations** $N_x$ 与 **(b) Effect of latent-space iterations** $N_z$；每行并排两张双纵轴折线图，左为 `Random Inpainting`，右为 `Gaussian Deblur`。横轴 `Iterations` 离散采样点为 $\{5, 10, 15, 20, 30, 40\}$（注意图中 $20\text{–}30\text{–}40$ 与 $5\text{–}10\text{–}15\text{–}20$ 按等距横格绘制）；左纵轴蓝色圆点实线为 `PSNR ↑`，右纵轴红色方块虚线为 `LPIPS ↓`。
3. **逐项展开（基于高分辨率原图读数）**：
   - **子图 (a) 像素域步数敏感性**（$N_x$）：
     - `Random Inpainting`：PSNR 从 $N_x = 5$ 的约 $33.70\text{ dB}$ 跃升至 $N_x = 10$ 的约 $34.17\text{ dB}$，随后在 $N_x = 15, 20, 30, 40$ 间保持平稳微升（依次约 $34.16 \to 34.24 \to 34.21 \to 34.33\text{ dB}$）；LPIPS 从约 $0.0213$ 快速降至 $N_x = 15\text{–}20$ 的约 $0.0136\text{–}0.0133$ 后彻底平台化（$N_x = 40$ 为 $0.0132$）。
     - `Gaussian Deblur`：左轴被截断在极窄区间 $[30.04, 30.16]$（全跨度仅 $0.12\text{ dB}$）——PSNR 从 $N_x = 5$ 的约 $30.055\text{ dB}$ 升至 $N_x = 15$ 峰值约 $30.157\text{ dB}$ 与 $N_x = 20$ 约 $30.152\text{ dB}$，再轻微回落至 $N_x = 30$ 的约 $30.113\text{ dB}$ 与 $N_x = 40$ 的约 $30.097\text{ dB}$；LPIPS 则从约 $0.080$ 单调下降至 $N_x = 20$ 约 $0.0655$ 并趋缓至 $N_x = 40$ 约 $0.0643$。
   - **子图 (b) 潜空间步数敏感性**（$N_z$）：
     - `Random Inpainting`：PSNR 呈现明显单峰倒 V 形，由 $N_z = 5$ 约 $33.23\text{ dB}$、$N_z = 10$ 约 $33.53\text{ dB}$ 冲至 $N_z = 15$ 尖峰约 $34.24\text{ dB}$，随后陡降至 $N_z = 20$ 约 $33.61\text{ dB}$、$N_z = 30$ 约 $33.37\text{ dB}$ 与 $N_z = 40$ 约 $33.15\text{ dB}$（回落超 $1.0\text{ dB}$）；但右轴 LPIPS 却从 $N_z = 5$ 约 $0.0276$ 一路单调下降至 $N_z = 15$ 约 $0.0134$ 乃至 $N_z = 40$ 约 $0.0092$。
     - `Gaussian Deblur`：PSNR 呈倒 U 形（$N_z = 5$ 约 $29.97\text{ dB}$ $\to$ $N_z = 10$ 峰值约 $30.20\text{ dB}$ $\to$ $N_z = 15$ 约 $30.15\text{ dB}$ $\to$ $N_z = 20$ 约 $30.09\text{ dB}$ $\to$ $N_z = 40$ 降至约 $29.46\text{ dB}$）；LPIPS 呈清晰 U 形（$N_z = 5$ 约 $0.0746$ $\to$ $N_z = 15$ 最低谷约 $0.0655$ $\to$ $N_z = 40$ 反弹恶化至约 $0.0774$）。
4. **趋势与异常核查（重要精细观察）**：对比 Sec. 5.6 正文概括可见两处需精确认定的细节——第一，关于 $N_x > 20$ 造成 PSNR 退化的描述仅在 `Gaussian Deblur` 上成立，且由于左纵轴高度截断（仅 $0.12\text{ dB}$ 跨度），视觉降幅被放大，实际降幅仅约 $0.06\text{ dB}$，而 `Random Inpainting` 上 PSNR 到 $N_x = 40$ 反而略高；第二，关于 $N_z > 15$ 过拟合造成性能下降的论述在 `Gaussian Deblur` 的双指标与 `Random Inpainting` 的 PSNR 上严格成立，但在 `Random Inpainting` 上 LPIPS 实际继续改善，呈现典型的失真—感知背离。整体而言，HDPS 对 $N_z$ 的敏感度显著高于对 $N_x$ 的敏感度，印证了 Appendix D.2 关于早停步数 $N_z$ 扮演隐式流形正则器的核心机制。
5. **正文对应**：直接支撑 Sec. 5.6 选择 $N_x = 20, N_z = 15$ 作为默认配置，并与 Appendix D.2 早停机制讨论形成理论—实验闭环。
6. **结论与边界**：该敏感性实验清晰界定了安全工作区（$N_x \in [15, 20]$，$N_z \in [10, 15]$），但仅在两个任务上扫描单变量边际效应，未评估 $(N_x, N_z)$ 联合交互效应、$12\times$ 超分上的最优步数以及步长 $(\eta_x, \eta_z)$ 的敏感度。
## 8.Appendix
本节按原文顺序完整覆盖附录 A–E 的全部内容，包括 Theorem 4.1 证明链（Eqs. (13)–(18)）的严谨核对、实现与基线超参数、补充耗时与收敛/暖启动实验、像素域对照与机理延伸讨论（含非线性算子扩展式 Eq. (19)），以及 5 幅全页定性补充图组；附录内全部 10 项图表均链接至第 9 节的对应精读条目。
1. **Appendix A：Theorem 4.1 完整证明与边界审视（Eqs. (13)–(18)）**：本节证明“像素域梯度步 + 解码器最优投影”如何在二阶项中获得非零的正交分量 $\langle \Delta \boldsymbol{x}, \boldsymbol{g}_\perp \rangle$。起点是围绕步长 $\eta_x = 0$ 对最优投影潜变量做二阶泰勒展开 $\hat{\boldsymbol{z}}_{0|t}(\eta_x) = \boldsymbol{z}_{0|t} + \eta_x \boldsymbol{v} + \frac{1}{2}\eta_x^2 \boldsymbol{w} + \mathcal{O}(\eta_x^3)$，将其代入二次可微解码器 $D$ 在 $\boldsymbol{z}_{0|t}$ 处的二阶泰勒展开，得到 Eq. (13)：
$$
D(\hat{\boldsymbol{z}}_{0|t}) = \boldsymbol{x}_{0|t} + \eta_x J_D \boldsymbol{v} + \tfrac{1}{2}\eta_x^2 \big(J_D \boldsymbol{w} + \boldsymbol{v}^\top \mathcal{H}_D \boldsymbol{v}\big) + \mathcal{O}(\eta_x^3)
$$
其中 $J_D$ 与海森张量 $\mathcal{H}_D$ 均在 $\boldsymbol{z}_{0|t}$ 处求值，$\boldsymbol{v}^\top \mathcal{H}_D \boldsymbol{v} \in \mathbb{R}^n$ 表示对解码器输出 $D(\boldsymbol{z})$ 的每个像素分量分别计算在 $\boldsymbol{z}_{0|t}$ 处沿方向 $\boldsymbol{v}$ 的二阶海森二次型并按像素维堆叠成的 $n$ 维向量。接着写出投影问题 $\hat{\boldsymbol{z}}_{0|t} = \arg\min_{\boldsymbol{z}} \|\hat{\boldsymbol{x}}_{0|t} - D(\boldsymbol{z})\|^2$ 的一阶必要性驻点条件 Eq. (14)：
$$
J_D(\hat{\boldsymbol{z}}_{0|t})^\top \big(D(\hat{\boldsymbol{z}}_{0|t}) - \hat{\boldsymbol{x}}_{0|t}\big) = \boldsymbol{0}
$$
将理想化单步像素更新 $\hat{\boldsymbol{x}}_{0|t} = \boldsymbol{x}_{0|t} - \eta_x \boldsymbol{g}$ 与 Eq. (13) 代入 Eq. (14)：由于零阶残差 $D(\boldsymbol{z}_{0|t}) - \boldsymbol{x}_{0|t} = \boldsymbol{0}$，展开 $J_D(\hat{\boldsymbol{z}}_{0|t})^\top = J_D^\top + \mathcal{O}(\eta_x)$ 与 $D(\hat{\boldsymbol{z}}_{0|t}) - \hat{\boldsymbol{x}}_{0|t} = \eta_x(J_D \boldsymbol{v} + \boldsymbol{g}) + \mathcal{O}(\eta_x^2)$ 后，仅需匹配 $\mathcal{O}(\eta_x)$ 阶系数即可精确得到 Eq. (15)：
$$
J_D^\top (J_D \boldsymbol{v} + \boldsymbol{g}) = \boldsymbol{0}
$$
代入正交分解 $\boldsymbol{g} = \boldsymbol{g}_\parallel + \boldsymbol{g}_\perp$ 并应用正交性 $J_D^\top \boldsymbol{g}_\perp = \boldsymbol{0}$，化简为正规方程 Eq. (16)：
$$
J_D^\top J_D \boldsymbol{v} = -J_D^\top \boldsymbol{g}_\parallel \implies \boldsymbol{v} = -(J_D^\top J_D)^{\dagger} J_D^\top \boldsymbol{g}_\parallel
$$
最后计算有效像素增量 $\Delta \boldsymbol{x} = D(\hat{\boldsymbol{z}}_{0|t}) - \boldsymbol{x}_{0|t}$ 在 $\boldsymbol{g}_\perp$ 上的内积，得 Eq. (17) 与最终结论 Eq. (18)：
$$
\langle \Delta \boldsymbol{x}, \boldsymbol{g}_\perp \rangle = \eta_x \underbrace{\langle J_D \boldsymbol{v}, \boldsymbol{g}_\perp \rangle}_{=\,0} + \tfrac{1}{2}\eta_x^2 \Big(\underbrace{\langle J_D \boldsymbol{w}, \boldsymbol{g}_\perp \rangle}_{=\,0} + \langle \boldsymbol{v}^\top \mathcal{H}_D \boldsymbol{v}, \boldsymbol{g}_\perp \rangle\Big) + \mathcal{O}(\eta_x^3)
$$
$$
\langle \Delta \boldsymbol{x}, \boldsymbol{g}_\perp \rangle = \tfrac{1}{2}\eta_x^2\,\boldsymbol{v}^\top \big(\boldsymbol{g}_\perp^\top \mathcal{H}_D\big) \boldsymbol{v} + \mathcal{O}(\eta_x^3)
$$
由于 $J_D \boldsymbol{v}, J_D \boldsymbol{w} \in \mathcal{R}(J_D)$ 且 $\boldsymbol{g}_\perp \in \mathcal{R}(J_D)^\perp$，两处切空间内积严格归零，仅保留二阶曲率缩并项。
**证明严谨性与边界核查（讲解者补充分析）**：上述 Eqs. (13)–(18) 的代数展开步骤本身准确无误，但存在四项必须明示的理论边界：（1）$\boldsymbol{v}$ 仅由 $\boldsymbol{g}_\parallel$ 决定，若某处像素梯度完全正交于切空间（$\boldsymbol{g}_\parallel = \boldsymbol{0}$），则 $\boldsymbol{v} = \boldsymbol{0}$，导致 Eq. (18) 的 $\mathcal{O}(\eta_x^2)$ 项同样归零；（2）公式仅说明 $\boldsymbol{g}_\perp^\top \mathcal{H}_D \neq \boldsymbol{0}$ 时内积非零，并未保证其符号为负（即沿 $-\boldsymbol{g}_\perp$ 真正降低损失）；（3）附录末句称纯潜空间优化在步长 $\eta$ 的“所有阶”均满足 $\langle \Delta \boldsymbol{x}, \boldsymbol{g}_\perp \rangle = 0$，该断言严格来说只在线性化解码器下成立——对非线性解码器，纯潜空间一步移动也会因 $\mathcal{H}_D$ 偏离切空间，只是其移动方向 $\boldsymbol{v}$ 与高阶展开完全独立于 $\boldsymbol{g}_\perp$；HDPS 的真实优势在于 $\hat{\boldsymbol{x}}_{0|t}$ 将 $\boldsymbol{g}_\perp$ 直接写入投影目标并在 $N_z$ 步迭代中动态更新新位置处的切空间 $J_D(\hat{\boldsymbol{z}}^{(k)})$；（4）证明针对单步无噪梯度与精确投影 $\arg\min$，而非实际执行的 $N_x$ 步带先验牵引的随机朗之万与 $N_z$ 步有限梯度下降。
2. **Appendix B：实现细节与基线配置（B.1–B.2）**：
   - **B.1 HDPS 默认配置**：汇总全局默认超参数于 [Table4 精读](#table4)（$\text{NFE}=50$、$t_0=0.8$、$N_x=20$、$N_z=15$、$\lambda=2.0$、$\sigma_n=0.03$），并列出三个数据集的精确 CFG 文本提示词——FFHQ 使用 `"a photo of a closed face"`，AFHQ 按猫狗类别分别使用 `"a photo of a closed face of a dog"` 或 `"a photo of a closed face of a cat"`，DIV2K 使用 DAPE `[42]` 自动生成的图像描述。缺口核对：附录 B.1 仍未披露内循环步长 $\eta_x$、$\eta_z$、Eq. (9) 所用优化器类型（纯梯度下降或 Adam）及五类任务伪逆 $\mathcal{A}^\dagger$ 的实现细节。
   - **B.2 对比方法配置**：所有五个基线统一采用 **Stable Diffusion 3.0** `[12]` 骨干与固定引导尺度 $2.0$，各自数据一致性配置如下——`LatentDAPS` `[45]`：$\text{NFE}=50$，$\beta_y = 1\times 10^{-4}$，朗之万 $N=15$ 步、步长 $\eta = 1\times 10^{-4}$；`ReSample` `[32]`：$\text{NFE}=50$，跳步长 $1$，总优化步数 $N=30$，超分任务取 $\{\gamma=0.5, \eta=10\}$，其余任务取 $\{\gamma=1, \eta=1\}$；`FlowChef` `[27]`：$\text{NFE}=100$，数据一致性恒定步长 $0.5$；`FlowDPS` `[19]`：沿用原设定，$\text{NFE}=50$，所有任务执行 $3$ 步梯度下降、步长 $15$；`FLAIR` `[11]`：沿用原正则权重，执行 $15$ 步梯度下降，超分步长 $\eta=12$、其余任务 $\eta=0.1$。
3. **Appendix C：补充实验结果（C.1–C.3）**：
   - **C.1 详细运行时间分解**：在 $\text{NFE}=50$、迭代预算 $N \in \{1, 3, 15\}$ 下拆解 ODE 积分阶段中优化环节的独立耗时（[Table5 精读](#table5)），证实 HDPS 的 $x$-optimization（无网络反传）与 $z$-optimization（仅反传 $D$）合计耗时在全部三档预算下均严格低于 FlowDPS 单步复合 $\mathcal{A}\circ D$ 反传耗时，从底层耗时结构解释了正文 Table 3 中 HDPS 更快的原因。
   - **C.2 测量一致性收敛分析**：追踪全部 $50$ 个去噪步上的潜解码残差 $\|\boldsymbol{y} - \mathcal{A}(D(\boldsymbol{z}_{0|t}))\|_2$ 与像素校正残差 $\|\boldsymbol{y} - \mathcal{A}(\hat{\boldsymbol{x}}_{0|t})\|_2$（[Fig8 精读](#fig8)）。实验证实：`Latent-Only` 在高残差平台过早停滞；`Pixel + Encoder` 呈现非单调反弹——采样后期编码器 $E$ 强行把带高频修正的 $\hat{\boldsymbol{x}}$ 拉回干净先验流形，反而抹掉了满足观测的高频细节导致残差回升；`Starting at t=1` 前期误差极大且像素残差剧烈震荡；而完整 `Pixel + Alignment`（含 $t_0=0.8$ 暖启动）从起步便位于更低误差盆地并单调降至全场最低残差。需要核正一处文本过强表述：正文 C.2 称最终残差比基线低“数个数量级（orders of magnitude lower）”，但核对 Fig. 8 纵轴刻度可见最终 $L_2$ 残差由约 $82\text{–}83$（Latent-Only）降至约 $49.5\text{–}52$（Pixel + Alignment），实质为约 $37\%\text{–}40\%$ 的显著 $L_2$ 降幅而非数量级倍差。
   - **C.3 初始化时间参数扫描**（$t_0$）：扫描 $t_0 \in \{1.0, 0.9, 0.8, 0.7, 0.6, 0.5\}$（[Fig7 精读](#fig7)），定量证实 $t_0 > 0.8$ 因早期结构混乱引入额外随机方差与伪影导致 PSNR 骤降，而 $t_0 < 0.6$ 过晚介入限制生成多样性导致 LPIPS 明显恶化，$t_0 = 0.8$ 恰好落在失真—感知帕累托拐点。
4. **Appendix D：深度机理与边界分析（D.1–D.4）**：
   - **D.1 与像素空间采样器的低分辨率对照**：在 FFHQ 子集、$256\times 256$ 分辨率、更高噪声 $\sigma_n = 0.05$ 设置下对比像素域扩散求解器 DPS `[7]`、DAPS `[45]` 与 HDPS（[Table6 精读](#table6)）。作者明确说明像素扩散先验与潜空间流先验属不同模型家族，该表旨在提供受控低分辨率参照而非主张先验容量等同。结果显示：随机修复上 HDPS 取得最优 PSNR（$30.65$）与 SSIM（$0.869$），DAPS 取得最优 LPIPS（$0.108$）；运动去模糊上 DAPS 领先 PSNR（$31.15$）与 LPIPS（$0.103$），HDPS 取得最优 SSIM（$0.856$）。结合 Table 1 中 LatentDAPS 的弱势表现，作者以此论证 HDPS 的核心收益并非单纯来自朗之万采样本身，而是来自像素校正与潜空间流演化通过对齐的耦合。
   - **D.2 锚定与早停的机理阐释**：作者回应了一个关键理论质疑——既然 Fig. 6(b) 表明 $N_z > 15$ 时解码器反演会过拟合像素伪影，这是否与 Proposition 3.1 矛盾？作者澄清：两者并无矛盾——“最终能拟合伪影”涉及解码器的表达容量，而 Proposition 3.1 指出的是固定点处局部一阶梯度的可达性瓶颈。以流预测 $\boldsymbol{z}_{0|t}$ 为起点并在有限步数 $N_z$ 早停构成一种隐式函数正则化：前几步优先吸收主导结构校正，早停则限制潜码过度偏离流轨迹锚点而不去追逐朗之万噪声。
   - **D.3 后验多样性分析**：点明 HDPS 保留了两处随机注入——Eq. (8) 的朗之万噪声 $\boldsymbol{\xi}_j$ 与 Eq. (11) 的独立潜空间扰动 $\boldsymbol{\epsilon}'$；确定性潜对齐会部分收缩方差，因此 $N_z$ 与状态更新噪声调度共同调节保真度与多样性的权衡。作者坦承当前评估仅覆盖重建保真与感知指标，多样本成对多样性与校准不确定性图尚未实验量化，留作未来工作。
   - **D.4 向非线性与真实世界退化的扩展（Eq. (19)）**：本式将 Eq. (8) 的线性似然梯度推广至已知可微非线性正向模型 $\mathcal{A}$ 与高斯测量噪声情形，证明混合域解耦结构在形式上不局限于线性算子。
$$
\nabla_{\boldsymbol{x}} \log p(\boldsymbol{y} \mid \boldsymbol{x}) = \frac{J_{\mathcal{A}}(\boldsymbol{x})^\top\big(\boldsymbol{y} - \mathcal{A}(\boldsymbol{x})\big)}{\sigma_y^2}
$$
推导起点为高斯对数似然 $\log p(\boldsymbol{y} \mid \boldsymbol{x}) = -\frac{1}{2\sigma_y^2}\|\boldsymbol{y} - \mathcal{A}(\boldsymbol{x})\|^2 + \text{const.}$，假设非线性算子 $\mathcal{A}$ 在 $\boldsymbol{x}$ 处可微且雅可比矩阵为 $J_{\mathcal{A}}(\boldsymbol{x}) = \frac{\partial \mathcal{A}(\boldsymbol{x})}{\partial \boldsymbol{x}}$（行数为观测维数、列数为 $n$）。对二次型按链式法则求微元：$\mathrm{d}\!\left(-\frac{1}{2\sigma_y^2}\|\boldsymbol{y}-\mathcal{A}(\boldsymbol{x})\|^2\right) = \frac{1}{\sigma_y^2}(\boldsymbol{y}-\mathcal{A}(\boldsymbol{x}))^\top J_{\mathcal{A}}(\boldsymbol{x})\,\mathrm{d}\boldsymbol{x} = \left(\frac{J_{\mathcal{A}}(\boldsymbol{x})^\top(\boldsymbol{y}-\mathcal{A}(\boldsymbol{x}))}{\sigma_y^2}\right)^\top \mathrm{d}\boldsymbol{x}$，即精确得到 Eq. (19)。当 $\mathcal{A}$ 退化为线性算子时，$J_{\mathcal{A}}(\boldsymbol{x}) \equiv \mathcal{A}$，该式精确回到 Eq. (8) 的第一项，且替换后完全不改变潜对齐 Eq. (9) 与流状态更新 Eq. (11)。对于不可微物理算子，若具备成对数据或仿真器，可用可微神经代理 $\widetilde{\mathcal{A}}$ 近似似然梯度，但复原上限受制于代理精度。作者非常克制地界定了盲复原与真实退化边界：当算子形式、参数与噪声分布均未知时，仅靠可微性远远不够，需要联合/交替估计退化模型并具备抗失配鲁棒性——因此作者明确声明非线性与真实退化属于“有前景的延伸方向”，而非当前模型的已验证能力。
5. **Appendix E：补充定性可视化图组**：提供 5 幅覆盖 FFHQ、AFHQ、DIV2K 三数据集的全页多样本定性对比图（每任务展示 $9$ 张图像 $\times 7$ 列方法，$\sigma_y = 0.03$），分别对应随机修复（[Fig9 精读](#fig9)）、高斯去模糊（[Fig10 精读](#fig10)）、运动去模糊（[Fig11 精读](#fig11)）、$\times 12$ 双三次超分（[Fig12 精读](#fig12)）与 $\times 12$ 平均池化超分（[Fig13 精读](#fig13)），补足了正文 Fig. 3 仅展示 3 行的样本覆盖缺口。

## 9.Appendix Figures & Tables
本节按原文附录编号顺序对全部 10 项附录图表（Table4、Table5、Fig7、Fig8、Table6、Fig9–Fig13）逐一建档精读，便于与附录正文及主实验证据交叉查验。
<a id="table4"></a>
#### Table4:
1. **位置与目的**：位于 Appendix B.1，原题 *Default hyperparameters for HDPS*，集中汇总正文实验采用的全局默认超参数。
2. **核心内容与核对**：共列 6 项——流步数 $\text{NFE} = 50$、初始化时间 $t_0 = 0.8$、每步像素朗之万步数 $N_x = 20$、每步潜对齐步数 $N_z = 15$、CFG 尺度 $\lambda = 2.0$、测量噪声水平 $\sigma_n = 0.03$。各项均与正文 Sec. 5.1、5.4、5.6 严格一致，唯一需注意的遗漏是未收录内循环步长 $\eta_x$ 与 $\eta_z$，以及 Table 3 中高预算耗时栏实测的是 $N_x = 15$ 而非本表默认 $N_x = 20$。
<a id="table5"></a>
#### Table5:
1. **位置与目的**：位于 Appendix C.1，原题 *Runtime of different optimization items with NFE=50*，对比 FlowDPS 复合优化与 HDPS 解耦优化在不同内循环步数下的细分耗时。
2. **核心数据与趋势**：横向三列为内循环步数 $N \in \{1, 3, 15\}$，四行耗时（秒）分别为：`FlowDPS, composite` $\mathcal{A}\circ D$（$0.8472 / 2.4127 / 12.6074\text{ s}$）、`HDPS,` $z$ `optimization`（$0.6824 / 2.0001 / 10.5765\text{ s}$）、`HDPS,` $x$ `optimization`（$0.1147 / 0.2426 / 1.1148\text{ s}$）、灰底汇总行 `HDPS,` $z+x$ `optimization`（$0.7900 / 2.2279 / 11.6242\text{ s}$）。
3. **核查与边界**：第一，像素域 $x$-optimization 仅占 HDPS 总优化耗时的约 $9.6\%\text{–}14.5\%$，验证了无神经网络反传的低开销特性；第二，即使对 $z$ 行与 $x$ 行做直接算术相加（$0.7971 / 2.2427 / 11.6913\text{ s}$，略高于灰底实测合计行约 $0.01\text{–}0.07\text{ s}$，源于分项与合并独立测时的正常波动），总耗时仍全线低于 FlowDPS 的复合 $\mathcal{A}\circ D$ 反传（节省约 $6.8\%\text{–}7.8\%$）；第三，表中未注明测试所用的具体退化算子与硬件（按正文 Sec. 5.5 上下文对应 RTX 4090 上的高斯去模糊）。
<a id="fig7"></a>
#### Fig7:
1. **位置与目的**：位于 Appendix C.2/C.3 所在页（紧接 Table 6 下方），由 Sec. 5.4 与 Appendix C.3 引用，原题“Sensitivity to initialization time $t_0$. $t_0 = 0.8$ achieves the best distortion–perception trade-off”。
2. **读法与数值**：并排两幅柱状图，横轴均为初始噪声水平 `Initial Noise Level` $t_0 \in \{0.5, 0.6, 0.7, 0.8, 0.9, 1.0\}$；左图纵轴 `PSNR ↑`（截断区间 $[26.4, 28.0]$），右图纵轴 `LPIPS ↓`（截断区间 $[0.144, 0.168+]$）。左图 PSNR 在 $t_0 = 0.5, 0.6, 0.7, 0.8$ 四档几乎持平于高位（分别约 $27.96 / 27.97 / 27.99 / 27.94\text{ dB}$），但在 $t_0 = 0.9$ 陡降至约 $27.28\text{ dB}$、$t_0 = 1.0$ 跌至约 $26.51\text{ dB}$；右图 LPIPS 从 $t_0 = 0.5$ 最差约 $0.172$ 持续改善至 $t_0 = 0.6$（约 $0.1615$）、$0.7$（约 $0.1518$）、$t_0 = 0.8$（约 $0.1458$）与 $t_0 = 0.9$（最低约 $0.1450$），随后在 $t_0 = 1.0$ 恶化反弹至约 $0.1588$。
3. **结论与边界**：$t_0 = 0.8$ 处于 PSNR 即将跌落前的高位平台边缘且 LPIPS 几乎触底，是清晰的帕累托最优折中点。需指出图题与 Appendix C.3 正文均未明示该图对应的具体任务与数据集（按指标区间约 $27.9\text{ dB} / 0.146$ 及源码文件名 `ablation-init_SR.pdf` 核对，对应超分辨率实验）。
<a id="fig8"></a>
#### Fig8:
1. **位置与目的**：位于 Appendix C.2 所在页顶部（版面排在 Fig. 7 之前但编号为 8），由 Appendix C.2 引用，原题 *Convergence of measurement consistency loss*。用于验证四种策略在 50 步采样过程中的残差下降动力学。
2. **读法与曲线展开**：左右两幅半对数折线图，横轴均为 `Denosing Step`（原图拼写略去字母 `i`，$0$ 至 $50$）；左图纵轴为潜解码误差 $\|\boldsymbol{y} - \mathcal{A}D(\boldsymbol{z}_{0|t})\|_2$（刻度跨越 $50$ 至 $500+$），右图纵轴为像素校正误差 $\|\boldsymbol{y} - \mathcal{A}(\boldsymbol{x}_{0|y})\|_2$（刻度 $5\times 10^1$ 至 $10^2$，注意右图纵轴下标写为 $\boldsymbol{x}_{0|y}$ 而正文 C.2 写为 $\hat{\boldsymbol{x}}_{0|t}$）。四条曲线：`Latent-Only`（蓝实线圆圈）、`Pixel + Encoder`（紫虚线方块）、`Starting at t=1`（绿点划线三角）、`Pixel + Alignment`（红点线菱形）。
3. **趋势、图文核对与边界**：左图与右图一致表明——`Latent-Only` 停滞在约 $82\text{–}83$ 的高残差平台；`Pixel + Encoder` 在前 $35$ 步下降后于第 $36\text{–}50$ 步急剧反弹（左图反弹至约 $128$，右图反弹至约 $77$），实证编码器 $E$ 破坏了后期高频测量一致性；`Starting at t=1` 起步误差极高（左图超 $450$）且右图前 $20$ 步剧烈抖动，末期才收敛至约 $52.5\text{–}55$；完整 `Pixel + Alignment` 从低起点单调收敛至最低残差（左图约 $52$，右图约 $49.5$）。再次强调前文核查：视觉数值显示最终 $L_2$ 残差相对基线下降约 $37\%\text{–}40\%$，并未达到 Appendix C.2 文本声称的“数个数量级”。此外，图题未显式标注任务名（按源码文件名 `ablation-dual_task_convergence_GD.pdf` 对应高斯去模糊）。
<a id="table6"></a>
#### Table6:
1. **位置与目的**：位于 Appendix C.2/D.1 所在页，由 Appendix D.1 引用，原题“Comparison with pixel-space posterior samplers on FFHQ at $256\times 256$ with measurement noise $\sigma_n = 0.05$”。用于在低分辨率场景下补全与像素域扩散求解器（DPS、DAPS）的横向参照。
2. **核心数据与比较**：在 FFHQ 子集 $256\times 256$、$\sigma_n = 0.05$ 设定下对比三种方法——`Random Inpainting`：`DPS` $28.92 / 0.840 / 0.162$，`DAPS` $30.13 / 0.799 / \mathbf{0.108}$，`HDPS` $\mathbf{30.65} / \mathbf{0.869} / 0.131$；`Motion Deblurring`：`DPS` $27.23 / 0.780 / 0.181$，`DAPS` $\mathbf{31.15} / 0.838 / \mathbf{0.103}$，`HDPS` $30.37 / \mathbf{0.856} / 0.140$。
3. **结论与边界**：HDPS 全面优于 DPS，与专精低分辨率像素先验的 DAPS 互有胜负（修复 PSNR/SSIM 与运动去模糊 SSIM 占优，DAPS 在两任务 LPIPS 与运动去模糊 PSNR 占优）。鉴于二者先验骨干不同且本表未说明具体子集大小，该表应理解为“HDPS 在低分辨率下保持与像素域 SOTA 相当的竞争力”，不能直接推演为同先验下的胜负结论。
<a id="fig9"></a>
#### Fig9:
1. **位置与目的**：位于 Appendix E，原题“Additional Qualitative results to illustrate the effectiveness of our proposed method on random inpainting task with $\sigma_y = 0.03$”。
2. **视觉核查**：$9$ 行样本涵盖 AFHQ（$3$ 张犬类）、FFHQ（$3$ 张人像）与 DIV2K（鹈鹕、熊猫、棕榈泳池各 $1$ 张），$7$ 列依次为 `Input`、`Resample`、`FlowChef`、`FlowDPS`、`FLAIR`、`Ours`、`Reference`。`Resample` 与 `FlowChef` 在泳池天空与肤色平滑区可见残余颗粒噪点，`FlowDPS` 局部略显柔和，而 `Ours` 与 `FLAIR` 均保持高结构还原度，其中 `Ours` 在狗毛质感、树叶细节与镜框清晰度上最接近参考图。
<a id="fig10"></a>
#### Fig10:
1. **位置与目的**：位于 Appendix E，原题“Additional Qualitative results to illustrate the effectiveness of our proposed method on Gaussian deblurring task with $\sigma_y = 0.03$”。
2. **视觉核查**：$9$ 行涵盖 DIV2K（番茄、岩上鹈鹕、草地马）、FFHQ（$3$ 张人像）与 AFHQ（$3$ 张犬类）。`Resample` 在几乎全部样本背景中均带有明显高频噪点（尤其草地马天空与末两行人像背景），`FlowChef` 与 `FlowDPS` 偏模糊平滑，`Ours` 在番茄表皮反光、鹈鹕羽纹、犬类胡须及人像胡茬处展现出显著更高的锐度与洁净背景。
<a id="fig11"></a>
#### Fig11:
1. **位置与目的**：位于 Appendix E，原题“Additional Qualitative results to illustrate the effectiveness of our proposed method on motion deblurring task with $\sigma_y = 0.03$”，补足正文 Fig. 3 缺失的运动去模糊视觉对照。
2. **视觉核查**：$9$ 行涵盖 FFHQ（$3$ 张人像）、AFHQ（$3$ 张犬类）与 DIV2K（木结构教堂、鳄鱼、陆龟）。在剧烈方向性运动模糊下，`FlowChef` 与 `FlowDPS` 对卷发、木瓦屋顶与鳄鱼/陆龟鳞甲恢复偏软，`Resample` 偶见轻微振铃噪点，`Ours` 能准确去除拖影并还原锐利建筑线条与生物鳞片纹理。
<a id="fig12"></a>
#### Fig12:
1. **位置与目的**：位于 Appendix E，原题“Additional Qualitative results to illustrate the effectiveness of our proposed method on $\times 12$ super-resolution task from bicubic downsampling with $\sigma_y = 0.03$”，补足正文 Fig. 3 缺失的双三次超分视觉对照。
2. **视觉核查**：$9$ 行涵盖 DIV2K（摩天楼、瀑布前的狗、雕像）、AFHQ（$3$ 张犬类）与 FFHQ（$3$ 张人像）。极端 $12\times$ 降采样下，`FLAIR` 在天空与肤色区域引入明显颗粒噪点（与 Table 1 中 FLAIR 在超分上掉分一致），`Resample` 纹理粗糙，`FlowDPS` 与 `Ours` 均能生成自然锐利的楼体立面、狗毛与面部细节，且 `Ours` 在高频边缘保真与背景洁净度上整体更稳健。
<a id="fig13"></a>
#### Fig13:
1. **位置与目的**：位于 Appendix E，原题“Additional Qualitative results to illustrate the effectiveness of our proposed method on $\times 12$ super-resolution task from average pooling with $\sigma_y = 0.03$”。
2. **视觉核查**：$9$ 行涵盖 DIV2K（火烈鸟群、暮色海礁、老虎）、FFHQ（$3$ 张人像，含带背景字样 `"KUBA"` 的女性）与 AFHQ（$3$ 张犬类）。与 Fig. 12 类似，`FLAIR` 仍见天空颗粒噪点，`Resample` 呈现轻微块状失真，`FlowDPS` 与 `Ours` 在火烈鸟羽毛、虎纹与五官细节上最为逼真；同时可见第 5 行女性背景中的小字 `"KUBA"` 在全部方法中均无法完全准确复原，直观揭示了 $144:1$ 极端信息压缩下后验重建的物理极限。
# Overall Review

- <font color="#ff0000">主要贡献：</font> 本文针对预训练潜空间流模型求解图像逆问题时的保真度瓶颈，做出了两项紧密咬合的核心贡献：（1）形式化提出并证明了<font color="#ff0000">一阶流形盲区（First-Order Manifold Blindness）</font>（Proposition 3.1），揭示严重压缩解码器的秩亏雅可比矩阵 $J_D$ 会使正交高频残差 $\boldsymbol{g}_\perp \in \mathcal{R}(J_D)^\perp$ 在复合反向传播 $\mathcal{A}\circ D$ 中归零，并以梯度范数与空间梯度图可视化（[Fig1 精读](#fig1)）提供实证；（2）提出免训练的混合域后验采样框架 **HDPS**（[Fig2 精读](#fig2)、[Algorithm1 精读](#algorithm1)），保留既有潜空间流匹配骨干（SD3 Medium）与退火朗之万采样思想（借鉴自 DAPS），创新地将二者通过严格串行闭环与<font color="#ff0000">优化式解码器反演潜对齐</font>（Eq. (9)）及 SNR 感知暖启动（Eq. (12)）耦合，在 FFHQ、AFHQ、DIV2K 三数据集五类 $768\times 768$ 线性逆问题上显著超越主流潜空间求解器（修复与去模糊三任务 $27/27$ 项指标全胜，FFHQ 运动去模糊相对 FLAIR 提升 $+2.27\text{ dB}$；[Table1 精读](#table1)）。
- <font color="#ff0000">技术优点：</font> 第一，问题诊断直击要害，将看似工程调参的复原发糊归因到“生成先验在潜空间、物理似然在像素空间”的根本域错配，设计逻辑高度自洽。第二，用基于锚点初始化的有限步解码器反演替代直接编码器映射 $E(\hat{\boldsymbol{x}})$，既避开复合算子 $\mathcal{A}\circ D$ 的病态反传，又借助解码器流形与早停机制充当隐式滤波器剔除像素域朗之万伪影，在 FFHQ 修复上相对直接编码带来 $+3.38\text{ dB}$ 跃升并彻底消除高斯去模糊 SSIM 暴跌（[Table2 精读](#table2)、[Fig4 精读](#fig4)）。第三，解耦反而提升了单步计算效率——在同等潜迭代步数 $N_z$ 下，HDPS 拆分后的 $x$ 与 $z$ 子任务总耗时低于 FlowDPS 单步复合反传（[Table3 精读](#table3)、[Table5 精读](#table5)），低预算 $N_z=3$ 即以 $6.21\text{ s}$ 超过 FlowDPS（$N_z=15$，$16.95\text{ s}$）达 $+2.26\text{ dB}$。第四，作者在附录中主动补充了 $256\times 256$ 像素域对比、早停正则机理解释以及非线性/盲逆问题边界声明，学术表述总体克制诚实。
- <font color="#ff0000">潜在不足：</font> 结合作者自承、理论复核与实验核查，存在五类值得关注的局限：（1）**理论证明的理想化缺口**：Theorem 4.1 仅针对单步无噪梯度与精确投影证明二阶内积非零，未证明其为下降方向（负号），在 $\boldsymbol{g}_\parallel = \boldsymbol{0}$ 时二阶项仍归零，且附录关于“纯潜空间优化在各阶均正交归零”的表述忽略了解码器非线性曲率，与实际运行 $N_x$ 步随机朗之万 + $N_z$ 步有限迭代存在理论鸿沟；（2）**复现关键超参数披露不全**：全文与附录均未给出像素朗之万步长 $\eta_x$、潜对齐步长 $\eta_z$、对齐优化器类型、$\boldsymbol{z}_{1|t}$ 显式定义、离散 $\sigma_t$ 网格与五类任务伪逆 $\mathcal{A}^\dagger$ 的具体实现，复现必须查阅官方开源代码；（3）**极端超分与任务边界**：在 $12\times$ 平均池化超分上 HDPS 的 PSNR/SSIM 略低于 FlowDPS，且全部实验仅在已知线性退化、已知固定高斯噪声（$\sigma_n=0.03/0.05$）与单一 SD3 Medium 骨干 + 文本提示词下完成，未测试无文本提示、FLUX 等其他流骨干、非线性退化或真实盲退化；（4）**后验不确定性与统计显著性缺失**：如 Appendix D.3 承认，缺乏多样本成对多样性、校准不确定性图以及多次运行的方差/显著性检验；（5）**细微图文与数据一致性瑕疵**：Table 1 与 Table 2/3 在 FFHQ 同任务上存在小幅数值差异（未说明消融子集大小）；Table 1 中双三次超分 SSIM 有两处次优下划线误标；Fig. 3 图题写“五类任务”而版面仅绘出三行；Appendix C.2 文本声称最终残差低“数个数量级”，而 Fig. 8 实际展示约 $37\%\text{–}40\%$ 降幅。
- <font color="#ff0000">相关工作定位：</font> 在生成式逆问题求解谱系中，HDPS 精准占据“像素域后验采样”与“潜空间流匹配求解器”的桥梁位置：相对像素域方法（DPS `[7]`、DDRM `[18]`、$\Pi$GDM `[33]`、DAPS `[45]`），HDPS 直接继承了 DAPS 的退火像素朗之万思想，但不再依赖难以扩展至 $768\times 768$ 的像素扩散先验，而是将其改造成嵌入 SD3 潜空间流轨迹中的中间物理校正层；相对潜空间扩散/流求解器（PSLD `[31]`、ReSample `[32]`、FlowChef `[27]`、FlowDPS `[19]`、FLAIR `[11]`），HDPS 放弃了共享的复合算子 $\mathcal{A}\circ D$ 反向传播路径，也区别于粗暴调用编码器 $E$ 的直觉回投方案，以“像素朗之万 + 锚定解码器反演”构建出当前线性逆问题高分辨率基准上综合表现最突出的免训练流匹配求解范式。
- <font color="#ff0000">启发与延伸：</font> 本文至少打开四个有明确依据的后续研究方向：（1）**更严格的对齐正则与步长自适应**：针对 Fig. 6(b) 暴露的 $N_z > 15$ 过拟合敏感性，可在 Eq. (9) 中引入以 $\boldsymbol{z}_{0|t}$ 为中心的二次近端惩罚项（对 $\|\boldsymbol{z} - \boldsymbol{z}_{0|t}\|^2$ 施加以锚点为中心的显式约束）或自适应早停判据，以替代手工固定步数 $N_z = 15$；（2）**加速内循环与跨骨干验证**：如作者在 Sec. 6 所提，用少步一致性模型或二阶近似加速像素校正与解码器反演，并在 FLUX、SD3.5 及不同压缩比（4/16/32 通道）VAE 上定量验证压缩率与盲区增益的关系；（3）**可微非线性算子与盲逆问题实证**：基于 Appendix D.4 的 Eq. (19)，在相位恢复、HDR 压缩、JPEG 去伪影等真实非线性退化及未知核盲去模糊上检验混合域解耦的抗失配稳健性；（4）**后验采样校准评估**：系统评测朗之万噪声 $\boldsymbol{\xi}_j$、潜注入噪声 $\boldsymbol{\epsilon}'$ 与 $N_z$ 对多样本多样性、覆盖率与误差校准的影响，补齐“后验采样”而非仅“单点复原”的统计学验证。
- <font color="#ff0000">适合谁读：</font> 适合具备扩散模型/流匹配基础、基本线性代数（雅可比、正交补、伪逆）与随机采样（朗之万动力学）背景的研究生、算法工程师及计算成像研究者阅读。若读者正在使用 SD3/FLUX 等潜空间大模型做图像复原、超分、医学/遥感成像重建，并受困于潜空间反传过平滑、梯度消失或调参脆弱问题，本文提供的“一阶流形盲区”几何诊断与“像素校正 + 锚定解码器反演”模块化模板具有极高的直接借鉴与二次开发价值；计划复现或部署的工程师建议配合官方仓库核对论文未列明的 $\eta_x, \eta_z$ 与 $\mathcal{A}^\dagger$ 实现细节。
