---
title: "Flow Straight and Fast: Learning to Generate and Transfer Data with Rectified Flow"
short_name: "Rectified-Flow"
year: 2023
venue: "ICLR 2023"
arxiv: "2209.03003"
category: "Generative-Models/Diffusion-and-Flow"
topics:
  - 生成模型
  - Rectified-Flow
  - 直线轨迹
  - 快速采样
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 待确认
repro_status: 待确认
tags:
  - 类型/论文精读
  - 论文/生成模型
  - 论文/扩散与流
---

# Flow Straight and Fast: Learning to Generate and Transfer Data with Rectified Flow

# First Time

## 1.Title & Authors
原题名为 *Flow Straight and Fast: Learning to Generate and Transfer Data with Rectified Flow*，自然译法为《直而快地流动：利用矫正流学习数据生成与域迁移》。题名直接点明本文提出的<font color="#ff0000">核心方法与双重主张</font>：通过名为 **Rectified Flow**（矫正流）的常微分方程（ODE）模型，使概率传输轨迹尽可能保持直线（Straight），从而在推理阶段只需极少甚至单步数值积分即可快速求解（Fast），并以同一算法统一解决数据生成（Generate，从简单噪声到数据分布）与域迁移（Transfer，两个经验数据分布之间的传输）两类分布传输任务。题名属于<font color="#ff0000">提出新方法并概括核心特性与适用任务</font>的类型；其中“直而快”落地到具体设计上，对应“用线性插值最小二乘训练 ODE + 迭代重流（Reflow）拉直轨迹 + 最终蒸馏（Distill）做单步推理”，其严格数学适用边界限于连续空间 $\mathbb{R}^d$ 上满足可矫正性（速度场局部有界且积分方程解唯一）的两个分布 $\pi_0$ 与 $\pi_1$。
论文作者依次为 **Xingchao Liu\***、**Chengyue Gong\*** 与 **Qiang Liu**，全部隶属于 University of Texas at Austin（德克萨斯大学奥斯汀分校），首页脚注明确说明 `*XL and CG contributed equally to this work.`，即 Xingchao Liu 与 Chengyue Gong 为共同第一作者，Qiang Liu 为资深通讯/指导作者。依据论文参考文献可核实的同组一手前置与同期工作，该团队此前研究过基于扩散桥的生成模型（Liu et al., *Let Us Build Bridges*, 2022 [44]）、面向分子生成的先验桥模型（Wu et al., 2022 [90]）以及无训练文生图优化方法 FuseDream（Liu et al., 2021 [43]）；Qiang Liu 另在同期预印本 *On Rectified Flow and Optimal Coupling*（2022 [42]）中专门推进矫正流与 $c$-最优耦合的理论联系。本文正是该团队将扩散桥与分布传输思想去噪化、纯 ODE 化的代表性工作（锁定版本为 `arXiv:2209.03003v1`，2022 年 9 月 7 日发布）。

## 2.Abstract
本节按原文顺序逐句精读摘要，标明各句论证职责并核对主张与范围：
- **第 1 句（方法定位与任务范围）**：“We present rectified flow, a surprisingly simple approach to learning (neural) ordinary differential equation (ODE) models to transport between two empirically observed distributions $\pi_0$ and $\pi_1$, hence providing a unified solution to generative modeling and domain transfer, among various other tasks involving distribution transport.” 本句确立核心工具与统一视角：作者提出用（神经）ODE 模型在任意两个仅通过经验样本观测的分布 $\pi_0$ 与 $\pi_1$ 之间构造传输映射。当 $\pi_0$ 取标准高斯分布、$\pi_1$ 取目标数据分布时即为生成建模；当 $\pi_0$ 与 $\pi_1$ 均为实际数据分布（如不同风格的图像或不同域的特征）时即为域迁移，无需为两类任务分别设计算法框架。
- **第 2 句（核心机制直觉）**：“The idea of rectified flow is to learn the ODE to follow the straight paths connecting the points drawn from $\pi_0$ and $\pi_1$ as much as possible.” 承接第 1 句的任务定义，点出 Rectified Flow 与一般神经 ODE 或概率流 ODE 的根本区别：不经由随机微分方程（SDE）反演，也不隐式通过最大似然搜索路径，而是直接让 ODE 速度场尽可能贴合连接 $\pi_0$ 与 $\pi_1$ 采样点的直线路径。
- **第 3 句（训练算法与可扩展性）**：“This is achieved by solving a straightforward nonlinear least squares optimization problem, which can be easily scaled to large models without introducing extra parameters beyond standard supervised learning.” 解释第 2 句如何落地为训练算法：目标函数是一个标准的无约束非线性最小二乘回归问题（见 Section 2.1 Eq. (1)），与常规监督学习一样可直接用随机梯度下降类优化器扩展到大规模神经网络，不引入对抗判别器（对比 GAN）或可逆架构与雅可比行列式约束（对比标准化流）。
- **第 4 句（直线路径的理论与计算优势）**：“The straight paths are special and preferred because they are the shortest paths between two points, and can be simulated exactly without time discretization and hence yield computationally efficient models.” 说明为何执着于直线路径：几何上，直线是欧氏空间两点间最短测地线；计算上，沿匀速直线运动的 ODE 无需多步时间离散即可一步精确积分，从而直接击中连续时间扩散/流模型推理慢的痛点。
- **第 5 句（单次矫正的理论保证）**：“We show that the procedure of learning a rectified flow from data, called rectification, turns an arbitrary coupling of $\pi_0$ and $\pi_1$ to a new deterministic coupling with provably non-increasing convex transport costs.” 定义从输入耦合学习矫正流的过程为<font color="#ff0000">矫正</font>（rectification），并给出首项核心理论保证（对应 Section 3.1 Theorem 3.3 与 Section 3.2 Theorem 3.5）：单次矫正不仅保持全部中间时刻的边缘分布、将任意（通常是独立的）输入耦合转化为确定性耦合，而且对<font color="#ff0000">所有凸传输代价函数</font>同时保证传输代价不增。
- **第 6 句（递归矫正与拉直效应）**：“In addition, recursively applying rectification allows us to obtain a sequence of flows with increasingly straight paths, which can be simulated accurately with coarse time discretization in the inference phase.” 承接单次矫正的局限（单次矫正因路径改线仍可能弯曲），引入递归矫正即重流（Reflow）的核心理论与算法作用（对应 Section 3.3 Theorem 3.7）：迭代地将上一轮矫正流生成的耦合作为输入，能以 $O(1/K)$ 速率让路径越来越直，使推理阶段用极粗时间离散也能保持高精度。
- **第 7 句（实证验证范围）**：“In empirical studies, we show that rectified flow performs superbly on image generation, image-to-image translation, and domain adaptation.” 列出本文验证的三大实证任务（对应 Section 5.2–5.4）：无条件图像生成（CIFAR-10 与四组 $256\times 256$ 数据集）、无配对图像到图像翻译（AFHQ、MetFace、CelebA-HQ，$512\times 512$）以及域自适应分类（OfficeHome 与 DomainNet 潜空间特征）。
- **第 8 句（最突出的单步推理结果）**：“In particular, on image generation and translation, our method yields nearly straight flows that give high quality results even with a single Euler discretization step.” 聚焦最强的定量与视觉证据：经过重流（以及在 CIFAR-10 上配合蒸馏），矫正流在图像生成与翻译上接近直线，仅用<font color="#ff0000">单步欧拉离散</font>（$N=1$）即可产出高质量结果（后文 Section 1 与 Table 1 明确该单步最优定量结果是在 CIFAR-10 上对 2-Rectified Flow 蒸馏后取得 FID 4.85、对 3-Rectified Flow 蒸馏后取得 Recall 0.51，而未蒸馏的 2-Rectified Flow 单步 FID 为 12.21；摘要此处未区分是否含蒸馏，阅读正文时需严格区分）。

| 要素 | 摘要提取与核对 |
|---|---|
| 问题 | 如何在仅观测两个分布 $\pi_0$、$\pi_1$ 的经验样本、缺乏配对数据的前提下，统一求解生成建模与域迁移的分布传输问题，同时克服 GAN 训练不稳定/模式坍塌、MLE 似然难算、现有连续时间扩散/ODE 模型推理需大量步数与复杂超参调优、以及传统最优传输高维计算慢的瓶颈。 |
| 方法 | 提出纯 ODE 的 Rectified Flow：沿线性插值路径求解无约束最小二乘回归拟合速度场（单次矫正，causalize 线性插值），并递归施加矫正（Reflow）逐步拉直轨迹（正文进一步补充最终阶段的 1 步 Distill 蒸馏与非线性插值推广，后者将既有 PF-ODE/DDIM 纳入统一框架）。 |
| 结果 | 理论上证明边缘分布保持、对所有凸代价传输成本非增以及 $O(1/K)$ 拉直收敛；实证上在图像生成、无配对图像翻译和域自适应上均表现优异，在图像生成与翻译上仅用单步欧拉离散即可得到高质量结果（具体指标与是否使用蒸馏见 Section 5 与 Table 1、Table 2）。 |
| 意义 | 作者主张矫正流以极简的纯 ODE 监督回归同时打通单步生成与连续时间模型，并统一生成与域迁移；同时表明扩散模型的成功主因在于稳定的优化范式而非扩散噪声本身。该意义由本文理论推导与中低规模基准实验支持，但在超大规模文生图与高维多轮误差累积边界上仍需后续验证。 |

## 3.Discussion
**结构适配说明**：锁定版本 `arXiv:2209.03003v1` 在 Section 5.4（Domain Adaptation）结束后直接进入 References 与 Appendix A，<font color="#ff0000">正文未设置独立的 Conclusion 章节</font>。依据结构适配规则，本节采用承担总结与收束功能的 **Section 4（Related Works and Discussion）中的两段核心讨论**（*Re-thinking the role of diffusion noise* 与 *Optimal vs. straight transport*）作为替代结论，并核对整合 Section 1（*Contribution*）、Section 2.3.1 末尾总结段与 Section 5 实验收束论述，确保每一项主张均严格归属原章节；Section 4 的文献综述细节将在 Second Time 的对应章节完整展开。
- **核心总结一：重新审视扩散噪声的角色，主张纯 ODE 在分布传输任务中总体优于 SDE**（源自 Section 4 *Re-thinking the role of diffusion noise* 与 Section 2.3.1 总结段）。作者基于本文纯 ODE 框架能够达到与完整模拟 SDE 相当甚至在少数步远超 PF-ODE 的实验事实（如 CIFAR-10 上 1-Rectified Flow 经 RK45 仅用 127 NFE 达到 FID 2.58、Recall 0.57，接近 2000 步 VP SDE 的 FID 2.55、Recall 0.58），提出一个超越摘要的核心观点：去噪扩散模型的成功主要源于稳定、可扩展的无约束优化目标，而非扩散噪声本身。作者从六个维度系统对比 ODE 与 SDE：（1）概念更简明、数值求解更快；（2）时间完全可逆，前向与反向求解同等容易，而 SDE 时间反演理论复杂且可能难算；（3）确定性且低传输成本的耦合 $(Z_0, Z_1)$ 提供语义平滑、可编辑的潜空间，而 DDPM/SDE 的随机耦合使端到端对应丧失潜空间操作价值；（4）训练难度不高于同边缘分布 SDE（在 Song et al. [73] 设定下，Eq. (15) 与 Eq. (18) 仅差线性重参数化）；（5）表达能力方面，任意 SDE 都存在同边缘分布的等效 ODE，足以覆盖分布传输任务，仅当需要刻画更丰富的时间相关性结构时才更适合用 SDE；（6）流形数据方面，神经 ODE 天然输出平滑低维流形，而 SDE 需精细退火噪声才能得到平滑图像，因此 SDE 更适合金融经济等高噪声数据或分子模拟等本身含物理扩散的过程。上述六点中，前四点有本文方法、Eq. (15)/(18) 证明与 CIFAR-10/AFHQ 编辑实验直接支撑，后两点中关于物理扩散与金融数据的适用性属于作者基于文献与机制的合理界定。
- **核心总结二：区分“直耦合”与“最优传输耦合”，确立快速推理导向的实用定位**（源自 Section 4 *Optimal vs. straight transport* 与 Section 3.4）。作者明确指出，在多维空间 $\mathbb{R}^d$（$d \ge 2$）中，递归重流收敛到的直耦合（straight coupling）虽然是每一步都对所有凸代价做 Pareto 下降的固定点，但<font color="#ff0000">并不保证对某个特定凸代价函数</font> $c$ <font color="#ff0000">达到全局最优</font>（仅在一维 $d=1$ 时与唯一单调最优耦合重合）。然而作者论证这反而是优势：高维连续最优传输极难求解，且已有研究（Korotin et al. [34]）显示精确最小化传输代价并不严格等同于下游学习指标最优；而从单步快速推理的角度看，所有直耦合都等价地支持单步精确欧拉模拟，寻找直耦合比寻找 $c$-最优耦合更容易且更直接服务于采样加速。
- **摘要与替代结论的核对（新增与限定主张）**：相较于摘要，正文的讨论与总结新增了三项重要界定与扩充：（1）明确把“去扩散化、纯 ODE 优先”上升为方法论判断，并在 Section 2.3.1 将 PF-ODE/DDIM 纳入非线性矫正流特例，指出其指数型 $\alpha_t$ 与非直 $\beta_t$ 导致弯曲轨迹与非均匀更新速度；（2）坦诚给出<font color="#ff0000">多轮重流的误差累积限制</font>（Section 2.2 与 Section 5.2）：不建议执行过多轮重流，因为每轮拟合速度场 $v^X$ 的估计误差会逐轮累积，导致大步数精确求解时指标退化（如 Table 1(a) 中 RK45 求解的 CIFAR-10 FID 从 1-RF 的 2.58 升至 2-RF 的 3.36、3-RF 的 3.96）；（3）明确点明最终单步最优指标依赖<font color="#ff0000">蒸馏</font>（Distill）且在 CIFAR-10 单步蒸馏中将 $L_2$ 损失替换为 LPIPS 感知损失（Appendix A），而原摘要仅笼统称“单步欧拉离散即有高质量结果”。
- **原文承认的限制与未来方向**：第一，重流步数受速度场估计误差累积限制（Section 2.2、Section 5.2）；第二，高维情形下普通矫正流无法保证得到特定 $c$-最优耦合，需如作者同期工作 [42] 将 $v(x, t)$ 限制为梯度场 $\nabla f(x, t)$ 以消除旋转分量（Section 3.4）；第三，本文默认推荐欧氏直线插值，而面向非欧几何结构或带约束轨迹的非线性插值 $X_t$ 留待未来研究（Section 2.3.1 结尾）；第四，本文未在图像生成中引入 ADA 等高级数据增强或与 GAN/截断扩散结合，作者指出这些正交技术有望进一步提升矫正流（Section 5.2）；第五，若条件分布 $X_0 \mid X_1$ 无密度函数，速度场可能无定义或不连续，需对 $X_0$ 加高斯噪声平滑（Section 2.2）。此外，讲解者补充观察到两点原文未显式归类为“局限”的边界：无配对图像翻译（Section 5.3）在 $512\times 512$ 上仅展示定性视觉样例而缺少 FID/KID/LPIPS 等定量对比；并且 `arXiv:2209.03003v1` 正文未包含独立总结章，部分实现细节（如 400 万重流样本对生成成本与 LPIPS 替换）散落在 Appendix A。
- **生活比喻（城市路口立交改线与直通快道）**：可以把 $\pi_0$ 与 $\pi_1$ 想象成河流两岸的出发点集群与目的地集群。最朴素的想法是让每辆车从随机配对的起点直奔终点（线性插值 $X_t$），但因为缺乏统筹，道路在河中央剧烈交叉（对应路径相交、非因果：车辆在路口必须提前知道最终目的地才能选对方向）。**单次矫正**相当于在每个时空交叉点只保留经过该处车辆的“平均行进方向”作为唯一路标（速度场 $v^X(x, t) = \mathbb{E}[X_1 - X_0 \mid X_t = x]$）：由于 ODE 解唯一性不允许两条轨迹在同一点分叉相交，车辆到达路口时自动“改线换乘”（rewiring），原路口原本要交叉驶向对面的两辆车各自拐向就近一侧，既保证了河两岸吞吐总量与沿途车流密度丝毫不差（边缘分布保持），又把总行驶路程变短（凸传输代价下降）。但因为刚改线时车辆在路口拐了弯（轨迹呈折线或曲线），开车仍需频繁打方向盘（数值求解需多步）。**重流（Reflow）**则是记下这批已就近匹配好的新起点与新终点 $(Z_0, Z_1)$，把旧弯路铲平直接修成直通快道：由于配对已经基本不交叉，新路几乎笔直，一脚油门直达终点（单步欧拉求解即可精确抵达）。<font color="#ff0000">类比适用边界</font>：现实车流中离散车辆数量有限且无须可微密度假设，而 Rectified Flow 的严格边缘保持与非交叉性依赖连续空间 $\mathbb{R}^d$ 中速度场 $v^{\boldsymbol{X}}$ 局部有界、ODE 积分方程解唯一的数学前提；且现实修路没有“神经网络拟合误差随修路轮次累积”的问题，而在算法中过多轮 Reflow 会因估计误差累积导致高步数生成质量下降。

# Second Time

## 1.Introduction
本节对应原文 Section 1（Introduction），目标是确立无监督学习的统一数学表述，诊断现有三大类生成与传输范式的根本瓶颈，并引出 Rectified Flow 的核心设计及实证主张。
**问题定义与统一视角**：作者指出，各类无监督学习相较监督学习的共同困难在于缺乏配对输入输出样本，因此本质上都是在两个分布的点之间建立有意义的对应关系。生成模型（如 GAN、VAE [19, 32, 14]）将数据分布映射到简单基础分布（如高斯分布）以实现采样与表示学习；域迁移（图像翻译、风格迁移、域自适应 [100, 16, 79, 59]）则在两个经验观测的数据分布间寻找映射。作者将二者统一表述为<font color="#ff0000">传输映射问题</font>（The Transport Mapping Problem）：给定 $\mathbb{R}^d$ 上两个分布的经验观测 $X_0 \sim \pi_0$ 与 $X_1 \sim \pi_1$，寻找传输映射 $T : \mathbb{R}^d \to \mathbb{R}^d$，使当 $Z_0 \sim \pi_0$ 时 $Z_1 := T(Z_0) \sim \pi_1$，即 $(Z_0, Z_1)$ 构成 $\pi_0$ 与 $\pi_1$ 的一个耦合（coupling / transport plan）。
**现有三大路线的论证链与研究缺口**：
- **传统单步神经网络模型**：GAN 采用极小极大对抗训练，易受数值不稳定与模式坍塌困扰，且依赖难以跨架构与数据集迁移的工程调参；基于最大似然估计（MLE）的 VAE、标准化流与自回归模型，则必须引入变分/蒙特卡洛近似或可逆结构约束，在模型表达能力与计算代价间面临严峻权衡。
- **连续时间隐式过程模型**：神经 ODE [6, 56] 与基于 SDE 的去噪扩散模型（分数生成模型 [71–73] 与 DDPM [23]）用神经网络参数化漂移力，在推理时用数值求解器积分，从而避免极小极大博弈与近似似然，并在图像质量与多样性上超越 GAN [12, 53, 61, 64]；且可通过概率流 ODE（PF-ODE [73]）与 DDIM [70] 转为确定性 ODE 加速。但它们仍存在两大痛点：其一，推理需反复调用昂贵的神经网络漂移函数，计算开销远高于 GAN/VAE；其二，去噪扩散的设计空间高度复杂、依赖大量超参搜索，理论与实证机制均未完全明晰 [29]。
- **生成与域迁移割裂及最优传输（OT）瓶颈**：传统方法将生成与域迁移分开处理（如在生成框架外额外定制 CycleGAN [100] 或扩散图像翻译 [75, 97]）。虽然最优传输（OT，最小化 $\mathbb{E}[c(Z_1 - Z_0)]$）[85, 2, 15, 59] 天然统一两者，但现有 OT 算法在高维大样本问题上极慢 [59]，且传输代价与实际学习指标并不严格对齐，精确求得最优传输映射未必换来更优学习效果 [34]。
**本文贡献与实证边界**：作者据此提出纯 ODE 的 Rectified Flow，通过无约束最小二乘回归令 ODE 尽可能沿直线路径传输 $\pi_0 \to \pi_1$，兼具三大优势：（1）直线既是最短路径，又无需时间离散即可单步精确模拟，从而架起单步模型与连续时间模型之间的桥梁；（2）单次矫正使所有凸传输代价 $c$ 同时非增，迭代重流（Reflow）使轨迹持续变直、显著降低数值离散误差；（3）算法概念与推理效率均优于 SDE 方法 [23, 73, 70]，且同一套算法直接覆盖图像生成、无配对图像翻译与域自适应（视觉样例见 [Fig1 精读](#fig1)）。作者在引文中声称 CIFAR-10 上在单步快速扩散/流模型 [5, 48, 91, 99, 47] 中取得 SOTA 的 FID 4.85 与 Recall 0.51；核对 Section 5.2 与 Table 1(a) 可知，FID 4.85 来自 `2-Rectified Flow (+Distill)`，Recall 0.51 来自 `3-Rectified Flow (+Distill)`，均包含最终蒸馏阶段且在 Appendix A 中对单步蒸馏使用了 LPIPS 损失。本章逻辑自然过渡至 Section 2，开始正式给出 Rectified Flow 的数学定义、核心性质与非线性推广。

## <font color="#ff0000">2.Method</font>
本节对应原文 Section 2（2.1 Overview、2.2 Main Results and Properties、2.3 A Nonlinear Extension 与 2.3.1 Probability Flow ODEs and DDIM），完整建立 Rectified Flow 的训练目标、因果化改线机制、核心理论性质直觉、闭式速度场与核估计器，以及通过非线性推广统一解析 PF-ODE/DDIM 的框架。
**Section 2.1 Overview（核心定义、非交叉改线与重流直觉）**：
**前向与反向 ODE（Section 2.1 无编号公式第 1 项）**：为构造将 $Z_0 \sim \pi_0$ 输送到 $Z_1 \sim \pi_1$ 的确定性流，作者在 $t \in [0, 1]$ 上定义常微分方程：
$$
\mathrm{d}Z_t = v(Z_t, t)\mathrm{d}t
$$
1. *定位与目的*：位于 Section 2.1 首段，作为 Rectified Flow 的生成与传输动力学载体，将无配对分布映射转化为求解初值问题（IVP）。
2. *直觉与变量界定*：$Z_t \in \mathbb{R}^d$ 为时刻 $t \in [0, 1]$ 的状态轨迹，$v : \mathbb{R}^d \times [0, 1] \to \mathbb{R}^d$ 为待学习的漂移/速度场（原文简记域为 $\mathbb{R}^d \to \mathbb{R}^d$）。前向采样从 $Z_0 \sim \pi_0$ 沿 $t: 0 \to 1$ 积分得 $Z_1 \sim \pi_1$。
3. *反向采样推导与原文笔误核对*：原文指出反向传输 $\pi_1 \to \pi_0$ 只需求解 $\mathrm{d}\tilde{X}_t = -v(\tilde{X}_t, t)\mathrm{d}t$（初值 $\tilde{X}_0 \sim \pi_1$）并令 $X_t = \tilde{X}_{1-t}$。按微积分链式法则严格核对：若 $\tilde{X}_t := X_{1-t}$ 且原前向方程为 $\mathrm{d}X_s = v(X_s, s)\mathrm{d}s$，则对 $t$ 求导得 $\frac{\mathrm{d}}{\mathrm{d}t}\tilde{X}_t = \frac{\mathrm{d}}{\mathrm{d}t}X_{1-t} = -v(X_{1-t}, 1-t) = -v(\tilde{X}_t, 1-t)$。因此严格时间反演的时间自变量应为 $1-t$，原文此处写作 $-v(\tilde{X}_t, t)\mathrm{d}t$ 属于时间参数反演的轻微笔误（仅当速度场不依赖时间或显式定义反演场时二者一致）；作者随后指出 Eq. (1) 具有时间对称性：互换 $(X_0, X_1)$ 并将时间 $t$ 置换为 $1-t$、同时翻转 $v$ 的符号，优化目标完全等价，因此前向与反向采样受到训练目标的同等支持。
4. *条件核对*：ODE 轨迹良定义需 $v(z, t)$ 满足局部有界与解的存在唯一性（例如在任意 $[0, a]$（$a < 1$）上关于 $z$ 一致 Lipschitz 连续）。
5. *训练/推理角色*：训练阶段不模拟该 ODE（无须反向传播穿越时间），仅在推理或 Reflow 采样新数据对时调用数值求解器模拟该 ODE（见 [Algorithm1 精读](#algorithm1)）。
6. *结论与边界*：该 ODE 形式使 Rectified Flow 天然可逆，但若 $v$ 在 $t \to 1$ 处出现奇异或不满足唯一性，数值求解可能失稳。
**线性插值最小二乘目标 Eq. (1)**：为让 ODE 尽可能跟随连接经验采样 $(X_0, X_1)$ 的直线方向 $X_1 - X_0$，作者提出无约束非线性最小二乘回归：
$$
\min_{v} \int_0^1 \mathbb{E}\left[\left\|(X_1 - X_0) - v(X_t, t)\right\|^2\right]\mathrm{d}t, \qquad \text{with} \qquad X_t = t X_1 + (1 - t) X_0.
$$
1. *定位与目的*：原文 Section 2.1 Eq. (1)，是整篇论文的核心训练目标，服务于将非因果的线性插值过程转化为可模拟的因果 ODE。
2. *直觉与变量界定*：$(X_0, X_1)$ 是 $\pi_0$ 与 $\pi_1$ 的任意输入耦合（无配对数据时默认取独立耦合 $\pi_0 \times \pi_1$），$X_t = t X_1 + (1-t) X_0 \in \mathbb{R}^d$ 为时刻 $t \in [0, 1]$ 的线性插值点，$X_1 - X_0 \in \mathbb{R}^d$ 为该直线的常速度方向，范数 $\|\cdot\|$ 为欧氏 $L_2$ 范数，期望对 $(X_0, X_1)$ 取均值，时间外积分等价于 $t \sim \mathrm{Uniform}([0, 1])$ 取期望。
3. *构造依据*：线性插值自身满足微分方程 $\mathrm{d}X_t = (X_1 - X_0)\mathrm{d}t$，但它是<font color="#ff0000">非因果</font>（non-causal / anticipating）的，因为在时刻 $t$ 推进状态需要预知终点 $X_1$。通过仅以当前位置与时间 $(X_t, t)$ 作为输入去回归未来方向 $X_1 - X_0$，优化问题把非因果插值<font color="#ff0000">因果化</font>（causalize）为仅依赖当前状态的马尔可夫确定性流。
4. *条件与边界*：需 $\mathbb{E}[\|X_1 - X_0\|^2] < +\infty$ 以保证目标有限；输入对 $(X_0, X_1)$ 无需配对，也不要求 $\pi_0$ 为高斯分布或具有解析密度。
5. *训练与推理用途*：实践中用神经网络 $v_\theta$ 参数化 $v$，以随机小批量采样 $(X_0, X_1)$ 与 $t \sim \mathrm{Uniform}([0, 1])$ 直接用 SGD/Adam 最小化经验损失（无需似然计算、对抗训练或训练期 ODE 模拟）。
6. *结论与边界*：当函数族具有足够表达力且精确求解 Eq. (1) 时，可导出边缘分布保持与凸传输代价非增保证；实际神经网络仅得到近似解，其逼近误差会在后续多轮重流中累积。
**非交叉改线与递归重流机制**：理解 Rectified Flow 为何自动降低传输代价的核心是 ODE 的<font color="#ff0000">非交叉性质</font>（non-crossing property）：若 ODE $\mathrm{d}Z_t = v(Z_t, t)\mathrm{d}t$ 的解存在唯一，则不存在任何位置 $z \in \mathbb{R}^d$ 与时刻 $t \in [0, 1)$ 使两条轨迹沿不同方向同时穿过 $(z, t)$（否则违背解唯一性）。然而随机配对的线性插值路径 $X_t$ 彼此剧烈交叉（见 [Fig2 精读](#fig2) 中 (a)）。最小化 Eq. (1) 使矫正流在交叉点处对轨迹进行<font color="#ff0000">改线重组</font>（rewiring），避开交叉的同时保持与 $X_t$ 完全一致的边缘密度流（见 [Fig2 精读](#fig2) 中 (b)）。<font color="#ff0000">全篇核心图选定说明</font>：在正文全部 17 项图表中，本文选定 **Fig2** 为唯一标红核心图，因为它用四联子图与中间改线示意图直接串起了全篇“交叉线性插值 $\to$ 非交叉改线降代价 $\to$ 端对重连 $\to$ Reflow 拉直成单步精确直线”的全部几何直觉与 Section 3 核心定理脉络；后续理解凸代价下降与拉直效应时应优先回看 [Fig2 精读](#fig2) 中 (b) 与 (d) 的对照。作者将 $(Z_0, Z_1) = \texttt{Rectify}((X_0, X_1))$ 记为单次矫正诱导的确定性耦合，将整条流记为 $\boldsymbol{Z} = \texttt{RectFlow}((X_0, X_1))$。递归施加该算子即得 **Reflow（重流）** 序列：$\boldsymbol{Z}^{k+1} = \texttt{RectFlow}((Z_0^k, Z_1^k))$，初值 $(Z_0^0, Z_1^0) = (X_0, X_1)$，其中 $\boldsymbol{Z}^k$ 称为 $k$-rectified flow。由于每轮改线都在减少路径交叉并拉直轨迹，重流最终产生近似直线的流，大幅压缩推理所需的时间离散步数（完整流程见 [Algorithm1 精读](#algorithm1)）。
**Section 2.2 Main Results and Properties（精确速度场、三大性质、蒸馏与核估计）**：
**精确最优速度场 Eq. (2)**：对于给定的输入耦合 $(X_0, X_1)$，Eq. (1) 在无约束函数空间中的精确极小值点为条件期望：
$$
v^X(x, t) = \mathbb{E}[X_1 - X_0 \mid X_t = x].
$$
1. *定位与目的*：原文 Section 2.2 Eq. (2)，是从优化目标 Eq. (1) 通往连续性方程与凸代价下降定理的枢纽表达式。
2. *直觉与变量界定*：$v^X(x, t) \in \mathbb{R}^d$ 表示所有在时刻 $t$ 经过空间点 $x$ 的直线插值方向 $X_1 - X_0$ 的条件平均速度。
3. *严谨推导*：对任意固定 $t \in [0, 1]$ 及任意可测函数 $v(\cdot, t)$，在损失中加减 $\mathbb{E}[X_1 - X_0 \mid X_t]$ 并展开平方范数：
$$
\mathbb{E}\left[\left\|(X_1 - X_0) - v(X_t, t)\right\|^2\right] = \mathbb{E}\left[\left\|(X_1 - X_0) - \mathbb{E}[X_1 - X_0 \mid X_t]\right\|^2\right] + \mathbb{E}\left[\left\|\mathbb{E}[X_1 - X_0 \mid X_t] - v(X_t, t)\right\|^2\right],
$$
因为交叉项按重期望公式为 $2\mathbb{E}\left[\mathbb{E}[(X_1 - X_0) - \mathbb{E}[X_1 - X_0 \mid X_t] \mid X_t]^\top (\mathbb{E}[X_1 - X_0 \mid X_t] - v(X_t, t))\right] = 0$。第一项与 $v$ 无关（即后文 Eq. (12) 中的相交度 $V((X_0, X_1))$），第二项非负且当且仅当在 $X_t$ 支集上几乎处处满足 $v(X_t, t) = \mathbb{E}[X_1 - X_0 \mid X_t]$ 时取零最小值。
4. *条件核对*：仅在 $x \in \mathrm{supp}(X_t)$ 上唯一确定；在支集外目标函数对 $v(x, t)$ 不施加约束（见 Section 3.1 Def. 3.1）。
5. *理论作用与两大性质直觉*：
   - **边缘保持（Theorem 3.3 预告）**：因 $v^X$ 等于穿过任意无穷小微元的平均速度，在每一时空点流入与流出的期望概率质量与 $X_t$ 完全一致，从而 $\mathrm{Law}(Z_t) = \mathrm{Law}(X_t), \forall t \in [0, 1]$。但两者全轨迹联合分布不同：$Z_t$ 将非因果、非马尔可夫、随机耦合的 $X_t$ 转化为因果、马尔可夫且确定性的耦合（causalizes, Markovianizes, derandomizes）。
   - **凸传输代价下降（Theorem 3.5 预告）**：$\mathbb{E}[c(Z_1 - Z_0)] \le \mathbb{E}[c(X_1 - X_0)]$ 对所有凸函数 $c : \mathbb{R}^d \to \mathbb{R}$ 同步成立（对全部凸代价做 Pareto 下降，不绑定具体 $c$）。原文以 $c(\cdot) = \|\cdot\|$ 给出图形化证明：$(Z_0, Z_1)$ 间直线段期望长度 $\mathbb{E}[\|Z_0 - Z_1\|]$ 由三角不等式（$(*)$）不超过改线折线 $Z_t$ 的总路径长度，而改线仅在交叉点重接片段而不改变总段长和（$(**)$），故等于原交叉直线总长 $\mathbb{E}[\|X_0 - X_1\|]$。
6. *结论与边界*：上述精确性质依赖无约束全局最优解 $v^X$ 及 ODE 解唯一性假设；有限容量神经网络的拟合误差会导致实际边缘分布与代价下降存在近似偏差。
**匀速直线条件与无粘 Burgers 方程（Section 2.2 无编号公式第 1 项）**：作者定义流 $\mathrm{d}Z_t = v(Z_t, t)\mathrm{d}t$ 为<font color="#ff0000">直的</font>（straight，准确指匀速直线），当且仅当几乎必然有 $Z_t = t Z_1 + (1-t) Z_0$（$\forall t \in [0, 1]$），等价于沿每条路径速度恒定 $v(Z_t, t) = Z_1 - Z_0 = \mathrm{const}$。此时单步欧拉更新 $Z_1 = Z_0 + v(Z_0, 0)$ 即给出精确终点。对沿轨迹的速度场求全时间导数：
$$
\frac{\mathrm{d}}{\mathrm{d}t} v(Z_t, t) = \partial_z v(Z_t, t)\dot{Z}_t + \partial_t v(Z_t, t) = \partial_z v(Z_t, t) v(Z_t, t) + \partial_t v(Z_t, t) = 0.
$$
1. *定位与目的*：位于 Section 2.2 *Reflow, straightening, fast simulation* 段，用于说明尽管线性插值 $\boldsymbol{X}$ 天生笔直却非因果，而令一个因果 ODE 满足直线条件在 PDE 层面高度非平凡。
2. *直觉与变量界定*：$\partial_z v(Z_t, t) \in \mathbb{R}^{d \times d}$ 为速度场关于空间坐标的雅可比矩阵，$\partial_t v(Z_t, t) \in \mathbb{R}^d$ 为关于时间的偏导数，$\dot{Z}_t = v(Z_t, t)$。
3. *推导依据*：由多元复合函数链式法则对 $t \mapsto v(Z_t, t)$ 求导得第一等号；代入 ODE 动力学 $\dot{Z}_t = v(Z_t, t)$ 得第二等号；由沿路径匀速直线条件 $v(Z_t, t) = \mathrm{const}$ 得总导数恒为零，即无粘 Burgers 方程 $\partial_t v + (\partial_z v) v = 0$。
4. *条件与边界*：要求 $v(z, t)$ 关于 $(z, t)$ 可微；该式成立区域为轨迹支集。无粘 Burgers 方程在特征线相交处会形成激波（不连续），这也从偏微分方程视角呼应了直线耦合必无路径交叉的几何本质。
5. *在整体论证中的作用*：解释为何不能靠单次朴素拟合一步得到全局直线流，从而引出量化直线度 $S(\boldsymbol{Z})$ 与迭代重流 Reflow 的必要性（直观展示见 [Fig3 精读](#fig3)）。
6. *结论与边界*：说明了精确直线流与无粘 Burgers 方程的等价性，Reflow 本质上是用纯采样-回归迭代在无需直接求解非线性 PDE 的情况下逼近其解。
**直线度度量 Eq. (3) 与蒸馏目标**：为度量任意连续可微过程 $\boldsymbol{Z} = \{Z_t\}$ 与匀速直线的偏离程度，作者定义直线度（Straightness）：
$$
S(\boldsymbol{Z}) = \int_0^1 \mathbb{E}\left[\left\|(Z_1 - Z_0) - \dot{Z}_t\right\|^2\right]\mathrm{d}t.
$$
1. *定位与目的*：原文 Section 2.2 Eq. (3)，既用于理论刻画 Reflow 的 $O(1/K)$ 拉直收敛率（Theorem 3.7），也用于玩具与 CIFAR-10 实验（[Fig3 精读](#fig3)、[Fig9 精读](#fig9)）中定量监测路径拉直过程。
2. *直觉与变量界定*：$\dot{Z}_t$ 为时刻 $t$ 瞬时速度，$Z_1 - Z_0$ 为起止点连线的平均速度。若 $S(\boldsymbol{Z}) = 0$，则几乎处处 $\dot{Z}_t = Z_1 - Z_0$，积分得 $Z_t = Z_0 + t(Z_1 - Z_0)$，即严格匀速直线。注意 $S(\boldsymbol{Z})$ 越小越直（0 最优）。
3. *与 Theorem 3.7 及蒸馏目标的关联*：Section 2.2 预告 Theorem 3.7 结论：
$$
\min_{k \in \{0 \cdots K\}} S(\boldsymbol{Z}^k) \le \frac{\mathbb{E}\left[\|X_1 - X_0\|^2\right]}{K}.
$$
（具体证明与下界指标对齐见后文 Section 3.3 Theorem 3.7 推导。）获得近似直线的 $\boldsymbol{Z}^k$ 后，作者进一步引入**蒸馏（Distillation）**以直接预测 $Z_1^k \approx \hat{T}(Z_0^k)$；当取参数化形式 $\hat{T}(z_0) = z_0 + v(z_0, 0)$ 时，蒸馏损失为：
$$
\mathbb{E}\left[\left\|(Z_1^k - Z_0^k) - v(Z_0^k, 0)\right\|^2\right],
$$
恰好是 Eq. (1) 固定 $t = 0$ 时的特例。
4. *条件与边界*：作者着重警示两项边界：（1）不建议施加过多轮 Reflow，因为 $v^X$ 的函数逼近误差会跨轮累积；（2）<font color="#ff0000">蒸馏与矫正有本质区别</font>——蒸馏力图忠实复刻当前耦合 $(Z_0^k, Z_1^k)$，不改变配对也不降低传输代价；矫正（Reflow）则通过全时间区间 $[0, 1]$ 回归生成更直、代价更低的新耦合 $(Z_0^{k+1}, Z_1^{k+1})$。因此蒸馏只应在最终阶段用于微调单步推理。
5. *实验用途*：在 CIFAR-10 中，1 轮重流即可将 1 步欧拉 FID 从 378 骤降至 12.21，再施加蒸馏（配合 Appendix A 的 LPIPS 损失）进一步降至 4.85。
6. *结论与边界*：$S(\boldsymbol{Z})$ 同时惩罚路径弯曲和沿直线变速两种偏离，直接刻画单步欧拉积分的均方误差上界（因单步欧拉位移 $v(Z_0, 0)$ 与真实位移 $Z_1 - Z_0$ 的偏差在路径趋直时趋零）。
**最优速度场的条件密度解析式 Eq. (4) 与空间梯度**：假设在给定 $X_1 = x_1$ 时，$X_0$ 具有条件概率密度函数 $\rho(x_0 \mid x_1)$，则最优速度场 $v^X(z, t) = \mathbb{E}[X_1 - X_0 \mid X_t = z]$ 可写为：
$$
v^X(z, t) = \mathbb{E}\left[\frac{X_1 - z}{1 - t}\eta_t(X_1, z)\right], \qquad \eta_t(X_1, z) = \rho\left(\frac{z - t X_1}{1 - t} \;\middle|\; X_1\right) \Bigg/ \mathbb{E}\left[\rho\left(\frac{z - t X_1}{1 - t} \;\middle|\; X_1\right)\right],
$$
且当 $\log \eta_t$ 关于 $z$ 连续可微时，其空间梯度（雅可比矩阵）为：
$$
\nabla_z v^X(z, t) = \frac{1}{1 - t}\mathbb{E}\left[\left((X_1 - z)\nabla_z \log \eta_t(X_1, z) - 1\right)\eta_t(X_1, z)\right].
$$
1. *定位与目的*：原文 Section 2.2 Eq. (4) 及其紧随的无编号梯度式，用来分析 $v^X$ 的存在性、连续性、Lipschitz 唯一性条件，以及解释为何需要平滑函数逼近而非精确套用经验分布。
2. *直觉与变量界定*：公式中全部期望 $\mathbb{E}[\cdot]$ 均关于 $X_1 \sim \pi_1$ 取值；$\eta_t(X_1, z)$ 是给定当前点 $X_t = z$ 时，终点为 $X_1$ 的后验密度与先验 $\pi_1$ 的比值（似然比权重，满足 $\mathbb{E}[\eta_t(X_1, z)] = 1$）。
3. *严谨六步补推*：
   - 第一步（变量代换）：由 $X_t = t X_1 + (1 - t) X_0 = z$（对 $t \in [0, 1)$），反解得 $X_0 = \frac{z - t X_1}{1 - t}$，从而速度方向 $X_1 - X_0 = X_1 - \frac{z - t X_1}{1 - t} = \frac{X_1 - z}{1 - t}$。
   - 第二步（贝叶斯后验密度）：固定 $X_1$，映射 $X_0 \mapsto X_t = t X_1 + (1 - t) X_0$ 是线性仿射变换，其逆变换的雅可比行列式绝对值为 $(1 - t)^{-d}$（仅依赖 $t$ 而不依赖 $X_1$）。故 $X_t$ 给定 $X_1$ 的条件密度为 $(1 - t)^{-d}\rho\left(\frac{z - t X_1}{1 - t} \mid X_1\right)$，边缘密度为 $(1 - t)^{-d}\mathbb{E}\left[\rho\left(\frac{z - t X_1}{1 - t} \mid X_1\right)\right]$。
   - 第三步（构造 Eq. (4)）：分子分母的常数因子 $(1 - t)^{-d}$ 精确消去，得后验加权密度比 $\eta_t(X_1, z)$，代入条件期望 $v^X(z, t) = \mathbb{E}\left[\frac{X_1 - z}{1 - t} \mid X_t = z\right]$ 即得 Eq. (4)。
   - 第四步（推导 $\nabla_z v^X(z, t)$）：在积分与求导可交换（控制收敛条件）下对 Eq. (4) 关于 $z$ 求梯度，应用乘积法则及对数导数恒等式 $\nabla_z \eta_t = \eta_t \nabla_z \log \eta_t$：
$$
\nabla_z v^X(z, t) = \frac{1}{1 - t}\mathbb{E}\left[\nabla_z(X_1 - z)\cdot \eta_t(X_1, z) + (X_1 - z)\nabla_z \eta_t(X_1, z)\right] = \frac{1}{1 - t}\mathbb{E}\left[\left((X_1 - z)\nabla_z \log \eta_t(X_1, z) - 1\right)\eta_t(X_1, z)\right].
$$
   （注：按向量微积分维度核对，原文将恒等矩阵 $I_d$ 简记为标量 $1$，且 $(X_1 - z)\nabla_z \log \eta_t(X_1, z)$ 应理解为外积 $(X_1 - z)(\nabla_z \log \eta_t)^\top \in \mathbb{R}^{d \times d}$；此处完整保留原文写法并注明矩阵维度含义。）
4. *边界条件与奇异性处理*：若 $\rho$ 处处正且连续，则 $v^X$ 在 $\mathbb{R}^d \times [0, 1)$ 上良定义且连续；若在任意 $[0, a]$（$a < 1$）上 $v^X$ 一致 Lipschitz 连续，则 ODE 解唯一。注意在 $t \to 1^-$ 时分母 $1 - t \to 0$，但若 $X_1$ 支集离散或条件分布 $X_0 \mid X_1$ 不存在密度（例如无配对图像翻译中 $\pi_0$ 集中在低维流形或有限点集上），$v^X$ 可能无定义或不连续。作者给出简单修复方案：给 $X_0$ 叠加独立高斯噪声 $\xi \sim \mathcal{N}(0, \sigma^2 I)$ 得到平滑变量 $\tilde{X}_0 = X_0 + \xi$，再对 $(\tilde{X}_0, X_1)$ 做矫正流，等价于构造随机化映射 $T(X_0 + \xi)$。
5. *对泛化的关键启发*：若 $\rho(\cdot \mid x_1)$ 已知且 $\pi_1$ 为有限经验点集，直接按 Eq. (4) 精确计算 $v^X$ 运行 ODE 会 100% 精准复现训练集样本点，产生完全过拟合、无法生成新样本。因此用神经网络或核平滑器近似 $v^X$ 不仅是高维计算的工程必须，更是获得平滑泛化分布、生成新颖样本的理论必要条件。
6. *结论与边界*：Eq. (4) 揭示了矫正流在有限经验数据下“精确解记忆、近似解泛化”的本质，并直接启发了下一式非参数核估计器的构造。
**Nadaraya–Watson 非参数核估计器 Eq. (5)**：在低维问题中，无需知晓条件密度 $\rho$，可将 Eq. (4) 中的密度权重替换为核相似度权重：
$$
v^{X,h}(z, t) = \mathbb{E}\left[\frac{X_1 - z}{1 - t}\omega_h(X_t, z)\right], \qquad \omega_h(X_t, z) = \frac{\kappa_h(X_t, z)}{\mathbb{E}[\kappa_h(X_t, z)]},
$$
其中 $\kappa_h(x, z) = \exp\left(-\|x - z\|^2 / 2h^2\right)$ 为带宽 $h > 0$ 的高斯 RBF 核。
1. *定位与目的*：原文 Section 2.2 Eq. (5)，用于 Section 2 及 Section 5.1 所有低维玩具实验（[Fig2 精读](#fig2)、[Fig3 精读](#fig3)、[Fig4 精读](#fig4)、[Fig5 精读](#fig5)、[Fig7 精读](#fig7)），在排除神经网络优化噪声的条件下精准验证理论性质。
2. *直觉与变量界定*：$\omega_h(X_t, z)$ 度量插值样本 $X_t$ 与查询点 $z$ 的邻近度并做期望归一化；这里期望对联合样本 $(X_0, X_1)$（从而确定 $X_t$）取均值，实践中用经验平均（及 Section 5.1 中的 top-$m$ 最近邻截断）替代。
3. *推导依据与渐近行为*：当 $h \to 0^+$ 时，归一化高斯核 $\omega_h(X_t, z)$ 坍缩为集中在 $X_t = z$ 处的条件概率测度，因此对任意 $X_t$ 可达的点 $z$（即条件期望存在处），$v^{X,h}(z, t) \to \mathbb{E}\left[\frac{X_1 - z}{1 - t} \mid X_t = z\right] = v^X(z, t)$。对于 $X_t$ 支集之外的点 $z$，该式自动寻找最近的 $X_t$ 进行外推。
4. *几何稳定性与条件*：因分子 $\frac{X_1 - z}{1 - t}$ 是指向 $\pi_1$ 支集内点 $X_1$ 的线性向量场，且 $\omega_h \ge 0$、期望和为 1，故 $v^{X,h}(z, t)$ 是指向 $\mathrm{supp}(\pi_1)$ 的线性速度场的凸组合，实践中表现出极佳的外推稳定性。
5. *适用边界*：受维度灾难制约，核估计器仅适用于低维玩具验证（如二维分布），高维图像任务必须改用深度神经网络（如 U-Net）拟合 Eq. (1)。
6. *结论与边界*：Eq. (5) 为验证 Rectified Flow、VP ODE、sub-VP ODE 的纯几何差异提供了无训练误差干扰的理想工具。
**Section 2.3 A Nonlinear Extension（非线性插值推广与 Eq. (6)）**：
作者将线性插值推广为连接 $X_0$ 与 $X_1$ 的任意路径连续可微随机过程 $\boldsymbol{X} = \{X_t : t \in [0, 1]\}$（时间导数为 $\dot{X}_t$），定义广义（非线性）矫正流：
$$
\mathrm{d}Z_t = v^{\boldsymbol{X}}(Z_t, t)\mathrm{d}t, \qquad \text{with} \qquad Z_0 = X_0, \qquad \text{and} \qquad v^{\boldsymbol{X}}(z, t) = \mathbb{E}\left[\dot{X}_t \mid X_t = z\right],
$$
（核对原文提示：原文 Section 2.3 该行印作 $v^{\boldsymbol{X}}(z, t) = \mathbb{E}[\dot{X}_t \mid X_t = t]$，将条件变量 $z$ 误排为 $t$，后文 Section 3.1 Def. 3.1 中为正确写法 $v^{\boldsymbol{X}}(x, t) = \mathbb{E}[\dot{X}_t \mid X_t = x]$。）对应的加权最小二乘目标为 **Eq. (6)**：
$$
\min_{v} \int_0^1 \mathbb{E}\left[w_t \left\|v(X_t, t) - \dot{X}_t\right\|^2\right]\mathrm{d}t.
$$
1. *定位与目的*：原文 Section 2.3 Eq. (6)，用于把基于 SDE 推导的概率流 ODE（PF-ODE）与 DDIM 统一收编为非线性矫正流特例，从而诊断其路径缺陷。
2. *直觉与变量界定*：$w_t : (0, 1) \to (0, +\infty)$ 为正权函数（默认 $w_t = 1$）；当 $X_t = t X_1 + (1-t) X_0$ 时 $\dot{X}_t = X_1 - X_0$，Eq. (6) 在 $w_t = 1$ 时精确退化为 Eq. (1)。
3. *性质分化与仿射插值族*：由 Section 3.1 Theorem 3.3，对任意可微插值 $\boldsymbol{X}$，Eq. (6) 诱导的流仍满足全时刻边缘保持 $\mathrm{Law}(Z_t) = \mathrm{Law}(X_t)$，$(Z_0, Z_1)$ 仍是合法耦合；但一旦 $\boldsymbol{X}$ 非直线，<font color="#ff0000">凸传输代价下降与重流拉直性质全部丧失</font>。特别考察仿射插值族 $X_t = \alpha_t X_1 + \beta_t X_0$（$\alpha_1 = \beta_0 = 1, \alpha_0 = \beta_1 = 0$），其时间导数 $\dot{X}_t = \dot{\alpha}_t X_1 + \dot{\beta}_t X_0$：
   - 若 $\beta_t = 1 - \alpha_t$，路径仍为直线但非匀速，等价于对标准线性插值做时间重参数化 $t \mapsto \alpha_t$；
   - 若 $\beta_t \neq 1 - \alpha_t$，则路径一般弯曲（除退化情形 $\dot{\alpha}_t X_1 = 0$、$\dot{\beta}_t X_0 = 0$ 或共线 $X_1 = a X_0$；原文此处将 $X_1 = a X_0$ 误印作 `X_1 = a X_1`）。
4. *条件与边界*：正权重 $w_t > 0$ 不改变无约束最优解 $v^{\boldsymbol{X}}$，但在有限容量神经网络训练中会影响不同时刻的误差分配。
5. *在全文中的作用*：为 Section 2.3.1 与 Section 3.5 建立扩散模型 PF-ODE 与矫正流的精确代数对应搭建统一语言。
6. *结论与边界*：说明“任意可微插值都能保持边缘”，但唯有欧氏直线插值赋予模型凸代价下降与重流拉直两大核心优势。
**Section 2.3.1 Probability Flow ODEs and DDIM（Eq. (7)–(8) 与扩散 ODE 缺陷诊断）**：
Song et al. [73] 从 VE、VP、sub-VP 三类 SDE 导出了三类确定性 PF-ODE（其中 VP ODE 对应 DDIM [70] 的连续时间极限）。作者预告 Proposition 3.11：所有 PF-ODE 变体均可等价视为 Eq. (6) 采用插值 $X_t = \alpha_t X_1 + \beta_t \xi$（$\alpha_1 = 1, \beta_1 = 0, \xi \sim \mathcal{N}(0, I)$）的特例。之所以引入 $\xi$ 而非直接写 $X_0$，是因为扩散模型中 $\alpha_0 \neq 0$、$\beta_0 \neq 1$，其真实初值 $X_0 = \alpha_0 X_1 + \beta_0 \xi$ 只能靠 $\alpha_0 X_1 \ll \beta_0 \xi$ 近似为 $\beta_0 \xi \sim \mathcal{N}(0, \beta_0^2 I)$；而在矫正流框架下完全可以直接设 $\alpha_0 = 0, \beta_0 = 1$ 并采用任意 $\pi_0$，彻底消除该近似误差。
**（sub-）VP ODE 系数 Eq. (7) 与 Eq. (8)**：
$$
\text{(sub-)VP ODE:} \qquad \alpha_t = \exp\left(-\frac{1}{4}a(1 - t)^2 - \frac{1}{2}b(1 - t)\right), \qquad \text{default values: } a = 19.9, \; b = 0.1,
$$
$$
\text{VP ODE:} \quad \beta_t = \sqrt{1 - \alpha_t^2}, \qquad \text{sub-VP ODE:} \quad \beta_t = 1 - \alpha_t^2.
$$
1. *定位与目的*：原文 Section 2.3.1 Eq. (7)–(8)，直接引用自 Song et al. [73] 匹配 DDPM/DDIM 离散噪声调度的连续时间极限，用于从路径几何与更新速度两方面剖析扩散 ODE 的先天不足。
2. *直觉与参数含义*：$a = 19.9, b = 0.1$ 源自 Ornstein–Uhlenbeck（OU）前向加噪过程线性噪声调度 $\beta_{\text{OU}}(s)$ 的积分；在 $t = 0$ 时 $\alpha_0 = \exp(-5.025) \approx 0.0066 \approx 0$，故 $\beta_0 \approx 1$，初值分布近似取 $\pi_0 = \mathcal{N}(0, I)$。
3. *与矫正流的几何对比推导*：
   - **缺陷一：路径弯曲且无法被重流拉直**。因 VP ODE 满足 $\alpha_t^2 + \beta_t^2 = 1$（圆弧关系而非直线关系 $\alpha_t + \beta_t = 1$）、sub-VP ODE 满足 $\beta_t = 1 - \alpha_t^2$，二者轨迹均显著弯曲，且即便反复重流也无法变直（见 [Fig4 精读](#fig4)）。
   - **缺陷二：时间更新速度高度不均**。指数形式的 $\alpha_t$ 导致 $t \lessapprox 0.5$ 时 $\alpha_t, \beta_t$ 变化极缓（见 [Fig6 精读](#fig6)），几乎所有有效位移集中在 $t \gtrapprox 0.5$ 的后期阶段，大步长欧拉离散时早期步数几乎白费（见 [Fig5 精读](#fig5)）。若仅把 VP ODE 的 $\alpha_t$ 改为线性 $\alpha_t = t$（保持 $\beta_t = \sqrt{1 - \alpha_t^2}$），虽可匀速推进，但因轨迹仍是弧线，$N = 1$ 时沿切线方向仍会严重过冲（见 [Fig5 精读](#fig5) 最右列）。
   - **VE ODE（无编号式）**：采用 $\alpha_t = 1$ 与 $\beta_t = \sigma_{\min}\sqrt{r^{2(1-t)} - 1}$，默认 $\sigma_{\min} = 0.01$，且 $\sigma_{\max} := r \sigma_{\min}$ 须大到匹配训练集样本间最大欧氏距离（Song & Ermon [72] Technique 1），从而 $X_0 = X_1 + \beta_0 \xi \approx \sigma_{\max} \xi \sim \mathcal{N}(0, \sigma_{\max}^2 I)$。因 $\dot{X}_t = \dot{\beta}_t \xi$ 方向恒与 $\xi$ 平行，VE ODE 的插值路径虽然是直线，但同样承受极不均匀的速度调度以及不自然的高方差先验限制（故无法直接应用于 $\pi_0 = \mathcal{N}(0, I)$ 的 Fig4、Fig5 玩具实验）。
4. *条件与边界*：上述诊断基于均匀时间网格欧拉求解与连续时间解析系数；后续如 Karras et al. [29]、Nichol & Dhariwal [54]、Zhang et al. [95] 虽改进了 $\alpha_t, \beta_t$ 或时间步排布，但仍受限于 SDE-to-ODE 的设计空间。
5. *四条方法论总结*：作者在 Section 2.3.1 结尾总结：（1）学习 ODE 可直接独立进行，无需绕道扩散/SDE；（2）ODE 路径可由任意平滑插值曲线 $X_t$ 显式指定；（3）初值分布 $\pi_0$ 可任意选取，与插值 $X_t$ 解耦；（4）默认强烈推荐标准线性插值 $X_t = t X_1 + (1-t) X_0$，仅在需要融入非欧几何或轨迹约束时考虑非线性 $X_t$（留待未来工作）。
6. *衔接下章*：至此完成方法设计与几何直觉的全部建立，下一章（Section 3）将对边缘保持、凸代价下降、$O(1/K)$ 拉直收敛、直耦合与最优传输的关系以及 PF-ODE 等价性给出严格数学证明。

## <font color="#ff0000">3.Theoretical Analysis</font>
本节对应原文 Section 3（3.1–3.5），为 Section 2 提出的全部性质提供严密数学证明，并明确每条定理的成立假设与理论边界。
**Section 3.1 The Marginal Preserving Property（Def. 3.1–3.2、Eq. (9)–(11) 与 Theorem 3.3）**：
本小节证明边缘保持对任意路径连续可微的非线性插值 $\boldsymbol{X}$ 普遍成立。
- **Definition 3.1 & Definition 3.2（可矫正性与积分方程 Eq. (9)）**：对路径连续可微随机过程 $\boldsymbol{X} = \{X_t : t \in [0, 1]\}$，在支集上定义期望速度 $v^{\boldsymbol{X}}(x, t) = \mathbb{E}[\dot{X}_t \mid X_t = x]$（$\forall x \in \mathrm{supp}(X_t)$），支集外任意赋值（如 $0$）。若 $v^{\boldsymbol{X}}$ 局部有界，且如下积分方程的解存在且唯一，则称 $\boldsymbol{X}$ **可矫正**（rectifiable），称 $\boldsymbol{Z} = \{Z_t : t \in [0, 1]\}$ 为其诱导的矫正流：
$$
Z_t = Z_0 + \int_0^t v^{\boldsymbol{X}}(Z_t, t)\mathrm{d}t, \qquad \forall t \in [0, 1], \qquad Z_0 = X_0.
$$
（注：积分方程 Eq. (9) 中原文将积分哑变量与积分上限同记为 $t$，遵循原文记号同时按标准勒贝格积分理解为在 $[0, t]$ 上对时间哑变量积分。）
- **Theorem 3.3 与 Eq. (10)–(11) 六步严谨推导**：假设 $\boldsymbol{X}$ 可矫正且 $\boldsymbol{Z}$ 为其矫正流，则对所有 $t \in [0, 1]$ 有 $\mathrm{Law}(Z_t) = \mathrm{Law}(X_t)$。
  1. *定位与目的*：Eq. (10) 与 Eq. (11) 构成 Theorem 3.3 的完整证明链，阐明为何用条件期望速度场替代非因果速度场不改变边缘密度演化。
  2. *直觉与变量界定*：$h : \mathbb{R}^d \to \mathbb{R}$ 为任意紧支集连续可微测试函数（注意此处 $h$ 与核带宽 $h$、风格特征 $h(x)$ 同形异义），$\pi_t := \mathrm{Law}(X_t)$ 为 $t$ 时刻边缘测度，$v_t^{\boldsymbol{X}} := v^{\boldsymbol{X}}(\cdot, t)$。
  3. *逐步证明*：
     - **第一步（测试函数期望演化，Eq. (10)）**：对 $\mathbb{E}[h(X_t)]$ 关于 $t$ 求导（在紧支集与局部有界条件保证的求导与期望可交换下）并应用链式法则与重期望公式：
$$
\frac{\mathrm{d}}{\mathrm{d}t}\mathbb{E}[h(X_t)] = \mathbb{E}\left[\nabla h(X_t)^\top \dot{X}_t\right] = \mathbb{E}\left[\nabla h(X_t)^\top v^{\boldsymbol{X}}(X_t, t)\right],
$$
     其中第二个等号的关键在于条件于 $X_t$ 取内层期望：$\mathbb{E}[\nabla h(X_t)^\top \dot{X}_t] = \mathbb{E}[\nabla h(X_t)^\top \mathbb{E}[\dot{X}_t \mid X_t]] = \mathbb{E}[\nabla h(X_t)^\top v^{\boldsymbol{X}}(X_t, t)]$。
     - **第二步（分布意义下的连续性方程，Eq. (11)）**：由定义，Eq. (10) 对任意紧支集 $C^1$ 测试函数 $h$ 成立，等价于边缘分布 $\pi_t$ 在广义函数（分布）意义下求解以 $v_t^{\boldsymbol{X}}$ 为漂移的连续性方程：
$$
\dot{\pi}_t + \nabla \cdot \left(v_t^{\boldsymbol{X}} \pi_t\right) = 0.
$$
     - **第三步（Eq. (10) 与 Eq. (11) 的分部积分等价验证）**：将 Eq. (11) 两端乘以紧支集测试函数 $h$ 并在 $\mathbb{R}^d$ 上积分，利用 $h$ 在无穷远为零实施分部积分 $\int h \nabla \cdot (v_t^{\boldsymbol{X}} \pi_t) = -\int \nabla h^\top (v_t^{\boldsymbol{X}} \pi_t)$：
$$
0 = \int h\left(\dot{\pi}_t + \nabla \cdot (v_t^{\boldsymbol{X}} \pi_t)\right) = \int \left(h \dot{\pi}_t - \nabla h^\top v_t^{\boldsymbol{X}} \pi_t\right) = \frac{\mathrm{d}}{\mathrm{d}t}\mathbb{E}[h(X_t)] - \mathbb{E}\left[\nabla h(X_t)^\top v^{\boldsymbol{X}}(X_t, t)\right].
$$
     - **第四步（唯一性闭合）**：因为 $Z_t$ 由完全相同的速度场 $v^{\boldsymbol{X}}$ 驱动且同初值 $Z_0 = X_0$，故 $\mathrm{Law}(Z_t)$ 满足同一个连续性方程 Eq. (11) 及同一初值 $\pi_0$。引用 Kurtz [37] Corollary 1.3（亦见 Ambrosio & Crippa [1] Theorem 4.1）：ODE $\mathrm{d}Z_t = v^{\boldsymbol{X}}(Z_t, t)\mathrm{d}t$ 解的唯一性等价于连续性方程 Eq. (11) 测度解的唯一性，由此即得 $\mathrm{Law}(Z_t) = \mathrm{Law}(X_t), \forall t \in [0, 1]$。
  4. *条件与缺口核对*：证明严格依赖 Def. 3.2 的<font color="#ff0000">可矫正性假设</font>（$v^{\boldsymbol{X}}$ 局部有界及 ODE 解存在唯一）；文中未对一般非光滑经验分布给出可矫正性的充分验证定理，实操中靠高斯平滑或光滑神经网络隐式满足。
  5. *理论作用*：确立了无论输入耦合是否独立、无论插值曲线是否直线，只要按 Eq. (6) 精确拟合速度场，矫正流就保证将 $\pi_0$ 精确输送至 $\pi_1$。
  6. *边界*：边缘分布一致并不意味着联合路径分布一致，也不意味着数值离散后无误差。
**Section 3.2 Reducing Convex Transport Costs（Def. 3.4 与 Theorem 3.5 无编号不等式）**：
本小节证明当且仅当采用欧氏空间测地线即线性插值 $X_t = t X_1 + (1-t) X_0$ 时，矫正必然对一切凸代价产生传输成本下降。
- **Definition 3.4**：若耦合 $(X_0, X_1)$ 的线性插值过程 $\boldsymbol{X} = \{t X_1 + (1-t) X_0 : t \in [0, 1]\}$ 可矫正，则称耦合 $(X_0, X_1)$ 可矫正，记 $\boldsymbol{Z} = \texttt{RectFlow}((X_0, X_1))$、$(Z_0, Z_1) = \texttt{Rectify}((X_0, X_1))$。
- **Theorem 3.5 六步推导**：设 $(X_0, X_1)$ 可矫正且 $(Z_0, Z_1) = \texttt{Rectify}((X_0, X_1))$，则对任意凸函数 $c : \mathbb{R}^d \to \mathbb{R}$ 有 $\mathbb{E}[c(Z_1 - Z_0)] \le \mathbb{E}[c(X_1 - X_0)]$。
  1. *定位与目的*：原文 Section 3.2 Theorem 3.5，将 Section 2.2 的几何三角不等式推广至任意凸函数 $c$。
  2. *直觉与变量界定*：位移 $Z_1 - Z_0$ 是沿轨迹 $[0, 1]$ 瞬时速度 $v^{\boldsymbol{X}}(Z_t, t)$ 的时间平均；每一步速度又是穿过同一点的所有原直线方向的平均。两次“先平均再算凸代价”都不大于“先算凸代价再平均”。
  3. *严谨七步链（完整还原原文证明）*：
$$
\begin{aligned}
\mathbb{E}[c(Z_1 - Z_0)] &= \mathbb{E}\left[c\left(\int_0^1 v^{\boldsymbol{X}}(Z_t, t)\mathrm{d}t\right)\right] &&\text{（由 Eq. (9) 知 } Z_1 - Z_0 = \int_0^1 v^{\boldsymbol{X}}(Z_t, t)\mathrm{d}t \text{）} \\
&\le \mathbb{E}\left[\int_0^1 c\left(v^{\boldsymbol{X}}(Z_t, t)\right)\mathrm{d}t\right] &&\text{（第一次 Jensen 不等式：} c \text{ 凸，对 } t \sim \mathrm{Uniform}([0,1]) \text{）} \\
&= \mathbb{E}\left[\int_0^1 c\left(v^{\boldsymbol{X}}(X_t, t)\right)\mathrm{d}t\right] &&\text{（由 Theorem 3.3：对所有 } t \text{ 有 } \mathrm{Law}(Z_t) = \mathrm{Law}(X_t) \text{）} \\
&= \mathbb{E}\left[\int_0^1 c\left(\mathbb{E}[X_1 - X_0 \mid X_t]\right)\mathrm{d}t\right] &&\text{（代入最优速度场定义 } v^{\boldsymbol{X}}(X_t, t) = \mathbb{E}[X_1 - X_0 \mid X_t] \text{）} \\
&\le \mathbb{E}\left[\int_0^1 \mathbb{E}\left[c(X_1 - X_0) \mid X_t\right]\mathrm{d}t\right] &&\text{（第二次 Jensen 不等式：} c \text{ 凸，对条件期望）} \\
&= \int_0^1 \mathbb{E}[c(X_1 - X_0)]\mathrm{d}t &&\text{（Fubini 定理与重期望公式 } \mathbb{E}[\mathbb{E}[c(X_1 - X_0) \mid X_t]] = \mathbb{E}[c(X_1 - X_0)] \text{）} \\
&= \mathbb{E}[c(X_1 - X_0)].
\end{aligned}
$$
  （核对原文排版注释：原文第 6 行右侧绿色注释误把 $c$ 略去写作 `E[E[(X_1-X_0)|X_t]] = E[(X_1-X_0)]`，实际应用的是对 $c(X_1 - X_0)$ 的重期望。）
  4. *非匀速直线插值的补充推导*：原文紧接指出，若 $X_t = \alpha_t X_1 + (1 - \alpha_t) X_0$ 且 $\dot{\alpha}_t \ge 0$（$\alpha_0 = 0, \alpha_1 = 1$），只要 $c$ 凸且 $m$-齐次（即 $c(ax) = |a|^m c(x), m \in (0, 1]$），不等式仍成立。可严谨补推如下：因 $\int_0^1 \dot{\alpha}_t \mathrm{d}t = 1$ 且 $\dot{\alpha}_t \ge 0$，可写 $Z_1 - Z_0 = \int_0^1 \frac{v^{\boldsymbol{X}}(Z_t, t)}{\dot{\alpha}_t} \dot{\alpha}_t \mathrm{d}t$，按概率测度 $\dot{\alpha}_t \mathrm{d}t$ 用 Jensen 不等式并代入 $v^{\boldsymbol{X}}(X_t, t) = \dot{\alpha}_t \mathbb{E}[X_1 - X_0 \mid X_t]$ 得 $\mathbb{E}[c(Z_1 - Z_0)] \le \int_0^1 \mathbb{E}[c(\mathbb{E}[X_1 - X_0 \mid X_t])] \dot{\alpha}_t \mathrm{d}t \le \mathbb{E}[c(X_1 - X_0)]$（更一般地，若按时间均匀测度 $\mathrm{d}t$ 直接用 Jensen，则需 $\int_0^1 \dot{\alpha}_t^m \mathrm{d}t \le (\int_0^1 \dot{\alpha}_t \mathrm{d}t)^m = 1$，这恰由凹函数 $u \mapsto u^m$（$m \in (0, 1]$）的 Jensen 不等式保证！这精准解释了为何原文限定 $m \in (0, 1]$）。
  5. *理论作用*：不依赖具体代价 $c$ 的设定，一次矫正即对所有凸代价同时执行非增改善，并且为下节 Theorem 3.6/3.7 的等号成立条件与二次代价精确下降量提供直接入口。
  6. *边界*：隐含可积性假设（保证 Fubini 交换积分次序及期望有限）；一旦插值曲线非直线（如 VP/sub-VP ODE），上述链条在 $\dot{X}_t \neq \dot{\alpha}_t (X_1 - X_0)$ 处断裂。
**Section 3.3 The Straightening Effect（Theorem 3.6 Eq. (12) 与 Theorem 3.7 Eq. (13)）**：
本小节刻画“直耦合”的四条等价判据，并证明递归重流以 $O(1/K)$ 速率消除轨迹弯曲与路径交叉。
- **Theorem 3.6 与相交度量 Eq. (12) 六步推导**：设 $(X_0, X_1)$ 可矫正，$X_t = t X_1 + (1-t) X_0$，$\boldsymbol{Z} = \texttt{RectFlow}((X_0, X_1))$。则 $(X_0, X_1)$ 是直耦合（$\texttt{Rectify}(\cdot)$ 的固定点）当且仅当以下四条等价命题成立：（1）存在严格凸函数 $c : \mathbb{R}^d \to \mathbb{R}$ 使 $\mathbb{E}[c(Z_1 - Z_0)] = \mathbb{E}[c(X_1 - X_0)]$；（2）$(X_0, X_1) = (Z_0, Z_1)$；（3）矫正流与线性插值过程完全重合 $\boldsymbol{X} = \boldsymbol{Z}$；（4）线性插值路径几乎处处不相交，即 **Eq. (12)**：
$$
V((X_0, X_1)) := \int_0^1 \mathbb{E}\left[\left\|X_1 - X_0 - \mathbb{E}[X_1 - X_0 \mid X_t]\right\|^2\right]\mathrm{d}t = 0.
$$
  1. *定位与目的*：原文 Section 3.3 Eq. (12)，将“单步精确模拟”“$\texttt{Rectify}$ 固定点”“严格凸代价无下降空间”与“插值直线互不相交”四个概念完全打通。
  2. *直觉与变量界定*：$V((X_0, X_1))$（证明中简记为 $V(\boldsymbol{X})$）是给定位置 $X_t$ 时方向向量 $X_1 - X_0$ 的条件方差在 $t \in [0, 1]$ 上的积分。$V = 0$ 意味着几乎必然地，经过同一点 $X_t$ 的直线只有唯一方向 $X_1 - X_0$，即不存在不同方向的路径交叉。
  3. *等价闭环证明*：
     - $3 \to 2 \to 1$：若 $\boldsymbol{X} = \boldsymbol{Z}$，则端对必相等 $(X_0, X_1) = (Z_0, Z_1)$，从而对任意严格凸 $c$（如 $c(x) = \|x\|^2$）代价相等。
     - $1 \to 4$：若对某严格凸 $c$ 满足 $\mathbb{E}[c(Z_1 - Z_0)] = \mathbb{E}[c(X_1 - X_0)]$，则 Theorem 3.5 证明链中的两次 Jensen 不等式必须同时取等。由于 $c$ 严格凸，第二次条件期望 Jensen 取等要求随机变量在其条件分布下几乎必然为常数，即对 $\boldsymbol{X}$ 与 $t \sim \mathrm{Uniform}([0, 1])$ 几乎必然有 $X_1 - X_0 = \mathbb{E}[X_1 - X_0 \mid X_t]$，故 $V(\boldsymbol{X}) = 0$。
     - $4 \to 3$：若 $V(\boldsymbol{X}) = 0$，则对任意 $s \in (0, 1]$ 有 $\int_0^s (X_1 - X_0)\mathrm{d}t = \int_0^s \mathbb{E}[X_1 - X_0 \mid X_t]\mathrm{d}t = \int_0^s v^X(X_t, t)\mathrm{d}t$，因此 $X_t = X_0 + \int_0^t (X_1 - X_0)\mathrm{d}t = X_0 + \int_0^t v^X(X_t, t)\mathrm{d}t$。因 $\boldsymbol{Z}$ 满足同一个积分方程 Eq. (9) 且初值相同，由可矫正性中的解唯一性立即得 $\boldsymbol{X} = \boldsymbol{Z}$。
  4. *条件核对*：循环闭环关键依赖 $c$ 的<font color="#ff0000">严格凸性</font>（普通凸函数如 $c(x) = \|x\|$ 在共线不严格凸方向无法仅凭等号推出唯一方向）以及可矫正性的解唯一性。
  5. *理论作用*：揭示“停止改线的充要条件就是所有路径互不相交且严格笔直”。
  6. *边界*：几乎必然意义下允许零测度集上的路径接触；非直耦合必定在严格凸代价下发生严格下降。
- **Theorem 3.7 与二次代价精确下降恒等式 Eq. (13) 六步推导**：设 $\boldsymbol{Z}^k$ 为第 $k$ 阶矫正流，$(Z_0^0, Z_1^0) = (X_0, X_1)$，假设每轮 $(Z_0^k, Z_1^k)$（$k = 0, \dots, K$）均各自可矫正，则有：
$$
\sum_{k=0}^K \left(S(\boldsymbol{Z}^{k+1}) + V((Z_0^k, Z_1^k))\right) \le \mathbb{E}\left[\|X_1 - X_0\|^2\right].
$$
因此只要 $\mathbb{E}[\|X_1 - X_0\|^2] < +\infty$，便有 $\min_{k \le K}\left(S(\boldsymbol{Z}^{k+1}) + V((Z_0^k, Z_1^k))\right) = O(1/K)$。其核心依赖单步二次代价精确下降恒等式（原文 Eq. (13)）：
$$
\mathbb{E}\left[\|X_1 - X_0\|^2\right] - \mathbb{E}\left[\|Z_1 - Z_0\|^2\right] = S(\boldsymbol{Z}) + V((X_0, X_1)).
$$
  1. *定位与原文笔误核对*：位于 Section 3.3 Theorem 3.7 及其证明 Eq. (13)。<font color="#ff0000">精确核对原文排版</font>：原文 Eq. (13) 印作 $\mathbb{E}[\|X_1 - X_0\|] - \mathbb{E}[\|Z_1 - Z_0\|] = S(\boldsymbol{Z}) + V((X_0, X_1))$，遗漏了左侧两个范数的平方 `^2`；而前一句明确声明取 $c(x) = \|x\|^2$，后一行施加到第 $k$ 步也准确写作 $\mathbb{E}[\|Z_1^k - Z_0^k\|^2] - \mathbb{E}[\|Z_1^{k+1} - Z_0^{k+1}\|^2] = S(\boldsymbol{Z}^{k+1}) + V((Z_0^k, Z_1^k))$，确凿证实 Eq. (13) 漏印平方。同时注意正文推论句将下标简写为 $\min_{k \le K}(S(\boldsymbol{Z}^k) + V((Z_0^k, Z_1^k)))$，与求和项 $S(\boldsymbol{Z}^{k+1}) + V((Z_0^k, Z_1^k))$ 存在 $k \mapsto k+1$ 的轻微指标偏移，但不影响 $O(1/K)$ 阶结论。
  2. *直觉与变量界定*：单步二次传输代价的减少量，恰好一丝不差地分解为两项非负能量之和：输入插值的相交方差 $V((X_0, X_1))$ 与输出矫正流的弯曲度 $S(\boldsymbol{Z})$！
  3. *严谨补推（两次二次 Jensen 缺口精确计算）*：原文省略了 Eq. (13) 的展开步骤，按希尔伯特空间方差恒等式 $\mathbb{E}[\|U\|^2] - \|\mathbb{E}[U]\|^2 = \mathbb{E}[\|U - \mathbb{E}[U]\|^2]$ 可一步步严谨补全：
     - 第一次 Jensen 缺口（时间均值 $Z_1 - Z_0 = \int_0^1 \dot{Z}_t \mathrm{d}t$）：对每条轨迹关于 $t \sim \mathrm{Uniform}([0, 1])$ 展开平方差并取期望，因 $\int_0^1 (\dot{Z}_t - (Z_1 - Z_0))\mathrm{d}t = 0$，交叉项消失：
$$
\int_0^1 \mathbb{E}\left[\|\dot{Z}_t\|^2\right]\mathrm{d}t - \mathbb{E}\left[\|Z_1 - Z_0\|^2\right] = \int_0^1 \mathbb{E}\left[\|(Z_1 - Z_0) - \dot{Z}_t\|^2\right]\mathrm{d}t = S(\boldsymbol{Z}).
$$
     - 边缘等价替换：由 Theorem 3.3 知 $\mathrm{Law}(Z_t) = \mathrm{Law}(X_t)$ 且 $\dot{Z}_t = v^X(Z_t, t)$，故 $\int_0^1 \mathbb{E}[\|\dot{Z}_t\|^2]\mathrm{d}t = \int_0^1 \mathbb{E}[\|v^X(X_t, t)\|^2]\mathrm{d}t = \int_0^1 \mathbb{E}[\|\mathbb{E}[X_1 - X_0 \mid X_t]\|^2]\mathrm{d}t$。
     - 第二次 Jensen 缺口（条件期望正交分解）：由毕达哥拉斯正交性，
$$
\mathbb{E}\left[\|X_1 - X_0\|^2\right] - \int_0^1 \mathbb{E}\left[\|\mathbb{E}[X_1 - X_0 \mid X_t]\|^2\right]\mathrm{d}t = \int_0^1 \mathbb{E}\left[\|X_1 - X_0 - \mathbb{E}[X_1 - X_0 \mid X_t]\|^2\right]\mathrm{d}t = V((X_0, X_1)).
$$
     - 两式相加即精确消去中间项 $\int_0^1 \mathbb{E}[\|\dot{Z}_t\|^2]\mathrm{d}t$，严格证得 $\mathbb{E}[\|X_1 - X_0\|^2] - \mathbb{E}[\|Z_1 - Z_0\|^2] = S(\boldsymbol{Z}) + V((X_0, X_1))$！
     - 裂项求和：令 $k = 0, \dots, K$ 累加，因末项 $\mathbb{E}[\|Z_1^{K+1} - Z_0^{K+1}\|^2] \ge 0$，故 $\sum_{k=0}^K (S(\boldsymbol{Z}^{k+1}) + V((Z_0^k, Z_1^k))) = \mathbb{E}[\|X_1 - X_0\|^2] - \mathbb{E}[\|Z_1^{K+1} - Z_0^{K+1}\|^2] \le \mathbb{E}[\|X_1 - X_0\|^2]$。取 $(K+1)$ 项最小即得 $\min_{0 \le k \le K}(S(\boldsymbol{Z}^{k+1}) + V((Z_0^k, Z_1^k))) \le \frac{\mathbb{E}[\|X_1 - X_0\|^2]}{K+1} = O(1/K)$。
  4. *条件与边界*：要求所有中间耦合 $(Z_0^k, Z_1^k)$ 均可矫正且初值二阶矩有限；注意定理保证的是前 $K$ 步的<font color="#ff0000">最小值</font>按 $O(1/K)$ 衰减，并未声称 $S(\boldsymbol{Z}^k)$ 关于 $k$ 严格单调递减（尽管实验中通常单调下降）。
  5. *算法指导意义*：为 Reflow 的有效性提供非渐近收敛率保障，说明仅需极少步数即可显著降低弯曲度。
  6. *边界*：这是理想无估计误差情形下的理论保证；实际神经近似下 $K$ 过大反而引入跨轮偏差累积。
**Section 3.4 Straight vs. Optimal Couplings（Theorem 3.8、Lemma 3.9、Theorem 3.10）**：
本小节厘清直耦合与最优传输 $c$-最优耦合的精确包含关系，从最优性充分必要条件与维数差异两方面界定矫正流的理论定位。
- **Theorem 3.8（严格凸代价最优蕴含直耦合）**：若可矫正耦合 $(X_0, X_1)$ 对某严格凸代价 $c$ 达到最小 $\mathbb{E}[c(X_1 - X_0)]$，则其必为直耦合。*证明*：令 $(Z_0, Z_1) = \texttt{Rectify}((X_0, X_1))$，一方面由 Theorem 3.5 有 $\mathbb{E}[c(Z_1 - Z_0)] \le \mathbb{E}[c(X_1 - X_0)]$，另一方面因 $(X_0, X_1)$ 已在所有同边缘耦合中达最小，故必取等号 $\mathbb{E}[c(Z_1 - Z_0)] = \mathbb{E}[c(X_1 - X_0)]$，直接触发 Theorem 3.6 条件 1，得证。
- **一维情形（一维实数线上重合）：Lemma 3.9 与 Theorem 3.10**：
  - *背景引用*：在 $\mathbb{R}$ 上，任意 $\pi_0, \pi_1$ 存在唯一单调耦合 $(X_0^*, X_1^*)$（对支集中任意 $(x_0, x_1)$ 与 $(x'_0, x'_1)$，若 $x_0 < x'_0$ 则 $x_1 \le x'_1$），当 $\pi_0$ 关于勒贝格测度绝对连续时它是确定性的 $X_1^* = T(X_0^*)$，且同时对一切非负凸代价 $c$ 最优（Santambrogio [65] Lemma 2.8 & Theorem 2.9）。
  - **Lemma 3.9 推导**：$\mathbb{R}$ 上的耦合是直的当且仅当它既是确定性的又是单调的。*必要性*：直耦合等于其矫正耦合 $(Z_0, Z_1)$，由 ODE 诱导故确定性；若非单调，存在 $z_0 < z'_0$ 且 $z_1 > z'_1$，由中值定理（连续线性路径相交）必存在 $t_0 \in (0, 1)$ 使 $z_{t_0} = z'_{t_0}$，由 ODE 解唯一性得 $t \ge t_0$ 时 $z_t = z'_t$（原文此处误印作 $z_t = z_t$），与 $z_1 > z'_1$ 矛盾。*充分性*：若确定且单调，则对支集中任意 $x_0 \neq x'_0$ 及任意 $t_0 \in [0, 1)$，因 $(1-t_0)(x_0 - x'_0)$ 与 $t_0(x_1 - x'_1)$ 同号且前者非零，故 $x_{t_0} \neq x'_{t_0}$，插值路径永不相交，从而 $X_1 - X_0 = \mathbb{E}[X_1 - X_0 \mid X_t] = v^X(X_t, t)$ 对 $t \in (0, 1)$ 成立，且 $X_t$ 是该 ODE 的唯一解，由 Theorem 3.6 条件 3 得直耦合。
  - **Theorem 3.10**：由 Lemma 3.9 结合 [65] 的唯一性与联合最优性立得：$\mathbb{R}$ 上对任意 $\pi_0, \pi_1$，直耦合要么不存在（例如 $\pi_0$ 含原子而无法由确定性映射分裂输送至连续 $\pi_1$），要么唯一且必为确定性单调耦合，对所有存在有限最小值的非负凸代价 $c$ 同时最优（核对原文笔误：Theorem 3.10 陈述句中将一维代价函数域误印作 $c : \mathbb{R}^d \to [0, +\infty)$，实应为 $c : \mathbb{R} \to [0, +\infty)$）。
- **多维情形（二维及以上分离）**：高维（$d \ge 2$）下不同凸代价 $c$ 一般无共同最优耦合，而 $\texttt{Rectify}(\cdot)$ 独立于具体 $c$，故直耦合只是 $c$-最优的<font color="#ff0000">必要非充分条件</font>。作者借此指出：Khrulkov & Oseledets [30] 曾猜想 VP ODE/DDIM 诱导二次最优传输，该猜想已被 [39, 78] 证伪；本文进一步说明连直耦合本身都不保证二次最优，更不用说路径弯曲的 VP ODE。若确实需要寻找二次代价 $c(\cdot) = \|\cdot\|^2$ 的最优耦合，作者预告其同期独立论文 [42] 的结果：在求解 Eq. (1) 时将速度场限制为梯度场 $v(x, t) = \nabla f(x, t)$，即可消除导致次优传输代价的速度场旋转分量（curl component），使 $\texttt{Rectify}(\cdot)$ 固定点收敛到二次最优传输耦合。
**Section 3.5 Denoising Diffusion Models and Probability Flow ODEs（Eq. (14)–(18) 与 Proposition 3.11）**：
本小节严格证明 Song et al. [73] 的 VE/VP/sub-VP PF-ODE 及 DDIM 均为非线性矫正流 Eq. (6) 在 $X_t = \alpha_t X_1 + \beta_t \xi$ 下的精确特例。
- **生成 SDE 与训练目标 Eq. (14)–(16)**：去噪扩散模型用标准布朗运动 $W_t$ 驱动生成 SDE（**Eq. (14)**）：
$$
\mathrm{d}U_t = b(U_t, t)\mathrm{d}t + \sigma_t \mathrm{d}W_t, \qquad U_0 \sim \pi_0,
$$
其通过将前向加噪（多为 OU 过程）时间反演得到。VE/VP/sub-VP SDE 的训练目标统一写作 **Eq. (15)**：
$$
\min_{v} \int_0^1 \mathbb{E}\left[w_t \left\|v(V_t, t) - Y_t\right\|_2^2\right]\mathrm{d}t, \qquad V_t = \alpha_t X_1 + \beta_t \xi_t, \qquad Y_t = -\eta_t V_t - \frac{\sigma_t^2}{\beta_t}\xi_t,
$$
（核对原文细节：正文说明 Eq. (15) 用于训练漂移网络 $b$，式中将优化变量记作 $v$；$\xi_t \sim \mathcal{N}(0, I)$ 为高斯噪声过程。）其中系数 $\alpha_t, \beta_t$ 由算法超参序列 $\eta_t, \sigma_t$ 按 **Eq. (16)** 确定：
$$
\alpha_t = \exp\left(\int_t^1 \eta_s \mathrm{d}s\right), \qquad \beta_t^2 = \int_t^1 \exp\left(2\int_t^s \eta_r \mathrm{d}r\right)\sigma_s^2 \mathrm{d}s.
$$
  - *Eq. (16) 推导验证*：令时间反转过程 $\tilde{V}_t = V_{1-t} = \alpha_{1-t} X_1 + \beta_{1-t} \xi_t$ 满足前向线性 OU 过程 $\mathrm{d}\tilde{V}_t = \eta_{1-t}\tilde{V}_t \mathrm{d}t + \sigma_{1-t}\mathrm{d}W_t$（初值 $\tilde{V}_0 = X_1$）。由常系数/变系数线性 SDE 积分因子法，其精确解的均值系数为 $\exp(\int_0^t \eta_{1-u}\mathrm{d}u) = \exp(\int_{1-t}^1 \eta_s \mathrm{d}s) = \alpha_{1-t}$，方差为 $\int_0^t \exp(2\int_u^t \eta_{1-r}\mathrm{d}r)\sigma_{1-u}^2 \mathrm{d}u = \int_{1-t}^1 \exp(2\int_{1-t}^s \eta_r \mathrm{d}r)\sigma_s^2 \mathrm{d}s = \beta_{1-t}^2$，将 $1-t$ 换回 $t$ 即精确得 Eq. (16)。特例核对：（1）VE SDE/SMLD 取 $\eta_t = 0 \implies \alpha_t = 1$；（2）(sub-)VP SDE 取 $\eta_s$ 为 $s$ 的线性函数，积分得指数型 $\alpha_t$ 即 Eq. (7)；（3）VP SDE/DDPM 取 $\eta_t = -\frac{1}{2}\sigma_t^2$，此时 $\beta_t^2 = \int_t^1 \exp(-\int_t^s \sigma_r^2 \mathrm{d}r)\sigma_s^2 \mathrm{d}s = 1 - \exp(-\int_t^1 \sigma_r^2 \mathrm{d}r) = 1 - \alpha_t^2$，精确还原 Eq. (8)。DDPM 进一步参数化 $b(x, t) = -\eta_t x - \frac{\sigma_t^2}{\beta_t}\epsilon(x, t)$，使网络 $\epsilon$ 直接预测噪声 $\xi_t$。注意理论精确边缘匹配 $\mathrm{Law}(U_1) = \pi_1$ 严格要求初值取 $U_0 = \alpha_0 X_1 + \beta_0 \xi_0$，实际以 $\alpha_0 X_1 \ll \beta_0 \xi_0$ 近似为 $\beta_0 \xi_0$（原文该句漏印下标 0 写作 $\beta \xi_0$）。
- **等效 PF-ODE Eq. (17)、等价回归目标 Eq. (18) 与 Proposition 3.11 六步严谨推导**：由 Fokker–Planck 方程性质，SDE Eq. (14) 可转为同边缘分布的确定性 PF-ODE **Eq. (17)**：
$$
\mathrm{d}Z_t = \tilde{b}(Z_t, t)\mathrm{d}t, \qquad \text{with} \qquad \tilde{b}(z, t) = \frac{1}{2}\left(b(z, t) - \eta_t z\right), \qquad \text{starting from } Z_0 = U_0 = \alpha_0 X_1 + \beta_0 \xi_0.
$$
  因为 $b$ 最小化 Eq. (15) 且目标 $Y_t = -\eta_t V_t - \frac{\sigma_t^2}{\beta_t}\xi_t$，将 $b(V_t, t) \approx Y_t$ 代入 $\tilde{b} = \frac{1}{2}(b - \eta_t V_t)$，立刻得到等效的 PF-ODE 回归目标 **Eq. (18)**：
$$
\min_{v} \int_0^1 \mathbb{E}\left[w_t \left\|v(V_t, t) - \tilde{Y}_t\right\|_2^2\right]\mathrm{d}t, \qquad V_t = \alpha_t X_1 + \beta_t \xi_t, \qquad \tilde{Y}_t = -\eta_t V_t - \frac{\sigma_t^2}{2\beta_t}\xi_t.
$$
  （注：原文称 Eq. (18) 与 Eq. (14) 仅差 $Y_t$ 第二项系数 $1/2$，实际对照对象为 Eq. (15)。）
  **Proposition 3.11（Eq. (16) 成立时 Eq. (18) 等价于非线性矫正流目标 Eq. (6)）**：即取插值 $X_t = \alpha_t X_1 + \beta_t \xi$ 时，PF-ODE 回归目标 Eq. (18) 与非线性矫正流 Eq. (6) 完全等价。
  1. *定位与目的*：原文 Section 3.5 核心命题，彻底打通扩散模型 PF-ODE 与非线性矫正流之间的数学桥梁。
  2. *关键预处理*：由于 Eq. (18) 只涉及每个固定时刻 $t$ 的单点边缘期望，$\xi_t$ 在不同时刻之间的时间相关性不影响目标函数值，故可无损取 $\xi_t \equiv \xi \sim \mathcal{N}(0, I)$，此时 $V_t = X_t = \alpha_t X_1 + \beta_t \xi$。只需证明 $\tilde{Y}_t = \dot{X}_t$。
  3. *先从 Eq. (16) 严谨推导系数导数关系*：
     - 对 $\alpha_t = \exp(\int_t^1 \eta_s \mathrm{d}s)$ 关于 $t$ 求导（变下限积分求导带负号）：$\dot{\alpha}_t = -\eta_t \alpha_t \implies \eta_t = -\frac{\dot{\alpha}_t}{\alpha_t}$。
     - 对 $\beta_t^2 = \int_t^1 \exp(2\int_t^s \eta_r \mathrm{d}r)\sigma_s^2 \mathrm{d}s$ 关于 $t$ 应用莱布尼茨积分求导法则（同时对下限 $t$ 与被积函数内的下限 $t$ 求导）：
$$
2\beta_t \dot{\beta}_t = -\exp(0)\sigma_t^2 + \int_t^1 (-2\eta_t)\exp\left(2\int_t^s \eta_r \mathrm{d}r\right)\sigma_s^2 \mathrm{d}s = -\sigma_t^2 - 2\eta_t \beta_t^2.
$$
     移项并代入 $\eta_t = -\frac{\dot{\alpha}_t}{\alpha_t}$ 即得：
$$
\sigma_t^2 = -2\beta_t \dot{\beta}_t - 2\eta_t \beta_t^2 = 2\beta_t^2\left(-\eta_t - \frac{\dot{\beta}_t}{\beta_t}\right) = 2\beta_t^2\left(\frac{\dot{\alpha}_t}{\alpha_t} - \frac{\dot{\beta}_t}{\beta_t}\right).
$$
  4. *代回目标速度完成验证并核对原文排版笔误*：利用 $X_t = \alpha_t X_1 + \beta_t \xi$ 故 $\alpha_t X_1 - X_t = -\beta_t \xi$，严谨推导链为：
$$
\begin{aligned}
\tilde{Y}_t &= -\eta_t X_t + \frac{\sigma_t^2}{2\beta_t^2}(\alpha_t X_1 - X_t) \\
&= -\eta_t(\alpha_t X_1 + \beta_t \xi) - \frac{\sigma_t^2}{2\beta_t}\xi \\
&= -\eta_t \alpha_t X_1 + \left(-\eta_t \beta_t - \frac{\sigma_t^2}{2\beta_t}\right)\xi \\
&= \dot{\alpha}_t X_1 + \dot{\beta}_t \xi = \dot{X}_t,
\end{aligned}
$$
  因为 $-\eta_t \alpha_t = \dot{\alpha}_t$，且 $-\eta_t \beta_t - \frac{\sigma_t^2}{2\beta_t} = \frac{\dot{\alpha}_t}{\alpha_t}\beta_t - \beta_t\left(\frac{\dot{\alpha}_t}{\alpha_t} - \frac{\dot{\beta}_t}{\beta_t}\right) = \dot{\beta}_t$。
  <font color="#ff0000">原文排版笔误核查</font>：原文 Proposition 3.11 证明的第 1 行、条件式 $(*)$ 与最终结果均完全正确，但在第 2–3 行出现两处印刷笔误——将 $-\eta_t$ 误印作 $-\dot{\eta}_t$（及 $-\dot{\eta}$），并将由 $(\alpha_t X_1 - X_t) = -\beta_t \xi$ 化简得到的负号项 $-\frac{\sigma_t^2}{2\beta_t}\xi$ 误印作正号项 $+\frac{\sigma_t^2}{2\beta_t}\xi$。上述严谨重推证实最终定理完全成立且与 Eq. (16)/(18) 严格自洽。
  5. *理论意义*：彻底揭开 PF-ODE 与 DDIM 的随机微积分神秘面纱——它们本质上只是用了特定非线性曲线 $X_t = \alpha_t X_1 + \beta_t \xi$ 的最小二乘速度拟合，但受限于 SDE 推导的历史包袱而失去了直线路径、匀速调度与任意初值分布 $\pi_0$ 三大自由度。
  6. *适用边界*：该等价严格成立要求 Eq. (14) 与 Eq. (17) 均采用精确初值 $Z_0 = U_0 = \alpha_0 X_1 + \beta_0 \xi_0$；实际采样用 $\mathcal{N}(0, \beta_0^2 I)$ 替代 $U_0$ 会引入截断初值近似误差，而标准线性矫正流从构造上即精确满足 $\alpha_0 = 0, \beta_0 = 1$，无此误差。

## 4.Related Works and Discussion
本节对应原文 Section 4（Related Works and Discussion），系统梳理 Rectified Flow 在五大文献脉络中的学术坐标，并对 First Time 第 3 节已摘要的核心讨论做深化回指与补充。
- **单步生成模型路线（Learning one-step models）**：经典单步生成涵盖 GAN [19, 4, 43]、VAE [32] 与离散时间标准化流 [62, 13, 14]。GAN 图像质量最高但面临极小极大训练不稳定与模式坍塌；VAE 与标准化流基于 MLE，分别受限于条件高斯变分近似与昂贵的可逆网络及雅可比计算。本文的“Reflow + Distillation”路线提供了一条全新的单步生成训练范式，同时绕开了对抗博弈与似然难算问题。
- **神经 ODE 训练路线（Learning ODEs: MLE and PF-ODEs）与 Eq. (19) 六步分析**：神经 ODE 主要有最大似然法（Chen et al. [6]）与 PF-ODE/DDIM 两类训练路线。其中 MLE 方法（**Eq. (19)**）通过最大化 ODE 终端输出分布 $\rho^{v, \pi_0}$ 在数据分布 $\pi_1$ 下的似然（原文写为散度优化）来训练漂移 $v$：
$$
\max_{v} \mathbb{D}(\pi_1;\; \rho^{v, \pi_0}).
$$
  1. *定位与目的*：原文 Section 4 Eq. (19)，用于对比连续标准化流（CNF）的 MLE 训练与 Rectified Flow 的显式插值回归训练。
  2. *变量界定与原文符号核查*：$\rho^{v, \pi_0}$ 表示从 $Z_0 \sim \pi_0$ 按 $\mathrm{d}Z_t = v(Z_t, t)\mathrm{d}t$ 演化至 $t = 1$ 的终端密度（要求 $\pi_0$ 密度已知可算），$\mathbb{D}(\cdot; \cdot)$ 在原文中定义为 KL 散度或其他差异度量。<font color="#ff0000">原文笔误提示</font>：若 $\mathbb{D}$ 表示 KL 散度等非负差异度量，匹配分布应为最小化 $\min_v \mathbb{D}(\pi_1; \rho^{v, \pi_0})$（或最大化对数似然），原文写作 $\max_v$ 属符号方向笔误。
  3. *MLE 路线的三大缺陷*：尽管瞬时变量替换公式使 CNF 摆脱了可逆架构限制，但（a）每步训练都须数值模拟整条 ODE，极度昂贵；（b）梯度反向传播穿越时间（BPTT）易引发梯度消失或爆炸；（c）目标仅约束终点分布 $Z_1 \sim \pi_1$，在理论上是<font color="#ff0000">欠定</font>（under-specified）的——存在无穷多条不同路径的 ODE 满足同一终点分布，因此常需额外引入传输代价正则化 [54, 55]，且最终学到的路径隐式取决于优化器初值与超参。
  4. *与 Rectified Flow 的本质差异*：PF-ODE/DDIM 避开了训练期模拟与 BPTT，但因作为 SDE 副产物而形式受限；Rectified Flow 揭示了更本质的原理——神经 ODE 作为生成模型高度过参数化（当 $v$ 为万能逼近器且 $\pi_0$ 绝对连续时，任意固定插值 $X_t$ 都能逼近任意目标分布），因此无需让 MLE 盲目摸索路径，直接预先指定最简单的欧氏测地线“道路” $X_t$ 即可一举消除欠定性与模拟开销。
  5. *对本篇方法的定位作用*：精准说明 Rectified Flow 同时克服了 CNF-MLE 的训练慢/欠定与 PF-ODE 的曲线/非匀速两难。
  6. *边界*：万能逼近论证针对精确解与绝对连续 $\pi_0$；当 $\pi_0$ 为离散经验图像集（无密度）时，仍需平滑或正则化。
- **去噪扩散 SDE 相关工作（Learning SDEs with denoising diffusion）**：尽管本文聚焦 ODE，扩散 SDE [71–74, 23] 在图像质量与多样性上超越 GAN [12]，已扩展至大规模文生图 [53, 61, 64]、视频 [24, 92, 21]、音乐 [51]、音频 [33, 40, 60]、文本 [41, 88] 与图像编辑 [97, 50]。作者将加速与扩展扩散模型的文献梳理为五个子方向并明确与本文的关系：
  - *改进训练与推理*：修改 DDPM 调度 [54]、系统梳理设计空间 [29]、指数积分采样器 [94]、定制高阶 PF-ODE 求解器 DPM-Solver [46]、解析最优逆方差 Analytic-DPM [5]（这些高阶求解器与调度技巧与 Rectified Flow 互补）。
  - *与其他生成模型结合*：DDPM Distillation [47] 蒸馏轨迹至条件 GAN，TDPM [99] 与早停扩散 [48, 18] 用 GAN 作为截断起点 $\pi_0$，潜空间扩散 [68, 89, 81] 结合 VAE；作者指出这些加速策略同样有望与 Rectified Flow 组合。
  - *无配对图像到图像翻译*：SDEdit [50] 先加噪再经预训练 SDE 去噪，ILVR [8] 引入参考图引导，DDIB [75] 串接两条 PF-ODE（源域 $\to$ 潜变量 $\to$ 目标域），EGSDE [97] 用预训练能量函数引导 SDE；相比之下，Rectified Flow 直接令 $\pi_0$ 为源域图像分布，用完全相同的单一 ODE 算法一步打通域迁移。
  - *扩散桥（Diffusion bridges）*：Peluchetti [57] 与作者团队前期工作 [44, 90] 通过 Doob $h$-变换等构造终点钉扎于数据点的扩散桥，极大拓宽了扩散设计空间，但在随机噪声与随机微积分包裹下难以看清何种桥过程最优；本文去掉扩散噪声，直接揭示“直线路径最优”，作者预期该直觉可反哺 SDE 扩散桥设计。
  - *薛定谔桥（Schrödinger bridges, SB）*：[87, 11, 7, 82] 以 SB 替代扩散建模，理论优美但求解计算开销极大。
- **核心讨论回指与深化（Re-thinking the role of diffusion noise & Optimal vs. straight transport）**：此两段已作为替代结论在 First Time 第 3 节完整精读，此处补充其在全篇论证链中的承上启下作用——基于 Section 3.5 的 Eq. (15) 与 Eq. (18) 仅差线性重参数化的证明，作者进一步指出在扩散模型设定下训练 ODE 并不会比训练同边缘 SDE 更难；而在最优传输对比方面，作者将本文与高维连续神经 OT 求解器文献 [67, 34, 35, 49, 63, 10] 显式区分，强调 Rectified Flow 主动放弃对单一 $c$ 的精确最优性，换取无需极小极大/凸势网络、可扩展至高分辨率图像且支撑单步欧拉采样的“直耦合”方案。下面进入 Section 5，全面核验上述理论与设计在低维玩具、图像生成、图像翻译与域自适应上的实证表现。

## 5.Experiments
本节对应原文 Section 5（5.1 Toy Examples、5.2 Unconditioned Image Generation、5.3 Image-to-Image Translation 与 5.4 Domain Adaptation），从低维可控玩具验证、无条件图像生成（CIFAR-10 与四组 $256 \times 256$ 高清集）、无配对图像到图像翻译（$512 \times 512$）与潜空间域自适应四个层次，全面检验单次矫正、迭代重流（Reflow）与最终蒸馏（Distillation）的实证表现与误差边界。
**统一实验流程与求解器设置（Section 5 开篇）**：全部实验均按 [Algorithm1 精读](#algorithm1) 执行：先从独立耦合 $(X_0, X_1) \sim \pi_0 \times \pi_1$ 最小化 Eq. (1) 得 1-rectified flow $\boldsymbol{Z}^1$；再模拟 $\boldsymbol{Z}^1$ 生成端对 $(Z_0^1, Z_1^1)$ 并以相同目标训练得 2-rectified flow $\boldsymbol{Z}^2$，重复 $k$ 轮得 $k$-rectified flow $\boldsymbol{Z}^k$；最终可选地在 $(Z_0^k, Z_1^k)$ 样本对上蒸馏单步模型 $z_1 = z_0 + v(z_0, 0)$。ODE 数值积分提供两类求解器：一是默认均匀步长 $1/N$ 的朴素欧拉法（用于固定步数 $N$ 评估与少步/单步生成）；二是 SciPy [86] 自适应步长五阶（四阶误差控制）Runge–Kutta 求解器 `RK45`，其相对与绝对误差容限严格沿用 Song et al. [73]，用于评估“完全求解 ODE”的上限质量及自适应函数评估次数 NFE。
**Section 5 & 5.1 无编号公式（均匀欧拉离散、kNN 核估计器与相对** $L_2$ **传输成本）六步详解**：
$$
\hat{Z}_{t+1/N} = \hat{Z}_t + \frac{1}{N} v(\hat{Z}_t, t), \qquad t \in \{0, \ldots, N\}/N,
$$
$$
v^{X,h}(z, t) \approx \sum_{i \in \mathrm{knn}(z, m)} \frac{x_1^{(i)} - z}{1 - t} \omega_h(x_t^{(i)}, z) \Bigg/ \sum_{i \in \mathrm{knn}(z, m)} \omega_h(x_t^{(i)}, z), \qquad x_t^{(i)} = t x_1^{(i)} + (1 - t) x_0^{(i)},
$$
$$
\frac{1}{n} \sum_{i=1}^n \left\|z_1^{(i)} - z_0^{(i)}\right\|^2 - \left\|z_1^{(i^*)} - z_0^{(i)}\right\|^2.
$$
1. *定位与目的*：分别位于 Section 5 开篇（欧拉步进）与 Section 5.1（kNN 局部核速度估计、Fig3(d) 的相对 $L_2$ 传输成本指标），用于实现零训练噪声的二维理论验证并定量刻画传输成本与最优传输的差距。
2. *直觉与变量界定*：第一式中 $\hat{Z}_t \in \mathbb{R}^d$ 为欧拉离散轨迹，$N \in \mathbb{N}_+$ 为离散步数（等于 NFE）；核对索引边界：按标准 $N$ 步从 $t=0$ 积分至 $t=1$，实际时间节点为 $t \in \{0, 1, \dots, N-1\}/N$（执行 $N$ 次更新到达 $\hat{Z}_1$），原文写作 $t \in \{0, \ldots, N\}/N$ 为端点下标略写。第二式中 $\{x_0^{(i)}, x_1^{(i)}\}_i$ 为从 $(X_0, X_1)$ 抽取的经验样本对，$\mathrm{knn}(z, m)$ 表示在 $\{x_t^{(i)}\}_i$ 中距查询点 $z$ 最近的前 $m$ 个邻居（默认 $m=100, h=1$），$\omega_h$ 为 Eq. (5) 的核权。第三式中 $\{z_0^{(i)}, z_1^{(i)}\}_{i=1}^n$ 为模拟流生成的 $n$ 对样本，$z_1^{(i^*)}$ 为在点集 $\{z_0^{(i)}\}$ 与 $\{z_1^{(i)}\}$ 之间求解离散 $L_2$ 最优传输指派问题所得的最优配对目标。
3. *构造依据与等价简化*：kNN 核估计器源于将 Eq. (5) 的全样本期望截断至局部 $m$ 近邻并重新归一化分母（因高斯 RBF 核 $\kappa_h(x_t^{(i)}, z)$ 随距离平方指数衰减，远点权重可忽略，截断后单步复杂度降至近邻搜索开销）；注意原 Eq. (5) 中 $\omega_h$ 本身自带常数分母 $\mathbb{E}[\kappa_h]$，在分子分母同除以 $\sum_{i \in \mathrm{knn}} \omega_h$ 时该全局常数精确约去，等价于直接用 $\kappa_h(x_t^{(i)}, z)$ 做局部 softmax 归一化。相对 $L_2$ 传输成本以离散精确最优分配成本 $\frac{1}{n}\sum_i \|z_1^{(i^*)} - z_0^{(i)}\|^2$ 为下界归零基准，故非负且取零当且仅当经验样本耦合达到离散 $L_2$ 最优。
4. *条件与高维失效边界*：原文明确警示<font color="#ff0000">相对传输成本指标仅在低维空间有效</font>——在高维空间中，即便速度场 $v^X$ 取一个完全随机的神经网络，经验点云间的上述相对 $L_2$ 成本也几乎恒趋近于零！作者指出，正是这一高维测度集中假象误导 Khrulkov & Oseledets [30] 提出了“DDIM 诱导 $L_2$ 最优传输”的错误猜想。
5. *实验验证角色（Section 5.1 Toy Examples）*：利用该 kNN 核估计器（默认 $N=100$ 步欧拉模拟），作者验证了 [Fig2 精读](#fig2)、[Fig3 精读](#fig3)、[Fig4 精读](#fig4) 与 [Fig5 精读](#fig5) 的全部核心性质，并在 [Fig7 精读](#fig7) 中对比了 2 隐藏层（每层 64 神经元）全连接神经网络（SGD/Adam 训练，L2 正则系数 0 与 0.01）与核估计器（$h = 0.01$ 与 $h = 1$）：核估计器对带宽 $h$ 和近邻数 $m$ 均不敏感，而神经网络因平滑函数逼近难以完美拟合分段线性真解，增大权重 L2 正则以增强网络平滑性可在矫正之外进一步助推路径变直。
6. *结论与边界*：低维玩具实验无训练误差地证实了线性矫正流拉直收敛、VP/sub-VP ODE 弯曲且非匀速以及网络平滑正则的辅助拉直作用，但 kNN 估计器无法扩展到高维图像，因此下节转入深度 U-Net 实证。
**Section 5.2 Unconditioned Image Generation（无条件图像生成：CIFAR-10 与** $256 \times 256$ **高清生成及编辑）**：
- **任务、架构与评测协议**：令 $\pi_0 = \mathcal{N}(0, I)$、$\pi_1$ 为目标图像分布，在 Song et al. [73] 开源代码基础上使用相同的 **DDPM++ U-Net** 架构参数化 $v^X$（确保与同架构 VP ODE、sub-VP ODE、VP SDE、sub-VP SDE 公平对照，详见 [Table1 精读](#table1) (a) 与 [Fig8 精读](#fig8)；不同架构的文献基线单列于 [Table1 精读](#table1) (b) 供参考）。生成质量由 FID（$\downarrow$）与 IS（$\uparrow$）度量，生成多样性由改进版 Recall（$\uparrow$）[38] 度量。
- **核心定量结果（CIFAR-10）**：
  - *完全求解 ODE（RK45 自适应步长）*：1-Rectified Flow 取得所有 ODE 模型中最低 FID（**2.58**）、最高 IS（**9.60**）与最高 Recall（**0.57**），仅需 127 NFE，少于 VP ODE（140 NFE，FID 3.93，Recall 0.51）、sub-VP ODE（146 NFE，FID 3.16，Recall 0.55）与 VE ODE（176 NFE，FID 5.38，Recall 0.56），质量与多样性全面追平需 2000 步欧拉求解的 VP SDE（FID 2.55，Recall 0.58）与 sub-VP SDE（FID 2.61，Recall 0.58）。
  - *少步与单步生成（欧拉求解）*：由 [Fig8 精读](#fig8) (a)(b) 可见，每轮重流均显著拉低小步数区间（$N \lessapprox 80$）的 FID 并拉升 Recall：在 $N=1$（不蒸馏）下，1-RF 的 FID 为 378（Recall 0.0），2-RF 骤降至 **12.21**（Recall 0.34），3-RF 进一步降至 **8.15**（Recall 0.41），远胜同架构 VP/sub-VP ODE（FID 均 451）。但<font color="#ff0000">在大步数区间（</font>$N \gtrapprox 80$<font color="#ff0000"> 与 RK45）重流指标发生系统性退化</font>（RK45 FID 从 1-RF 的 2.58 退化至 2-RF 的 3.36、3-RF 的 3.96；Recall 从 0.57 降至 0.54、0.53），直接印证了 Section 2.2 关于速度场估计误差跨轮累积的理论警示。
  - *单步蒸馏与文献对比*：对 $k$-RF 施加单步蒸馏后，2-Rectified Flow (+Distill) 取得 FID **4.85**、IS 9.01、Recall 0.50，3-Rectified Flow (+Distill) 取得 FID 5.21、IS 8.79、Recall **0.51**，1-Rectified Flow (+Distill) 取得 IS **9.08**、FID 6.18、Recall 0.45。三者全面击败蒸馏后的 VP ODE（FID 16.23，Recall 0.29）、sub-VP ODE（FID 14.32，Recall 0.35）、DDIM Distillation（FID 9.36，Recall 0.51）以及同为 U-Net 架构的单步 GAN（TDPM $T=1$ FID 8.91、Denoising Diffusion GAN $T=1$ FID 14.6）；Recall（0.50/0.51）亦高于 StyleGAN2+ADA（0.49）与 StyleGAN-XL（0.47），但 FID（4.85）仍落后于采用 ADA 与特化生成架构的 StyleGAN2+ADA（2.92）与 StyleGAN-XL（1.85）。作者明确界定：本文未加入 ADA 等高级数据增强，也未结合 GAN 判别器，且需结合 Appendix A 注意 CIFAR-10 单步蒸馏（$k=1$）将损失替换为 LPIPS 感知相似性。
- **拉直效应量化与终端线性外推（Section 5.2 无编号公式：终端外推与潜码编辑）六步详解**：
$$
\hat{z}_1^t = z_t + (1 - t) v(z_t, t),
$$
$$
z_0' = \alpha z_0 \quad (\alpha \in (0, 1)), \qquad z_0' = \alpha z_0 + \sqrt{1 - \alpha^2}\xi, \quad \xi \sim \mathcal{N}(0, I).
$$
  1. *定位与目的*：第一式位于 Section 5.2 *Reflow straightens the flow* 段与 [Fig10 精读](#fig10) 题注（亦见 [Fig19 精读](#fig19)），用于沿任意采样轨迹可视化检验流是否接近直线；后两式位于 [Fig12 精读](#fig12) 题注，用于基于 1-rectified flow 可逆潜空间执行确定性与随机图像修复编辑。
  2. *直觉与变量界定*：第一式中 $z_t \in \mathbb{R}^d$ 为时刻 $t$ 的轨迹状态，$(1 - t)$ 为剩余积分时长，$v(z_t, t)$ 为瞬时速度，$\hat{z}_1^t$ 为从 $z_t$ 出发沿当前切线方向匀速直线外推至 $t=1$ 的终端预测图。后两式中 $z_0$ 是将拼接的非自然图 $z_1$ 反向积分 ODE 得到的低似然潜码，$\alpha \in (0, 1)$ 为收缩系数，$\xi \sim \mathcal{N}(0, I)$ 为独立标准高斯噪声，$z_0'$ 为向先验 $\pi_0 = \mathcal{N}(0, I)$ 高概率区移动后的修改潜码。
  3. *数学原理与性质推导*：若轨迹严格匀速直线，则 $z_t = z_0 + t(z_1 - z_0)$ 且 $v(z_t, t) \equiv z_1 - z_0$，代入得 $\hat{z}_1^t = z_0 + t(z_1 - z_0) + (1-t)(z_1 - z_0) = z_1$，即<font color="#ff0000">外推图关于时间</font> $t$ <font color="#ff0000">严格恒定</font>；反之路径弯曲则 $\hat{z}_1^t$ 随 $t$ 剧烈变动。潜码编辑方面，对标准高斯密度 $\log p(z_0) = -\frac{1}{2}\|z_0\|^2 + \text{const}$，确定性缩放 $z_0' = \alpha z_0$ 直接减小 $\|z_0'\|^2 = \alpha^2 \|z_0\|^2$ 以单调提高对数密度（但会把样本推向分布中心原点、减小范数而导致生成图像过度平滑）；随机编辑式 $z_0' = \alpha z_0 + \sqrt{1-\alpha^2}\xi$ 则是标准高斯不变的 Ornstein–Uhlenbeck / Langevin 转移核：若 $z_0$ 已在典型球壳上则保持二阶矩 $\mathbb{E}[\|z_0'\|^2] = \alpha^2 \|z_0\|^2 + (1-\alpha^2)d$，在向高概率典型集回归的同时维持正常高频纹理方差。
  4. *条件与边界*：$\hat{z}_1^t$ 视觉定性判断需与定量直线度 $S(\boldsymbol{Z})$（见 [Fig9 精读](#fig9)）配合；潜码编辑依赖 ODE 的可逆性与潜空间语义平滑性，若反向求解步数不足导致嵌入失真（见 [Fig20 精读](#fig20)）或 $\alpha$ 过小，会破坏原图身份保持。
  5. *高分辨率与编辑实证*：[Fig9 精读](#fig9) 在 CIFAR-10 上证实每轮 Reflow 均持续降低直线度 $S(\boldsymbol{Z})$ 并拉直随机像素轨迹；[Fig10 精读](#fig10) 在 AFHQ Cat 上显示 2-RF 的 $\hat{z}_1^t$ 从 $t=0$ 起即与最终图几乎完全一致，1-RF 亦在 $t \approx 0.1$ 呈现清晰猫脸，而 sub-VP ODE 需等到 $t \approx 0.6$ 才出现清晰轮廓；[Fig11 精读](#fig11) 与 [Fig1 精读](#fig1) 展示 1-RF/2-RF 在 LSUN Bedroom、LSUN Church、CelebA-HQ、AFHQ Cat 四组 $256 \times 256$ 数据集上的高清生成效果；[Fig12 精读](#fig12) 验证反向嵌入加两类潜码修饰可将黑白猫拼接图自然融合。
  6. *证据边界*：四组 $256 \times 256$ 高清生成仅提供定性视觉样例（[Fig1 精读](#fig1)、[Fig10 精读](#fig10)–[Fig12 精读](#fig12)），正文及附录均未报告 $256 \times 256$ 分辨率下的 FID/IS/Recall 定量指标。
**Section 5.3 Image-to-Image Translation（无配对图像到图像翻译与特征加权损失 Eq. (20)）**：
- **核心痛点与设计动机**：在无配对图像翻译（$\pi_0, \pi_1$ 分别为两种风格域）中，经典 CycleGAN [100, 25] 需同时维护两个对抗网络并加循环一致性损失 $F(G(x)) \approx x$。Rectified Flow 因 ODE 天然时间可逆而免费满足循环一致性且无需对抗训练。但作者指出一个关键任务差异：图像翻译追求的并非将源域图像 $X_0$ 严格映射为完全脱离原图身份的 $\pi_1$ 样本，而是<font color="#ff0000">迁移风格属性的同时保留原图主体身份</font>（例如将人脸变为仍“神似原人脸”的人猫混合脸）。为此作者提出特征加权矫正流损失 **Eq. (20)**：
$$
\min_{v} \int_0^1 \mathbb{E}\left[\left\|\nabla h(X_t)^\top \left(X_1 - X_0 - v(X_t, t)\right)\right\|_2^2\right]\mathrm{d}t, \qquad X_t = t X_1 + (1 - t) X_0.
$$
- **Eq. (20) 六步严谨推导**：
  1. *定位与目的*：原文 Section 5.3 Eq. (20)，通过引入风格特征映射 $h(x)$ 的梯度显著性加权，使速度场学习聚焦于驱动域风格变化的关键像素坐标。
  2. *直觉与变量界定*：$h(x)$ 为提取待迁移风格的特征映射（实践中取在 ImageNet 预训练的 EfficientNet [77] 上微调得到的 $\pi_0$ vs $\pi_1$ 二分类器的潜层表示），$\nabla h(x)$（正文文字亦记作 $\nabla_x h(x)$）为其关于输入图像 $x$ 的雅可比/梯度；$H_t := h(X_t)$ 为线性插值在特征空间中的轨迹，$H'_t := h(Z_t)$ 为 ODE 轨迹在特征空间中的演化。
  3. *链式法则推导*：对 $H_t = h(X_t)$（其中 $X_t = t X_1 + (1-t) X_0$）关于 $t$ 求时间导数，得特征空间线性插值动力学 $\mathrm{d}H_t = \nabla h(X_t)^\top (X_1 - X_0)\mathrm{d}t$；对 $H'_t = h(Z_t)$（其中 $\mathrm{d}Z_t = v(Z_t, t)\mathrm{d}t$）关于 $t$ 求时间导数，得 ODE 特征动力学 $\mathrm{d}H'_t = \nabla h(Z_t)^\top v(Z_t, t)\mathrm{d}t$。令两者在同一插值点 $X_t$ 处的特征时间导数平方差最小，即直接导出 Eq. (20)：$\min_v \int_0^1 \mathbb{E}[\|\nabla h(X_t)^\top (X_1 - X_0) - \nabla h(X_t)^\top v(X_t, t)\|_2^2]\mathrm{d}t$。
  4. *条件与边界核对*：该式要求 $h(x)$ 关于输入像素 $x$ 几乎处处可微，且需预先训练一个区分 $\pi_0$ 与 $\pi_1$ 的外部领域分类器（引入了额外预训练骨干与微调开销）。更重要的是，当 $\nabla h(X_t)$ 秩亏（即特征维数远小于图像像素维数 $d$）时，Eq. (20) 的解不再唯一——在 $\nabla h(X_t)^\top$ 的零空间方向上，损失不约束 $v(X_t, t)$（恰恰允许保留与域分类无关的姿态/轮廓身份，或依赖网络隐式正则化）。正因如此，Eq. (20) 改变了标准 Eq. (1) 的精确最优解 $v^X$，Theorem 3.3 的严格像素级边缘匹配不再自动保证，而是转向特征空间中的风格迁移匹配。
  5. *实验设置与结果*：在 AFHQ（Cat、Wild Animals）、MetFace 与 CelebA-HQ 三个数据集上按 80%/20% 随机划分训练/测试集、缩放至 $512 \times 512$，架构与训练基本沿用 Section 5.2（超参详见 Appendix A）。[Fig1 精读](#fig1)、[Fig13 精读](#fig13)、[Fig14 精读](#fig14)、[Fig15 精读](#fig15) 展示了测试集上的双向翻译：1-RF 在 $N=100$ 下可生成多样高质量目标域图像（如猫到狐狸/狮子/老虎/猎豹），而经 1 轮重流的 2-RF 在仅 $N=1$ 步欧拉离散下即可产出清晰、保留原图构图与关键装饰细节的翻译结果。
  6. *证据边界*：本节（及 Appendix A 的 [Fig21 精读](#fig21)）全部为定性视觉展示，未提供与 CycleGAN、SDEdit、DDIB、EGSDE 等基线的 FID/KID/LPIPS 定量对比，也未给出 Eq. (20) 对比原始 Eq. (1) 的定量或视觉消融。
**Section 5.4 Domain Adaptation（潜空间域自适应）**：
- **任务与设置**：面对训练域（$\pi_1$）与未知测试域（$\pi_0$）间的域偏移问题，作者用 Rectified Flow 直接将测试域样本输送至训练域以减轻分类精度退化。基准采用 DomainBed [20] 中的 **DomainNet** [58]（6 个域，每域 345 类）与 **Office-Home** [83]（4 个域，每域 65 类）。具体流程：先用预训练分类模型将训练与测试样本全部映射到其最后一个隐藏层的潜表示空间，再在该潜表示空间上用 DDPM++ 架构训练 1-rectified flow（超参见 Appendix A）；推理时用 $N=100$ 均匀欧拉步将测试集潜特征迁移回训练域，并直接送入在训练域上训练好的分类头计算分类准确率（$\uparrow$）。
- **核心结果与边界**：由 [Table2 精读](#table2) 可见，1-rectified flow 在 OfficeHome 上达到 $69.2 \pm 0.5$（领先所有基线，超越次优 Deep CORAL [76] 的 $68.7 \pm 0.3$ 与 ERM 的 $66.5 \pm 0.3$），在 DomainNet 上达到 $41.4 \pm 0.1$（与 Deep CORAL 的 $41.5 \pm 0.2$ 在误差范围内持平，显著优于 ERM 40.9、Mixup 39.2、ARM 35.5、IRM 33.9）。注意两点实验边界：（1）该任务仅报告了 1-rectified flow（$N=100$）的结果，未测试 Reflow 加速步数的影响；（2）作者在正文中未说明将一维潜向量送入原用于二维图像的 DDPM++ U-Net 时的具体张量变形/适配方式，也未显式指出该设定是否假设测试时可访问无标签目标测试域特征批次（即经典无监督域自适应 UDA vs 域泛化 DG 的协议差异——Table 2 中 ERM/IRM/Mixup/MLDG/CORAL 多出自 DomainBed 域泛化基准，而构造 $\pi_0 \to \pi_1$ 矫正流需要目标域 $\pi_0$ 的无标签样本，协议存在额外信息利用，解读对比时须留意此边界）。

## 6.Additional Experiment Details
本节对应原文 Appendix A（Additional Experiment Details），完整覆盖附录中给出的三段 PyTorch 实现伪代码、三类实验的详细训练超参数与数据集规格，以及六组补充视觉与潜空间分析实验。
**PyTorch 伪代码实现（Algorithms 2–4）**：附录开篇紧接 References 给出 Rectified Flow 的极简可运行 PyTorch 风格伪代码，直观证明算法无需复杂工程框架：核心训练函数（见 [Algorithm2 精读](#algorithm2)）仅用 8 行代码实现 Eq. (1) 的小批量均方误差反传；采样函数（见 [Algorithm3 精读](#algorithm3)）通过调用 `ODE_solver` 将源分布批次转为确定性耦合对 $(Z_0, Z_1)$；重流主控函数（见 [Algorithm4 精读](#algorithm4)）循环 $K$ 轮交替调用训练与采样，且每轮采样均从原始 `Data` 重新抽取源样本 $x_0 \sim \pi_0$，避免对有限噪声样本过拟合。
**三类实验的完整超参数与关键实现边界**：
- **CIFAR-10 无条件生成配置**：图像分辨率 $32 \times 32$，网络采用 Song et al. [73] 的 DDPM++ 架构；训练采用 EMA 平滑（衰减系数极高，达 **0.999999**），Adam [31] 优化器，学习率 $2 \times 10^{-4}$，dropout 率 $0.15$。**Reflow 关键成本细节**：每轮重流前需先用 $i$-rectified flow 生成 **400 万对** $(z_0, z_1)$ 组成新数据集 $D$，再在 $D$ 上对 $i$-rectified flow 微调 **300,000 步** 得到 $(i+1)$-rectified flow（这意味着多轮重流虽加速推理，但离线采样生成 400 万对图像与长步微调带来不可忽视的额外训练预算）。**Distillation 关键机制与边界**：为把 $i$-rectified flow 蒸馏为 $k$ 步生成器，微调时不再从连续区间 $[0, 1]$ 采样时间，而是仅从离散时间网格 $t \in \{0, 1/k, \dots, (k-1)/k\}$ 随机采样；特别地，当目标步数 $k = 1$<font color="#ff0000">（单步蒸馏）时，作者将</font> $L_2$ <font color="#ff0000">损失替换为 LPIPS 感知相似性损失 [96]</font>，理由是经验上表现更佳。这一细节直接解释了 Table 1(a) 中 `(+Distill)` 单步 FID 跃升（如 2-RF 从 12.21 降至 4.85）不仅来自路径直度，也部分得益于感知损失对单步模糊的抑制。
- **图像到图像翻译配置（原文小节标题存在拼写笔误 `Expreiment`）**：同样采用 DDPM++ U-Net 表示 $v^X$ 并沿用 [Algorithm1 精读](#algorithm1)（$\pi_0, \pi_1$ 分别为两个图像域）。优化器为 AdamW [45]（$\beta = (0.9, 0.999)$、weight decay $0.1$、dropout $0.1$），batch size 仅为 $4$，训练 $1{,}000$ epochs，EMA 衰减系数 $0.9999$；学习率在 $\{5\times 10^{-4}, 2\times 10^{-4}, 5\times 10^{-5}, 2\times 10^{-5}, 5\times 10^{-6}\}$ 网格搜索并选取最低训练损失模型（未注明独立验证集早停）。三组数据集规格：AFHQ [9] 含 15,000 张 $512 \times 512$ 图像（cat、dog、wild 三域各 5,000 张）；MetFace [28] 含 1,336 张 $1024 \times 1024$ 艺术人像 PNG；CelebA-HQ [27] 含 30,000 张 $1024 \times 1024$ 人脸图。统一 80%/20% 随机切分训练/测试集并缩放到 $512 \times 512$。注意附录此处未补充 Section 5.3 Eq. (20) 风格分类器 $h(x)$ 的训练超参及单轮 Reflow 生成的数据对规模。
- **域自适应配置**：采用 AdamW [45]，batch size $16$，总迭代 $50\text{k}$ 步，学习率 $10^{-4}$，weight decay $0.1$，配合 OneCycle [69] 学习率调度器。
**六组补充视觉与潜空间分析实验（Fig16–Fig21）**：
- **少步 ODE 横向对比（[Fig16 精读](#fig16)）**：在 CIFAR-10 上直观对比 $N = 1, 2, 3$ 步欧拉生成结果——VE、VP、sub-VP ODE 在 1–3 步下输出全部退化为纯噪声，1-RF 已能给出模糊但可辨认的马匹轮廓，2-RF 在 1 步即生成清晰马匹。
- **高分辨率与对比潜空间插值（[Fig17 精读](#fig17)、[Fig18 精读](#fig18)）**：在 $256 \times 256$ 四组数据集上沿方差保持插值曲线 $\sqrt{\alpha} z_0 + \sqrt{1 - \alpha} z_1$（$\alpha \in [0, 1]$，$z_0, z_1 \sim \mathcal{N}(0, I)$）展示平滑语义过渡（[Fig17 精读](#fig17)）；在 AFHQ Cat 上进一步通过 [Fig18 精读](#fig18) 验证三点：（a）1-RF、2-RF 与蒸馏模型的潜空间语义结构高度一致，且 2-RF 在 $N=1$ 下依然维持可辨认插值；（b）将白猫潜码逐步替换黑猫潜码外围区域（空间掩码组合），可沿轨迹产生全局协调的渐变猫脸；（c）先验缩放 $z_0 = \alpha \xi$ 揭示缩放尺度权衡——$\alpha < 1$ 令图像过度平滑（趋近先验高密度均值模式），$\alpha > 1$ 则迅速引入高频噪声伪影。
- **CIFAR-10 轨迹直线度外推（[Fig19 精读](#fig19)）**：复现 [Fig10 精读](#fig10) 的 $\hat{z}_1^t$ 外推实验到 CIFAR-10，验证同随机种子下 2-RF 从 $t=0$ 起终端预测即高度稳定，而 sub-VP ODE 需到 $t \ge 0.5$ 才显现清晰结构。
- **双向可逆嵌入与单步重建（[Fig20 精读](#fig20)）**：系统组合七种“反向 ODE 求解器 + 前向 ODE 求解器”（RK45、$N=1$、Distilled）测试真实猫图的潜空间反演与重建，证实 2-RF 仅靠单步反向 + 单步前向即可获得可辨认重建，而蒸馏模型将单步双向重建质量提升至接近 RK45 精确反演的水平。
- **更多无配对域迁移轨迹（[Fig21 精读](#fig21)）**：补充 1-RF（$N=100$ 均匀欧拉步）在 Cat $\leftrightarrow$ Wild、MetFace $\leftrightarrow$ CelebA-HQ、Cat $\leftrightarrow$ MetFace 间的数十条完整时间演化轨迹，展示姿态保持与风格迁移的视觉多样性。

## 7.Algorithms
本节按原文顺序对正文核心算法（Algorithm 1，位于 Section 2.1/2.2）及附录三段 PyTorch 实现伪代码（Algorithms 2–4，位于 Appendix A）逐项执行五步详解，核对每行输入输出、循环控制、符号细节及工程实现边界。
<a id="algorithm1"></a>
#### <font color="#ff0000">Algorithm1:</font>
1. **编号、原题名、章节与目的**：原文编号为 Algorithm 1，英文原题名为 *Rectified Flow: Main Algorithm*，位于 Section 2.1/2.2。它以统一的三段式高层伪代码概括整篇论文的完整算法体系：核心子过程 `RectFlow` 负责单次最小二乘训练与 ODE 采样（实现边缘保持与凸传输代价非增），可选阶段 `Reflow` 负责递归重流拉直轨迹，可选阶段 `Distill` 负责在最终阶段把近直线流蒸馏为单步直接映射模型。该算法同时涵盖训练、离线重流样本生成与推理（前向/反向采样及单步推理）。
2. **输入、输出、参数与初始化**：
   - *输入*：来自源分布 $\pi_0$ 与目标分布 $\pi_1$ 的某个耦合 $(X_0, X_1)$ 的经验样本抽样（无配对数据时默认取独立耦合 $\pi_0 \times \pi_1$）；参数化速度场模型 $v_\theta : \mathbb{R}^d \to \mathbb{R}^d$（含时间自变量，完整签名实为 $\mathbb{R}^d \times [0, 1] \to \mathbb{R}^d$），可训练参数为 $\theta$。
   - *状态与初始化*：递归重流阶段初始化零阶端对为原始输入耦合 $(Z_0^0, Z_1^0) = (X_0, X_1)$；可选蒸馏阶段引入单步神经网络 $\hat{T}$（正文特例取 $\hat{T}(z_0) = z_0 + v(z_0, 0)$）。
   - *输出*：单次调用 `RectFlow` 返回完整连续时间流 $\boldsymbol{Z} = \{Z_t : t \in [0, 1]\}$ 及其诱导确定性端对耦合 $(Z_0, Z_1)$；递归执行 $K$ 轮 `Reflow` 输出 $k$-阶矫正流序列 $\boldsymbol{Z}^k$（$k = 1, \dots, K$）；执行 `Distill` 输出单步预测网络 $\hat{T}$。
3. **逐块逻辑详解**：
   - **核心子过程 `Procedure: Z = RectFlow((X_0, X_1))`**：
     - *步骤 1（`Inputs`）*：接收输入耦合样本对 $(X_0, X_1)$ 与待拟合速度场模型 $v_\theta$。
     - *步骤 2（`Training`）*：求解无约束最小二乘优化问题 $\hat{\theta} = \arg\min_\theta \mathbb{E}[\|X_1 - X_0 - v(t X_1 + (1 - t) X_0, t)\|^2]$，其中时间变量 $t \sim \mathrm{Uniform}([0, 1])$。该步对应正文 Eq. (1)，用当前线性插值点 $X_t = t X_1 + (1 - t) X_0$ 和时刻 $t$ 预测直线常速度方向 $X_1 - X_0$，把非因果线性插值因果化为马尔可夫速度场；训练期全程无需运行数值 ODE 求解器。*原文记号核对*：该行框内公式将 $v_\theta(\cdot, t)$ 漏印了参数下标 $\theta$ 写作 $v(\cdot, t)$，结合前一行 `Inputs` 与左侧 $\arg\min_\theta$ 可确认优化对象即 $v_\theta$。
     - *步骤 3（`Sampling`）*：冻结拟合所得参数 $\hat{\theta}$，从 $Z_0 \sim \pi_0$ 出发数值求解前向 ODE $\mathrm{d}Z_t = v_{\hat{\theta}}(Z_t, t)\mathrm{d}t$（$t : 0 \to 1$）抽取确定性端对 $(Z_0, Z_1)$；或利用目标函数时间对称性，从 $Z_1 \sim \pi_1$ 出发反向积分（严格时间反演满足 $\mathrm{d}\tilde{X}_t = -v_{\hat{\theta}}(\tilde{X}_t, 1 - t)\mathrm{d}t$，见 Section 2.1 公式推导核对）以将 $\pi_1$ 映回 $\pi_0$。
     - *步骤 4（`Return`）*：返回整条流 $\boldsymbol{Z} = \{Z_t : t \in [0, 1]\}$，为下一轮重流或直接推理提供轨迹与端对。
   - **可选阶段 `Reflow (optional)`**：以初值 $(Z_0^0, Z_1^0) = (X_0, X_1)$ 启动，按递推关系 $\boldsymbol{Z}^{k+1} = \texttt{RectFlow}((Z_0^k, Z_1^k))$ 反复调用 `RectFlow`。上一轮采样得到的非交叉、低代价耦合 $(Z_0^k, Z_1^k)$ 取代原随机耦合作为新一轮线性插值的数据输入，持续拉直轨迹。
   - **可选阶段 `Distill (optional)`**：在完成目标轮数 $k$ 的重流后，以 $\boldsymbol{Z}^k$ 生成的端对 $(Z_0^k, Z_1^k)$ 为监督数据训练单步神经网络 $\hat{T}$，使 $\hat{T}(Z_0^k) \approx Z_1^k$，从而在推理时彻底省去多步数值积分。
4. **循环控制、公式对应与边界条件**：`Training` 对应 Eq. (1) 及理论最优解 Eq. (2)；`Sampling` 对应积分方程 Eq. (9)（实现中由均匀欧拉法 $\hat{Z}_{t+1/N} = \hat{Z}_t + v(\hat{Z}_t, t)/N$ 或 SciPy RK45 执行）；`Reflow` 的单步代价下降与 $O(1/K)$ 拉直收敛率分别由 Theorem 3.5、Theorem 3.6（Eq. (12)）与 Theorem 3.7（Eq. (13)）保证；`Distill` 取 $\hat{T}(z_0) = z_0 + v(z_0, 0)$ 时对应 Eq. (1) 固定 $t = 0$ 的特例（Appendix A 在 CIFAR-10 单步蒸馏中进一步替换为 LPIPS 感知损失）。算法框未写明重流停止条件 $K$ 与内层 SGD 迭代步数：正文 Section 2.2 与 Section 5.2 明确警示 $K$ 不宜过大（通常取 $K = 2$ 或 $3$），否则每轮逼近误差会跨轮累积；若 $X_0 \mid X_1$ 无条件密度导致 $v^X$ 奇异，需预先对 $X_0$ 叠加高斯平滑噪声 $\tilde{X}_0 = X_0 + \xi$。
5. **输出用途、正确性与复杂度**：单轮 `Training` 每次梯度更新仅需 1 次前向/反向传播，训练复杂度与标准监督回归一致且天然免除 BPTT 与对抗判别器；主要额外开销落在 `Reflow` 离线采样阶段（如 CIFAR-10 每轮需模拟生成 400 万对样本并微调 300,000 步）。推理阶段经 1 轮重流即可在 1–few 步欧拉离散下输出高质量样本，蒸馏后 NFE 恒为 1。算法严格区分 `Reflow`（改变并拉直耦合）与 `Distill`（忠实保持当前耦合、仅压缩步数），因此 `Distill` 只应在最后一步执行。
<a id="algorithm2"></a>
#### Algorithm2:
1. **编号、原题名、章节与目的**：原文编号为 Algorithm 2，英文原题名为 `Train(Data)`，位于 Appendix A 开篇。它给出 Algorithm 1 中 `Training` 步骤的最小化 PyTorch 风格参考实现，用于直观展示 Rectified Flow 训练核心仅需约 8 行常规深度学习代码即可落地。
2. **输入、输出、参数与初始化**：
   - *输入*：`Data={x0, x1}`，表示产生小批量源/目标耦合样本对 `(x0, x1)` 的数据加载器（每批张量中 `x0` 采样自 $\pi_0$、`x1` 采样自 $\pi_1$，样本数为 `batchsize`）。
   - *状态与初始化*：第 1 行 `initialize Model` 初始化待学习的神经网络速度场 `Model`（即 $v_\theta(x, t)$）；优化器 `Optimizer` 在循环内被调用，但该简写伪代码未将其列为显式输入或初始化行。
   - *输出*：训练更新后的神经网络模型 `Model`（对应 Algorithm 1 中的 $v_{\hat{\theta}}$）。
3. **逐行执行详解**：
   - 第 1 行 `initialize Model`：创建或初始化参数化速度场网络（如 DDPM++ U-Net）。
   - 第 2 行 `for x0, x1 in Data:`：按小批量遍历输入耦合数据集 `Data`，每步读取同批次的 `x0`（来自 $\pi_0$）与 `x1`（来自 $\pi_1$）。
   - 第 3 行 `Optimizer.zero_grad()`：清空上一迭代累积的参数梯度。
   - 第 4 行 `t = torch.rand(batchsize)`：为当前批次内每个样本独立均匀采样时间步 $t \in [0, 1]$，对应 Eq. (1) 对 $t \sim \mathrm{Uniform}([0, 1])$ 的蒙特卡洛估计。
   - 第 5 行 `Loss = ( Model(t*x1+(1-t)*x0, t) - (x1-x0) ).pow(2).mean()`（原文蓝字高亮核心行）：在线构造线性插值点 $X_t = t X_1 + (1 - t) X_0$，前向计算网络预测速度 $v_\theta(X_t, t)$，再与目标直线方向 $X_1 - X_0$ 求逐元素平方差并取批次均值，直接实现 Eq. (1) 的经验最小二乘损失。
   - 第 6–7 行 `Loss.backward()` 与 `Optimizer.step()`：自动微分反向传播梯度，并由优化器更新 `Model` 参数。
   - 第 8 行 `return Model`：遍历结束后返回训练好的速度场模型。
4. **边界条件、实现省略与细节核对**：作为教学级伪代码，此处省略了四项真实实验配置（见 Appendix A 正文）：（1）外层多 epoch / 多迭代步循环（如 CIFAR-10 微调 300,000 步、图像翻译训练 1,000 epochs）；（2）对高维图像张量（形状 `(batchsize, C, H, W)`），一维向量 `t = torch.rand(batchsize)` 在计算 `t*x1+(1-t)*x0` 前需显式广播变形为 `(batchsize, 1, 1, 1)`；（3）未画出 EMA 权重滑动平均（CIFAR-10 衰减率 0.999999，图像翻译 0.9999）与 dropout/weight decay/学习率调度；（4）在图像翻译任务中，该行平方损失需替换为 Section 5.3 的特征梯度加权损失 Eq. (20)，在 CIFAR-10 单步蒸馏时需固定 $t = 0$ 并替换为 LPIPS 损失。
5. **输出用途与复杂度**：返回的 `Model` 直接传给 Algorithm 3 的 `Sample` 生成下一轮矫正耦合，或直接作为最终推理速度场。单步小批量时间与显存复杂度仅等价于一次标准图像回归网络前向+反向传播，无需额外判别器显存或 ODE 伴随状态存储。
<a id="algorithm3"></a>
#### Algorithm3:
1. **编号、原题名、章节与目的**：原文编号为 Algorithm 3，英文原题名为 `Sample(Model, Data)`，位于 Appendix A 开篇。它对应 Algorithm 1 中 `Sampling` 步骤的 PyTorch 伪代码实现，功能是利用已训练好的速度场模型 `Model` 对源分布样本做 ODE 数值积分，生成新的确定性矫正耦合数据集 $(Z_0, Z_1)$。
2. **输入、输出、参数与初始化**：
   - *输入*：已训练速度场模型 `Model`（即 $v(x, t)$）与数据迭代器 `Data`（仅需从中提取源分布样本 `x0`，维度标注为 `batchsize x dim`）。
   - *初始化*：第 1 行 `coupling = []` 初始化空列表，用于顺序收集生成出的确定性样本对批次。
   - *输出*：列表 `coupling`，包含新生成的矫正耦合 $(Z_0, Z_1)$ 样本对。
3. **逐行执行详解**：
   - 第 1 行 `coupling = []`：建立存储新耦合对的容器。
   - 第 2 行 `for x0, _ in Data:`：遍历 `Data`，只取出源分布批次 `x0`（来自 $\pi_0$），用下划线 `_` 显式丢弃原配对中的目标样本 `x1`（因为目标点将完全由当前 ODE 确定性演化重新产生）。
   - 第 3 行 `x1 = model.ODE_solver(x0)`：以 `x0` 为初值 $Z_0$，调用模型内置数值 ODE 求解器（如均匀 $N$ 步欧拉法或自适应 RK45）沿 $t: 0 \to 1$ 积分 $\mathrm{d}Z_t = v(Z_t, t)\mathrm{d}t$，得到终端样本 `x1`（即 $Z_1$）。*原文记号核对*：函数头参数名为首字母大写的 `Model`，但第 3 行误写为小写 `model.ODE_solver(x0)`，实指同一模型实例。
   - 第 4 行 `coupling.append((x0, x1))`：将起止点组成确定性耦合对 `(x0, x1)` 追加至结果列表。
   - 第 5 行 `return coupling`：遍历完所有源样本批次后返回完整矫正耦合集。
4. **边界条件与实现差异**：该步的计算代价正比于 `ODE_solver` 的函数评估次数 NFE 与目标样本总量（如 CIFAR-10 Reflow 需生成 400 万对样本，通常以多卡并行分片落盘而非全部常驻内存列表 `coupling`）。在生成建模中 $\pi_0 = \mathcal{N}(0, I)$ 是解析先验，实际无需受限于有限 `Data` 中的固定 `x0`，可按需无限在线采样全新独立高斯噪声；在域迁移中 $\pi_0$ 为有限源域图像集，则遍历源域样本并可配合数据增强。反向采样只需将 `ODE_solver` 改为从 `x1` 逆时积分即可。
5. **输出用途与复杂度**：返回的 `coupling` 直接作为下一轮 `Train` 的输入（见 Algorithm 4），或作为最终单步蒸馏 `Distill` 的监督样本对。若采样求解器步数过少（数值离散误差过大），生成的 $(Z_0, Z_1)$ 将偏离真实边缘分布 $\pi_1$，从而把离散误差带入下一轮重流训练，因此 Reflow 采样阶段须使用较高精度求解器（如 RK45 或足够多欧拉步）。
<a id="algorithm4"></a>
#### Algorithm4:
1. **编号、原题名、章节与目的**：原文编号为 Algorithm 4，英文原题名为 `Reflow(Data)`，位于 Appendix A 开篇。它对应 Algorithm 1 中 `Reflow` 递归外循环的 PyTorch 伪代码主控程序，通过交替调用 Algorithm 2（`Train`）与 Algorithm 3（`Sample`）迭代执行 $K$ 轮矫正，输出拉直后的第 $K$ 阶矫正耦合。
2. **输入、输出、参数与初始化**：
   - *输入*：初始数据耦合 `Data={x0, x1}`（一般为独立耦合 $\pi_0 \times \pi_1$），以及预设总重流轮数 $K$（伪代码循环直接引用 $K$，未写在函数括号形参中）。
   - *初始化*：第 1 行 `Coupling = Data` 将第 0 阶耦合初始化为原始观测数据对 $(Z_0^0, Z_1^0) = (X_0, X_1)$。
   - *输出*：第 $K$ 阶矫正耦合 `Coupling`（即 $(Z_0^K, Z_1^K)$ 的样本集合）。
3. **逐行执行详解**：
   - 第 1 行 `Coupling = Data`：设定初始训练耦合为原始输入数据。
   - 第 2 行 `for k = 1, ..., K:`：执行 $K$ 轮顺序递归矫正，每轮对应计算一阶新的矫正流 $\boldsymbol{Z}^k$。
   - 第 3 行 `Model = Train(Coupling)`：调用 Algorithm 2，在当前阶耦合 `Coupling` 上通过 Eq. (1) 最小二乘回归拟合第 $k$ 阶速度场模型 `Model`。
   - 第 4 行 `Coupling = sample(Model, Data)`：调用 Algorithm 3，使用新学得的 `Model` 从原始 `Data` 的源分布 $\pi_0$ 重新抽样并积分生成第 $k$ 阶确定性端对耦合，覆盖更新 `Coupling` 供下一轮训练使用。*原文记号核对*：此处函数名写作小写 `sample`，而 Algorithm 3 题名为首字母大写的 `Sample`，实为同一函数。
   - 第 5 行 `return Coupling`：完成 $K$ 轮迭代后返回最终拉直耦合 `Coupling`。
4. **关键循环依赖与实现细节核对**：第 4 行传入的是原始 `Data` 而非上一轮的 `Coupling`，这一设计至关重要——它在每轮都从 $\pi_0$ 重新抽取起点 $x_0$（而非反复锁死在同一组有限噪声点上），有效降低对固定噪声集合的过拟合风险。此外核对 Appendix A 正文可见两处实际实验细节与简写伪代码的差异：（1）伪代码 `Train` 内部写的是 `initialize Model`（每轮从零初始化），而 CIFAR-10 实际实现是<font color="#ff0000">热启动微调</font>（从第 $i$ 阶模型权重继续微调 300,000 步得到第 $i+1$ 阶模型），大幅节省训练时间；（2）伪代码末尾仅 `return Coupling`，实际部署与蒸馏需同时保留第 $K$ 轮的 `Model` 权重。
5. **输出用途、正确性与复杂度**：理论上 Theorem 3.7 保证随着 $K$ 增大直线度以 $O(1/K)$ 趋零；实际受每轮 `Train` 近似误差与 `Sample` 离散误差累积制约，正文实验取 $K = 2$ 或 $3$ 即达到少步生成质量与大步数上限之间的最佳平衡。总计算开销近似为 $K$ 倍单轮训练成本加上 $K$ 次大规模离线 ODE 采样成本。
## 8.Figures & Tables
本节按原文版面出现顺序对正文全部 17 项图表（Fig1–Fig15、Table1–Table2）及附录全部 6 项图（Fig16–Fig21），共计 23 项条目执行六步精读，完整覆盖所有子图面板、坐标尺度、表头协议与视觉核对细节；其中标红的 **Fig2** 为全篇核心机制图。
<a id="fig1"></a>
#### Fig1:
1. **位置与目的**：位于 Section 1（Introduction），英文原题概述为 *The trajectories of rectified flows for image generation and image transfer between human and cat faces*。作者在开篇用一张高冲击力视觉结果图同时回答两个核心问题：（1）同一个纯 ODE 算法能否统一完成高斯噪声到图像的生成与跨图像域迁移；（2）仅 1 轮重流（2-Rectified Flow）能否让轨迹足够直，以致单步欧拉离散（$N=1$）即可生成清晰结果。
2. **读法与版面结构**：全图共 4 行 $\times$ 7 列。列标题从左到右依次为 `Initialization`（初值 $Z_0$）、均匀欧拉步数 $N = 1, 2, 5, 10, 1000$ 以及最右列 `Distilled (N=1)`（单步蒸馏输出）。上两行为无条件图像生成（$\pi_0$ 为标准高斯噪声，$\pi_1$ 为 AFHQ 猫脸），下两行为无配对域迁移（$\pi_0$ 为 MetFace 艺术人脸，$\pi_1$ 为 AFHQ 猫脸）；每类任务中前一行是 `1-Rectified Flow`，后一行是经过 1 轮重流的 `2-Rectified Flow`。
3. **逐行（全部四个子行）展开**：
   - *第 1 行（`row1-gen-1rf`：图像生成，1-Rectified Flow）*：相同高斯噪声初值下，$N=1$ 仅生成高度模糊的红褐色块状猫影；$N=2$ 呈现较清晰的橘猫；$N=5$ 过渡为浅棕灰猫；$N=10$ 变为灰斑猫；$N=1000$ 收敛为细节锐利的深灰猫；`Distilled (N=1)` 单步精准复现了 $N=1000$ 的深灰猫外观。不同步数下猫的毛色与身份发生明显漂移，直观暴露出 1-RF 轨迹仍具明显弯曲。
   - *第 2 行（`row2-gen-2rf`：图像生成，2-Rectified Flow）*：相同高斯噪声初值下，仅用 $N=1$ 单步欧拉更新即可直接生成五官锐利、瞳孔与毛发清晰的深灰猫，且在 $N=1, 2, 5, 10, 1000$ 与 `Distilled (N=1)` 全部六列中保持近乎完全一致的身份、姿态与色调，直接证明 1 轮重流已把高维图像轨迹拉得接近直线。
   - *第 3 行（`row3-trans-1rf`：人脸 → 猫脸迁移，1-Rectified Flow）*：输入为一张复古油画年轻男子半身像。$N=1$ 时几乎停留在略带重影的人脸状态（仅头部边缘出现模糊猫耳）；$N=2$ 出现较明显猫脸轮廓但细节浑浊；随 $N$ 增至 $5, 10, 1000$，逐步演化为一只高清晰度、保留原人像衣领构图与侧头角度的橘白相间猫；`Distilled (N=1)` 亦单步生成相似橘白猫。
   - *第 4 行（`row4-trans-2rf`：人脸 → 猫脸迁移，2-Rectified Flow）*：同一人像输入下，仅 $N=1$ 单步即生成清晰、胡须与眼神分明且保留原图光照与衣领构图的橘白猫，其外观在 $N=1 \to 1000$ 及 `Distilled (N=1)` 各列中高度稳定一致。
4. **趋势与关键细节**：对比 1-RF 与 2-RF 的核心差异不仅在于 $N=1$ 清晰度天壤之别，更在于<font color="#ff0000">跨步数身份一致性</font>——1-RF 轨迹弯曲导致粗步长欧拉严重偏离终端耦合点，而 2-RF 轨迹笔直使 $N=1$ 与 $N=1000$ 落点几乎重合；另需观察到 2-RF（$N=1000$）与 1-RF（$N=1000$）生成的猫在细微毛色与脸型上仍极为接近，说明重流在保持语义耦合的同时主要消除路径弯曲。
5. **正文对应**：对应 Section 1 *Contribution*、Section 2.2 *Reflow*、Section 5.2 及 Section 5.3 的核心实证引述，视觉呼应 Table 1(a) 中 CIFAR-10 上 1-RF（$N=1$ FID 378）到 2-RF（$N=1$ FID 12.21）再到蒸馏（FID 4.85）的跃迁。
6. **结论与边界**：该图强有力地展示了单算法统一生成与域迁移及重流对少步/单步视觉质量的巨大增益；但其属于精选单一样例定性展示，不能替代高分辨率数据集上的 FID/Recall 统计评估，且“Distilled ($N=1$)”列在 CIFAR-10 实验中额外引入了 LPIPS 感知损失（Appendix A），需区分纯 2-RF 欧拉单步与蒸馏单步的各自贡献。
<a id="fig2"></a>
#### <font color="#ff0000">Fig2:</font>
1. **位置与目的（全篇核心图）**：位于 Section 2.1（Overview）开篇，英文原题为 *(a) Linear interpolation of data input ... (b) The rectified flow ... (c) The linear interpolation of the end points ... (d) The rectified flow induced from ...*。本图是**全篇最具统摄力的核心机制图**，用极简二维双簇传输问题完整演示了 Rectified Flow 的四大核心思想：非因果交叉插值 $\to$ 非交叉改线（rewiring）降代价 $\to$ 端对重构 $\to$ 递归重流（Reflow）拉直为单步精确直线。
2. **读法与图例**：全图从左至右排列 `(a)`、`(b)`（右侧附一个放大改线箭头示意图）、`(c)`、`(d)` 四个子面板，最右侧为图例框：紫色点簇表示源分布 $\pi_0$（左侧上下两团），红色点簇表示目标分布 $\pi_1$（右侧上下两团）；虚线（蓝/绿色）表示 `Linear Interpolation`（非因果直线插值），实线（蓝/绿色）表示 `Rectified Flow`（因果 ODE 轨迹）。蓝、绿两种轨迹颜色用于追踪出发自不同簇或配对关系的粒子流。
3. **逐项子图展开**：
   - **`(a)` Linear interpolation** $X_t = t X_1 + (1 - t) X_0$：输入为独立耦合 $(X_0, X_1) \sim \pi_0 \times \pi_1$，左侧上/下紫簇分别向右侧上/下红簇连出虚线，形成明显的“X”形剧烈交叉。这说明线性插值虽然每条线段各自笔直，但交叉点处同一位置存在两条不同方向的路径，属于非因果过程。
   - **`(b)` Rectified flow** $Z_t$ **induced by** $(X_0, X_1)$（含右侧局部改线插图）：在 `(a)` 的基础上求解 Eq. (1) 得到的 1-rectified flow 轨迹为实线。在原“X”交叉区，ODE 解唯一性禁止轨迹相交，原本企图斜向交叉的蓝线与绿线在中央相遇后发生“V”字形折转改线（见紧邻右侧的小放大图：来自上方 $X_0(Z_0)$ 沿斜下虚线指向下方 $X_1$ 的粒子，在交叉点折向上方改驶至上方 $Z_1$），使上方紫簇全部流向上方红簇、下方紫簇全部流向下方红簇。边缘密度随时间演化与 `(a)` 丝毫不差，但端对 $(Z_0, Z_1)$ 的欧氏位移显著缩短。
   - **`(c)` Linear interpolation** $Z_t = t Z_1 + (1 - t) Z_0$：丢弃 `(b)` 中的弯曲折线过程，直接用直线虚线连接 `(b)` 产出的新端对 $(Z_0, Z_1)$。此时上下两组平行水平带完全不相交（$V((Z_0, Z_1)) = 0$）。*原文小注*：子图 `(c)` 底部标签复用符号 $Z_t = t Z_1 + (1 - t) Z_0$ 指代端对的线性插值（与 `(b)` 中的 ODE 过程 $Z_t$ 同形，阅读时按语境区分）。
   - **`(d)` Rectified flow** $Z'_t$ **induced by** $(Z_0, Z_1)$：在 `(c)` 的无交叉端对上执行一轮重流（Reflow）所得的 2-rectified flow 实线轨迹与 `(c)` 的水平直线完全重合，轨迹笔直且匀速，单步欧拉即可精确抵达终点。
4. **机制对应与异常核查**：`(a) -> (b)` 演示“改线但不改边缘密度、同时降低凸传输代价”（Theorem 3.3 与 Theorem 3.5）；`(b) -> (c)` 演示“三角不等式拉紧折线缩短长度”（Section 2.2 图形化证明）；`(c) -> (d)` 演示“无交叉插值即直耦合固定点”（Theorem 3.6）。图中 `(b)` 折线在中央拐角曲率极大，直观说明为何 1-RF 在大步长欧拉下误差依然很大，必须依赖 1 轮重流进入 `(d)`。
5. **正文对应与回看重点**：直接服务于 Section 2.1（*Flows avoid crossing*）、Section 2.2（三大性质直觉）、Section 3.1–3.3（Theorem 3.3、3.5、3.6、3.7）及 Section 5.1（核估计器实现）。读者复盘全篇理论证明时，回看 `(b)` 与 `(d)` 的对比即可立刻抓住“单次矫正改线降代价但不一定直，重流拉直但不必绑定单一最优传输代价”的核心脉络。
6. **结论与边界**：该对称双簇玩具中 1 轮重流即完全达到精确直线且恰与 $L_2$ 最优传输重合；在更复杂的高维多模态分布中，1 轮重流通常只能得到“近直线”而非严格零曲率，且如 Section 3.4 与 [Fig3 精读](#fig3) (d) 所示，高维直耦合并不保证对特定凸代价全局最优。
<a id="fig3"></a>
#### Fig3:
1. **位置与目的**：位于 Section 2.2（*Reflow, straightening, fast simulation*），英文原题为 *(a)-(c) Samples of trajectories drawn from the reflows on a toy example ... (d) The straightness and the relative L2 transport cost v.s. the reflow steps*。旨在多模态二维星形/环状分布上展示多轮递归重流（$\boldsymbol{Z}^1 \to \boldsymbol{Z}^2 \to \boldsymbol{Z}^3$）逐步解开轨迹缠绕、拉直路径，并定量追踪直线度与相对 $L_2$ 传输成本随重流步数的收敛曲线。
2. **读法与实验设置**：由左至右为 `(a)`、` (b)`、`(c)` 三个二维轨迹图及 `(d)` 一个双曲线定量折线图。轨迹图中外圈 6 团紫色点为 $\pi_0$、内圈 6 团红色点为 $\pi_1$，绿线与蓝线为连接不同模态的采样流轨迹（采用 Section 2.2 Eq. (5) 非参数核估计器，带宽 $h = 0.1$，结合 Section 5.1 使用 $N = 100$ 均匀欧拉步模拟）。`(d)` 横轴为 `Reflow Step`（$0$ 至 $20$），纵轴将两项指标各自归一化至 $[0, 1]$（$0$ 分别代表严格直线与离散 $L_2$ 最优传输下界），绿色方块虚线为 `Transport Cost`，蓝色圆点虚线为 `Straightness`。
3. **逐项子图展开**：
   - **`(a)` The 1st rectified flow** $\boldsymbol{Z}^1 = \texttt{RectFlow}((X_0, X_1))$：外圈紫簇与内圈红簇之间的轨迹在中心区域高度弯曲缠绕、出现剧烈折转，尽管彼此已非交叉，但远非直线。
   - **`(b)` Reflow** $\boldsymbol{Z}^2 = \texttt{RectFlow}((Z_0^1, Z_1^1))$：仅经过 1 轮重流，中心混乱缠绕几乎彻底清除，轨迹整理为 6 束清晰指向各自邻近内圈红簇的通道，仅在靠近内圈边缘处留有轻微弧度与少量跨簇分支。
   - **`(c)` Reflow** $\boldsymbol{Z}^3 = \texttt{RectFlow}((Z_0^2, Z_1^2))$：经过 2 轮重流后，6 束径向轨迹近乎化作笔直光滑的平行线段，每团紫点直接沿最短径向线连向对应红点。
   - **`(d)` Transport cost, Straightness**：`Straightness`（蓝线）在第 1 步重流即从 $1.0$ 断崖式跌至接近 $0$，并在后续 $k = 2 \dots 20$ 始终贴近 $0$；`Transport Cost`（绿线）同样在第 1 步从 $1.0$ 骤降至约 $0.35$，随后在 $k = 2 \dots 20$ 缓慢单调下降并平台化于约 $0.25$ 附近，并未归零。
4. **趋势与关键异常解读**：`(d)` 中最富理论深意的现象是<font color="#ff0000">直线度几乎归零而相对</font> $L_2$ <font color="#ff0000">传输成本停留在非零正值（约 0.25）</font>——这并非实验故障，而是 Section 3.4 理论的生动实证：在二维空间（$d = 2$）中，Reflow 迅速收敛到一个直耦合固定点（$S(\boldsymbol{Z}) \approx 0$），但直耦合只是 $L_2$-最优的必要非充分条件，因速度场可能残余旋转分量而停留在高于全局 $L_2$ 最优成本的直耦合上。
5. **正文对应**：对应 Section 2.2 Eq. (3) 直线度定义、Section 3.3 Theorem 3.7 的 $O(1/K)$ 收敛率、Section 3.4 多维直耦合与 $c$-最优耦合分离，以及 Section 5.1 关于相对 $L_2$ 传输成本公式及其仅在低维有效的警示。
6. **结论与边界**：证实仅 1–2 轮重流即可将复杂多模态二维流拉至近乎直线；但本图使用无参数训练误差的核估计器（$h=0.1$）且为二维低维设定，未反映高维神经网络重流时的误差累积问题（后者见 [Fig8 精读](#fig8) 与 [Table1 精读](#table1)）。
<a id="fig4"></a>
#### Fig4:
1. **位置与目的**：位于 Section 2.3.1（Probability Flow ODEs and DDIM），英文原题为 Comparing rectified flow with VP ODE and sub-VP ODE when $\pi_0 = \mathcal{N}(0, I)$ ...。用于实证检验 Section 2.3 的核心理论断语：在生成建模设定（中心标准高斯到外圈六模态低方差混合高斯）下，线性 Rectified Flow 经 1 轮重流即显著变直，而采用非线性系数 $\beta_t \neq 1 - \alpha_t$ 的 VP ODE 与 sub-VP ODE 不仅原始轨迹弯曲，而且<font color="#ff0000">即便施加 Reflow 也无法拉直</font>。
2. **读法与版面**：全图以竖线分为三大列，每列上方注明方法与插值公式，内部并排左右两幅小图分别对应 `1-Rectified Flow`（左）与 `2-Rectified Flow`（右，即对该 ODE 施加 1 轮重流）。中央紫色点云为 $\pi_0 = \mathcal{N}(0, I)$，外围 6 个红色点团为低方差混合高斯 $\pi_1$，绿/蓝曲线为采用 Section 5.1 核估计器模拟的 ODE 轨迹。
3. **逐列（全部三个子列）展开**：
   - **左列** `Rectified-flow`（$\alpha_t = t, \beta_t = 1 - t$）：1-RF 轨迹从中央高斯向外辐射时因改线存在弯曲和交错折返；经 1 轮重流变为 2-RF 后，轨迹立刻收束为 6 束清晰笔直的射线，直接从各扇区指向对应红点。
   - **中列** `VP-ODE`（$\alpha_t$ 由 Eq. (7) 给出，$\beta_t = \sqrt{1 - \alpha_t^2}$）：1-RF 轨迹呈现大幅度的花瓣状向外/向内弧线弯曲；施加 1 轮重流变为 2-RF 后，轨迹弯曲形态几乎毫无改善，依然维持显著弧形。
   - **右列** `sub-VP-ODE`（$\alpha_t$ 由 Eq. (7) 给出，$\beta_t = 1 - \alpha_t^2$）：与 VP ODE 高度类似，1-RF 与 2-RF 均呈严重弯曲弧线，重流无法消除由 $\beta_t \neq 1 - \alpha_t$ 内生决定的路径曲率。
4. **趋势与对比**：三列对比精确剥离了“算法框架”与“插值曲线选择”两个因素——在完全相同的最小二乘回归与重流框架下，唯有直线测地线插值（$\beta_t = 1 - \alpha_t$）赋予模型可拉直性。
5. **正文对应**：直接支撑 Section 2.3（非线性推广丧失拉直性质）与 Section 2.3.1（*Non-straight paths* 论点），也解释了为何 Table 1(a) 中 VP/sub-VP ODE 无法像 2-RF/3-RF 那样靠重流实现高质量少步欧拉采样。正文亦注明 VE ODE 因依赖高方差先验 $\mathcal{N}(0, \sigma_{\max}^2 I)$ 无法应用于此处 $\pi_0 = \mathcal{N}(0, I)$ 对比而未绘制。
6. **结论与边界**：直观证伪了非线性扩散插值可经重流变直的可能；边界在于此处仅测试二维核估计器下的连续时间轨迹（$N=100$），未呈现离散步数 $N$ 变化对采样落点的影响（由紧随的 [Fig5 精读](#fig5) 补齐）。
<a id="fig5"></a>
#### Fig5:
1. **位置与目的**：位于 Section 2.3.1，英文原题为 Trajectories of different methods when varying the number of discretization steps $N$。用于把扩散 PF-ODE 的两大先天缺陷——**路径弯曲**（$\beta_t \neq 1 - \alpha_t$）与**时间速度极度不均**（指数型 $\alpha_t$）——在极简的双球面高斯传输任务中彻底解耦，并观察二者在粗时间步数 $N = 1, 2, 5, 100$ 欧拉离散下的具体失效模式。
2. **读法与网格结构**：4 行 $\times$ 4 列矩阵。行对应均匀欧拉离散步数 $N \in \{1, 2, 5, 100\}$；4 列依次为 `Rectified Flow`（$\alpha_t = t, \beta_t = 1 - t$）、`VP ODE`（Eq. (7) $\alpha_t$, $\beta_t = \sqrt{1 - \alpha_t^2}$）、`sub-VP ODE`（Eq. (7) $\alpha_t$, $\beta_t = 1 - \alpha_t^2$）以及作者构造的消融对照 `VP ODE (const speed)`（线性 $\alpha_t = t$, 弧线 $\beta_t = \sqrt{1 - \alpha_t^2}$）。各格中左侧紫点为 $\pi_0$、右侧红点为 $\pi_1$、橙色点为各中间欧拉离散节点位置（原文题注将 `orange` 误拼作 `orangle`）、蓝色曲线为欧拉折线轨迹。
3. **逐行（全部四个步数子面板）展开**：
   - *第 1 行 `N=1`*：`Rectified Flow` 沿直线从左紫簇精准收敛至右侧红簇的均值中心（形成锥形束）；`VP ODE` 与 `sub-VP ODE` 几乎原地不动（橙点仍重叠在左侧紫簇上），因为指数型 $\alpha_t$ 在 $t=0$ 处初始速度接近零；`VP ODE (const speed)` 虽然迈出大步，却因沿圆弧初切线斜向上直线外推而严重过冲至红簇正上方空白区。
   - *第 2 行 `N=2`*：`Rectified Flow` 在均匀中点落下一排橙点，第 2 步即完整、准确地覆盖整个右侧红簇；`VP ODE` 与 `sub-VP ODE` 第 1 步停在左侧、第 2 步猛然向上偏飞，依然错过红簇；`VP ODE (const speed)` 沿更细两段折线继续明显偏高过冲。
   - *第 3 行 `N=5`*：`Rectified Flow` 沿笔直水平通道均匀分布 4 个中间橙点簇并精准抵达红簇；`VP ODE` 与 `sub-VP ODE` 多个橙点挤在左侧前半程（$t \lessapprox 0.5$），后半程跨度极大并呈上拱弧形（sub-VP 勉强接近红簇，VP 仍略有偏移）；`VP ODE (const speed)` 橙点沿弧线间距均匀，但因轨迹弯曲在终点仍有轻微上偏。
   - *第 4 行 `N=100`*：步数充足时四种方法均精确到达红簇，但轨迹几何一目了然——`Rectified Flow` 是水平直管，后三种 VP/sub-VP 变体均走出明显的上拱圆弧路径（其中 `VP ODE` 与 `VP ODE (const speed)` 连续轨迹几何完全相同，仅时间参数化不同）。
4. **趋势与核心诊断**：该消融矩阵清晰拆解了两种误差来源：（1）仅把 $\alpha_t$ 改为线性（最右列）能消除“前期原地踏步、后期暴冲”的非均匀步长浪费，但因曲线切线方向不断偏转，在 $N=1, 2$ 时反而导致严重过冲；（2）唯有同时满足直线路径（$\beta_t = 1 - \alpha_t$）与匀速推进（$\alpha_t = t$），才在少步欧拉下无过冲且快速收敛。
5. **正文对应**：直接支撑 Section 2.3.1 *Non-uniform speed* 讨论，并与紧邻的 [Fig6 精读](#fig6) 形成机理闭环。
6. **结论与边界**：即便在最简单的单峰球面高斯传输中，扩散 PF-ODE 的粗步长欧拉误差也远大于 Rectified Flow；需注意 `N=1` 下即使是 1-RF 也仅输出 $\pi_1$ 的条件均值（收敛于一点），覆盖完整方差仍需 $N \ge 2$ 或先经 Reflow/耦合匹配，这与高维图像上 1-RF 在 $N=1$ 变模糊的机理一致。
<a id="fig6"></a>
#### Fig6:
1. **位置与目的**：位于 Section 2.3.1 文本右侧环绕图，英文原题为 $t$ vs. $\alpha_t, \beta_t$ of different methods。用于以函数曲线直接可视化 Eq. (7)–(8) 的时间调度形状，直观解释 [Fig5 精读](#fig5) 中 VP/sub-VP ODE 在 $t \lessapprox 0.5$ 几乎停滞的数学根源。
2. **读法与坐标**：横轴为时间 $t \in [0, 1]$，纵轴为插值系数 $\alpha_t, \beta_t \in [0, 1]$（未截断，刻度清晰标注 $0.0, 0.5, 1.0$）。实线统一表示数据权重 $\alpha_t$，虚线统一表示噪声权重 $\beta_t$；三种颜色区分方法：紫色为 `Rectified Flow`，蓝色为 `VP ODE`，绿色为 `sub-VP ODE`。
3. **逐曲线展开**：
   - *`Rectified Flow`（紫线）*：$\alpha_t = t$ 为从 $(0, 0)$ 到 $(1, 1)$ 的恒定斜率直上升线，$\beta_t = 1 - t$ 为从 $(0, 1)$ 到 $(1, 0)$ 的恒定斜率直下降线，二线对称交于 $(0.5, 0.5)$，任意时刻 $\alpha_t + \beta_t \equiv 1$ 且导数恒常。
   - *`VP ODE`（蓝线）*：$\alpha_t = \exp(-\frac{1}{4}\cdot 19.9(1-t)^2 - \frac{1}{2}\cdot 0.1(1-t))$ 在 $t \in [0, 0.4]$ 几乎贴地平缓（接近 $0$），随后在 $t \in [0.5, 1.0]$ 陡然拉升至 $1$；对应 $\beta_t = \sqrt{1 - \alpha_t^2}$ 在 $t \in [0, 0.5]$ 几乎水平保持在 $1.0$ 附近，直到 $t > 0.6$ 才近乎垂直坠落至 $0$。
   - *`sub-VP ODE`（绿线）*：共享完全相同的 $\alpha_t$（与蓝色实线重合）；$\beta_t = 1 - \alpha_t^2$ 同样在 $t \lessapprox 0.4$ 停留在 $1.0$ 附近，但中后期下降略早且斜率较 VP ODE 稍缓，反映其在 $t \to 1$ 时方差收缩略温和。
4. **趋势与异常**：在 $t \in [0, 0.5]$ 整个前半时间区间内，VP/sub-VP ODE 的 $(\alpha_t, \beta_t)$ 变化幅度微乎其微，绝大多数分布演化全部挤压在后半段 $t \in [0.5, 1.0]$；同时在任一中间时刻（如 $t = 0.7$），$\alpha_t + \beta_t > 1$，偏离直线组合条件。
5. **正文对应**：与 Section 2.3.1 Eq. (7)–(8) 严格一致，直接解释了 [Fig5 精读](#fig5) 中橙点堆积左侧、以及 [Fig10 精读](#fig10) 和 [Fig19 精读](#fig19) 中 sub-VP ODE 直到 $t \approx 0.5\text{–}0.6$ 才浮现清晰图像的共同根源。
6. **结论与边界**：图形化坐实了默认 DDPM/VP 连续时间调度在均匀时间欧拉求解下的低效性；需说明若改用非均匀时间网格或高阶指数积分求解器（如 DPM-Solver [46]、EDM [29]），可部分缓解非均匀速度问题，但仍无法消除由 $\beta_t \neq 1 - \alpha_t$ 引起的路径固有曲率。
<a id="fig7"></a>
#### Fig7:
1. **位置与目的**：位于 Section 5.1（Toy Examples），英文原题为 Rectified flows fitted with neural networks trained with different L2 penalty (left), and kernel estimator with different bandwidth $h$ (right)。用于回答两个实证问题：（1）当把无参数核估计器替换为带训练噪声的全连接神经网络时，矫正与重流是否依然有效；（2）模型平滑度正则（神经网络 L2 权重衰减 vs 核带宽 $h$）如何影响轨迹直度。
2. **读法与颜色注意**：全图共 2 行 $\times$ 6 列。左侧 3 列为 2 隐藏层（每层 64 神经元）全连接神经网络拟合的 `1-Rectified Flow`、`2-Rectified Flow`、`3-Rectified Flow`（上行 `L2 Penalty=0`，下行 `L2 Penalty=0.01`）；右侧 3 列为 Eq. (5) 非参数核估计器拟合的 `1/2/3-Rectified Flow`（上行 $h = 0.01$，下行 $h = 1$）。<font color="#ff0000">图例颜色核对提醒</font>：本图题注中 $\pi_0$ 为红色点（内圈）、$\pi_1$ 为紫色点（外圈），与 [Fig3 精读](#fig3) 颜色对应互换，阅读时应以本图题注为准。
3. **逐项子组（全部四个配置子组）展开**：
   - *左上 `NN-L2=0`（无权重衰减神经网络）*：1-RF 轨迹呈粗糙波浪状且在模态间存在较多杂乱分叉；经 2-RF 与 3-RF 后主体迅速理顺为 6 条外放射线束，但因神经网络对理想分段线性真解存在拟合波动，各束轨迹仍可见轻微弯折与少量毛刺。
   - *左下 `NN-L2=0.01`（增强 L2 正则神经网络）*：即便在 1-RF 阶段，轨迹已显著比 `L2=0` 更光滑整齐；到 2-RF 与 3-RF 时路径笔直度与纯净度明显优于无正则模型，说明增强函数逼近器的平滑性可在重流之外提供额外的“隐式拉直助力”。
   - *右上 `Kernel-h=0.01`（窄带宽核估计器）*：1-RF 清晰展现精确分段改线结构，2-RF 与 3-RF 迅速拉直为锐利直线，仅在极少数孤立点存在窄核导致的局部分叉。
   - *右下 `Kernel-h=1`（宽带宽核估计器）*：1-RF、2-RF、3-RF 的整体轨迹几何与拉直进程和 $h = 0.01$ 几乎完全一致，证实带宽跨越两个数量级（$100\times$）对结果极不敏感。
4. **趋势与对比**：神经网络即使有拟合误差，2–3 轮重流仍稳健产生高度笔直的流；而相比核估计器对带宽的鲁棒性，神经网络的轨迹光滑度对权重衰减（平滑正则）较为敏感。
5. **正文对应**：直接验证 Section 5.1 中“核估计器对 $m, h$ 不敏感（故默认取 $h=1, m=100$）”以及“增强神经网络 L2 平滑正则可额外辅助拉直”的实证发现。
6. **结论与边界**：该发现对高维神经网络训练具有实用启发（如图像翻译中采用 weight decay 0.1）；但在高维图像上过强 L2 正则可能导致欠拟合、损害生成细节，本图仅在 2 层 64 宽 MLP 的二维玩具问题中观察到该趋势，高维权衡未在正文做专门消融。
<a id="table1"></a>
#### Table1:
1. **位置与目的**：位于 Section 5.2（Unconditioned Image Generation），英文原题为 *Results on CIFAR10 unconditioned image generation*。是全篇最核心的定量基准评测表，系统回答两方面问题：（a）在严格同架构（DDPM++ U-Net）控制变量下，Rectified Flow 与 VP/sub-VP ODE/SDE 在单步生成与完整求解下的全面优劣；（b）跨架构横向对照下，本文单步与全步生成在既有 GAN、U-Net GAN、蒸馏 ODE 与扩散 SDE 文献中的真实水平。
2. **读法、指标与比较协议**：表分左右两子表——`(a) Results using the DDPM++ architecture`（严格同架构、同开源代码库 Song et al. [73] 公平对照）与 `(b) Recent results with different architectures reported in literature`（文献报告参考，含不同骨干网络、额外数据增强 ADA/DiffAug 等）。列头统一为 `Method`、`NFE`（$\downarrow$，主网络前向评估次数，对 ODE/SDE 即离散步数 $N$）、`IS`（$\uparrow$，图像质量）、`FID`（$\downarrow$，图像分布距离）、`Recall`（$\uparrow$，按 [38] 口径的生成多样性）。括号内斜体数值表示对应方法经单步蒸馏 `(+Distill)` 后的指标；粗体标示各子分组内的最优值；`-` 表示原文献未报告（StyleGAN-XL 未报 IS）。
3. **逐子表分组展开**：
   - **子表 `(a)`（DDPM++ 同架构严格对照，三大分组）**：
     - **分组一：ODE One-Step Generation**（Euler solver, $N=1$，括号内为 `+Distill`）：未蒸馏时，1-RF（IS 1.13 / FID 378 / Recall 0.0）与 VP ODE（451）、sub-VP ODE（451）均基本失效；经 1 轮重流后 **2-RF 跃升至 IS 8.08 / FID 12.21 / Recall 0.34**，3-RF 进一步达 **IS 8.47 / FID 8.15 / Recall 0.41**。施加单步蒸馏后，1-RF (+Distill) 取得该组最高 IS（**9.08**，FID 6.18，Recall 0.45）；**2-RF (+Distill) 取得最低 FID（4.85，IS 9.01，Recall 0.50）**；**3-RF (+Distill) 取得最高 Recall（0.51，FID 5.21，IS 8.79）**。三者均大幅领先同架构蒸馏的 VP ODE（FID 16.23，Recall 0.29）与 sub-VP ODE（FID 14.32，Recall 0.35）。
     - **分组二：ODE Full Simulation**（RK45 自适应 $N$）：**1-RF 以最少步数（127 NFE）包揽该组全部三项第一：IS 9.60、FID 2.58、Recall 0.57**，全面压制 VP ODE（140 NFE，FID 3.93，Recall 0.51）与 sub-VP ODE（146 NFE，FID 3.16，Recall 0.55）。但 2-RF（110 NFE，FID 3.36，Recall 0.54）与 3-RF（104 NFE，FID 3.96，Recall 0.53）虽然 NFE 持续下降（流更直），质量与多样性却逐轮退化。
     - **分组三：SDE Full Simulation**（Euler solver, $N=2000$）：VP SDE（2000 NFE，IS 9.58，FID 2.55，Recall 0.58）与 sub-VP SDE（2000 NFE，IS 9.56，FID 2.61，Recall 0.58）在付出约 $16\times$ 计算步数后，结果与 127 NFE 的 1-RF（FID 2.58，Recall 0.57）基本持平。
   - **子表 `(b)`（文献跨架构参考，五大分组）**：
     - *GAN One-Step*：StyleGAN-XL（FID 1.85，Recall 0.47）与 StyleGAN2+ADA（FID 2.92，Recall 0.49）在 FID 上仍显著领先 2-RF (+Distill) 的 4.85，但 Recall 全部低于 2-RF (+Distill) 的 0.50 与 3-RF (+Distill) 的 0.51；StyleGAN2 无 ADA（FID 8.32，Recall 0.41）与 StyleGAN2+DiffAug（FID 5.79，Recall 0.42）则双双弱于 2-RF (+Distill)。
     - *GAN with U-Net One-Step*：采用与本文相近 U-Net 结构的 TDPM ($T=1$, FID 8.91, Recall 0.46) 与 Denoising Diffusion GAN ($T=1$, FID 14.6, Recall 0.19) 均大幅落后于 2-RF (+Distill)（FID 4.85, Recall 0.50），甚至不如未蒸馏的 3-RF（FID 8.15）。
     - **ODE One-Step**（$N=1$）：DDIM Distillation（FID 9.36, Recall 0.51）FID 接近本文两倍；NCSN++ (VE ODE) 即使蒸馏后仍彻底崩溃（FID 254, Recall 0.0）。
     - *ODE/SDE Full Simulation*：NCSN++ VE ODE（176 NFE, FID 5.38, Recall 0.56）弱于 1-RF；DDPM（1000 NFE, FID 3.21, Recall 0.57）弱于 1-RF；NCSN++ VE SDE（2000 NFE, FID 2.38, Recall 0.59）为全表扩散上限，但耗时约 $16\times$。
4. **趋势、权衡与不利证据**：表格清晰暴露两条核心权衡：（1）**少步提速 vs 满步精度退化**——Reflow 次数从 1 增至 3 时，$N=1$ 未蒸馏 FID 从 378 狂降至 8.15，RK45 所需 NFE 从 127 降至 104，但 RK45 最终 FID 却从 2.58 恶化至 3.96、Recall 从 0.57 降至 0.53，证实速度场逼近误差随重流轮次累积；（2）**蒸馏组合的收益分化**——2-RF (+Distill) 达到最佳 FID（4.85），而 3-RF (+Distill) 的 FID 反升至 5.21（仅 Recall 略升 0.01），说明过多重流后的误差累积会限制蒸馏上限。
5. **正文对应与口径核查**：完全支撑 Section 1、Section 5.2 主结论；核查 Appendix A 需特别补充一项影响公平比较的隐藏协议——CIFAR-10 单步蒸馏（`+Distill`）将 $L_2$ 损失替换为了 **LPIPS 感知损失**，且每轮重流额外生成了 400 万对样本微调 300k 步。同时表题注明本文未采用 ADA 数据增强，对比 StyleGAN2+ADA 时架构与数据增强协议均不同。
6. **结论与边界**：确凿证明 Rectified Flow 在同架构下无论是满步求解（127 NFE 追平 2000 NFE SDE）还是单步生成（4.85 FID / 0.51 Recall 领先既有单步扩散/流及 U-Net GAN）均具突出优势；但该定量证据仅在 CIFAR-10（$32\times 32$ 无条件生成）上建立，且单步最优 FID 依赖 LPIPS 蒸馏而非纯最小二乘单步欧拉。
<a id="fig8"></a>
#### Fig8:
1. **位置与目的**：位于 Section 5.2，英文原题为 (a) Results of rectified flows and (sub-)VP ODE on CIFAR10 with different number $N$ of Euler discretization steps. (b) The FID and recall during different reflow and training steps。以连续曲线补全 [Table1 精读](#table1) 仅展示 $N=1$ 与 RK45 两端点的不足，完整刻画质量与多样性随步数 $N$ 及重流训练迭代步的动态演化。
2. **读法与坐标尺度**：
   - *`(a)` 左右两小图*：横轴均为 `Number of Steps (log)`（对数坐标，$N$ 从 $1$ 至 $1000$）；左图纵轴为 `FID (log)`（对数坐标，显示窗口约 $2.6$ 至 $11$，超出上界的差结果被裁出图外），右图纵轴为线性 `Recall`（截断窗口约 $0.40$ 至 $0.58$）。顶部图例含 8 条曲线与 3 个单步五角星：`sub-VP ODE`（粉圆）、`VP ODE`（橙圆）、`VE ODE`（蓝圆）、`sub-VP SDE`（粉叉虚线）、`VP SDE`（橙叉虚线）、`1-Rectified Flow`（绿圆）、`2-Rectified Flow`（红圆）、`3-Rectified Flow`（紫蓝圆），以及 $N=1$ 处的 `1/2/3-Distilled`（绿/红/紫蓝五角星）。
   - *`(b)` 左右两小图*：横轴均为 `Number of Training Iterations`（$\times 10^4$，从 $0$ 至 $60$），两条红色竖虚线在 $0$ 与 $30\times 10^4$ 处标注 `Reflow`；左图纵轴 `FID (log)`（约 $4$ 至 $22$），右图纵轴 `Recall`（约 $0.27$ 至 $0.53$）。橙线为 `2-Rectified Flow`（$0\text{–}30\times 10^4$ 步），紫蓝线为 `3-Rectified Flow`（$30\text{–}60\times 10^4$ 步）；圆圈、方块、叉号分别代表用 $N = 1, 2, 3$ 步欧拉评测。
3. **逐子图展开**：
   - *`(a)` 步数-指标权衡曲线*：在极少步区（$N = 1\text{–}10$），仅 2-RF 与 3-RF 落入可用区间（$N=1$ FID 分别为 12.21 与 8.15，$N=5\text{–}10$ 即降至约 $4\text{–}5$），而 1-RF 要到 $N \approx 10\text{–}20$ 才跌破 FID 10，sub-VP ODE 需 $N \approx 40$、VP ODE 需 $N \approx 100$、VE ODE 需 $N \approx 500$、VP/sub-VP SDE 需 $N \ge 200\text{–}500$ 才进入图内窗口。单步处三颗星（`2-Distilled` 红星 FID 4.85 最低、`3-Distilled` 紫星 Recall 0.51 最高）大幅突破纯欧拉单步曲线。关键交叉点位于 $N \approx 50\text{–}80$：超过此步数后，`1-Rectified Flow`（绿线）反超 2-RF 与 3-RF，在 $N=1000$ 达最低 ODE FID（约 2.6）与最高 ODE Recall（约 0.57），而 2-RF 与 3-RF 在 $N \ge 20$ 后即早早趋平（受跨轮误差下限锁死）。
   - *`(b)` 重流训练动态曲线*：在 $0$ 步触发第一次 `Reflow`（进入 2-RF 训练）瞬间，$N=1, 2, 3$ 三条曲线的 FID 全部剧烈跳水、Recall 剧烈攀升，并在前 $10\times 10^4$ 步内完成绝大部分收益（随后 $10\text{–}30\times 10^4$ 步缓慢平台化）；在 $30\times 10^4$ 步触发第二次 `Reflow`（进入 3-RF 训练）瞬间，$N=1$ 曲线再次出现显著台阶式跃升（FID 从约 12 降至 8，Recall 从 0.34 跃升至 0.41），而 $N=2, 3$ 的边际改进幅度已明显收窄，展示重流收益随轮次递减。
4. **趋势与异常核查**：`(a)` 存在显著的 `1-RF` vs `2/3-RF` 性能交叉（$N \lessapprox 80$ 重流占优，$N \gtrapprox 80$ 1-RF 占优），提醒部署时须依推理预算选择流阶数；`(b)` 曲线在 $30\times 10^4$ 步后的平台化现象说明单轮重流无需无限训练，但离线生成 400 万对数据并微调 300k 步仍是显著成本。另需留意 `(a)` 纵轴采用对数尺度与截断范围，放大了低 FID 区（3–6）视觉间距。
5. **正文对应**：精确对应 Section 5.2 *Results on few and single step generation* 关于 $N \lessapprox 80$ 改善、大步数因估计误差累积退化及每轮重流带来台阶式改善的论述，并与 [Table1 精读](#table1) (a) 数据逐点一致。
6. **结论与边界**：提供全篇最有说服力的效率-精度帕累托前沿证据；但仅针对最朴素的均匀步长一阶欧拉求解器（未与结合 DPM-Solver/Heun 等高阶求解器的 VP/EDM 对比，也未给出多次随机种子误差条）。
<a id="fig9"></a>
#### Fig9:
1. **位置与目的**：位于 Section 5.2 右侧环绕图，英文原题为 *The straightening effect on CIFAR10. Left: the straightness measure on different reflow steps and training iterations. Right: trajectories of randomly sampled pixels following 1- and 2-rectified flow*。用于将二维玩具的拉直验证（[Fig3 精读](#fig3)）推广至真实高维图像分布（CIFAR-10，$d = 3072$），同时从定量指标与像素级轨迹双视角验证 Reflow 的拉直效应。
2. **读法与坐标核查**：
   - *`Left`（直线度演化曲线）*：横轴为 `Number of Training Iterations`（$\times 10^4$，$0$ 至 $60$），两条红色竖虚线在 $0$ 与 $30$ 处标 `Reflow`；纵轴为 `Straightness`（Eq. (3) 的经验估计值，或按维度平均后的尺度），<font color="#ff0000">轴截断核查</font>：纵轴并非从 $0$ 起步，而是高度截断在约 `0.0565` 至 `0.0615` 区间！绿色单点位于 $0$ 处代表 `1-Rectified Flow`（约 `0.0612`），橙线为 `2-Rectified Flow`（$0\text{–}30\times 10^4$），紫蓝线为 `3-Rectified Flow`（$30\text{–}60\times 10^4$）。
   - *`Right`（随机像素值轨迹对比）*：并排两小图分别为 `1-Rectified Flow`（左）与 `2-Rectified Flow`（右），横轴为时间 $t \in [0, 1]$，纵轴为 `Pixel Value`（未标具体数值刻度），多条彩色折线追踪同一批随机抽取像素随时间演化的值轨迹。
3. **逐子图展开**：
   - *`Left`*：进入 2-RF 训练后，直线度从 `0.0612` 持续单调下降至 300k 步时的约 `0.0581`；进入 3-RF 训练后进一步跌至 350k–400k 步时的约 `0.0569`，在 500k 步出现轻微反弹（约 `0.0575`）后于 600k 步回落至约 `0.0568`。
   - *`Right`*：`1-Rectified Flow` 下多条像素轨迹在 $t \in [0, 1]$ 间呈现明显弯折与曲率起伏；经过 1 轮重流进入 `2-Rectified Flow` 后，几乎所有彩色像素轨迹均化为近似直线的单调斜线段。
4. **趋势与审慎异常观察**：本图有两个关键阅读细节：（1）`Left` 图纵轴严重截断（仅展示 `0.057` 到 `0.061`），表面上看下降幅度极陡，实则数值相对降幅约为 $7\%$（从 `0.0612` 至 `0.0568`），且绝对值并未像二维玩具 [Fig3 精读](#fig3) (d) 那样趋近 $0$——这既可能源于高维空间速度场估计噪声残留，也说明原文未注明该值是否做过逐像素维度归一化或具体统计口径；（2）即便数值降幅看似温和，结合 `Right` 图与 [Fig8 精读](#fig8) (a) 可知，它已足以将 $N=1$ FID 从 378 骤降至 12.21，反映高维像素空间的轻微弯曲就能导致单步欧拉严重失真。
5. **正文对应**：对应 Section 5.2 *Reflow straightens the flow*（注：原文该句遗留编辑笔误写作 `decreases improves the straightness`），衔接 [Fig10 精读](#fig10) 的视觉外推验证。
6. **结论与边界**：定性与定量共同证实 Reflow 在 CIFAR-10 上有效拉直高维轨迹，但纵轴截断与缺少归一化口径说明限制了跨论文绝对数值可比性，且 3-RF 训练中段的轻微反弹提示有限样本与 SGD 随机性会带来非单调波动。
<a id="fig10"></a>
#### Fig10:
1. **位置与目的**：位于 Section 5.2，英文原题为 Sample trajectories $z_t$ of different flows on the AFHQ Cat dataset, and the extrapolation $\hat{z}_1^t = z_t + (1 - t)v(z_t, t)$ from different $z_t$。旨在 $256 \times 256$ 高清图像生成任务中，通过对比真实中间态 $z_t$ 与单步切线终端外推图 $\hat{z}_1^t$ 随时间 $t$ 的稳定性，直观可视化 1-RF、2-RF 与 sub-VP ODE 的路径直度差距。
2. **读法与四模块布局**：全图分为四个区域，所有三个模型共享完全相同的初始高斯随机种子：左上为外推几何示意图 `Schematic`；右上为 `1-Rectified Flow`；左下为 `sub-VP ODE`；右下为 `2-Rectified Flow`。每个模型模块含上下两行图——上行是真实 ODE 中间状态 $z_t$，下行是沿当时瞬时速度直线外推至 $t=1$ 的预测终图 $\hat{z}_1^t = z_t + (1 - t)v(z_t, t)$；底部为带刻度的单调时间轴 $t$。
3. **逐项（全部四个子模块）展开**：
   - **左上 `Schematic`**（外推几何示意图）：横轴时间 $t$（$0$ 至 $1$），纵轴状态 $z_t$。蓝色实线展示弯曲轨迹从绿点 $z_0$ 经蓝点 $z_t$ 抵达红点 $z_1$；蓝色虚线箭头从 $z_t$ 沿切线方向直线延伸至 $t=1$ 得到紫点 $\hat{z}_1^t$，橙色竖虚线标出外推偏差 $\|\hat{z}_1^t - z_1\|$。轨迹越直，该橙色偏差在任意 $t$ 处越趋于零。
   - **右上 `1-Rectified Flow`**（时间刻度 $t = 0, 0.01, 0.025, 0.1, 0.5, 1$）：上行 $z_t$ 在 $t \le 0.1$ 视觉上仍以高频噪声为主，到 $t=0.5$ 浮现猫脸轮廓，$t=1$ 成为清晰深灰猫；下行 $\hat{z}_1^t$ 在 $t=0, 0.01$ 时高度模糊呈红褐影，$t=0.025$ 现出清晰轮廓，$t=0.1$ 已出现锐利猫眼与毛色（但色调与细节仍在微调），$t=0.5$ 几乎定型。这表明 1-RF 虽然早期仍弯曲，但比传统扩散提早得多就锁定了主体结构。
   - **左下 `sub-VP ODE`**（时间刻度 $t = 0.4, 0.6, 1$）：即便推迟到 $t = 0.4$，上行 $z_t$ 与下行 $\hat{z}_1^t$ 依然充满大量噪点且轮廓朦胧，直到 $t = 0.6$ 外推图 $\hat{z}_1^t$ 才变清晰（呼应 [Fig6 精读](#fig6) 中 $\alpha_t$ 后期才启动的滞后特性）。同时因耦合不同，同一随机种子生成了一只不同姿态与灰白花纹的猫。
   - **右下 `2-Rectified Flow`**（时间刻度 $t = 0, 0.01, 0.025, 0.1, 0.5, 1$）：上行 $z_t$ 与 1-RF 一样沿线性插值边缘规律逐步去噪；而下行 $\hat{z}_1^t$ 从最起点 $t = 0$ 开始就已经是清晰完整、毛色与眼神细节齐全的最终灰猫，历经 $t = 0.01, 0.025, 0.1, 0.5, 1$ 六个时刻几乎肉眼难辨变化，直观证明 $\hat{z}_1^t$ 近乎与时间 $t$ 无关、整条高维生成轨迹近乎完美直线。
4. **趋势与对比**：三组对比层层递进：`sub-VP ODE` 须等到 $t \approx 0.6$ 才看清终点，`1-RF` 提前到 $t \approx 0.1$，`2-RF` 则在起点 $t = 0$ 一步到位。注意 $z_t$ 行在 1-RF 与 2-RF 中均在 $t \le 0.1$ 充满噪声，说明“轨迹变直”改变的是速度方向的一致性而非破坏每时刻的边缘含噪分布 $\mathrm{Law}(Z_t) = \mathrm{Law}(X_t)$！
5. **正文对应**：直接支撑 Section 5.2 *Reflow straightens the flow* 与终端外推公式 $\hat{z}_1^t = z_t + (1-t)v(z_t, t)$，并与附录 CIFAR-10 同类对照 [Fig19 精读](#fig19) 相互印证。
6. **结论与边界**：以极其直观的视觉证据展示 2-RF 在 $256 \times 256$ 高清图像上的近似直线特性；局限在于仅展示单一种子案例，且未在 $256 \times 256$ 分辨率上附带定量直线度 $S(\boldsymbol{Z})$ 或 FID 数值。
<a id="fig11"></a>
#### Fig11:
1. **位置与目的**：位于 Section 5.2（*High-resolution image generation*），英文原题为 Examples of $256 \times 256$ images generated by 1-rectified flow。用于展示纯 ODE 最小二乘训练的 Rectified Flow 能否直接扩展至多种不同场景类型的 $256 \times 256$ 高分辨率无条件图像生成。
2. **读法与版面**：横向并排 4 个数据集子面板 `(A)`、`(B)`、`(C)`、`(D)`，每个面板内含 $2 \times 2$ 共 4 张独立生成的 $256 \times 256$ 图像样例，全部由 1-rectified flow 从 $\pi_0 = \mathcal{N}(0, I)$ 采样生成（正文未写明此处具体使用的求解器是 RK45 还是多步欧拉）。
3. **逐项子图（全部四个面板）展开**：
   - **`(A)` LSUN Church**：生成 4 座建筑风格迥异的户外教堂（白色尖塔教堂、多金顶圆穹顶教堂、石砌哥特教堂、对称立面教堂），蓝天白云背景自然，屋顶与钟楼几何结构规整。
   - **`(B)` CelebA HQ**：生成 4 张不同性别、肤色、发型与表情的近景人像，面部五官对称自然、光影过渡协调。
   - **`(C)` LSUN Bedroom**：生成 4 间不同视角与装潢风格的卧室室内图，床具、窗帘、台灯与墙面透视关系连贯。
   - **`(D)` AFHQ Cat**：生成 4 只毛色与品种各异的猫脸特写（橘猫、长毛波斯猫、黑白猫、虎斑猫），眼神灵动、胡须与毛发纹理细腻。
4. **视觉质量与局限核查**：16 张样例整体清晰度与多样性高，未见明显模式坍塌；细部观察可见 `(B)` CelebA HQ 背景与衣领处有轻微柔和化，属高分辨无条件扩散/流生成常见现象。
5. **正文对应**：直接支撑 Section 5.2 *High-resolution image generation* 关于跨四个高分辨数据集均能生成高质量图像的论述，并与附录潜空间插值 [Fig17 精读](#fig17) 共用同四套高分辨模型。
6. **结论与边界**：提供多领域 $256 \times 256$ 可扩展性的定性直观证据；<font color="#ff0000">关键证据边界</font>是正文与附录均未报告这四个 $256 \times 256$ 数据集上的 FID、IS、Recall 定量分数、具体采样 NFE 或采样是否经过筛选（cherry-picking），因此无法定量比较其与同分辨率扩散/GAN 基线的差距。
<a id="fig12"></a>
#### Fig12:
1. **位置与目的**：位于 Section 5.2，英文原题概述为 *An example of image editing using 1-rectified flow*。用于验证 Section 4 中提出的 ODE 核心优势之一——<font color="#ff0000">时间可逆性与语义平滑的高斯潜空间</font>：将人工拼接的非自然图像反演至潜空间、提高先验似然后正向还原，实现无需额外编辑训练的图像融合修复。
2. **读法与三区域布局**：全图以虚线分隔为左侧输入/重建区与右侧上下两行编辑对比区。左侧 2 $\times$ 2 分别为 `Image 1`（深棕色虎斑猫）、`Image 2`（白猫）、`Crossover`（将 Image 1 上半部分与 Image 2 下半部分直接硬拼接构成的含明显水平断层图 $z_1$）与 `Reconstruction`（将 $z_1$ 反向积分至 $z_0$ 再正向积分还原，检验可逆保真度）。右侧两行按收缩系数 $\alpha \in \{0.9, 0.8, 0.7, 0.6, 0.5\}$ 从左到右展示正向生成图 $z'_1$：上行为确定性缩放 $z'_0 = \alpha z_0$，下行为随机 Langevin 扰动 $z'_0 = \alpha z_0 + \sqrt{1 - \alpha^2}\xi$（$\xi \sim \mathcal{N}(0, I)$）。
3. **逐项子块展开**：
   - **左侧 `Inputs-Crossover-Recon`**：`Crossover` 在猫眼下方出现生硬的横切拼接线与毛色突变；`Reconstruction` 几乎逐像素还原了带横切线的拼接图，证明 1-RF 的双向 ODE 积分具有极高精确可逆性。
   - **右上 `Deterministic-row`**（$z'_0 = \alpha z_0$）：随着 $\alpha$ 从 $0.9$ 递减至 $0.5$，潜码向标准高斯高密度原点收缩，拼接横缝在 $\alpha = 0.8\text{–}0.7$ 处自然弥合，融合出一只额头棕斑、脸颊雪白的双色猫；但当 $\alpha$ 进一步降至 $0.6, 0.5$ 时，猫毛高频纹理明显变得过度平滑、质感发塑料感（验证向原点收缩损失典型球壳方差，亦与 [Fig18 精读](#fig18) (c) 一致）。
   - **右下 `Stochastic-Langevin-row`**（$z'_0 = \alpha z_0 + \sqrt{1 - \alpha^2}\xi$）：因引入高斯不变核噪声保持典型球壳范数，拼接缝在 $\alpha = 0.8\text{–}0.7$ 顺滑消失的同时，直至 $\alpha = 0.5$ 依然保持极其锐利真实的毛发纹理与鼻眼质感；代价是随着 $\alpha$ 减小，随机成分 $\sqrt{1 - \alpha^2}\xi$ 增强，与原始拼接图的精确五官对齐度有所放松。
4. **趋势与机制对比**：上下两行清晰呈现高维高斯潜空间编辑的经典权衡——纯确定性收缩 $z'_0 = \alpha z_0$ 忠实贴近原结构却引入高频过度平滑；保方差随机扰动 $z'_0 = \alpha z_0 + \sqrt{1 - \alpha^2}\xi$ 维持真实纹理细节却随 $\alpha$ 降低逐渐引入随机变化。
5. **正文对应**：直接支撑 Section 5.2 末段与潜码编辑公式推导，并呼应 Section 4 关于纯 ODE 可逆潜空间优于随机 SDE 耦合的论述。
6. **结论与边界**：演示了 1-RF 零额外训练执行图像修复/融合的能力；局限为仅给出单组猫脸拼接样例，未说明此处反演与前向积分所用的求解器步数（RK45 或欧拉 $N$），也未与 SDEdit [50] 等扩散编辑基线定量或定性对照。
<a id="fig13"></a>
#### Fig13:
1. **位置与目的**：位于 Section 5.3（Image-to-Image Translation），英文原题为 Samples of 1-rectified flow simulated with $N = 100$ Euler steps between different domains。用于展示基于特征加权损失 Eq. (20) 训练的 1-rectified flow 在无配对条件下双向跨图像域迁移的视觉效果与风格多样性。
2. **读法与四面板布局**：横向 4 个任务面板 `(A)`–`(D)`，每个面板由 2 列 $\times$ 2 行构成：上行 2 张为来自测试集（20% 留出集，$512 \times 512$）的源域输入图像，下行对应位置 2 张为经 1-rectified flow（$N = 100$ 均匀欧拉步）翻译出的目标域结果。
3. **逐项子图（全部四个面板）展开**：
   - **`(A)` Cat** $\to$ **Wild Animals**：左列橘白猫保持原朝向与头部轮廓迁移为棕黄色美洲狮/母狮；右列灰虎斑猫保留耳位与正面构图迁移为斑纹细腻的豹/猎豹。
   - **`(B)` Wild Animals** $\to$ **Cat**：左列雪豹迁移为神态相似的银灰虎斑家猫；右列红狐迁移为同姿态的棕白三花家猫，成功实现逆向风格转换。
   - **`(C)` MetFace** $\to$ **CelebA Face**：左列古典油画女性肖像迁移为现代彩色摄影微笑女性，保留脸型、发际与光影；右列灰白大理石雕像半身像迁移为写实彩色金发男性照片，成功将材质从石雕转换为真实皮肤与毛发。
   - **`(D)` CelebA Face** $\to$ **MetFace**：左列现代男性照片迁移为暖调古典油画人像，保留五官与视线方向；右列微笑女性照片迁移为泛白复古肖像画/素描风格，但细看面部质感略显粗糙粉化、边缘略硬，呈现一定的风格伪影。
4. **趋势与边界观察**：同一套无对抗网络算法能够同时处理动物跨物种与写实-艺术人脸的双向迁移，输出在姿态与构图上保持良好身份对应；但 `(D)` 右列表明在跨模态差异大（高对比度摄影 $\to$ 仅含 1,336 张样本的 MetFace 艺术画集）时，视觉保真度相对不稳定。
5. **正文对应**：支撑 Section 5.3 *Results* 及 Eq. (20) 风格特征加权损失的实际效果，超参细节见 Appendix A（batch size 4、1,000 epochs、AdamW）。
6. **结论与边界**：展示 1-RF 在 $512 \times 512$ 无配对域迁移上的可行性；但仅提供 8 对定性样例，缺乏 FID/KID/身份保持 LPIPS 定量评价，也缺乏去除 Eq. (20) 特征加权（退回 Eq. (1)）的消融对比。
<a id="fig14"></a>
#### Fig14:
1. **位置与目的**：位于 Section 5.3，英文原题为 Samples of results of 1- and 2-rectified flow simulated with $N = 1$ and $N = 100$ Euler steps。用于直接对比 1 轮重流（Reflow）在无配对 $512 \times 512$ 图像翻译（MetFace $\to$ AFHQ Cat）中对单步欧拉推理（$N = 1$）质量的决定性提升。
2. **读法与版面**：2 行 $\times$ 5 列对比表。每行对应一张 MetFace 测试集古典人像输入；5 列依次为 `Initialization`（源域输入）、`1-Rectified Flow (N=100)`、`2-Rectified Flow (N=100)`、`1-Rectified Flow (N=1)` 与 `2-Rectified Flow (N=1)`。
3. **逐行（全部两行）展开**：
   - **`row1`（卷发红晕男童油画 → 猫）**：在 $N=100$ 下，1-RF 与 2-RF 均生成清晰锐利的橘白小猫，且高度保留原画姿态、深色背景甚至连脸颊左侧一抹红晕都被自然映射为猫脸上的小色斑。切至单步 $N=1$ 后，`1-Rectified Flow` 严重模糊失真，呈现五官重叠的人猫模糊影；而 `2-Rectified Flow` 在仅 $N=1$ 步下依然产出眼睛清亮、胡须与耳朵轮廓分明、构图与 $N=100$ 高度一致的橘白猫（仅毛发锐度略柔和于 $N=100$）。
   - **`row2`（佩戴蓝色缎带发饰的女子油画 → 猫）**：在 $N=100$ 下，1-RF 与 2-RF 均成功将人脸转换为佩戴完全相同蓝色缎带发饰的白橘花猫。切至 $N=1$ 后，`1-Rectified Flow` 退化为边缘虚化的半人半猫重影；`2-Rectified Flow` 在 $N=1$ 下完整保留了清晰蓝色头饰、猫眼与胡须，视觉质量大幅超越 1-RF。
4. **趋势与细节核查**：对比第 2 列与第 3 列（同为 $N=100$），1-RF 与 2-RF 产出的猫高度一致，说明重流保持了语义对应关系；对比第 4 列与第 5 列（同为 $N=1$），1-RF 失败而 2-RF 清晰可用，直接将拉直效应从高斯生成延伸至跨图像域迁移。同时肉眼对比第 3 列（2-RF, $N=100$）与第 5 列（2-RF, $N=1$），可见 $N=1$ 仍有轻微对比度偏淡与细微毛发柔化，表明单轮重流后轨迹“近直”而非绝对零误差。
5. **正文对应**：直接支撑 Section 5.3 关于“1 轮重流使 2-RF 在图像翻译上仅需单步欧拉即可返回良好结果”的主张，并与 [Fig1 精读](#fig1) 下两行形成呼应。
6. **结论与边界**：有力展示了重流加速在跨图像域迁移上的定性优势；但仅展示了 2 个 MetFace $\to$ Cat 样例，未呈现单步蒸馏结果及定量指标，也未说明 $512 \times 512$ 图像翻译中 1 轮重流生成了多少离线样本对。
<a id="fig15"></a>
#### Fig15:
1. **位置与目的**：位于 Section 5.3，英文原题作 (a) Samples of trajectories $z_t$ of 1- and 2-rectified flow for transferring between different domains（注：原题注文字前漏写对 `(b)` 的说明，实际图下包含 `(a)` 与 `(b)` 两个并列子标题）。旨在可视化图像域迁移沿时间 $t \in [0, 1]$ 的连续演化轨迹，检验渐进平滑性与 1-RF、2-RF 路径差异。
2. **读法与双子图布局**：全图左右分为 `(a)` 与 `(b)` 两半，底部均有从 $t = 0$ 到 $t = 1$ 的水平时间轴，每行等间隔抽取 6 帧状态 $z_t$。
3. **逐子图展开**：
   - **`(a)` 1-rectified flow between different domains**（左半部 4 行）：从上到下依次演示四类不同跨域轨迹——第 1 行家猫平滑变为野猫/美洲狮，第 2 行豹/野猫平滑变为虎斑家猫，第 3 行黑白古典女像平滑上色并写实化为 CelebA 女性照片，第 4 行戴眼镜现代男性照片平滑迁移为绘画风格人像。四条轨迹均在保留头部朝向与构图的同时渐进切换纹理与域属性。
   - **`(b)` 1- and 2-rectified flow for MetFace** $\to$ **Cat**（右半部 4 行，分成上下两组 `1-Rectified Flow` vs `2-Rectified Flow` 对照）：上组对年轻男性卷发油画分别展示 1-RF（第 1 行）与 2-RF（第 2 行）的 6 帧演化；下组对灰发古典女性肖像分别展示 1-RF（第 3 行）与 2-RF（第 4 行）的 6 帧演化。两组对照显示 1-RF 与 2-RF 最终落点猫脸高度一致，而 2-RF 从第 2–3 帧起即以更均匀、线性的像素/结构混合速度向目标猫脸过渡。
4. **趋势与异常观察**：所有轨迹中间帧均无突兀跳变或崩坏，印证了线性插值边缘保持特性；但在 `(a)` 第 4 行（戴眼镜男 $\to$ MetFace）的最终帧可见眼眶与眼镜框处略显粗糙变形，说明复杂局部配饰（眼镜）在小样本艺术画域中仍具迁移挑战。
5. **正文对应**：呼应 Section 5.3 *Results*，并与附录 [Fig21 精读](#fig21) 的大规模轨迹图集形成从精选到扩展的衔接。
6. **结论与边界**：直观呈现了域迁移的连续平滑演化；但仅用 6 帧视觉序列定性展示，未提供像素级直线度曲线或中间帧伪影统计。
<a id="table2"></a>
#### Table2:
1. **位置与目的**：位于 Section 5.4（Domain Adaptation），英文原题为 *The accuracy of the transferred testing data using different methods, on the OfficeHome and DomainNet dataset. Higher accuracy means the better performance*。旨在将 Rectified Flow 的验证从像素生成/翻译进一步拓展到潜特征空间的判别式分类迁移，检验其在标准域偏移基准上的分类准确率（$\uparrow$）。
2. **读法、行列与协议核查**：表共 8 列：首列 `Method` 为数据集名称，随后 6 列为六种主流基线算法（`ERM`、`IRM`、`ARM`、`Mixup`、`MLDG`、`CORAL` [Deep CORAL]），末列以竖线分隔给出 `Ours`（在预训练分类器最后一层潜特征空间上用 DDPM++ 训练、$N = 100$ 均匀欧拉步推理的 1-rectified flow）。两行分别报告 `OfficeHome`（4 域、65 类）与 `DomainNet`（6 域、345 类）的测试准确率均值与标准误（$\pm$ 数值），粗体标出每行最优（或误差范围内并列最优）。
3. **逐行数据展开与分组比较**：
   - **`OfficeHome` 行**：基线中 `IRM`（$64.3 \pm 2.2$）与 `ARM`（$64.8 \pm 0.3$）低于朴素 `ERM`（$66.5 \pm 0.3$），`MLDG`（$66.8 \pm 0.6$）略高于 `ERM`，`Mixup`（$68.1 \pm 0.3$）与 `CORAL`（$68.7 \pm 0.3$）表现最强；`Ours` 取得全行最高 $69.2 \pm 0.5$（相对 `ERM` 提升 $+2.7$ 个百分点，超越次优 `CORAL` $+0.5$ 个百分点）。
   - **`DomainNet` 行**：`IRM`（$33.9 \pm 2.8$）、`ARM`（$35.5 \pm 0.2$）与 `Mixup`（$39.2 \pm 0.1$）均低于 `ERM`（$40.9 \pm 0.1$），`MLDG`（$41.2 \pm 0.1$）与 `CORAL`（$41.5 \pm 0.2$）领先；`Ours` 取得 $41.4 \pm 0.1$，与 `CORAL` 的 $41.5 \pm 0.2$ 在误差区间内持平，两者在原表中均被加粗标记。
4. **趋势与重要协议审视**：本表存在两处必须明确界定的<font color="#ff0000">比较协议边界</font>：（1）`ERM`、`IRM`、`Mixup`、`MLDG`、`CORAL` 在 DomainBed [20] 中通常作为**域泛化**（Domain Generalization, DG）方法评测（训练时不接触目标测试域样本），而本文 Rectified Flow 是直接学习“未知测试域 $\pi_0 \to$ 训练域 $\pi_1$”的分布传输（实质依赖访问无标签目标测试域特征分布，更接近**无监督域自适应** UDA 设定），因此与纯 DG 基线直接对比时存在额外目标域无标签数据信息利用；（2）正文未说明预训练骨干具体型号（如 ResNet-50）、也未说明如何将一维潜特征向量送入二维图像架构 DDPM++。
5. **正文对应**：完全支撑 Section 5.4 *Results* 论述（超参见 Appendix A：AdamW, batch size 16, 50k 步, OneCycle 调度）。
6. **结论与边界**：证实了 1-rectified flow 在非图像像素的高维语义特征分布对齐上同样有效且训练稳定；但未探索 Reflow 对域自适应精度或推理步数（目前固定 $N=100$）的影响，且需在严格对齐目标域样本访问权限的 UDA 基线下做进一步验证。
<a id="fig16"></a>
#### Fig16:
1. **位置与目的**：位于 Appendix A，英文原题为 *Few-step generation with different ODEs*。用于把 [Table1 精读](#table1) (a) 与 [Fig8 精读](#fig8) (a) 中 CIFAR-10 极少步（$N = 1, 2, 3$）的巨大 FID 差距具象为同随机种子下的单样本视觉对比。
2. **读法与双区块布局**：全图分为左右两块，每块横跨 $N = 1$（1 帧）、$N = 2$（2 帧中间与终态）与 $N = 3$（3 帧逐步演化）三组欧拉离散步设置。左侧为三条扩散 PF-ODE 基线（`VE ODE`、`VP ODE`、`sub-VP ODE`），右侧为本文两阶模型（`1-Rectified Flow`、`2-Rectified Flow`）。
3. **逐区块展开**：
   - **`Left-VE-VP-subVP`（扩散基线组）**：无论取 $N = 1$、$N = 2$ 还是 $N = 3$ 步均匀欧拉，`VE ODE`、`VP ODE` 与 `sub-VP ODE` 的所有输出图像均完全停留在毫无语义结构的灰色/彩色纯噪声状态，直观印证 Table 1 中其 $N=1$ FID 高达 451–461 的彻底失效。
   - **`Right-1RF-2RF`（矫正流组）**：`1-Rectified Flow` 在 $N=1$ 虽高度模糊但已呈现出棕绿色前景/背景色块；在 $N=2$ 迅速形成略带柔化的棕色骏马轮廓；在 $N=3$ 马匹形态更清晰。经过 1 轮重流的 `2-Rectified Flow` 则在 $N=1$ **单步**即直接生成清晰锐利的棕色马匹，且在 $N=2$ 与 $N=3$ 步的终点输出几乎与单步完全一致。
4. **趋势与对比**：同一种子、同一 DDPM++ 架构下，扩散 ODE 在 $N \le 3$ 全军覆没，1-RF 在 $N=2, 3$ 快速成型，2-RF 在 $N=1$ 一步成型，视觉对比极具说服力。
5. **正文对应**：直接可视化支撑 Appendix A 与 Section 5.2 关于 CIFAR-10 少步欧拉生成优势的定量结果（[Table1 精读](#table1)、[Fig8 精读](#fig8)）。
6. **结论与边界**：直观展示均匀欧拉步下的极端差距；边界在于仅使用朴素一阶欧拉与单个马匹样本，未与针对扩散设计的专用少步高阶求解器（如 DPM-Solver）对比。
<a id="fig17"></a>
#### Fig17:
1. **位置与目的**：位于 Appendix A，英文原题为 To visualize the latent space, we randomly sample $z_0$ and $z_1$ from $\mathcal{N}(0, I)$, and show the generated images of $\sqrt{\alpha}z_0 + \sqrt{1 - \alpha}z_1$ for $\alpha \in [0, 1]$。用于检验高分辨率（$256 \times 256$）Rectified Flow 的高斯潜空间是否具备跨数据集的全局语义平滑性与连续插值能力。
2. **读法与插值公式说明**：全图 4 行 $\times$ 10 列，从左到右对应插值权重 $\alpha$ 在 $[0, 1]$ 间等距变化；采用方差保持插值 $\sqrt{\alpha}z_0 + \sqrt{1 - \alpha}z_1$（确保每个中间潜码依然精确服从标准高斯分布 $\mathcal{N}(0, I)$，落在高维高斯典型球壳上而非像线性插值那样向低范数原点塌缩）。
3. **逐行（全部四个数据集）展开**：
   - **`AFHQ-Cat`（第 1 行）**：从最左张嘴的三花猫平滑变形为暹罗猫，再无缝过渡为最右纯黑黄眼猫，五官对齐连贯。
   - **`CelebA-HQ`（第 2 行）**：从偏右视角的微笑棕发女性平滑过渡到正面微笑女性，发色、妆容与光照自然演变，无鬼影重影。
   - **`LSUN-Church`（第 3 行）**：从单塔白色石教堂平滑演变为带多座金色圆顶的复合教堂，建筑透视与天空云层协调变换。
   - **`LSUN-Bedroom`（第 4 行）**：从左侧靠窗大床布局自然过渡至不同朝向与墙饰的卧室场景，室内空间结构始终合理。
4. **趋势与对比**：四类结构差异巨大的高分辨场景均展现出无断裂的语义连续插值，印证了 Section 4 中“确定性低代价 ODE 耦合天然诱导平滑潜空间”的论点。
5. **正文对应**：呼应 Appendix A 潜空间可视化分析、Section 5.2 高分辨率生成（[Fig11 精读](#fig11)）及 [Fig18 精读](#fig18) 的进一步对比。
6. **结论与边界**：证明了高斯先验典型球壳插值的视觉流畅性；原文未明确注明本图使用的是 1-RF 还是 2-RF 以及具体采样求解器步数。
<a id="fig18"></a>
#### Fig18:
1. **位置与目的**：位于 Appendix A，英文原题分 `(a)`、`(b)`、`(c)` 三部分，旨在 AFHQ Cat 数据集上深入剖析 Rectified Flow 潜空间的三大关键性质：跨阶数/跨采样器潜空间一致性、空间局部潜码组合编辑能力，以及先验半径缩放 $\alpha \xi$ 的视觉效应。
2. **读法与三面板结构**：全图以虚线划分为左侧 `(a)`（上下各 3 行共 6 行 $\times$ 5 列）、右上 `(b)`（3 行 $\times$ 5 列）与右下 `(c)`（2 行 $\times$ 5 列）。*原文题注笔误核查*：`(a)` 题注将两模型称作 `Rectified Flow (0) and (1)`（零基编号笔误），图内标题明确标为 `1-Rectified Flow` 与 `2-Rectified Flow`。
3. **逐子图（全部三个面板）展开**：
   - **`(a)` 跨阶数与跨采样器潜空间插值对比**（固定同组随机种子）：`1-Rectified Flow` 下，`RK45` 与 `Distilled (N=1)` 均能给出清晰、几乎一致的 5 帧猫脸渐变，但纯欧拉 `N=1` 退化为完全不可辨认的模糊棕影；`2-Rectified Flow` 下，`RK45`、纯欧拉 `N=1` 与 `Distilled (N=1)` 三行全部产出清晰、高度一致的平滑插值，且与 `1-Rectified Flow` 的语义变化轨迹高度相似。这同时证实了三点：（i）重流保持潜空间语义拓扑相近；（ii）2-RF 单步即可维持可辨认插值；（iii）单步蒸馏忠实保真原流潜空间。
   - **`(b)` 空间边界掩码潜码组合**：第 1 行 `Mask Pattern` 示意将黑猫潜码的外围边界逐步替换为白猫潜码（中心黑猫方块由全图逐步缩小至消失）；第 2 行 `1-Rectified Flow` 与第 3 行 `2-Rectified Flow` 显示，生成结果并未出现死板的方形硬拼边界，而是先由黑猫整体转变为均匀灰猫，再过渡为棕灰混色虎斑猫，最终平滑演化为纯白猫，表明网络潜空间具备全局语义协调性。
   - **`(c)` 先验尺度缩放实验**（$z_0 = \alpha \xi, \xi \sim \mathcal{N}(0, I)$，$\alpha \in \{0.0, 0.5, 1.0, 1.25, 1.5\}$）：对 1-RF 与 2-RF 呈现完全一致的规律——当 $\alpha = 0.0$（原点 $z_0 = 0$）时生成极度光滑、缺乏毛发细节的“平均态白猫”；$\alpha = 0.5$ 时仍偏平滑柔和；$\alpha = 1.0$（标准高斯典型球壳）达到最清晰自然的虎斑猫质感；$\alpha = 1.25$ 开始出现高频噪点；$\alpha = 1.5$ 迅速崩坏为严重彩色椒盐噪声。
4. **趋势与机理解析**：`(c)` 完美解释了为何 [Fig12 精读](#fig12) 的确定性缩放 $z'_0 = \alpha z_0$ 会随 $\alpha$ 减小而过度平滑，以及为何 [Fig17 精读](#fig17) 必须采用保方差的 $\sqrt{\alpha}z_0 + \sqrt{1 - \alpha}z_1$ 而非直线 $\alpha z_0 + (1 - \alpha)z_1$（后者在中点处范数缩水至 $\frac{1}{\sqrt{2}} \approx 0.71$，会落入过度平滑区！）。
5. **正文对应**：深度衔接 Appendix A、[Fig12 精读](#fig12) 与 [Fig17 精读](#fig17)，为 Rectified Flow 的潜空间几何提供最全面的诊断证据。
6. **结论与边界**：系统阐明了潜空间插值、局部编辑与半径敏感性的操作规则；局限在于全部基于 AFHQ Cat 单一类别的定性样例。
<a id="fig19"></a>
#### Fig19:
1. **位置与目的**：位于 Appendix A，英文原题为 Sample trajectories $z_t$ of different flows on the CIFAR10 dataset, and the extrapolation $\hat{z}_1^t = z_t + (1 - t)v(z_t, t)$ from different $z_t$。是 [Fig10 精读](#fig10)（AFHQ Cat）在 CIFAR-10（$32 \times 32$）上的镜像验证，检验相同随机种子下三类模型轨迹直度差异。
2. **读法与四模块布局**：与 Fig10 布局相似但刻度更细——左上为 `1-Rectified Flow`，右上为 `2-Rectified Flow`，左下为外推几何 `Schematic`，右下为 `subVP-ODE`。三个模型统一采用 8 个时间刻度 $t = 0, 0.001, 0.002, 0.1, 0.3, 0.5, 0.8, 1$，各展示上行真实状态 $z_t$ 与下行终端外推图 $\hat{z}_1^t$。
3. **逐项（全部四个子模块）展开**：
   - **`Schematic`（左下）**：与 Fig10 相同的曲线外推示意图，标明弯曲轨迹 $z_t$、切线外推点 $\hat{z}_1^t$ 及终点误差。
   - **`1-Rectified Flow`（左上）**：上行 $z_t$ 直到 $t = 0.8$ 才显现棕马；下行 $\hat{z}_1^t$ 在 $t \le 0.1$ 呈模糊灰褐块，$t = 0.3$ 显出清晰棕马轮廓，$t = 0.5, 0.8$ 进一步锐化至与 $t = 1$ 棕马一致。
   - **`2-Rectified Flow`（右上）**：上行 $z_t$ 同样随 $t$ 逐步去噪；下行 $\hat{z}_1^t$ 从最起点 $t = 0$（以及 $0.001, 0.002, 0.1, 0.3, 0.5, 0.8$）全部稳定呈现同一匹清晰棕色马，肉眼几乎与 $t = 1$ 终图无差。
   - **`subVP-ODE`（右下）**：下行 $\hat{z}_1^t$ 在 $t = 0, 0.001, 0.002, 0.1, 0.3$ 五个前期时刻全是纯彩色随机噪声，毫无图像语义，直到 $t = 0.5$ 才突然浮现白马轮廓，并在 $t = 0.8 \to 1$ 清晰成型。
4. **趋势与对比**：相比 [Fig10 精读](#fig10)，本图在极早时刻（$t = 0.001, 0.002$）加密采样并完整展示 `subVP-ODE` 从 $t = 0$ 起的全程，更加残酷地暴露了 `subVP-ODE` 在整个前半程（$t \le 0.3$）外推预测完全无效的弊端，同时验证 `2-Rectified Flow` 在低分辨率多类数据（CIFAR-10）上同样实现全时域近恒定外推。
5. **正文对应**：直接呼应 Section 5.2 外推公式与 [Fig10 精读](#fig10)，并从轨迹直度层面佐证 [Fig16 精读](#fig16) 中同一匹马在 $N = 1, 2, 3$ 步的成像差距。
6. **结论与边界**：在 CIFAR-10 上复现了路径拉直视觉证据；同样为单一种子定性观察，定量支撑须结合 [Fig8 精读](#fig8) 与 [Fig9 精读](#fig9)。
<a id="fig20"></a>
#### Fig20:
1. **位置与目的**：位于 Appendix A，英文原题概述为 *Latent space embedding / image reconstruction*。用于检验 Rectified Flow 作为可逆生成模型执行“反向 ODE 潜码反演（$z_1 \to \hat{z}_0$）+ 正向 ODE 重建（$\hat{z}_0 \to \hat{z}_1$）”的端到端保真度，特别是对比 1-RF、2-RF 与蒸馏模型在单步反演与单步重建中的表现。
2. **读法与网格结构**：左侧为真实输入图像 `Original Image` $z_1$（一只橘白相间猫）及下方双向闭环示意图（$z_1 \to \hat{z}_0 \to \hat{z}_1$）。右侧以虚线分两行——上行 `1-Rectified Flow`、下行 `2-Rectified Flow`；7 列对应 7 种“反向求解器 / 前向求解器”组合（以竖虚线分为左 4 列未蒸馏组与右 3 列含蒸馏组）：（1）`RK45 / RK45`、（2）`N=1 / RK45`、（3）`RK45 / N=1`、（4）`N=1 / N=1`、（5）`Distilled / RK45`、（6）`RK45 / Distilled`、（7）`Distilled / Distilled`。
3. **逐行（两个模型行覆盖全部 7 列）展开**：
   - **`1-Rectified Flow`（上行）**：第 1 列（`RK45 / RK45`）几乎无损重建原猫；第 2 列（`N=1 / RK45`）虽前向用高精度 RK45，但单步反向嵌入严重失真，重建出完全不同的暗红色猫；第 3 列（`RK45 / N=1`）严重模糊仅存色块；第 4 列（`N=1 / N=1`）彻底崩坏为暗灰黑雾。引入蒸馏模型后，第 5–7 列（含 `Distilled / Distilled`）重建清晰度大幅跃升，基本恢复原橘白猫面貌（仅眼周与背景细节略软于 RK45）。
   - **`2-Rectified Flow`（下行）**：第 1 列（`RK45 / RK45`）同样近乎完美重建；第 2 列（`N=1 / RK45`）单步反向嵌入竟然准确锁定原猫语义，正向还原出眼神、鼻头与花纹高度忠实的橘白猫；第 3 列（`RK45 / N=1`）单步正向清晰重建原猫；即便在最严苛的第 4 列（`N=1 / N=1`），2-RF 仍成功输出清晰可辨的橘白猫脸！引入蒸馏后，第 5–7 列（尤其是 `Distilled / Distilled`）单步双向重建几乎追平 `RK45 / RK45` 的保真水准。
4. **趋势与核心洞见**：本图揭示了拉直效应的<font color="#ff0000">双向对称价值</font>——因为轨迹近似直线，不仅正向单步生成大幅受益（第 3 列），反向单步图像反演/编码（第 2 列）同样首次变得准确可用！结合蒸馏后，Rectified Flow 可实质充当一对单步编码器 + 单步解码器（类比高速可逆自编码器）。
5. **正文对应**：拓展了 Section 2.1 的时间对称性与 [Fig12 精读](#fig12) 的图像编辑能力，展示高步数反演瓶颈如何被 Reflow 与 Distill 打破。
6. **结论与边界**：演示了单步双向嵌入与重建的实用潜力；但原文未交代此处“反向蒸馏模型（$z_1 \to \hat{z}_0$: Distilled）”的训练损失（是否用 $L_2$ 潜码回归）与数据规模，也未在测试集上给出 PSNR/SSIM/LPIPS 定量重建统计。
<a id="fig21"></a>
#### Fig21:
1. **位置与目的**：位于 Appendix A 末尾，英文原题为 More results for image-to-image translation between different domains. The images in each row are time-uniformly sampled from the trajectory of 1-rectified flow solved $N = 100$ Euler steps with constant step size。用于弥补正文 [Fig13 精读](#fig13)–[Fig15 精读](#fig15) 样例数量的局限，以大批量无筛选感展示多组跨域迁移轨迹的稳定性与多样性。
2. **读法与三块大图结构**：全图纵向堆叠 3 个大型矩阵块（对应源码 `traj1.pdf`、`traj2.pdf`、`traj3.pdf`），每块均排布为 4 列 $\times$ 6 行共 24 条迁移轨迹（总计 72 条完整演化轨迹），每条轨迹水平等时采样 6 帧图像，全部由 1-rectified flow 在 $N = 100$ 均匀欧拉步下生成。
3. **逐块（全部三个区块）展开**：
   - **`Block1-Animals`（顶部区块，24 条动物互译轨迹）**：左两列为 `Cat -> Wild Animals`（12 只不同花色家猫平稳蜕变为美洲狮、猞猁、野猫、狐狸等野生动物），右两列为 `Wild Animals -> Cat`（12 只老虎、红狐、猎豹、猞猁等野生动物平稳变为毛色与姿态呼应的家猫）。毛发纹理与眼鼻位置过渡顺畅，类别输出多样。
   - **`Block2-Faces-to-Cat-Face`（中部区块，24 条人像与人-猫混合跨域轨迹）**：左两列上段呈现 `MetFace -> Cat`（古典艺术肖像渐变为猫脸），左两列下段呈现 `MetFace -> CelebA`（黑白/彩色油画人像写实化为现代彩色人脸照片）；右两列呈现 `CelebA -> MetFace`（各类年龄、性别、表情的现代人像照片平稳转化为古典油画、石膏雕像与素描风格人像）。
   - **`Block3-Cat-Face-to-Art-Cat`（底部区块，24 条猫脸与艺术人像双向轨迹）**：左两列呈现 `Cat -> MetFace`（各式家猫正面像渐变为构图、明暗与神态呼应的古典人像画），右两列呈现 `MetFace -> Cat`（各类古典人像渐变为姿态、背景色调与发饰位置高度一致的家猫）。
4. **趋势与失败细节观察**：72 条大批量轨迹整体展现出极高的结构连续性与生成多样性，无明显崩溃样本；细查局部样例可见，部分 `Cat -> MetFace` 终点人像面部轮廓略偏圆润/略带动物眼距残影，部分 `CelebA -> MetFace` 在强曝光人脸（如中部区块右侧第 4–5 行）上艺术化纹理略粗糙，反映出在语义跨度极大（猫 $\leftrightarrow$ 人）或目标域样本较少（MetFace 仅 1,336 张）时，仅靠 Eq. (20) 特征加权仍会出现轻度混叠。
5. **正文对应**：直接扩充 Section 5.3 的定性结果，印证单一 Rectified Flow 框架在多种配对域上的泛化能力。
6. **结论与边界**：大幅增强了图像翻译视觉结果的说服力；但全部 72 条轨迹均仅展示 `1-Rectified Flow`（$N = 100$），未补充同等规模的 `2-Rectified Flow`（$N = 1$）大批量样例，且依然缺乏定量指标评价。
# Overall Review

- <font color="#ff0000">主要贡献：</font> 本文提出 **Rectified Flow（矫正流）**，以极简的纯 ODE 无约束线性插值最小二乘回归（Eq. (1)，[Algorithm1 精读](#algorithm1)）统一求解生成建模与无配对域迁移两大分布传输任务，并通过递归重流（**Reflow**）拉直传输轨迹，打通连续时间流模型与单步高速生成之间的鸿沟。理论层面严格建立了三条支柱性结果：（1）对任意可微插值普遍成立的边缘分布保持（Theorem 3.3，Eq. (10)–(11)）；（2）线性插值独有的全凸代价同步非增性质（Theorem 3.5）；（3）递归重流以 $O(1/K)$ 速率将路径拉直并消除交叉（Theorem 3.6–3.7，Eq. (12)–(13)），同时以 Proposition 3.11（Eq. (14)–(18)）证明既有 VE/VP/sub-VP PF-ODE 与 DDIM 均为非线性矫正流特例，清晰揭示了其路径弯曲与速度不均的根源。实证层面在 CIFAR-10 同架构 DDPM++ 上，1-RF 以 127 NFE（RK45）取得 FID 2.58、Recall 0.57（逼近 2000 步 VP SDE），2-RF 经单步蒸馏取得 FID 4.85、3-RF 蒸馏取得 Recall 0.51（[Table1 精读](#table1)），并验证了 $256 \times 256$ 图像生成、$512 \times 512$ 无配对图像翻译与潜空间域自适应（[Table2 精读](#table2)）。需区分既有组件与本文新增：U-Net 骨干（DDPM++）、自适应 RK45 求解器、LPIPS 感知损失与连续性方程工具均继承自既有文献，本文的核心创新在于“线性插值因果化 + 迭代重流拉直 + 去扩散纯 ODE 统一框架”的范式构建与严格理论闭环。
- <font color="#ff0000">技术优点：</font> 第一，**极简可扩展的监督式训练范式**：彻底抛弃 GAN 的极小极大对抗博弈、CNF/MLE（Eq. (19)）昂贵的训练期 ODE 模拟与 BPTT、以及扩散 SDE 繁杂的噪声调度与随机微积分设计空间，核心训练实现仅需 8 行标准均方误差回归（[Algorithm2 精读](#algorithm2)）。第二，**直觉与严格证明高度统一的几何机制**：借助 ODE 非交叉改线（[Fig2 精读](#fig2)）自动实现全凸代价 Pareto 下降，并利用重流把高维流形传输拉至近匀速直线（[Fig3 精读](#fig3)、[Fig9 精读](#fig9)、[Fig10 精读](#fig10)），使最朴素的均匀步长单步欧拉即可产出清晰图像并同步加速反向潜空间反演（[Fig20 精读](#fig20)）。第三，**天然时间可逆且任意先验解耦**：ODE 时间对称性免除了图像翻译中的循环一致性正则（Section 5.3）并赋予语义平滑、支持局部编辑与修复的可逆潜空间（[Fig12 精读](#fig12)、[Fig17 精读](#fig17)、[Fig18 精读](#fig18)）；摆脱高斯初值近似（$\alpha_0 = 0, \beta_0 = 1$）使其无缝适用于任意两个经验数据分布之间的传输。第四，**对扩散 ODE 缺陷的穿透性诊断**：通过非线性推广（Eq. (6)–(8)）与 [Fig4 精读](#fig4)–[Fig6 精读](#fig6) 消融，首次从路径曲率与时间速度两轴彻底拆解了 DDIM/PF-ODE 少步性能差的原因。
- <font color="#ff0000">潜在不足：</font> 第一，**多轮重流的估计误差累积与离线采样高开销（作者承认且实验证实）**：每轮重流虽大幅压低少步（$N \lessapprox 80$）FID，却因神经网络逼近误差跨轮叠加导致满步（RK45）指标系统性恶化（CIFAR-10 FID 由 1-RF 的 2.58 退化至 2-RF 的 3.36、3-RF 的 3.96，[Table1 精读](#table1)、[Fig8 精读](#fig8)）；且 Appendix A 披露 CIFAR-10 每轮重流需离线模拟生成 400 万对样本并微调 300k 步，总训练算力显著高于单轮训练。第二，**单步 SOTA 指标依赖 LPIPS 蒸馏且对比维度有限（证据核查发现）**：摘要与引言强调的单步最优 FID 4.85 实际来自 2-RF 叠加蒸馏，且 Appendix A 明确在 $k = 1$ 蒸馏时将 $L_2$ 损失替换为 LPIPS 感知损失（而纯未蒸馏 2-RF 单步 FID 为 12.21）；同时少步曲线 [Fig8 精读](#fig8) (a) 仅以最朴素均匀一阶欧拉对比扩散基线，未纳入 DPM-Solver、EDM Heun 等同期高阶少步采样器对照。第三，**高分辨生成与图像翻译缺少定量评测与关键消融（缺少验证）**：四组 $256 \times 256$ 生成（[Fig11 精读](#fig11)）与 $512 \times 512$ 无配对图像翻译（[Fig13 精读](#fig13)–[Fig15 精读](#fig15)、[Fig21 精读](#fig21)）全部仅展示定性视觉样例，无 FID/KID/LPIPS 指标，也未验证 Section 5.3 特征加权损失 Eq. (20) 相比原始 Eq. (1) 的定量增益及额外 EfficientNet 域分类器的训练成本；且 Eq. (20) 中 $\nabla h(X_t)$ 秩亏使其不再严格满足 Theorem 3.3 的像素级边缘匹配保证。第四，**域自适应协议与理论边界**：[Table2 精读](#table2) 将依赖目标测试域无标签分布的矫正流与 DomainBed 域泛化基线并列比较，且正文未说明一维潜向量适配 DDPM++ 的网络改造细节；理论层面，所有定理均以“可矫正性（速度场局部有界、ODE 解存在唯一）”为前提，高维下普通直耦合不保证达到特定 $c$-最优传输（Section 3.4），且 [Fig9 精读](#fig9) 左图纵轴截断（0.057–0.061）并未给出现实高维直线度归一化口径。此外原文存在若干轻微印刷笔误（如 Section 2.1 反向 ODE 时间自变量误写 $t$、Section 2.3 误写 $X_t = t$ 与 $X_1 = a X_1$、Eq. (13) 漏印范数平方、Proposition 3.11 中间行符号与点号笔误、Eq. (19) 散度方向误写 $\max_v$、Appendix A 算法大小写不一致），已在正文对应推导处逐一核实更正。
- <font color="#ff0000">相关工作定位：</font> 本文与同期独立提出的 **Flow Matching**（Lipman et al., 2022）及 **Stochastic Interpolants**（Albergo & Vanden-Eijnden, 2022）共同奠定了现代连续时间流匹配（Continuous-Time Flow Matching / Rectified Flow）范式。相较于早期基于最大似然的连续标准化流（Neural ODE [6]、FFJORD），Rectified Flow 通过预设直线插值直接消除训练期 ODE 模拟与路径欠定性；相较于 Score SDE / DDPM / DDIM [73, 23, 70] 及作者团队此前带随机噪声的扩散桥工作 [44, 90]，本文彻底去除扩散噪声与 SDE 推导包袱，并将 PF-ODE/DDIM 统一收编为非直线、非匀速特例（Proposition 3.11）；相较于高维连续神经最优传输求解器 [34, 59] 与薛定谔桥 [11, 87]，本文放弃对特定代价 $c$ 的精确最优性（将梯度场约束寻找 $c$-最优耦合留给同期理论伴生作 [42]），以极低算法复杂度换取更直接服务于单步快速采样的“直耦合”框架；在扩散加速生态中，Reflow 属于“在训练阶段改造动力学几何”，与 DPM-Solver [46]、Analytic-DPM [5] 等推理期高阶求解器及 ADA/潜空间 VAE 等架构策略形成正交互补。
- <font color="#ff0000">启发与延伸：</font> 第一，**大规模条件生成与 DiT 结合（后续已成主流方向）**：本文仅在 $32 \times 32$ 至 $512 \times 512$ 无条件/双域 U-Net 上验证，将 Rectified Flow 线性插值目标与 Diffusion Transformer（DiT）及非均匀时间采样（如 logit-normal 权重 $w_t$）结合扩展至文生图、视频与多模态大模型，是极具价值的工程与算法延伸。第二，**消除多轮 Reflow 误差累积与离线采样成本**：探索单阶段在线一致性/自矫正（避免生成数百万离线样本对）、高阶数值积分生成高质量重流配对、或在重流中结合实时真实数据正则，以打破 Table 1 中“少步变好但满步 FID 退化”的权衡。第三，**结合小批量近似最优传输与梯度场约束**：在单轮训练的小批量层面引入 minibatch OT 预配对以进一步降低初始 $V((X_0, X_1))$，或沿作者同期工作 [42] 将 $v$ 约束为梯度场 $\nabla f(x, t)$ 以在需要严格 $L_2$ 最优耦合的物理/科学传输问题中消除旋转分量。第四，**非欧流形与结构化约束插值**：如 Section 2.3.1 结尾所展望，面向分子构象、旋转群 $SO(3)$、图或离散序列等非欧几何空间设计测地线非线性插值 $X_t$，同时保留低曲率快速采样优势。第五，**图像翻译与单步反演的严谨评估**：补齐 Eq. (20) 的消融及与 CycleGAN/SDEdit/DDIB 的定量对比，并将 [Fig20 精读](#fig20) 的双向单步蒸馏进一步发展为高速图像编辑与零样本逆问题先验求解器。
- <font color="#ff0000">适合谁读：</font> 极力推荐给**扩散模型、流匹配与连续时间生成模型方向的研究生与算法工程师**作为必读奠基文献——只需具备基础概率论（条件期望、Jensen 不等式）、多元微积分与常微分方程基础（无需深厚的随机微积分/Itô 测度论背景），即可顺畅读懂全篇主方法与 Section 3 的精巧证明，并可直接用 Appendix A 的 8 行 PyTorch 逻辑上手复现。对**高速少步/单步采样加速、无配对图像翻译与潜空间编辑、或最优传输与生成建模交叉理论**感兴趣的研究者，重点精读 Section 2.3.1、Section 3.1–3.5 与 [Table1 精读](#table1)/[Fig8 精读](#fig8)/[Fig20 精读](#fig20) 将获得极高回报；若是追求开箱即用的超大规模文生图工程方案或需要严密 UDA 域自适应基准对比的读者，则应将本文定位为底层动力学范式基础，并结合后续大尺度 Rectified Flow（如 SD3/FLUX 等工程实践）延伸阅读。
