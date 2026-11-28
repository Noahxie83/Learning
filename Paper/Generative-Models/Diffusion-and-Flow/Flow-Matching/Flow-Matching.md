---
title: "Flow Matching for Generative Modeling"
short_name: "Flow-Matching"
year: 2023
venue: "ICLR 2023"
arxiv: "2210.02747"
category: "Generative-Models/Diffusion-and-Flow"
topics:
  - 生成模型
  - Flow-Matching
  - 连续归一化流
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 已完成
status_note: "以 2026-11-03 用户明确确认为依据"
repro_status: 待确认
tags:
  - 类型/论文精读
  - 论文/生成模型
  - 论文/扩散与流
---

# Flow Matching for Generative Modeling

# First Time

## 1.Title & Authors
原题名为 Flow Matching for Generative Modeling，自然译为《面向生成式建模的流匹配》。题名直接点明本文的核心方法名称（Flow Matching，流匹配）与应用任务域（Generative Modeling，生成式建模），属于典型的方法提出型标题。从语义边界看，题名本身概括性较强，正文将其具体落地为：基于连续归一化流（Continuous Normalizing Flows, CNFs）的免模拟（simulation-free）训练范式，重点在无条件高维图像生成（CIFAR-10 与 ImageNet 32/64/128/256）及 64×64→256×256 条件图像超分辨率任务上验证，并讨论高斯条件概率路径族（涵盖扩散路径与最优传输位移插值路径）。
作者列表按原文顺序为：Yaron Lipman（Meta AI (FAIR)、Weizmann Institute of Science）、Ricky T. Q. Chen（Meta AI (FAIR)）、Heli Ben-Hamu（Weizmann Institute of Science）、Maximilian Nickel（Meta AI (FAIR)）、Matt Le（Meta AI (FAIR)）。原文未标注共同第一作者、同等贡献或随机排序脚注，默认按传统贡献与资深顺序署名。依据公开可核实的一手文献与本文参考文献可见：Yaron Lipman 长期深耕几何深度学习与流形生成建模，此前与 Heli Ben-Hamu、Ricky T. Q. Chen、Maximilian Nickel 合作提出流形上的免模拟概率路径匹配工作（Ben-Hamu et al., 2022）；Ricky T. Q. Chen 是 Neural ODE（Chen et al., 2018）、FFJORD（Grathwohl et al., 2018）与 `torchdiffeq` 库的核心作者，构成了本文 CNF 与自适应 ODE 求解器的直接理论与工程基石。本文锁定版本为 arXiv:2210.02747v2（2023 年 2 月 8 日修订预印本，对应 ICLR 2023 接收稿排版）。

## 2.Abstract
本节按原文顺序逐句精读摘要，拆解研究脉络并提取四要素。
第 1 句（背景与宏观主张）：We introduce a new paradigm for generative modeling built on Continuous Normalizing Flows (CNFs), allowing us to train CNFs at unprecedented scale. 作者直接宣布基于连续归一化流（CNFs）提出一种新的生成式建模范式，使 CNF 的训练能够扩展到前所未有的规模。此处对应传统 CNF 难以扩展到高分辨率图像的历史瓶颈，后文实验将其具体化为 ImageNet 32/64/128/256。
第 2 句（核心方法定义）：Specifically, we present the notion of Flow Matching (FM), a simulation-free approach for training CNFs based on regressing vector fields of fixed conditional probability paths. 承接第 1 句，明确新范式的具体机制为 Flow Matching（FM）：一种免模拟（训练时无需调用 ODE 数值求解器）的 CNF 训练方法，核心思想是对固定条件概率路径对应的向量场做回归。
第 3 句（理论兼容性与统一视角）：Flow Matching is compatible with a general family of Gaussian probability paths for transforming between noise and data samples---which subsumes existing diffusion paths as specific instances. 说明 FM 并非只服务于单一插值形式，而是适用于将噪声分布变换到数据样本的一般高斯概率路径族，并将现有扩散模型所用的概率路径（如 VE 与 VP 扩散路径）作为特例纳入同一框架。
第 4 句（扩散路径上的意外发现）：Interestingly, we find that employing FM with diffusion paths results in a more robust and stable alternative for training diffusion models. 指出即使沿用扩散概率路径，使用 FM 目标函数（直接回归生成向量场）也能成为现有分数匹配/噪声匹配之外更稳健、训练更稳定的替代方案（后文在 Section 6.1 的 ImageNet 64×64 训练曲线与 Appendix F 的 CIFAR-10 采样 NFE 曲线给出实证支撑）。
第 5 句（超越扩散的扩展能力）：Furthermore, Flow Matching opens the door to training CNFs with other, non-diffusion probability paths. 逻辑递进，强调 FM 解除了必须从随机扩散过程推导概率路径的束缚，允许直接采用非扩散概率路径训练 CNF。
第 6 句（核心非扩散实例：OT 路径）：An instance of particular interest is using Optimal Transport (OT) displacement interpolation to define the conditional probability paths. 给出本文最核心的非扩散路径实例——基于最优传输（Optimal Transport, OT）位移插值（displacement interpolation）定义条件概率路径（即均值与标准差随时间线性变化的高斯路径）。
第 7 句（OT 路径的优势主张）：These paths are more efficient than diffusion paths, provide faster training and sampling, and result in better generalization. 主张 OT 条件路径相较于扩散路径具有更高效率，带来更快的训练收敛、更快的采样以及更好的泛化性能（这里“更好泛化”在正文对应测试集负对数似然 BPD 与生成样本 FID 的改善，比较基准为同架构、同超参数下的扩散基线）。
第 8 句（大规模实证总结）：Training CNFs using Flow Matching on ImageNet leads to consistently better performance than alternative diffusion-based methods in terms of both likelihood and sample quality, and allows fast and reliable sample generation using off-the-shelf numerical ODE solvers. 总结大规模实验结果：在 ImageNet 上用 FM 训练的 CNF 在似然（BPD）与样本质量（FID）两项指标上均稳定优于所对比的扩散类方法（Table 1 消融中的 DDPM、Score Matching、ScoreFlow），且无需专门定制扩散采样器，仅用现成数值 ODE 求解器即可实现快速可靠的样本生成。

| 要素 | 内容 |
|---|---|
| 问题 | 扩散模型受限于简单扩散过程所诱导的狭窄概率路径空间，训练迭代极长且高效采样依赖专门求解器；而更一般的 CNF 虽能表达任意概率路径，但最大似然训练需要昂贵的数值 ODE 模拟，已有免模拟方法又受限于难计算积分或有偏梯度，难以扩展到大规模高维图像。 |
| 方法 | 提出免模拟的 Flow Matching（FM）框架及其逐样本无偏等价目标 Conditional Flow Matching（CFM），推导一般高斯条件概率路径的闭式条件向量场公式；在统一涵盖扩散路径（VE/VP）的同时，引入基于最优传输（OT）位移插值的直线、恒速条件路径。其中 CNF 骨架、连续性方程、去噪分数匹配式的条件化思路、扩散路径与 McCann 位移插值为已有组件，本文核心组合在于将条件概率路径—边缘向量场聚合定理、CFM 无偏梯度等价定理与高斯/OT 显式流向量场结合为可扩展 CNF 训练范式。 |
| 结果 | 在 CIFAR-10 与 ImageNet 32×32/64×64 同架构、同超参数消融对比中，FM-OT 在测试集 NLL（BPD）、样本质量（FID）与自适应 ODE 采样步数（NFE）上全面优于 DDPM、Score Matching、ScoreFlow 与 FM-Diffusion；在无条件 ImageNet 128×128 上取得 NLL 2.90 与 FID 20.9（优于所列无条件 GAN 基线）；在 ImageNet 64×64→256×256 超分辨率上取得 FID 3.4 与 IS 200.8（优于 SR3 的 FID 5.2 与 IS 180.1），并在低 NFE 固定步长求解器（Euler、Midpoint、RK4）下显著降低数值误差与采样代价。 |
| 意义 | 打破了 CNF 长期无法大规模扩展的训练瓶颈，提供了脱离随机扩散过程、直接从概率路径出发设计生成模型的统一视角；既给出扩散模型的更稳健训练替代，又展示了简单直线路径（OT）在训练收敛与 ODE 数值积分效率上的直接收益（主要来自作者核心主张，并获同架构对照与理论定理支持）。 |

## 3.Conclusion
本文包含独立的结论章（Section 7 Conclusion，共一段三句，随后附有独立的 Section 8 Social responsibility）。以下逐句拆解原 Section 7，并核对摘要与结论的主张差异。
第 1 句（框架与扩展性总结）：作者回顾本文提出了 Flow Matching，一种面向 Continuous Normalizing Flow 模型的免模拟（simulation-free）训练框架，核心依托条件构造（conditional constructions）使其能够轻松扩展到极高维度。证据对应 Section 3 的 Theorem 1 与 Theorem 2（将难处理的边缘路径与边缘向量场转化为单样本无偏 CFM 回归）及 Section 6 在 ImageNet 128×128 与 256×256 上的训练结果。成立条件是能够高效采样条件路径 $p_t(x \mid x_1)$ 并解析计算对应条件向量场 $u_t(x \mid x_1)$，且目标数据分布支持在连续欧氏空间 $\mathbb{R}^d$ 中被平滑近似。
第 2 句（对扩散模型的新视角）：作者指出 FM 框架为扩散模型提供了替代视角，并主张放弃随机扩散过程构造，转而更直接地规定概率路径，从而构造出能够加速采样和/或提升生成质量的路径。证据对应 Section 4.1 证明 VE/VP 扩散概率流 ODE 向量场均落入本文高斯条件向量场特例（Appendix D 给出与 Fokker-Planck 概率流 ODE 的严格等价证明），以及 Section 6.1–6.2 中 FM-OT 相比扩散路径在训练收敛速度、NLL/FID 与低 NFE 采样误差上的全面优势。
第 3 句（实证回顾与未来方向）：作者概括实验已经验证了 FM 框架在训练与采样上的易用性，并展望未来 FM 将开启使用多种概率路径的大门，例如非各向同性高斯（non-isotropic Gaussians）或更一般的核函数（more general kernels）。这里前半句属于基于本文实验的已验证结论，后半句属于作者提出的未来研究方向，本文尚未对非各向同性高斯或非高斯核进行实验验证。
与摘要核对及限制检视：结论整体与摘要保持一致，未凭空夸大定量指标，但新增了对未来路径推广方向（非各向同性高斯与一般核）的显式展望，同时弱化了摘要中关于“better generalization”的具体措辞。需要明确指出，Section 7 原文并未专门列出方法的局限性；真正披露的局限与边界分散在正文其他章节中（例如 Section 4.1 末段明确承认条件流是最优传输并不意味着边缘向量场 $u_t(x)$ 是全局最优传输解；Section 6.1 承认 CIFAR-10 上绝对 FID 6.35 劣于文献中针对 CIFAR-10 调优架构的扩散模型，归因于所用 U-Net 未针对 CIFAR-10 优化；Section 6.3 的超分 PSNR/SSIM 低于 Regression 与 SR3）。
生活类比与适用边界：可以把从纯噪声生成图像的过程类比为“引导成千上万名散落在操场各处的观众（标准高斯噪声 $p_0$）依次走到各自指定的座位（真实数据分布 $q$）”。传统最大似然 CNF 训练像每次都先让所有人按当前指挥走完全程、再根据终局站位反向微调每一步指令，模拟代价极高；扩散模型则规定了一套曲折绕路且在最后几步才急转弯就座的统一路线（扩散路径），虽然每步可局部监督，但绕弯导致走得慢且容易冲过头折返；本文的 FM-OT 做法是直接为每个目标座位规定一条从随机起点出发的匀速直线走廊（条件 OT 路径），并在交叉路口训练一个统一的路标系统（神经网络 $v_t$）去拟合各路线的平均方向。适用边界在于：当多条指向不同座位的直线在空间中途交叉时，最终学到的统一路标是这些直线方向的后验加权平均（边缘向量场），因此实际合成轨迹在全局上仍是弯曲的（不是全局最优传输直线），只是比扩散路径更平滑、更接近直线。

# Second Time

## 1.Introduction
本节对应原论文 Section 1 Introduction，核心任务是确立生成式建模中“扩散路径受限”与“一般 CNF 难以扩展”的双重研究缺口，引出 Flow Matching 范式及其核心设计脉络。
背景与现有范式瓶颈：深度生成模型旨在从未知数据分布中估计密度并采样。近期图像生成领域的显著突破（如 Ramesh et al., 2022; Rombach et al., 2022）主要依托扩散模型（Ho et al., 2020; Song et al., 2020b）可扩展且相对稳定的训练机制。然而，作者指出，扩散模型受限于必须由简单随机扩散过程诱导概率路径，导致可选的采样概率路径空间高度受限，直接引发两类实践痛点：一是训练时间极长，二是高效采样必须依赖专门定制的加速采样方法（如 Song et al., 2020a; Zhang & Chen, 2022）。
切入点与 CNF 训练缺口：为了突破扩散过程的限制，本文回到更具一般性的确定性框架——连续归一化流（Continuous Normalizing Flows, CNFs; Chen et al., 2018）。CNFs 原则上可以建模任意概率路径，且已知能够囊括扩散过程诱导的概率路径（Song et al., 2021）。但在现有文献中，除了能借助去噪分数匹配（Denoising Score Matching, Vincent, 2011）高效训练的扩散特例外，并不存在可扩展的通用 CNF 训练算法：经典最大似然训练（如 FFJORD, Grathwohl et al., 2018）在每次前向与反向传播中都需要昂贵的数值 ODE 模拟；而已有免模拟方法要么包含高维下难以估计的积分（Moser Flow, Rozen et al., 2021），要么在小批量随机梯度下存在有偏梯度（Ben-Hamu et al., 2022）。
本文方案与三层贡献链：作者提出 Flow Matching（FM），一种高效的免模拟 CNF 训练方法，允许直接绕开随机扩散过程的构造，直接使用一般概率路径监督 CNF 训练。论证链分为三步并在后文依次展开：
- 第一步（Section 3，目标构造与免模拟等价）：提出 Flow Matching 目标，直接回归生成目标概率路径的向量场；进而证明可由逐样本（即条件）概率路径与条件向量场构造出边缘目标，并受去噪分数匹配启发，提出逐样本的 Conditional Flow Matching（CFM）目标，证明其与难计算的 FM 目标具有完全相同的参数梯度。
- 第二步（Section 4，一般高斯条件路径族与 OT 实例）：构造通用的高斯条件概率路径族及其闭式向量场，将现有扩散路径纳入特例；实证发现即使沿用扩散路径，改用 FM 目标也能获得比分数匹配更稳健、稳定的训练与更优性能；更重要的是，该路径族包含基于最优传输（OT）位移插值（McCann, 1997）的特殊实例——其条件轨迹为直线而非扩散的弯曲路径，从而在经验上转化为更快训练、更快生成与更好指标。
- 第三步（Section 6，大规模实证验证）：在大规模高多样性图像数据集 ImageNet（以及 CIFAR-10）上验证 FM 与 OT 路径，表明其在似然估计、样本质量以及计算代价—样本质量权衡上优于所对比的扩散基线，并以精选的无条件 ImageNet 128×128 生成样本作为直观展示，详见 [Fig1 精读](#fig1)。
证据边界与本章承接：本节中关于“训练更稳健、更快生成、更好权衡”的陈述属于作者对全篇结果的预告性主张，其严格数学依据在 Section 3–4 给出，实证比较范围（同架构消融与无条件 ImageNet 128/超分对比）在 Section 6 检验。下一节（Section 2）先严格建立 CNF、流映射与推前密度的数学预备知识。

## 2.Preliminaries: Continuous Normalizing Flows
本节对应原论文 Section 2 Preliminaries: Continuous Normalizing Flows，目的是为全篇统一数据空间、概率密度路径、向量场、流映射（flow）及“向量场生成概率路径”的严格数学定义，为 Section 3 提出 Flow Matching 目标和证明 Theorem 1 奠定基础。
基本数学对象：设 $\mathbb{R}^d$ 为数据空间，数据点记为 $x = (x^1, \dots, x^d) \in \mathbb{R}^d$。本文围绕两个核心对象展开：其一是概率密度路径（probability density path）$p : [0, 1] \times \mathbb{R}^d \to \mathbb{R}_{>0}$，即随时间 $t$ 变化的严格正概率密度函数（原文脚注 1 约定用下标表示时间参数，如 $p_t(x)$），满足归一化条件 $\int p_t(x) dx = 1$；其二是时变向量场（time-dependent vector field）$v : [0, 1] \times \mathbb{R}^d \to \mathbb{R}^d$。
<font color="#ff0000">公式 Eq. (1) 与 Eq. (2)（流映射 ODE 定义与初值条件）</font>：
- 定位与目的：Section 2 Eq. (1)–(2)，由时变向量场 $v_t$ 构造时变微分同胚映射（流）$\phi : [0, 1] \times \mathbb{R}^d \to \mathbb{R}^d$。
$$
\frac{d}{dt}\phi_t(x) = v_t(\phi_t(x))
$$
$$
\phi_0(x) = x
$$
- 直觉与符号：Eq. (1) 把空间中的点 $x$ 视作随时间漂移的粒子，它在 $t$ 时刻的位置是 $\phi_t(x) \in \mathbb{R}^d$，瞬时速度由向量场 $v_t$ 在该当前位置处的取值 $v_t(\phi_t(x)) \in \mathbb{R}^d$ 决定；Eq. (2) 规定 $t = 0$ 时刻粒子尚未移动，流映射退化为恒等映射。其中 $x$ 为初始空间坐标输入，$v_t$ 为给定或待学习的向量场函数，$\phi_t(x)$ 为 ODE 积分得到的轨迹状态。
- 性质、依据与成立条件：两式属于常微分方程初值问题（IVP）的定义式。原文指出该 ODE 定义了一个时变微分同胚（time-dependent diffeomorphic map）；从标准 ODE 理论看，要保证解在 $t \in [0, 1]$ 全局存在、唯一且为光滑可逆的微分同胚，需要向量场 $v_t(x)$ 满足关于 $x$ 的连续可微性及全局 Lipschitz（或线性增长）等温和正则条件（原文在 Appendix C 括号中亦提及 mild conditions on $v_t$）。
- 参数化与用途：按 Chen et al. (2018)，当用带可学习参数 $\theta \in \mathbb{R}^p$ 的神经网络 $v_t(x; \theta)$ 建模 $v_t$ 时，对应参数化流 $\phi_t$ 即为 Continuous Normalizing Flow（CNF）。训练阶段 FM 避开求解 Eq. (1)–(2)；推理采样阶段则从先验采样 $x_0$ 并对 Eq. (1)–(2) 在 $t \in [0, 1]$ 数值积分得样本 $\phi_1(x_0)$。
<font color="#ff0000">公式 Eq. (3) 与 Eq. (4)（推前方程与变量替换显式公式）</font>：
- 定位与目的：Section 2 Eq. (3)–(4)，建立流映射 $\phi_t$ 对概率密度分布的变换规则，从而严格界定“向量场生成概率路径”的含义。
$$
p_t = [\phi_t]_* p_0
$$
$$
[\phi_t]_* p_0(x) = p_0(\phi_t^{-1}(x))\det \left[ \frac{\partial \phi_t^{-1}}{\partial x}(x) \right]
$$
- 直觉与符号：若初始样本服从简单先验密度 $p_0$（例如纯高斯噪声），经可逆映射 $\phi_t$ 搬运后，在 $t$ 时刻的新密度 $p_t$ 由推前（push-forward）算子 $*$ 给出。点 $x$ 处的目标密度等于把它拉回初始时刻 $\phi_t^{-1}(x)$ 处的先验密度，乘以逆映射局部体积缩放因子——雅可比矩阵 $\frac{\partial \phi_t^{-1}}{\partial x}(x) \in \mathbb{R}^{d \times d}$ 的行列式。
- 推导依据与条件核对：Eq. (3) 为推前记号定义，Eq. (4) 源自多元微积分中概率密度变量替换定理（change of variables）。需要注意两个严谨细节：第一，严格意义下一般微分同胚的密度变换因子应带绝对值 $\lvert \det[\frac{\partial \phi_t^{-1}}{\partial x}(x)] \rvert$，但由于 $\phi_0 = \mathrm{id}$ 的雅可比行列式为 $+1$，且 $\phi_t$ 随 $t \in [0, 1]$ 连续变化且保持可逆（行列式不能过零），因此 $\det[\frac{\partial \phi_t^{-1}}{\partial x}(x)] > 0$ 恒成立，原文不加绝对值在数学上与连续流保定向性一致；第二，该式要求 $\phi_t$ 为 $C^1$ 微分同胚。
- 核心概念与附录衔接：原文定义，若向量场 $v_t$ 诱导的流 $\phi_t$ 满足 Eq. (3)，则称 $v_t$ 生成（generate）概率密度路径 $p_t$。实际检验某向量场 $v_t$ 是否生成 $p_t$ 的标准工具是连续性方程（continuity equation，Appendix B Eq. 26），它是后文 Theorem 1 的关键证明工具；而 CNF 在任意测试点 $x \in \mathbb{R}^d$ 处计算精确或无偏对数似然 $p_1(x)$ 的方法详见 Appendix C。
本章小结与下节联系：Section 2 确立了“向量场 $v_t$ → ODE 流 $\phi_t$ → 推前路径 $p_t$”的确定性桥梁。由于直接通过 Eq. (4) 做最大似然训练必须反复求解 ODE，下一节（Section 3）将反其道而行之：先固定一条期望的概率路径 $p_t$ 及其生成向量场 $u_t$，再通过简单的向量场回归训练 $v_t$。

## <font color="#ff0000">3.Flow Matching</font>
本节对应原论文 Section 3 Flow Matching（含 3.1 与 3.2 两小节），是全篇的理论核心。本节要解决的根本问题是：如何设计一个完全无需 ODE 模拟、且在仅有未知数据分布样本 $x_1 \sim q(x_1)$ 时仍可无偏随机梯度优化的 CNF 训练目标。
设定与时间约定：设 $x_1$ 为服从未知数据分布 $q(x_1)$ 的随机变量，训练时仅有样本访问权限而无密度解析式。设 $p_t$ 为一条概率路径，满足初始端 $p_0 = p$ 为简单先验分布（如标准正态分布 $p(x) = \mathcal{N}(x \mid 0, I)$），终端 $p_1$ 在分布上近似等于 $q$。注意本文采用“$t = 0$ 为噪声、$t = 1$ 为数据”的正向生成时间约定，因此推理采样始终沿时间正向积分，无需像扩散文献那样先建数据→噪声随机过程再做时间反转。
<font color="#ff0000">公式 Eq. (5)（Flow Matching 边缘目标函数）</font>：
- 定位与目的：Section 3 Eq. (5)，给定目标概率密度路径 $p_t(x)$ 及其生成向量场 $u_t(x)$，定义直接回归向量场的 Flow Matching（FM）损失。
$$
\mathcal{L}_{\mathrm{FM}}(\theta) = \mathbb{E}_{t, p_t(x)} \lVert v_t(x) - u_t(x) \rVert^2
$$
- 直觉与符号：该式是标准的均方回归损失。其中 $\theta \in \mathbb{R}^p$ 是 CNF 向量场网络 $v_t$ 的可学习参数（为简洁省略显式 $\theta$ 记号），时间 $t \sim \mathcal{U}[0, 1]$ 服从均匀分布，状态 $x \sim p_t(x)$ 从 $t$ 时刻的目标边缘路径采样，$\lVert \cdot \rVert^2$ 为 $\mathbb{R}^d$ 上的欧氏二范数平方。直觉上，只要让神经网络 $v_t(x)$ 在整个时空支撑上逼近目标向量场 $u_t(x)$，当损失达到零时，$v_t = u_t$，所学的 CNF 便自动生成目标路径 $p_t(x)$。
- 性质、计算障碍与动机：Eq. (5) 属于设计目标定义式，单步计算无需 ODE 模拟且不需要散度估计。但朴素使用 Eq. (5) 在实践中不可行（intractable）：一方面满足 $p_1 \approx q$ 的路径有无穷多种，另一方面即使指定了边缘路径 $p_t$，对于未知复杂数据分布 $q$ 我们也无法解析写出生成它的边缘向量场 $u_t$。为此，Section 3.1 与 3.2 分两步拆解这一障碍：先用逐样本条件构造出边缘 $(p_t, u_t)$，再将不可算的边缘回归等价替换为逐样本条件回归。
在 Section 3.1（Constructing $p_t, u_t$ from conditional probability paths and vector fields）中，作者用混合分布构造目标边缘路径与边缘向量场。给定单个数据点 $x_1$，定义条件概率路径 $p_t(x \mid x_1)$，使其满足两个端点条件：$t = 0$ 时 $p_0(x \mid x_1) = p(x)$（所有样本共用同一先验）；$t = 1$ 时 $p_1(x \mid x_1)$ 是高度集中在 $x = x_1$ 附近的分布，例如小标准差 $\sigma > 0$ 的高斯分布 $p_1(x \mid x_1) = \mathcal{N}(x \mid x_1, \sigma^2 I)$。
<font color="#ff0000">公式 Eq. (6) 与 Eq. (7)（边缘概率路径及其终端近似）</font>：
- 定位与目的：Section 3.1 Eq. (6)–(7)，通过对数据分布 $q(x_1)$ 边缘化条件概率路径来构造全局目标路径 $p_t(x)$，并验证其在 $t = 1$ 逼近真实数据分布 $q(x)$。
$$
p_t(x) = \int p_t(x \mid x_1) q(x_1) dx_1
$$
$$
p_1(x) = \int p_1(x \mid x_1) q(x_1) dx_1 \approx q(x)
$$
- 直觉与推导：Eq. (6) 是定义式，将任意时刻的全局分布表示为所有单样本条件路径的混合分布（在 $t = 0$ 时自然有 $p_0(x) = \int p(x) q(x_1) dx_1 = p(x)$）。Eq. (7) 将 $t = 1$ 代入 Eq. (6)：当 $p_1(x \mid x_1) = \mathcal{N}(x \mid x_1, \sigma^2 I)$ 且 $\sigma > 0$ 足够小时，该积分相当于真实分布 $q$ 与极窄高斯核的卷积（核密度平滑），因此在弱收敛意义下随 $\sigma \to 0$ 逼近 $q(x)$（Eq. 7 属于近似关系，误差量级由终端标准差 $\sigma$ 控制）。
<font color="#ff0000">公式 Eq. (8) 与 Theorem 1（边缘向量场聚合公式及连续性方程证明）</font>：
- 定位与目的：Section 3.1 Eq. (8) 与 Theorem 1，证明将每个单样本条件向量场 $u_t(x \mid x_1)$ 按后验概率加权聚合后，所得边缘向量场 $u_t(x)$ 恰好生成边缘概率路径 $p_t(x)$。
$$
u_t(x) = \int u_t(x \mid x_1) \frac{p_t(x \mid x_1) q(x_1)}{p_t(x)} dx_1
$$
- 直觉与符号：假设对所有 $t \in [0, 1]$ 与 $x \in \mathbb{R}^d$ 有 $p_t(x) > 0$，使分母良定义。其中 $u_t(\cdot \mid x_1) : \mathbb{R}^d \to \mathbb{R}^d$ 是生成单样本条件路径 $p_t(\cdot \mid x_1)$ 的条件向量场。由贝叶斯法则，权重 $\frac{p_t(x \mid x_1) q(x_1)}{p_t(x)}$ 正是在 $t$ 时刻观测到位置 $x$ 时、该粒子来自目标样本 $x_1$ 的后验密度，因此 $u_t(x)$ 是条件速度场在后验分布下的期望（凸组合）。
- 完整严谨证明链（整合 Appendix A Theorem 1 与 Appendix B Eq. 26）：依据连续性方程（Eq. 26，向量场生成概率路径的充要条件），已知对每个 $x_1$ 有 $\frac{d}{dt} p_t(x \mid x_1) = -\mathrm{div}\big(u_t(x \mid x_1) p_t(x \mid x_1)\big)$。对 Eq. (6) 两边关于 $t$ 求导：
$$
\frac{d}{dt} p_t(x) = \int \left( \frac{d}{dt} p_t(x \mid x_1) \right) q(x_1) dx_1 = -\int \mathrm{div}\Big( u_t(x \mid x_1) p_t(x \mid x_1) \Big) q(x_1) dx_1 = -\mathrm{div}\left( \int u_t(x \mid x_1) p_t(x \mid x_1) q(x_1) dx_1 \right) = -\mathrm{div}\Big( u_t(x) p_t(x) \Big)
$$
- 逐步依据与正则条件：第 1 步交换 $\frac{d}{dt}$ 与 $\int dx_1$，第 2 步代入条件路径满足的连续性方程，第 3 步交换空间散度算子 $\mathrm{div}$ 与积分 $\int dx_1$，第 4 步将 Eq. (8) 改写为 $\int u_t(x \mid x_1) p_t(x \mid x_1) q(x_1) dx_1 = u_t(x) p_t(x)$ 代入。严格来说，第 1 步与第 3 步要求被积函数满足微积分 Leibniz 积分求导法则的正则条件（连续可微及可积控制函数，原文在 Appendix A 中明确注明），且需要 $p_t(x) > 0$。原文亦说明 Theorem 1 可从 Peluchetti (2021) 的扩散混合表示定理（Diffusion Mixture Representation Theorem）导出。
- 边界与局限：Theorem 1 解决了“如何用单样本对象定义全局边缘向量场”的理论存在性问题，但 Eq. (6) 与 Eq. (8) 中的对 $q(x_1)$ 积分仍不可计算，因此无法直接计算 $u_t(x)$ 来优化 Eq. (5)。
在 Section 3.2（Conditional Flow Matching）中，作者受去噪分数匹配（Vincent, 2011）启发，跳过计算边缘 $u_t(x)$，直接对条件向量场做回归。
<font color="#ff0000">公式 Eq. (9)（Conditional Flow Matching 目标函数）</font>：
- 定位与目的：Section 3.2 Eq. (9)，提出可单样本无偏蒙特卡洛估计的训练损失 $\mathcal{L}_{\mathrm{CFM}}(\theta)$。
$$
\mathcal{L}_{\mathrm{CFM}}(\theta) = \mathbb{E}_{t, q(x_1), p_t(x \mid x_1)} \big\lVert v_t(x) - u_t(x \mid x_1) \big\rVert^2
$$
- 直觉与计算优势：其中 $t \sim \mathcal{U}[0, 1]$，$x_1 \sim q(x_1)$（直接从训练集抽样），$x \sim p_t(x \mid x_1)$（按预设条件分布采样）。只要单样本条件路径 $p_t(x \mid x_1)$ 易采样且条件向量场 $u_t(x \mid x_1)$ 可解析求值，每次训练迭代只需一次神经网络前向与反向传播，彻底无需 ODE 求解，也无需计算散度或难以处理的边缘积分。
<font color="#ff0000">公式 Sec3.2-Thm2（Theorem 2：FM 与 CFM 梯度严格等价）</font>：
- 定位与目的：Section 3.2 Theorem 2 段内公式，证明优化可计算的 $\mathcal{L}_{\mathrm{CFM}}(\theta)$ 与优化不可计算的 $\mathcal{L}_{\mathrm{FM}}(\theta)$ 具有完全一致的参数梯度与全局最优解。
$$
\nabla_\theta \mathcal{L}_{\mathrm{FM}}(\theta) = \nabla_\theta \mathcal{L}_{\mathrm{CFM}}(\theta)
$$
- 完整严谨证明链（整合 Appendix A Theorem 2）：假设 $p_t(x) > 0$ 对所有 $x \in \mathbb{R}^d, t \in [0, 1]$ 成立；为保证积分存在且可由 Fubini 定理交换积分次序，Appendix A 进一步假设当 $\lVert x \rVert \to \infty$ 时 $q(x)$ 与 $p_t(x \mid x_1)$ 足够快衰减趋于零，且 $u_t, v_t, \nabla_\theta v_t$ 有界。首先利用欧氏二范数的双线性展开两个损失被积项：
$$
\lVert v_t(x) - u_t(x) \rVert^2 = \lVert v_t(x) \rVert^2 - 2\langle v_t(x), u_t(x) \rangle + \lVert u_t(x) \rVert^2
$$
$$
\lVert v_t(x) - u_t(x \mid x_1) \rVert^2 = \lVert v_t(x) \rVert^2 - 2\langle v_t(x), u_t(x \mid x_1) \rangle + \lVert u_t(x \mid x_1) \rVert^2
$$
第一项（二次项）对 $p_t(x)$ 取期望，代入 Eq. (6) 并由 Fubini 定理交换积分次序：
$$
\mathbb{E}_{p_t(x)} \lVert v_t(x) \rVert^2 = \int \lVert v_t(x) \rVert^2 p_t(x) dx = \int \lVert v_t(x) \rVert^2 p_t(x \mid x_1) q(x_1) dx_1 dx = \mathbb{E}_{q(x_1), p_t(x \mid x_1)} \lVert v_t(x) \rVert^2
$$
第二项（交叉内积项）代入 Eq. (8)，分母 $p_t(x)$ 与外层积分密度 $p_t(x)$ 精确约去，再利用内积线性性与 Fubini 定理交换积分次序：
$$
\mathbb{E}_{p_t(x)} \langle v_t(x), u_t(x) \rangle = \int \left\langle v_t(x), \frac{\int u_t(x \mid x_1) p_t(x \mid x_1) q(x_1) dx_1}{p_t(x)} \right\rangle p_t(x) dx = \int \langle v_t(x), u_t(x \mid x_1) \rangle p_t(x \mid x_1) q(x_1) dx_1 dx = \mathbb{E}_{q(x_1), p_t(x \mid x_1)} \langle v_t(x), u_t(x \mid x_1) \rangle
$$
第三项 $\mathbb{E}_{t, p_t(x)} \lVert u_t(x) \rVert^2$ 与 $\mathbb{E}_{t, q(x_1), p_t(x \mid x_1)} \lVert u_t(x \mid x_1) \rVert^2$ 均不依赖网络参数 $\theta$。对时间 $t \sim \mathcal{U}[0, 1]$ 再取期望后，两个目标函数仅差一个与 $\theta$ 无关的常数（实际上即为条件向量场关于后验分布的期望条件方差，讲解者补充说明：这意味着 CFM 的最小值通常严格大于 0，不等于 0 时依然可能已达到 FM 的零误差最优解）。因此两端对 $\theta$ 求梯度严格相等，得 $\nabla_\theta \mathcal{L}_{\mathrm{FM}}(\theta) = \nabla_\theta \mathcal{L}_{\mathrm{CFM}}(\theta)$。
- 证据边界与理论作用：Theorem 2 的等价性在“期望梯度”意义下成立，随机小批量采样下提供无偏梯度估计，但并未直接给出 CFM 随机梯度方差的界（不同条件路径构造会导致不同的回归方差与学习难度，这正是 Section 4 比较扩散路径与 OT 路径的出发点）。
本章小结与下节联系：Section 3 通过 Theorem 1 与 Theorem 2 完成了“全局不可算边缘流匹配 → 逐样本可算条件流匹配”的理论跃迁。但要真正落地训练，还必须回答如何具体设计 $p_t(x \mid x_1)$ 并解析求得对应的 $u_t(x \mid x_1)$，这正是 Section 4 的主题。

## <font color="#ff0000">4.Conditional Probability Paths and Vector Fields</font>
本节对应原论文 Section 4 Conditional Probability Paths and Vector Fields（含 4.1 节），解决如何为一般高斯条件概率路径族解析构造最简洁的生成向量场，并系统实例分析扩散路径（VE、VP）与最优传输（OT）位移插值路径。
一般高斯条件概率路径族：CFM 目标适用于任意条件路径，本文聚焦于最实用且涵盖扩散过程的高斯条件概率路径族。
<font color="#ff0000">公式 Eq. (10)（高斯条件概率路径定义）</font>：
- 定位与目的：Section 4 Eq. (10)，用时变均值与各向同性标量标准差参数化一族从先验到单数据点的高斯条件路径。
$$
p_t(x \mid x_1) = \mathcal{N}\big(x \mid \mu_t(x_1), \sigma_t(x_1)^2 I\big)
$$
- 定义、边界条件与原文符号核对：其中 $\mu : [0, 1] \times \mathbb{R}^d \to \mathbb{R}^d$ 为时变均值向量，原文将标准差记作 $\sigma : [0, 1] \times \mathbb{R} \to \mathbb{R}_{>0}$（核对原文 Eq. 10 后文：此处定义域第二个因子误印为 $\mathbb{R}$，因自变量为 $x_1 \in \mathbb{R}^d$，实际含义是给定 $x_1$ 的正标量标准差函数，特别在本节具体实例中 $\sigma_t$ 与 $x_1$ 无关）。边界条件设定为：在 $t = 0$ 处 $\mu_0(x_1) = 0$、$\sigma_0(x_1) = 1$，保证所有条件路径始于同一标准高斯噪声 $p(x) = \mathcal{N}(x \mid 0, I)$；在 $t = 1$ 处 $\mu_1(x_1) = x_1$、$\sigma_1(x_1) = \sigma_{\min}$，且 $\sigma_{\min} > 0$ 取足够小，使 $p_1(x \mid x_1)$ 高度集中在 $x_1$ 周围。注意正文与附录均未披露实验中 $\sigma_{\min}$ 的具体数值（原文设定缺口）。
为何从无穷多生成向量场中选定仿射流：给定一条概率路径，满足连续性方程 Eq. (26) 的生成向量场有无穷多个——只要向任意生成场叠加一个满足 $\mathrm{div}(p_t(x) \cdot) = 0$ 的无散分量（例如对旋转不变分布叠加入旋转分量），路径密度完全不变，却会造成多余的轨迹弯曲与计算浪费。因此，作者选择对应高斯分布规范仿射变换的最简洁条件流。
<font color="#ff0000">公式 Eq. (11) 与 Eq. (12)（条件仿射流及其推前验证）</font>：
- 定位与目的：Section 4 Eq. (11)–(12)，定义条件于 $x_1$ 的仿射流映射 $\psi_t(x)$，并验证它将标准高斯推前到 Eq. (10)。
$$
\psi_t(x) = \sigma_t(x_1) x + \mu_t(x_1)
$$
$$
[\psi_t]_* p(x) = p_t(x \mid x_1)
$$
- 推导与核对：Eq. (11) 为仿射映射定义（对给定 $x_1$ 与 $t$，它是关于 $x$ 的缩放加平移；当 $t = 0$ 时 $\psi_0(x) = 1 \cdot x + 0 = x$，满足初值条件 Eq. 2）。对 Eq. (12) 用变量替换公式 Eq. (4) 补推验证：因为 $\sigma_t(x_1) > 0$，逆映射为 $\psi_t^{-1}(x) = \frac{x - \mu_t(x_1)}{\sigma_t(x_1)}$，雅可比矩阵为 $\sigma_t(x_1)^{-1} I \in \mathbb{R}^{d \times d}$，行列式为 $\sigma_t(x_1)^{-d}$；代入标准高斯密度 $p(x) = (2\pi)^{-d/2} \exp(-\frac{1}{2}\lVert x \rVert^2)$ 即得 $[\psi_t]_* p(x) = (2\pi \sigma_t(x_1)^2)^{-d/2} \exp\big(-\frac{\lVert x - \mu_t(x_1) \rVert^2}{2\sigma_t(x_1)^2}\big) = \mathcal{N}(x \mid \mu_t(x_1), \sigma_t(x_1)^2 I) = p_t(x \mid x_1)$，Eq. (12) 严格成立。
<font color="#ff0000">公式 Eq. (13) 与 Eq. (14)（条件流 ODE 关系与重参数化 CFM 损失）</font>：
- 定位与目的：Section 4 Eq. (13)–(14)，用 $\psi_t$ 唯一确定条件向量场 $u_t(\cdot \mid x_1)$，并将 CFM 损失重写为对先验噪声 $x_0$ 的直接重参数化回归。
$$
\frac{d}{dt}\psi_t(x) = u_t(\psi_t(x) \mid x_1)
$$
$$
\mathcal{L}_{\mathrm{CFM}}(\theta) = \mathbb{E}_{t, q(x_1), p(x_0)} \left\lVert v_t(\psi_t(x_0)) - \frac{d}{dt}\psi_t(x_0) \right\rVert^2
$$
- 推导依据：Eq. (13) 直接将条件流 $\psi_t$ 与条件场 $u_t(\cdot \mid x_1)$ 代入流的定义 ODE（Eq. 1）。对于 Eq. (14)，起点是 Eq. (9) $\mathcal{L}_{\mathrm{CFM}}(\theta) = \mathbb{E}_{t, q(x_1), p_t(x \mid x_1)} \lVert v_t(x) - u_t(x \mid x_1) \rVert^2$：由 Eq. (12) 可知，若 $x_0 \sim p(x_0)$，则随机变量 $x = \psi_t(x_0)$ 的分布恰好是 $p_t(x \mid x_1)$（重参数化技巧）；将该变量代换代入 Eq. (9)，再用 Eq. (13) 将 $u_t(\psi_t(x_0) \mid x_1)$ 替换为 $\frac{d}{dt}\psi_t(x_0)$，即得严格等式 Eq. (14)。这一形式极其便于实现：甚至无需先反解出 $u_t(x \mid x_1)$ 的欧拉视角表达式，直接对轨迹 $\psi_t(x_0)$ 关于 $t$ 求导即可得到回归目标。
<font color="#ff0000">公式 Eq. (15)（Theorem 3：一般高斯条件路径的唯一仿射生成向量场）</font>：
- 定位与目的：Section 4 Theorem 3 Eq. (15)，反解出条件向量场 $u_t(x \mid x_1)$ 在状态空间 $x$ 处的显式闭式公式（记 $f' = \frac{d}{dt} f$ 为对时间 $t$ 的导数）。
$$
u_t(x \mid x_1) = \frac{\sigma'_t(x_1)}{\sigma_t(x_1)}\big(x - \mu_t(x_1)\big) + \mu'_t(x_1)
$$
- 完整严谨推导（整合 Appendix A Theorem 3 与 Eq. 25）：
  1. 起点为 Eq. (13)，记 $w_t(x) = u_t(x \mid x_1)$（原文 Appendix A 证明内记号），则 $\frac{d}{dt}\psi_t(x) = w_t(\psi_t(x))$。
  2. 因为对一切 $t \in [0, 1]$ 有 $\sigma_t(x_1) > 0$，仿射映射 $\psi_t$ 可逆；令 $x = \psi_t^{-1}(y)$ 代入（原文 Eq. 25 略写为 $\psi'_t(\psi^{-1}(y)) = w_t(y)$，其中撇号表示先对 $\psi_t$ 的时间参数求偏导再在 $\psi_t^{-1}(y)$ 处求值）。
  3. 求逆 Eq. (11) 得 $\psi_t^{-1}(y) = \frac{y - \mu_t(x_1)}{\sigma_t(x_1)}$；对 Eq. (11) 关于 $t$ 求导（固定输入 $x$ 与 $x_1$）得 $\psi'_t(x) = \sigma'_t(x_1) x + \mu'_t(x_1)$。
  4. 将 $\psi_t^{-1}(y)$ 代入 $\psi'_t$，立即得 $w_t(y) = \frac{\sigma'_t(x_1)}{\sigma_t(x_1)}(y - \mu_t(x_1)) + \mu'_t(x_1)$。再把哑变量 $y$ 记回 $x$ 即得 Eq. (15)。
- 维度、条件与理论作用：由于 $\sigma_t(x_1), \sigma'_t(x_1) \in \mathbb{R}$ 且 $x, \mu_t(x_1), \mu'_t(x_1) \in \mathbb{R}^d$，右侧维度严格为 $\mathbb{R}^d$。所需条件是 $\mu_t(x_1), \sigma_t(x_1)$ 对 $t$ 可微且 $\sigma_t(x_1) > 0$（注意若某路径在端点有 $\sigma_t = 0$ 则该处出现奇点）。因为 $\psi_t$ 满足 Eq. (12) 且 $u_t(x \mid x_1)$ 唯一定义了 $\psi_t$，所以 $u_t(x \mid x_1)$ 必然生成高斯路径 $p_t(x \mid x_1)$。Eq. (15) 成为统一导出扩散向量场与 OT 向量场的母公式。
在 Section 4.1（Special instances of Gaussian conditional probability paths）中，作者将任意可微且满足边界条件的 $(\mu_t, \sigma_t)$ 具体化为两大代表实例。
第一类实例：Example I: Diffusion conditional VFs。传统扩散模型通过随机过程从数据逐步加噪至纯噪声，为了在任意时刻 $t$ 拥有闭式转移核，只能受限于特定形式的高斯条件路径（Sohl-Dickstein et al., 2015; Ho et al., 2020; Song et al., 2020b）。将传统扩散时间反转（使 $t = 0$ 为噪声、$t = 1$ 为数据）后，两类主流扩散路径均落入 Eq. (10)。
<font color="#ff0000">公式 Eq. (16) 与 Eq. (17)（逆向 VE 扩散条件路径与向量场）</font>：
- 定位与目的：Section 4.1 Eq. (16)–(17)，将方差爆炸（Variance Exploding, VE）扩散路径纳入本文框架并代入 Theorem 3 求得条件向量场。
$$
p_t(x) = \mathcal{N}(x \mid x_1, \sigma_{1-t}^2 I)
$$
$$
u_t(x \mid x_1) = -\frac{\sigma'_{1-t}}{\sigma_{1-t}}(x - x_1)
$$
- 符号核对与严谨推导：原文 Eq. (16) 左侧简写为 $p_t(x)$（漏写了条件 $\mid x_1$，语境上指条件路径 $p_t(x \mid x_1)$），其中 $\sigma_t$ 为单调递增噪声尺度函数，满足 $\sigma_0 = 0$ 且 $\sigma_1 \gg 1$。由此读出 $\mu_t(x_1) = x_1$（常数，故 $\frac{d}{dt}\mu_t(x_1) = 0$）与 $\sigma_t(x_1) = \sigma_{1-t}$。由链式法则对时间 $t$ 求导：$\frac{d}{dt}\sigma_{1-t} = -\sigma'_{1-t}$（此处 $\sigma'_{1-t}$ 表示函数 $\sigma$ 对其自变量的导数在 $1 - t$ 处求值）。将 $\mu_t, \mu'_t, \sigma_t, \sigma'_t$ 代入 Eq. (15)，直接得到精确等式 Eq. (17)。注意当 $t \to 1$ 时 $\sigma_{1-t} \to \sigma_0 = 0$，Eq. (17) 分母趋近于零，实践中需截断时间区间。
<font color="#ff0000">公式 Eq. (18) 与 Eq. (19)（逆向 VP 扩散条件路径与向量场）</font>：
- 定位与目的：Section 4.1 Eq. (18)–(19)，将最常用的方差保持（Variance Preserving, VP）扩散路径代入 Theorem 3，得出 FM-Diffusion 所回归的精确目标向量场。
$$
p_t(x \mid x_1) = \mathcal{N}\big(x \mid \alpha_{1-t} x_1, (1 - \alpha_{1-t}^2) I\big), \quad \text{where } \alpha_t = e^{-\frac{1}{2}T(t)}, \; T(t) = \int_0^t \beta(s) ds
$$
$$
u_t(x \mid x_1) = \frac{\alpha'_{1-t}}{1 - \alpha_{1-t}^2}(\alpha_{1-t} x - x_1) = -\frac{T'(1-t)}{2}\left[\frac{e^{-T(1-t)}x - e^{-\frac{1}{2}T(1-t)}x_1}{1 - e^{-T(1-t)}}\right]
$$
- 逐步严谨推导（从 Eq. 18 与 Eq. 15 推至 Eq. 19）：
  1. 由 Eq. (18) 识别均值与标准差：$\mu_t(x_1) = \alpha_{1-t} x_1$，$\sigma_t(x_1) = \sqrt{1 - \alpha_{1-t}^2}$。
  2. 对 $t$ 应用链式法则求导：$\frac{d}{dt}\mu_t(x_1) = -\alpha'_{1-t} x_1$；$\frac{d}{dt}\sigma_t(x_1) = \frac{-2\alpha_{1-t}(-\alpha'_{1-t})}{2\sqrt{1 - \alpha_{1-t}^2}} = \frac{\alpha_{1-t}\alpha'_{1-t}}{\sqrt{1 - \alpha_{1-t}^2}}$。
  3. 计算比值：$\frac{\sigma'_t(x_1)}{\sigma_t(x_1)} = \frac{\alpha_{1-t}\alpha'_{1-t}}{1 - \alpha_{1-t}^2}$。
  4. 代入 Eq. (15) 并通分合并同类项：
$$
u_t(x \mid x_1) = \frac{\alpha_{1-t}\alpha'_{1-t}}{1 - \alpha_{1-t}^2}(x - \alpha_{1-t}x_1) - \alpha'_{1-t}x_1 = \frac{\alpha'_{1-t}}{1 - \alpha_{1-t}^2}\big(\alpha_{1-t}x - \alpha_{1-t}^2 x_1 - (1 - \alpha_{1-t}^2)x_1\big) = \frac{\alpha'_{1-t}}{1 - \alpha_{1-t}^2}(\alpha_{1-t}x - x_1)
$$
  5. 再代入 $\alpha_{1-t} = e^{-\frac{1}{2}T(1-t)}$ 与其导数 $\alpha'_{1-t} = -\frac{1}{2}T'(1-t)e^{-\frac{1}{2}T(1-t)}$（此处 $\alpha'_{1-t}$ 与 $T'(1-t)$ 均为函数对其自变量的导数在 $1 - t$ 处求值），展开括号得 $\alpha'_{1-t}\alpha_{1-t} = -\frac{1}{2}T'(1-t)e^{-T(1-t)}$ 与 $-\alpha'_{1-t}x_1 = \frac{1}{2}T'(1-t)e^{-\frac{1}{2}T(1-t)}x_1$，提出公因式 $-\frac{T'(1-t)}{2}$ 即严格得到 Eq. (19) 最右端形式。
- 与扩散文献的深层联系与缺陷诊断：作者在 Appendix D 中进一步证明，Eq. (17) 与 Eq. (19) 与 Song et al. (2020b) Eq. (13) 的确定性概率流 ODE（Probability Flow ODE）在限制于单样本条件扩散过程时完全重合。但扩散路径有两大固有缺陷：其一，当 $t = 1$ 时 $T(0) = 0$ 导致 $1 - e^{-T(0)} = 0$，分母奇异，必须截断在 $[0, 1 - \epsilon]$（Appendix E.1 取 $\epsilon = 10^{-5}$）；其二，扩散过程在有限时间内并不真正抵达精确先验噪声分布（$t = 0$ 时 $\alpha_1 = e^{-\frac{1}{2}T(1)} > 0$，均值未完全归零、方差未精确等于 $I$），实践中只能用近似高斯强行替代 $p_0(x)$。同时，采用 FM 目标直接回归 Eq. (19) 相比分数匹配在训练稳定性上更具优势（见 Section 6.1 与 [Fig8 精读](#fig8)）。
第二类实例：Example II: Optimal Transport conditional VFs。由于 FM 允许直接指定任意可微的 $(\mu_t, \sigma_t)$，作者提出最自然的线性时间变化方案，并证明它恰好是两个高斯之间的 Wasserstein-2 最优传输位移插值。
<font color="#ff0000">公式 Eq. (20) 与 Eq. (21)（OT 线性均值/标准差路径与条件向量场）</font>：
- 定位与目的：Section 4.1 Eq. (20)–(21)，定义均值与标准差均随 $t$ 线性变化的条件高斯路径，并代入 Theorem 3 得出其生成向量场。
$$
\mu_t(x) = t x_1, \quad \text{and} \quad \sigma_t(x) = 1 - (1 - \sigma_{\min})t
$$
$$
u_t(x \mid x_1) = \frac{x_1 - (1 - \sigma_{\min})x}{1 - (1 - \sigma_{\min})t}
$$
- 符号核对与逐步推导：原文 Eq. (20) 将自变量简误写为 $\mu_t(x), \sigma_t(x)$（按 Section 4 定义应为 $\mu_t(x_1), \sigma_t(x_1)$）。验证端点：$t = 0$ 时 $\mu_0 = 0, \sigma_0 = 1$，精确抵达标准高斯 $\mathcal{N}(0, I)$（消除了扩散路径有限时间无法达到纯噪声的误差）；$t = 1$ 时 $\mu_1 = x_1, \sigma_1 = \sigma_{\min}$。对 $t$ 求导得 $\mu'_t = x_1$、$\sigma'_t = -(1 - \sigma_{\min})$。代入 Eq. (15) 并通分：
$$
u_t(x \mid x_1) = \frac{-(1 - \sigma_{\min})}{1 - (1 - \sigma_{\min})t}(x - t x_1) + x_1 = \frac{-(1 - \sigma_{\min})x + (1 - \sigma_{\min})t x_1 + (1 - (1 - \sigma_{\min})t) x_1}{1 - (1 - \sigma_{\min})t} = \frac{x_1 - (1 - \sigma_{\min})x}{1 - (1 - \sigma_{\min})t}
$$
分子中 $(1 - \sigma_{\min})t x_1$ 项精确抵消，化简得到简洁的 Eq. (21)。与 VP 扩散场 Eq. (19) 不同，因 $\sigma_{\min} > 0$，分母 $1 - (1 - \sigma_{\min})t \ge \sigma_{\min} > 0$ 在整个闭区间 $t \in [0, 1]$ 上处处良定义、无端点奇异性。
<font color="#ff0000">公式 Eq. (22) 与 Eq. (23)（OT 条件流映射与对应 CFM 损失）</font>：
- 定位与目的：Section 4.1 Eq. (22)–(23)，写出 OT 条件流 $\psi_t(x)$ 及最简洁的重参数化训练损失（FM-OT 实际训练公式）。
$$
\psi_t(x) = \big(1 - (1 - \sigma_{\min})t\big)x + t x_1
$$
$$
\mathcal{L}_{\mathrm{CFM}}(\theta) = \mathbb{E}_{t, q(x_1), p(x_0)} \Big\lVert v_t(\psi_t(x_0)) - \big(x_1 - (1 - \sigma_{\min})x_0\big) \Big\rVert^2
$$
- 逐步推导：将 Eq. (20) 直接代入仿射流 Eq. (11) 即得 Eq. (22)。再对 Eq. (22) 在 $x = x_0$ 处关于 $t$ 求导得 $\frac{d}{dt}\psi_t(x_0) = -(1 - \sigma_{\min})x_0 + x_1 = x_1 - (1 - \sigma_{\min})x_0$，代入重参数化损失 Eq. (14) 即得精确等式 Eq. (23)。观察 Eq. (23) 的回归目标 $x_1 - (1 - \sigma_{\min})x_0$：它不仅完全不依赖时间 $t$，而且既不含指数噪声调度也不含小分母，数值尺度天然平稳，训练时不需要像扩散模型那样额外设计复杂的随时间变化损失权重 $\lambda(t)$。
<font color="#ff0000">公式 Eq. (24)（McCann OT 位移插值概率路径）</font>：
- 定位与目的：Section 4.1 Eq. (24)，引用最优传输理论（McCann, 1997, Definition 1.1 & Example 1.7）证明 Eq. (22) 在单样本条件层面的最优性。
$$
p_t = [(1 - t)\mathrm{id} + t\psi]_\star p_0
$$
- 引用条件与补推验证：其中 $\psi : \mathbb{R}^d \to \mathbb{R}^d$ 是将 $p_0$ 推前到 $p_1$ 的 Wasserstein-2 最优传输映射，$\mathrm{id}(x) = x$ 为恒等映射，$(1 - t)\mathrm{id} + t\psi$ 称为 OT 位移映射（displacement map），下标 $\star$ 与 Eq. (3) 的推前算子 $*$ 同义。依据 McCann (1997) Example 1.7（两个各向同性高斯分布间的 $W_2$ 最优传输映射为正定仿射缩放加平移），当 $p_0 = \mathcal{N}(0, I)$ 且 $p_1(\cdot \mid x_1) = \mathcal{N}(x_1, \sigma_{\min}^2 I)$ 时，最优映射恰为 $\psi(x) = \sigma_{\min} x + x_1$；将其代入位移映射 $(1 - t)\mathrm{id}(x) + t\psi(x) = (1 - t)x + t(\sigma_{\min}x + x_1) = (1 - (1 - \sigma_{\min})t)x + t x_1$，严格吻合 Eq. (22)。这说明每个粒子沿 Eq. (22) 运动时轨迹严格为直线且速率恒定。
<font color="#ff0000">公式 Sec4.1-unnum1（OT 条件向量场的时间可分离结构）</font>：
- 定位与目的：Section 4.1 末段无编号段内公式，从代数上严格解释为何 OT 条件向量场在空间任意固定点 $x$ 处的方向不随时间 $t$ 改变。
$$
u_t(x \mid x_1) = g(t) h(x \mid x_1)
$$
- 推导与几何直觉：直接对照 Eq. (21)，将分母视作仅依赖时间 $t$ 的正标量因子 $g(t) = \frac{1}{1 - (1 - \sigma_{\min})t} > 0$，分子视作仅依赖空间位置 $x$ 与样本 $x_1$ 的静态向量场 $h(x \mid x_1) = x_1 - (1 - \sigma_{\min})x$。因为 $g(t)$ 恒正，改变时间 $t$ 只改变向量模长缩放比例而不改变其方向！相比之下，扩散条件分数 $\nabla \log p_t(x \mid x_1) = -\frac{x - \alpha_{1-t}x_1}{1 - \alpha_{1-t}^2}$ 与扩散条件向量场 Eq. (19) 分子中均含有随时间变化的系数 $\alpha_{1-t}$，导致固定位置处的向量方向随 $t$ 持续旋转甚至在轨迹上产生“冲过头后折返（overshoot and backtracking）”。作者通过两张直观可视化展示了这一本质差异，详见核心机制图 [Fig2 精读](#fig2)、轨迹对比图 [Fig3 精读](#fig3) 以及附录的 VP 扩散条件向量场图 [Fig8 精读](#fig8)。
关键理论边界（作者明确声明）：在 Section 4.1 结尾，作者给出一条至关重要的限定——虽然单样本条件流 $\psi_t$ 是 $p_0$ 与 $p_1(\cdot \mid x_1)$ 之间的最优传输解，但这绝不意味着边缘化后的边缘向量场 $u_t(x)$ 是先验 $p_0$ 到数据分布 $q$ 的全局最优传输解（因为不同 $x_1$ 的条件直线会交叉，边缘场是它们的后验平均）。作者仅预期边缘向量场保持相对简单平滑，而其实际加速收益需由 Section 6 实验检验。
本章小结与下节联系：Section 4 完成了从一般高斯路径母公式（Theorem 3）到扩散特例与 OT 直线路径的完整构造。下一节（Section 5）将把本文置于 CNF 与扩散模型研究脉络中，明确继承、区别与同期工作关系。

## 5.Related Work
本节对应原论文 Section 5 Related Work，目的是将 Flow Matching 精准定位在“连续归一化流（CNF）训练加速”与“扩散模型及概率流 ODE”两条研究脉络的交汇点上，厘清继承关系、本质差别与同期工作定位。
第一条主线：连续归一化流（CNFs）从最大似然到免模拟训练的演进。
- **经典最大似然训练与维度瓶颈**：CNFs 由 Chen et al. (2018) 提出，是归一化流（概述见 Kobyzev et al., 2020; Papamakarios et al., 2021）的连续时间推广。传统 CNF 通过最大似然目标训练，前向密度计算与反向梯度传播都必须串行求解数值 ODE；尽管 FFJORD（Grathwohl et al., 2018）借助无偏迹估计展示了 CNF 在图像合成上的可行性，但串行 ODE 模拟的高时间复杂度仍使其难以扩展到极高分辨率图像。
- **ODE 正则化改良（未改变模拟范式）**：大量后续工作通过给 ODE 施加正则化来降低数值积分刚性与步数，包括状态空间增广（Dupont et al., 2019）、加入传输势能或动能/雅可比正则项（Yang & Karniadakis, 2019; Finlay et al., 2020; Onken et al., 2021; Tong et al., 2020; Kelly et al., 2020），以及随机采样积分时间区间（Du et al., 2022）。作者指出，这类方法仅仅让 ODE 更容易求解，并未从根本上改变依赖 ODE 模拟的训练算法。
- **免模拟（simulation-free）CNF 先驱与剩余障碍**：另一方向显式规定目标概率路径与动力学以避开训练期 ODE 模拟。其中，Moser Flow（Rozen et al., 2021）在先验密度与目标密度之间做线性插值，但损失函数包含在高维空间难以准确估计的积分；Ben-Hamu et al. (2022) 采用了与本文相近的一般概率路径匹配思路，但在随机小批量优化设定下产生有偏梯度。相比之下，Flow Matching 借助 Theorem 1 与 Theorem 2 同时达成免模拟、无偏随机梯度以及无需散度计算的单一均方回归形式，从而直接扩展到高维图像。
第二条主线：扩散模型、条件分数匹配与超越扩散的概率路径构造。
- **与去噪分数匹配的继承与推广**：扩散模型（Sohl-Dickstein et al., 2015; Ho et al., 2020; Song & Ermon, 2019）通过构造随机加噪扩散过程间接定义目标概率路径；Song et al. (2020b) 阐明其训练核心在于去噪分数匹配（Denoising Score Matching, Vincent, 2011），即用单样本条件目标提供对边缘分数匹配的无偏梯度。本文的 Conditional Flow Matching（Eq. 9 与 Theorem 2）明确受这一条件无偏等价性启发，但把匹配对象从分数函数推广为直接匹配生成向量场 $u_t(x)$。
- **与扩散改进路线及有限时间桥构造的差别**：在扩散框架下，后续工作围绕损失重加权（ScoreFlow, Song et al., 2021）、分类器引导与 U-Net 架构改进（Dhariwal & Nichol, 2021）以及可学习噪声调度（Nichol & Dhariwal, 2021; Kingma et al., 2021）取得进展。作者特别强调，Nichol & Dhariwal (2021) 与 VDM（Kingma et al., 2021）虽允许学习噪声调度，但仍受限于单参数简单扩散过程所定义的高斯条件路径子集，**不包含本文的 OT 条件路径**（后者将均值线性系数 $t$ 与标准差线性系数 $1 - (1 - \sigma_{\min})t$ 解耦于随机扩散微分方程之外）。此外，扩散桥理论路线（De Bortoli et al., 2021; Wang et al., 2021; Peluchetti, 2021）通过有限时间扩散桥来消除无限时间去噪构造在终端的先验近似误差；而本文在直接规定概率路径时，通过令 $\mu_0 = 0, \sigma_0 = 1$（如 OT 路径 Eq. 20）自然满足精确初始分布边界。
- **概率流视角与同期工作（Concurrent Work）**：已有文献（Maoutsa et al., 2020a; Song et al., 2020b; 2021）建立了扩散过程与共享同一边缘路径的确定性 CNF（概率流 ODE）之间的对应关系；本文则彻底跨出扩散过程构造，直接面向任意概率路径设计训练目标，同时保留高效训练与精确似然计算。作者客观记录了三项同期工作：Rectified Flow（Liu et al., 2022）与 Stochastic Interpolants（Albergo & Vanden-Eijnden, 2022）独立提出了与本文相似的免模拟 CNF 条件训练目标；Action Matching（Neklyudov et al., 2023）则在假设 $u_t$ 为梯度场的条件下推导了隐式训练目标。
作者评价与核实边界：本节对前驱工作缺陷的概括（如 Moser Flow 高维积分难算、Ben-Hamu et al. 小批量有偏梯度、VDM 不含 OT 路径）均与原论文技术设定相符；对同期工作的表述客观克制，未在正文实验中加入与 Rectified Flow 或 Stochastic Interpolants 的直接定量对照（合理，属同期工作）。此外，原文在 Section 5 页面排版了 2D 棋盘格对比图 [Fig4 精读](#fig4)，将在 Section 6.2 采样效率部分结合展开。

## 6.Conclusion Cross-Check and Social Responsibility
本节对应原论文实验章之后的两个独立非实验章节：Section 7 Conclusion（已在 `# First Time` 的 `## 3.Conclusion` 逐句精读，此处结合理论精读做回指核对）与 Section 8 Social responsibility（全量精读）。
**Section 7（Conclusion）理论回指与补充语境**：在完成 Section 2–5 的完整公式推导后回看结论三句，可以更清晰地锚定其精确证据支撑与未验证边界：(1)“依靠条件构造轻松扩展到极高维度”严格对应 Theorem 1（边缘向量场聚合）、Theorem 2（FM/CFM 无偏梯度等价）与 Theorem 3（一般高斯路径闭式条件场），使高维图像训练彻底脱离 ODE 模拟与散度计算；(2)“放弃随机扩散构造转而直接规定概率路径”在 Section 4.1 落地为摆脱 VP/VE 单参数扩散调度并引入 McCann OT 线性位移插值（Eq. 20–24），解决有限时间未抵纯噪声与端点奇异两大结构缺陷；(3) 结论末尾展望的“非各向同性高斯（non-isotropic Gaussians）或更一般核函数（more general kernels）”直接指向突破 Eq. (10) 中各向同性标量方差 $\sigma_t(x_1)^2 I$ 的限制，该方向在本文仅属开放构想，尚未给出闭式流推导或实验检验。
**Section 8（Social responsibility）精读**：本节设置目的是交代大规模图像生成模型的伦理风险缓解思路与训练算力能耗意义，正文仅一段两层论点：
- **潜在滥用风险与缓解建议**：作者承认图像生成模型除众多正面应用外，亦可能被用于有害目的（原文写作 harmful proposes，属 purposes 的轻微拼写笔误）。提出的缓解方向包括使用内容受控的训练集（content-controlled training sets）以及对生成图像实施验证与分类过滤（image validation/classification）。此处属于作者给出的高层治理建议，本文并未在 ImageNet/CIFAR-10 实验中加入内容安全审核或有害生成评估。
- **训练算力与能源节约主张**：作者引用 Amodei & Hernandez (2018) 与 Thompson et al. (2020) 指出训练大型深度学习模型的能源需求正快速攀升，主张聚焦于用更少梯度更新次数与更低图像吞吐量完成训练的方法，从而实现可观的时间与能源节约。证据连接至 Section 6.1：在 ImageNet-128 上 FM-OT 相比 Dhariwal & Nichol (2021) 将训练图像总吞吐量降低约 33%（尽管模型参数量增大 25%），且在 ImageNet-64 收敛更快（[Fig5 精读](#fig5)）、在 CIFAR-10 与 ImageNet 上自适应采样 NFE 大幅减少（[Table1 精读](#table1)）。需明确证据边界：该节能主张是基于训练吞吐量与采样 NFE 缩减的合理推论，原文未公布不同方法在同一硬件上的端到端挂钟耗时（wall-clock time）、GPU 功耗或碳排放实测数据。
至此，正文全部非实验章节精读完毕；以下两节依次展开全部正文图表六步精读（`## 7.Body Figures and Tables`）与实验章剩余细节（`## 8.Experiments`），随后逐章覆盖 Appendix A–F 全部证明、推导与补充图表。

## 7.Body Figures and Tables
本节对正文全部 9 项图表（Figure 1–7 与 Table 1–2）执行六步精读，覆盖所有子图面板、坐标刻度、图例、异常趋势与比较协议。顺序遵循原文版面自上而下混排（注：原文在 Section 6 页面中由于 LaTeX 浮动体排版，将 Figure 6 置于 Table 1 下方、Section 6.1 之前，而将 Figure 5 以环绕图嵌入 Section 6.1 右下角，形成版面顺序 `Table 1 → Figure 6 → Figure 5` 与正文引用顺序 `Table 1 → Figure 5 (Sec 6.1) → Figure 6 (Sec 6.2)` 的错位；以下条目按版面顺序列出并在各条目中注明对应章节）。
<font color="#ff0000">正文最核心图选定与回看重点：</font>从全部正文图表中选定 **Fig2** 标红为核心图。原因在于 Fig2 直接将全文最关键的范式转换可视化——展示为何从扩散条件分数 $\nabla \log p_t(x \mid x_1)$ 转向 OT 条件向量场 $u_t(x \mid x_1)$ 会让时间上的目标方向保持严格恒定，从而串联起 Section 4 的 Theorem 3 / Eq. (21)、[Fig3 精读](#fig3) 的无过冲直线轨迹，以及 Section 6 全部训练加速与低 NFE 采样收益；回看时应重点对照 Fig2 中扩散分数的汇点漂移、边界蓝化（梯度爆炸）与 OT 场的常方向单调缩放，并联合附录 [Fig8 精读](#fig8) 核对 VP 扩散条件向量场本身的时变旋转特征。
<a id="fig1"></a>
#### Fig1:
1. **位置与目的**：原题为 *Unconditional ImageNet-128 samples of a CNF trained using Flow Matching with Optimal Transport probability paths*，以环绕图嵌入 Section 1（Introduction），直观回应“CNF 能否突破维度限制并扩展至高分辨率自然图像生成”的开篇问题。
2. **读法**：全图为 6 行 $\times$ 6 列共 36 张无条件生成的 ImageNet $128\times 128$ 彩色自然图像，无类别标签或条件引导输入，未标注具体 NFE 或求解器名称（按 Section 6 默认配置使用 `dopri5` 容差 $10^{-5}$）。
3. **逐项展开**：36 张图像涵盖高度多样的自然物体与场景，包括热气球、碗装菜肴、大象、校车、蝴蝶、鹦鹉、犬类、公鸡、瀑布山景、复古汽车、彩绘陶瓷壶、意面与公交车等，全局构图完整、纹理细节清晰且色彩自然。
4. **趋势与边界观察**：Section 1 末句明确写明这些是“selected（精选）”样本，因此 Fig1 仅能证明 FM-OT 模型具备生成高质量多样化 $128\times 128$ 图像的能力上限，不能单独代表无挑选分布的平均视觉保真度。
5. **正文对应**：定量质量由 [Table1 精读](#table1) 右表（无条件 ImageNet-128 FID 20.9、NLL 2.90 BPD）支撑；无挑选（non-curated）样本分布需对照附录 [Fig13 精读](#fig13)（150 张随机网格，可见部分纹理扭曲或语义混叠样本）。
6. **结论与边界**：Fig1 支持“免模拟 FM-OT 首次将纯 CNF 无条件图像生成推进到 $128\times 128$ 高分辨率实用水准”，但定性判断须以随机样本集与 FID/NLL 定量结果为准。
<a id="fig2"></a>
#### <font color="#ff0000">Fig2:</font>
1. **位置与目的**：原题为 *Compared to the diffusion path's conditional score function, the OT path's conditional vector field has constant direction in time and is arguably simpler to fit with a parametric model. Note the blue color denotes larger magnitude while red color denotes smaller magnitude.* 位于 Section 4.1 顶部，用于可视化并解释为何 OT 条件向量场在几何与优化上比扩散条件分数函数更易于神经网络回归。
2. **读法**：全图从左至右分为三部分——最左窄面板为 2D 空间参照图，标出先验高斯分布 $p_0$（紫色密度云，黑方块标注原点 $0$）和目标单样本 $x_1$（右上方黑点）；中间 4 个方格为 `Diffusion path – conditional score function`，展示 $t = 0.0, 1/3, 2/3, 1.0$ 四个时刻的 VP 条件分数场 $\nabla \log p_t(x \mid x_1)$（基于 Eq. (18)）；右侧 4 个方格为 `OT path – conditional vector field`，展示相同四个时刻的 OT 条件向量场 $u_t(x \mid x_1)$（基于 Eq. (21)）。两组的起点高斯 $p_0$ 与终点高斯 $p_1$ 完全一致；黑色箭头表示向量场方向，底色表示向量场模长大小（<font color="#ff0000">蓝色表示大模长，红色表示小模长</font>）。
3. **逐项展开**：
- **参照面板**：明确原点 $0$ 位于左下方、目标点 $x_1$ 位于右上方，构建从左下至右上的单样本传输几何。
- **中间面板（Diffusion 条件分数，4 时刻）**：在 $t=0.0$ 时，所有箭头指向原点 $0$（因为此时分布中心位于 $0$，分数指向原点），原点附近呈深红（零模长），外围呈黄绿；在 $t=1/3$ 与 $t=2/3$ 时，随着均值 $\alpha_{1-t}x_1$ 逐渐移动，汇点从原点向右上方的 $x_1$ 漂移，空间中几乎所有位置的箭头方向都随时间持续旋转；到了 $t=1.0$，汇点抵达 $x_1$，但因方差 $1 - \alpha_{1-t}^2 \to 0$，整幅区域迅速变为深蓝，表示分数模长剧烈发散。
- **右侧面板（OT 条件向量场，4 时刻）**：在 $t=0.0, 1/3, 2/3, 1.0$ 全部四个时刻中，空间每一点的箭头方向**完全静止不变**，始终径向指向右上方固定汇点 $x_1 / (1-\sigma_{\min}) \approx x_1$；唯一变化是底色整体随时间从红橙（$t=0.0$ 较小模长）均匀过渡至黄绿（$t=1/3, 2/3$）再到蓝色（$t=1.0$ 较大但仍受 $1/\sigma_{\min}$ 约束的有限模长）。
4. **趋势与关键对照缺口**：Fig2 直观印证了 Section 4.1 的可分离公式 $u_t(x \mid x_1) = g(t)h(x \mid x_1)$。但必须注意一项比较口径细节：Fig2 左侧画的是**扩散条件分数** $\nabla \log p_t(x \mid x_1)$（传统 Score Matching 的回归目标），而右侧画的是**OT 条件向量场** $u_t(x \mid x_1)$；VP 扩散自身对应的**扩散条件向量场**（Eq. (19)，即 FM w/ Diffusion 的回归目标）并未放在 Fig2，而是放在附录 [Fig8 精读](#fig8)（可见其方向同样随时间旋转，且在 $t=0$ 模长极小而在 $t=1$ 剧烈增大）。
5. **正文对应**：直接对应 Section 4.1 Eq. (18)、Eq. (21) 与可分离式 $u_t(x \mid x_1) = g(t) h(x \mid x_1)$，并为 Section 6.1 的快速收敛（[Fig5 精读](#fig5)）与 Section 6.2 的低步数采样（[Fig7 精读](#fig7)）提供几何解释。
6. **结论与边界**：Fig2 仅展示单样本条件场（一个 $x_1$）在 2D 空间的形态，只能说明“条件回归目标的几何复杂度显著降低”，尚需结合多样本边际聚合（[Fig4 精读](#fig4)）和高维图像实验（[Table1 精读](#table1)）验证实际边际流场与泛化优势。
<a id="fig3"></a>
#### Fig3:
1. **位置与目的**：原题为 *Diffusion and OT trajectories*，以环绕图位于 Section 4.1 Example II，对比单个数据点 $x_1$ 条件下，粒子在扩散条件向量场与 OT 条件向量场驱动下的积分轨迹形态。
2. **读法**：左右两面板分别为 `Diffusion` 与 `OT`。每个面板均标出左下黑色方块（先验中心 $0$）与右上黑色圆点（目标样本 $x_1$），以 5 条不同颜色曲线绘制从 5 个相同初始噪声点出发沿 ODE 演化至 $t=1$ 的粒子路径。
3. **逐项展开**：
- **`Diffusion` 面板**：5 条彩色轨迹呈明显弧形弯曲，其中绿色、橙色与蓝色轨迹先大幅偏离连线方向，甚至在到达 $x_1$ 前出现明显的“过冲（overshoot）”再反向折返（backtracking）汇入 $x_1$。
- **`OT` 面板**：从同样 5 个起点出发的 5 条彩色轨迹全部为严格笔直的线段，以恒定速率径直指向 $x_1$，没有任何弯曲或折返。
4. **趋势与机制解释**：扩散轨迹之所以弯曲并过冲，源于 VP 路径均值 $\alpha_{1-t}x_1$ 与标准差 $\sqrt{1-\alpha_{1-t}^2}$ 的非线性时间耦合；而 OT 条件流 $\psi_t(x) = (1 - (1-\sigma_{\min})t)x + t x_1$（Eq. (22)）对 $t$ 是一次线性函数，二阶时间导数恒为零，故条件轨迹严格笔直且恒速。
5. **正文对应**：直接支撑 Section 4.1 关于 OT 位移插值（Eq. (24)，McCann 1997）直线恒速特性的论述，也是数值 ODE 求解器在 OT 路径上截断误差更小（[Fig7 精读](#fig7)）的几何根源。
6. **结论与边界**：与 Fig2 相同，Fig3 展示的是单点条件流轨迹而非训练后神经网络学到的多模态边际流轨迹；真实数据分布下不同 $x_1$ 的直线在空间交叉，边际流轨迹不会绝对笔直（但仍显著更平直，见 [Fig4 精读](#fig4) 与 [Fig6 精读](#fig6)）。
<a id="fig4"></a>
#### Fig4:
1. **位置与目的**：原题为 *(left) Trajectories of CNFs trained with different objectives on 2D checkerboard data. The OT path introduces the checkerboard pattern much earlier, while FM results in more stable training. (right) FM with OT results in more efficient sampling, solved using the midpoint scheme.* 版面置于 Section 5 顶部，正文于 Section 6.2（Sample paths 与 Low-cost samples）引用，用于在直观可控的 2D 多模态分布上同时检验概率密度演化节奏、训练稳定性与极低 NFE 采样质量。
2. **读法**：全图由竖线分为左右两大块，每块均分三行对应三种模型（5 层 512 宽 MLP，相同学习率与超参数，见 Appendix E）：第一行 `Score matching w/ Diffusion`（右简写 `SM w/ Dif`）、第二行 `Flow Matching w/ Diffusion`（右简写 `FM w/ Dif`）、第三行 `Flow Matching w/ OT`（右简写 `FM w/ OT`）。热力图颜色从深紫（零密度）经蓝绿至亮黄（高密度）。左块每行包含 10 帧从 $t=0$（最左）至 $t=1$（最右）的边际密度快照；右块包含 4 列固定步长 Midpoint 求解器生成的终态密度，分别为 `NFE=4`、`NFE=8`、`NFE=10`、`NFE=20`。
3. **逐项展开**：
- **左块（密度路径演化，10 帧）**：第一行 `SM w/ Diffusion` 与第二行 `FM w/ Diffusion` 在前 6 帧几乎停留在各向同性高斯亮斑形态，直到最后 3–4 帧才迅速分裂出棋盘格；其中 `SM w/ Diffusion` 末帧格块边缘略显模糊且中间出现微弱噪点，而 `FM w/ Diffusion` 更规整。第三行 `FM w/ OT` 从第 4–5 帧就已清晰浮现 4 团聚簇与棋盘结构，随后平滑均匀地锐化至边界清晰、空洞干净的终态棋盘格。
- **右块（Midpoint 低步数采样，4 列）**：在 `NFE=4` 时，`SM w/ Dif` 与 `FM w/ Dif` 完全退化为对角条纹/交叉线伪影，而 `FM w/ OT` 已勾勒出初步的棋盘方格轮廓；在 `NFE=8` 与 `NFE=10` 时，`SM w/ Dif` 与 `FM w/ Dif` 仍布满深色空洞与扭曲边界，而 `FM w/ OT` 已呈现近乎完整的清晰棋盘格；到 `NFE=20` 时三者均可辨认，但 `FM w/ OT` 方格填充最均匀。
4. **趋势与异常**：注意一个细微但重要的观察——在相同 VP 扩散路径上，左块 `FM w/ Diffusion` 比 `SM w/ Diffusion` 末帧更干净，且结合附录 [Fig9 精读](#fig9) 可见 `ScoreFlow` 与 `DDPM` 在同超参数下也呈现出相似的“后期骤变”密度演化节奏。
5. **正文对应**：直接验证 Section 6.2 中“OT 路径更早开始生成结构、低 NFE 固定步长求解优势明显”的主张；同时证明即使在多模态非凸分布上，由条件直线聚合出的边际向量场依然保持极佳的数值可积性。
6. **结论与边界**：Fig4 为 2D 低维可控实验，提供了直觉清晰的多模态边际证据，但未报告该 2D 任务的定量 Wasserstein/KL 距离，高维有效性仍需依托 [Table1 精读](#table1) 与 [Fig7 精读](#fig7)。
<a id="table1"></a>
#### Table1:
1. **位置与目的**：原题为 *Likelihood (BPD), quality of generated samples (FID), and evaluation time (NFE) for the same model trained with different methods.* 位于 Section 6.1 顶部，是全文最核心的定量对比主表，用于回答“在相同 U-Net 架构与受控预算下，FM-Diffusion 与 FM-OT 相比 DDPM、Score Matching 与 ScoreFlow 在似然、样本质量与采样计算量上表现如何”以及“FM-OT 在无条件 ImageNet-128 上相对既有 GAN 基线处于何种水平”。
2. **读法**：全表由左右两个独立子表并排构成。左表覆盖三个无条件图像数据集：`CIFAR-10`、`ImageNet 32×32`、`ImageNet 64×64`，每个数据集列三项越小越优指标：`NLL↓`（测试集负对数似然，单位 bits per dimension, BPD，采用均匀反量化重要性采样，见 Appendix E.2）、`FID↓`（50k 生成样本的 Fréchet Inception Distance）、`NFE↓`（自适应 `dopri5` 求解器在容差 $10^{-5}$ 下生成 50k 样本的平均函数评估次数）。行分为两组：`Ablations`（DDPM、Score Matching、ScoreFlow）与 `Ours`（FM w/ Diffusion、FM w/ OT）。右表为无条件 `ImageNet 128×128`，仅列 `NLL↓` 与 `FID↓`（不含 NFE），对比 6 个文献 GAN 基线（`–` 表示 GAN 无法计算精确似然）与 `FM w/ OT`。全表加粗标示各列最优值（仅 `FM w/ OT` 行被加粗）。
3. **逐项展开**：
- **CIFAR-10（左表第 1 组）**：DDPM（NLL 3.12 / FID 7.48 / NFE 274）、Score Matching（3.16 / 19.94 / 242）、ScoreFlow（3.09 / 20.78 / 428）vs FM w/ Diffusion（3.10 / 8.06 / 183）与 FM w/ OT（**2.99** / **6.35** / **142**）。FM w/ OT 全面领先，NLL 较次优 ScoreFlow 降 0.10 BPD，FID 较次优 DDPM 降 1.13，NFE 较 DDPM 减少 48.2%。
- **ImageNet 32×32（左表第 2 组）**：DDPM（3.54 / 6.99 / 262）、Score Matching（3.56 / 5.68 / 178）、ScoreFlow（3.55 / 14.14 / 195）vs FM w/ Diffusion（3.54 / 6.37 / 193）与 FM w/ OT（**3.53** / **5.02** / **122**）。FM w/ OT 再次包揽三项最优，NFE 相比次优 Score Matching 降 31.5%，相比 DDPM 降 53.4%。
- **ImageNet 64×64（左表第 3 组）**：DDPM（3.32 / 17.36 / 264）、Score Matching（3.40 / 19.74 / 441）、ScoreFlow（3.36 / 24.95 / 601）vs FM w/ Diffusion（3.33 / 16.88 / 187）与 FM w/ OT（**3.31** / **14.45** / **138**）。FM w/ OT 的 FID 比 DDPM 低 2.91、比 FM w/ Diffusion 低 2.43，NFE 比 ScoreFlow 节省 77.0%、比 DDPM 节省 47.7%。
- **ImageNet 128×128（右表）**：6 个无条件 GAN 模型 FID 从 MGAN 的 58.9、PacGAN2 的 57.5、Logo-GAN-AE 的 50.9、Self-cond. GAN 的 41.7、Uncond. BigGAN 的 25.3 降至 PGMGAN 的 21.7；`FM w/ OT` 取得 **20.9** FID，且同时提供 **2.90** BPD 的似然估计。
4. **趋势、例外与核查发现**：
- **FM w/ Diffusion 并非在所有单项上均胜过所有扩散基线**：尽管在 CIFAR-10 与 ImageNet-64 上 FM w/ Diffusion 明显优于 Score Matching 与 ScoreFlow，但在 ImageNet-32 上 Score Matching 的 FID（5.68 vs 6.37）与 NFE（178 vs 193）略优于 FM w/ Diffusion，在 CIFAR-10 上 DDPM 的 FID（7.48 vs 8.06）与 ScoreFlow 的 NLL（3.09 vs 3.10）略优于 FM w/ Diffusion。真正实现全指标碾压的是 **FM + OT 路径的组合**。
- **CIFAR-10 绝对 FID 偏高**：作者在 Section 6.1 坦承 CIFAR-10 上 6.35 的 FID 高于 Ho et al. (2020) 与 Song et al. (2020b; 2021) 的历史最佳结果（通常 2–3），归因于直接沿用了面向 ImageNet 设计的 Dhariwal & Nichol (2021) U-Net 架构而未针对 CIFAR-10 调优。
- **与附录 Table 4 的细微数值差异**：核对附录 [Table4 精读](#table4)（$K=15$）发现，ImageNet-32 上 Score Matching 与 FM w/ Diffusion 的 NLL 在 Table 4 分别为 3.57 与 3.56，而在 Table 1 左表分别印为 3.56 与 3.54（相差 0.01–0.02 BPD；其余全部 13 个 NLL 数值两表完全一致），差异来源原文未作说明，可能源于不同批次重要性采样或评测脚本更新。
- **右表比较协议边界**：右表对比的是已发表 GAN 文献数字而非同架构重训扩散模型，且作者明确说明排除了使用自监督 ResNet50 条件信息的 IC-GAN（Casanova et al., 2021），此外右表未报告 ImageNet-128 的平均 NFE。
5. **正文对应**：全面支撑 Section 6.1 的核心实证结论；左表的训练超参数见附录 [Table3 精读](#table3)，不同 $K$ 值反量化 NLL 见 [Table4 精读](#table4)，其中 Section 6.1 写“基线允许更多迭代以更好收敛”，而 Appendix E 写“相同 Epoch 数”，实际以 Table 3 公布的统一 Epoch 数为主要基准。
6. **结论与边界**：Table 1 为“同架构受控条件下 FM-OT 同时改善 NLL、FID 与自适应 ODE NFE”提供了最强定量证据，但对 CIFAR-10 最优架构上限以及 ImageNet-128 上与同规模扩散模型的直接受控对比仍有证据空白。
<a id="fig6"></a>
#### Fig6:
1. **位置与目的**：原题为 *Sample paths from the same initial noise with models trained on ImageNet 64×64. The OT path reduces noise roughly linearly, while diffusion paths visibly remove noise only towards the end of the path. Note also the differences between the generated images.* 版面置于 Table 1 正下方，正文于 Section 6.2（Sample paths）引用，将 Fig4 在 2D 棋盘格观察到的演化节奏差异扩展到高维自然图像空间。
2. **读法**：全图横向排布三个 3 行 $\times$ 7 列图像矩阵，依次为 `Score Matching w/ Diffusion`、`Flow Matching w/ Diffusion` 与 `Flow Matching w/ OT`。同一行在三个矩阵中共享完全相同的初始随机噪声种子 $x_0$（共 3 个样本：第 1 行石拱桥风景、第 2 行摩托车、第 3 行绿色容器/绿植）；每行 7 列按时间从左（$t=0$ 纯噪声）到右（$t=1$ 终态生成图像）依次展示采样中间状态。
3. **逐项展开**：
- **`Score Matching w/ Diffusion`（左）与 `Flow Matching w/ Diffusion`（中）**：第 1 至第 4 列几乎被高强度彩色高斯噪声淹没，人眼几乎无法分辨物体轮廓；直至第 5 列才隐约浮现大块色调，主体结构与清晰纹理集中在最后两列（第 6–7 列）突然涌现。
- **`Flow Matching w/ OT`（右）**：噪声衰减呈近似线性节奏——从第 2–3 列起即可辨认石拱桥穹顶、深色车体与绿色主体的布局和明暗关系，第 4–7 列平滑渐进地去除剩余噪声并锐化细节。
4. **趋势与细节观察**：图注特别提醒观察同一初始噪声生成的终态图像差异——虽然三者共享相同种子并对应相似大致语义（桥、摩托、绿色物品），但在局部构图、背景色调与物体细节上存在明显区别，表明三种训练方法学到的边际流映射 $\phi_1(x_0)$ 并不完全相同。
5. **正文对应**：直接印证 Section 6.2 对“OT 路径更早开始去噪生成、扩散路径直至末尾才消除噪声”的论述，并与 2D 棋盘格（[Fig4 精读](#fig4)）及低 NFE 误差曲线（[Fig7 精读](#fig7)）形成一致证据链。
6. **结论与边界**：Fig6 为 3 个随机种子的定性轨迹展示，直观解释了为何固定步长 ODE 求解器在 OT 路径上更易保持低截断误差，但不具备统计代表性，定量效率结论须以 [Fig7 精读](#fig7) 为准。
<a id="fig5"></a>
#### Fig5:
1. **位置与目的**：原题为 *Image quality during training, ImageNet 64×64.* 以环绕图嵌入 Section 6.1（Faster training 段），用于检验 FM 与扩散基线在训练过程中的收敛速度与稳定性差异。
2. **读法**：横轴为训练轮数 `Epoch`（刻度 50, 100, 150, 200, 250），纵轴为样本质量指标 `FID`（范围 15–40，越小越优，虚线横向辅助网格间距为 5）。图例包含 5 条折线，每 50 个 Epoch 记录一个采样点：`FM OT`（蓝色实线）、`FM Dif`（橙色实线）、`SM Dif`（红色虚线）、`DDPM`（绿色虚线）、`ScoreFlow`（紫色虚线）。
3. **逐项展开**：
- **`FM OT`（蓝色实线）**：全程位于所有曲线最下方，从 Epoch 50 的约 25.3 单调平滑下降至 Epoch 100 约 20.8、Epoch 150 约 17.5、Epoch 200 约 16.0、Epoch 250 约 14.1–14.45（对应 Table 1 的 14.45）。
- **`FM Dif`（橙色实线）**：同样保持严格单调平稳下降，从 Epoch 50 约 28.4 依次降至约 24.8、20.7、16.8 与约 15.8–16.88。
- **`DDPM`（绿色虚线）**：Epoch 50 约 30.1，Epoch 100 约 23.7，Epoch 150 约 19.0（一度略低于 `FM Dif`），但 Epoch 200 明显反弹回升至约 22.1，随后在 Epoch 250 回落至约 17.0–17.36。
- **`SM Dif`（红色虚线）**：Epoch 50 约 31.8，Epoch 100 约 26.4，但在 Epoch 150 剧烈恶化飙升至约 32.0，之后在 Epoch 200/250 回落至约 20.1 / 19.7。
- **`ScoreFlow`（紫色虚线）**：波动最为剧烈，Epoch 50 与 Epoch 100 均超出纵轴上限 40（被截断），Epoch 150 降至约 32.5，Epoch 200 再次反弹冲出 40 以上，至 Epoch 250 才回落至约 24.5–24.95。
4. **趋势与异常**：两条实线（FM 家族）呈现平滑单调收敛，而三条虚线（传统扩散损失）均出现不同程度的非单调反弹甚至剧烈震荡；尤其 `ScoreFlow` 纵轴被截断于 40，说明其部分训练阶段采样质量严重退化。此外 Epoch 250 处所有曲线仍在下降区间末端，未呈现完全平坦平台。
5. **正文对应**：直接支撑 Section 6.1“FM-OT 更快且更大幅度降低 FID”与摘要中“FM 用于扩散路径比分数匹配更稳定鲁棒”的断言，并与附录 [Fig10 精读](#fig10) 中 CIFAR-10 训练期 NFE 稳定性曲线互相呼应。
6. **结论与边界**：Fig5 为单次训练运行记录，未报告多种子方差带，且仅展示 ImageNet-64 上至 250 Epoch 的恒定学习率设置（Table 3）；更大训练轮数下 DDPM 是否能追平或是否需要学习率衰减仍留有讨论空间。
<a id="fig7"></a>
#### Fig7:
1. **位置与目的**：原题为 *Flow Matching, especially when using OT paths, allows us to use fewer evaluations for sampling while retaining similar numerical error (left) and sample quality (right). Results are shown for models trained on ImageNet 32×32, and numerical errors are for the midpoint scheme.* 位于 Section 6.2 顶部，定量验证在低计算预算（固定步长 ODE 求解器，$\mathrm{NFE} \le 100$）下，FM-OT 是否在数值截断误差与 FID 两个维度均优于扩散模型。
2. **读法**：全图横向排布 4 个子图，竖线左侧为数值误差图（1 面板），右侧为 3 个不同模型的 FID–NFE 对比面板，全部基于 Table 1 的 ImageNet $32\times 32$ 模型：
- **左面板（`Error of ODE solution`）**：横轴 `NFE`（20–100，实际起点 10），纵轴 `Error`（对数坐标，$10^{-2}$ 至 $10^{-1}$，定义为低 NFE 与 1000 NFE Midpoint 参考解之间的逐像素 MSE，平均 256 个随机噪声种子）。三条曲线分别为 `SM-Dif`（蓝）、`FM-Dif`（橙）、`FM-OT`（绿）。
- **右三面板（`Flow matching w/ OT`、`Flow matching w/ Diffusion`、`Score matching w/ Diffusion`）**：横轴 `NFE`（0–100），纵轴 `FID`（0–50，纵轴上限截断于 50，越小越优）。每个面板内比较 3 种经典现成固定步长 ODE 求解器：`Euler`（绿）、`Midpoint`（橙）、`RK4`（蓝）。
3. **逐项展开**：
- **左面板（数值误差）**：三种模型误差均随 NFE 增加近似幂律下降，但 `FM-OT`（绿）全程位于最下方，`FM-Dif`（橙）居中，`SM-Dif`（蓝）最高。例如在 $\mathrm{NFE} = 60$ 时 `FM-OT` 的误差已低于另外两者在 $\mathrm{NFE} = 100$ 左右的水平，与正文“达到相同数值误差仅需约 60% 的 NFE”一致。
- **右面板 1（`Flow matching w/ OT`）**：三种求解器在极低 NFE 下即迅速收敛——`Midpoint` 在 $\mathrm{NFE} = 10$ 时 FID 已约 12，在 $\mathrm{NFE} = 20$ 即逼近最优谷底（约 6–7）；`Euler` 在 $\mathrm{NFE} = 10$ 约 23、$\mathrm{NFE} = 20$ 约 10；`RK4` 在 $\mathrm{NFE} = 10$ 约 45（因单步占 4 次评估、步数过少），但在 $\mathrm{NFE} = 20$ 降至约 11；到 $\mathrm{NFE} \ge 40$ 时三种求解器全部收拢于 FID 5–6 附近。
- **右面板 2（`Flow matching w/ Diffusion`）**：`Midpoint` 仍表现良好（$\mathrm{NFE} = 10$ 约 13，$\mathrm{NFE} = 20$ 约 8），`RK4` 在 $\mathrm{NFE} = 20$ 仍超出 50，至 $\mathrm{NFE} = 40$ 才降至约 9；但一阶 `Euler` 在低步数下性能严重崩溃（$\mathrm{NFE} = 20$ 远超 50，$\mathrm{NFE} = 40$ 约 27，直至 $\mathrm{NFE} = 100$ 仍高达约 14）。
- **右面板 3（`Score matching w/ Diffusion`）**：所有固定步长求解器均大幅恶化——`Midpoint` 在 $\mathrm{NFE} = 20$ 达到局部最低约 17 后甚至在 40–100 区间略微上浮至约 20；`RK4` 在 $\mathrm{NFE} = 40$ 约 30、$\mathrm{NFE} = 100$ 仍约 23；`Euler` 在 $\mathrm{NFE} = 100$ 仍高达约 27。
4. **趋势与异常发现**：对比右面板 3 与 Table 1 左表可以发现一项极具启发性的异常：`Score matching w/ Diffusion` 用自适应 `dopri5`（NFE=178）在 Table 1 取得了 5.68 的不错 FID，但在 Fig7 的固定步长求解器下即使 NFE=100 也只能停留在 FID 20 左右！原因在于扩散分数场在 $t \to 1$ 附近高度病态/奇异（呼应 [Fig2 精读](#fig2) 末帧全蓝发散），均匀固定步长无法在近 $t=1$ 区域自动加密步长，必须依赖自适应求解器或专用非均匀时间离散化；而 `FM-OT` 向量场全域平滑无奇点，连最朴素的等步长 Euler/Midpoint 都能直接高效采样。
5. **正文对应**：直接定量验证 Section 6.2（Low-cost samples）及摘要中“使用现成通用数值 ODE 求解器即可快速可靠采样”的主张，且与附录 [Fig16 精读](#fig16)、[Fig17 精读](#fig17) 的高分辨率低 NFE 视觉效果一致。
6. **结论与边界**：Fig7 强有力地证明了 FM-OT 对现成固定步长 ODE 求解器的友好性，但实验仅报告了 ImageNet $32\times 32$ 一种分辨率的定量曲线，且未与 DDIM 或 DEIS 等扩散专用加速采样器做同 NFE 直接对比。
<a id="table2"></a>
#### Table2:
1. **位置与目的**：原题为 *Image super-resolution on the ImageNet validation set.* 以环绕表嵌入 Section 6.3，用于检验 FM-OT 框架能否平滑拓展到条件图像生成任务（$64\times 64 \to 256\times 256$ 图像超分辨率）。
2. **读法**：列为模型名称 `Model` 及四项指标：`FID↓`（越小越优）、`IS↑`（Inception Score，越大越优）、`PSNR↑`（峰值信噪比，越大越优）、`SSIM↑`（结构相似性，越大越优）。四行依次为：`Reference`（原始高清验证集自身参考上限，PSNR/SSIM 记为 `–`）、`Regression`（直接回归基线）、`SR3`（Saharia et al., 2022 扩散超分模型）、`FM w/ OT`（本文条件流匹配模型）。加粗标识不含 Reference 行的各列最优模型值。
3. **逐项展开**：
- **`Reference`**：FID 1.9、IS 240.8（提供验证集真实分布参考基准）。
- **`Regression`**：FID 15.2、IS 121.1、PSNR **27.9**、SSIM **0.801**（像素级均方误差最优，但输出过平滑，感知质量最差）。
- **`SR3`**：FID 5.2、IS 180.1、PSNR 26.4、SSIM 0.762（显著优于回归基线的感知指标，同时保持较高像素保真度）。
- **`FM w/ OT`**：FID **3.4**、IS **200.8**、PSNR 24.7、SSIM 0.747（相比 SR3，FID 再降 1.8、IS 提升 20.7，显著逼近 Reference 分布水平）。
4. **趋势与不利证据**：Table 2 清晰呈现经典的“感知质量—像素失真权衡（perception–distortion trade-off）”：`FM w/ OT` 在分布感知指标（FID、IS）上大幅领先 SR3，但在像素逐点保真指标上**低于** SR3（PSNR 低 1.7 dB，SSIM 低 0.015）以及 Regression（PSNR 低 3.2 dB，SSIM 低 0.054）。作者引用 Saharia et al. (2022) 观点认为 FID 与 IS 更能反映生成质量，并将 PSNR/SSIM 差距表述为“similar”，但客观来看 1.7 dB 的 PSNR 下降是实质性差异，表明 FM-OT 倾向生成更锐利真实的高频纹理而牺牲部分逐像素一致性。
5. **正文对应与缺失信息**：对应 Section 6.3 与附录超分样例 [Fig14 精读](#fig14)、[Fig15 精读](#fig15)。需明确记录原文缺口：论文未在正文或 Appendix E（包括 [Table3 精读](#table3)）中披露条件超分实验的具体网络结构、条件注入方式（例如低清图上采样拼接）、训练轮数、学习率及推理 NFE，因此该实验的可复现信息完整度低于无条件实验。
6. **结论与边界**：Table 2 证实 FM-OT 可有效拓展至高分辨率（$256\times 256$）条件生成并取得优异的 FID/IS，但在需要严格像素保真的复原场景（高 PSNR/SSIM 优先）以及与 SR3 同算力/同采样步数严格对齐方面仍缺少完整细节披露。
## 8.Experiments
原文第 6 节 `Experiments` 在 CIFAR-10（Krizhevsky et al., 2009）与 ImageNet 32/64/128/256 分辨率（Chrabaszcz et al., 2017；Deng et al., 2009）上系统验证了 Flow Matching 框架的密度估计、样本质量、训练收敛速度、低步数 ODE 采样效率与条件图像超分辨率能力（注：本节正文及全篇附录均**不含任何编号 Algorithm 伪代码框**，具体训练损失与采样公式见 Section 4 与 Appendix E，因此本笔记按规范省略独立的 `Algorithms` 节）。
**通用评测协议（Section 6 引言）**：除特别说明外，所有模型的对数似然与生成样本均使用自适应步长 ODE 求解器 `dopri5`（Dormand & Prince, 1980，依托 `torchdiffeq` 库 Chen, 2018），绝对误差容差与相对误差容差均设为 `atol=rtol=1e-5`。作者重点围绕两组对比展开消融：其一是训练目标消融（固定标准 VP 扩散路径，对比 DDPM 噪声预测、Score Matching、ScoreFlow 与本文 FM w/ Diffusion）；其二是概率路径消融（固定 FM 目标，对比 VP 扩散路径与 OT 位移插值路径）。
**Section 6.1 密度建模与 ImageNet 样本质量**：
- **受控同架构消融（CIFAR-10、ImageNet-32、ImageNet-64）**：所有对比模型均采用最小改动的 Dhariwal & Nichol (2021) U-Net 架构（具体通道数、深度、注意力分辨率、批大小与优化器配置见附录 [Table3 精读](#table3)），在统一无条件设定下对比 50k 样本的测试集 NLL（BPD，均匀反量化重要性采样）、FID 与自适应 `dopri5` 平均 NFE。结果汇总于 [Table1 精读](#table1) 左表：FM w/ OT 在全部 3 个数据集的 9 项指标中无一例外全部夺冠（CIFAR-10：2.99 BPD / 6.35 FID / 142 NFE；ImageNet-32：3.53 BPD / 5.02 FID / 122 NFE；ImageNet-64：3.31 BPD / 14.45 FID / 138 NFE）。作者诚实指出 CIFAR-10 上 6.35 的 FID 劣于已有专门面向 CIFAR-10 调优的扩散文献值，归因于直接复用 ImageNet 风格 U-Net 架构所致。
- **高分辨率无条件 ImageNet-128 扩展**：在 [Table1 精读](#table1) 右表中，FM w/ OT 首次将纯 CNF 无条件生成扩展至 $128\times 128$ 分辨率，达到 20.9 FID 与 2.90 BPD，超越 MGAN（58.9）至 PGMGAN（21.7）在内的 6 个无条件 GAN 基线；作者明确说明排除了借助自监督 ResNet50 特征作条件的 IC-GAN（Casanova et al., 2021）。无挑选生成结果展示于附录 [Fig11 精读](#fig11)、[Fig12 精读](#fig12) 与 [Fig13 精读](#fig13)。
- **更快的训练收敛与吞吐节省（Faster training）**：对比文献中传统扩散模型动辄上百万次迭代（如 ScoreFlow 1.3M 步、VDM 10M 步），FM 在受控实验中收敛显著更快。在 ImageNet-64 训练过程曲线（[Fig5 精读](#fig5)）中，FM-OT 与 FM-Dif 呈单调平滑下降，而 SM-Dif、DDPM 与 ScoreFlow 均出现不同程度反弹与震荡。在 ImageNet-128 规模上，Dhariwal & Nichol (2021) 训练了 4.36M 迭代 $\times$ batch size 256（总计约 1.116B 图像吞吐），而 FM-OT（采用参数量约大 25% 的模型）仅用 500k 迭代 $\times$ batch size 1536（约 0.768B 图像吞吐，[Table3 精读](#table3)），总图像吞吐量减少约 31%–33%（原文记为 33%，基于约 1.5k 近似）。此外，附录 [Fig10 精读](#fig10) 显示 Score Matching 在 CIFAR-10 训练期间采样 NFE 剧烈飙升后才回落，而 FM-OT 与 FM-Dif 的采样 NFE 在整个训练周期内始终保持平稳低位。
**Section 6.2 采样效率**：
- **ODE 采样机制与直觉**：推理采样从标准高斯 $x_0 \sim \mathcal{N}(0, I)$ 出发，沿训练好的向量场 $v_t$ 在 $t \in [0, 1]$ 上数值求解 ODE Eq. (1) 得到 $\phi_1(x_0)$。相比随机 SDE 采样，确定性 ODE 求解器在同等算力下数值误差更低（Kloeden et al., 2012）且可直接调用多种成熟数值积分方案（如 DDIM、指数积分器本质上也依托概率流 ODE 视角，见 Appendix D）。作者验证无论使用何种现成 ODE 求解器，FM w/ OT 始终生成最高效的采样器。
- **采样路径定性对比（Sample paths）**：在 ImageNet-64（[Fig6 精读](#fig6)）与 2D 棋盘格（[Fig4 精读](#fig4) 左块）中，OT 路径沿时间近乎线性地清除噪声并很早就形成清晰语义/几何结构，而扩散路径（无论用 SM 还是 FM 训练）在绝大部分时间仍被噪声主导，直到接近 $t=1$ 的极窄区间才骤然去噪。
- **低成本固定步长采样（Low-cost samples）**：针对 ImageNet-32 模型在固定步长求解器（$\mathrm{NFE} \le 100$）下的系统评测（[Fig7 精读](#fig7)）表明：(i) 以 1000 NFE Midpoint 解为真值基准（256 个随机种子），FM-OT 达到相同逐像素 MSE 误差仅需扩散模型约 60% 的 NFE；(ii) 在 Euler、Midpoint 与 RK4 三种通用求解器下，FM-OT 在极低 NFE（如 Midpoint NFE=20）即可达到接近最优的 FID，而 SM w/ Diffusion 在固定步长下严重退化（FID 停滞在 17–27 区间），充分凸显无奇点平直向量场对现成 ODE 求解器的决定性优势。2D 棋盘格 Midpoint 低步数效果见 [Fig4 精读](#fig4) 右块；ImageNet-128 与 ImageNet-256 在不同 NFE（10–100）下的同初始噪声视觉演进见附录 [Fig16 精读](#fig16) 与 [Fig17 精读](#fig17)。
**Section 6.3 低分辨率图像的条件采样（超分辨率）**：作者在 ImageNet 验证集上测试了 64×64 → 256×256 图像超分辨率条件生成，沿用 SR3（Saharia et al., 2022）评测协议，与原始验证集参考（Reference）、直接像素回归（Regression）及 SR3 对比。定量结果见 [Table2 精读](#table2)（FM-OT 的 FID 3.4 与 IS 200.8 大幅领先 SR3 的 5.2 与 180.1，但 PSNR 24.7 / SSIM 0.747 低于 SR3 的 26.4 / 0.762 与 Regression 的 27.9 / 0.801），视觉对比样本见附录 [Fig14 精读](#fig14) 与 [Fig15 精读](#fig15)。该实验证明 FM-OT 具备向高分辨率条件生成迁移的潜力，但正如 Table 2 精读指出，原文缺失该任务的网络条件架构、训练超参数与 NFE 汇报。

## 9.Appendix A: Theorem Proofs
本节对应原论文 Appendix A（Theorem Proofs），给出正文三大核心定理（Theorem 1、Theorem 2 与 Theorem 3）的完整形式化证明及所需正则性前提。由于 Theorem 1 与 Theorem 2 的完整逐步推演已分别整合进 `## 3.Flow Matching`，此处核对二者在附录中补充的严格正则条件，并完整推导附录中唯一带编号的公式 Eq. (25)（Theorem 3 证明核心步）。
- **Theorem 1 正则性条件核查**：证明从 Eq. (6) 出发，先后将时间求导 $\frac{d}{dt}$ 与空间散度 $\mathrm{div}$ 同对数据分布 $q(x_1)$ 的积分交换，再代入条件连续性方程与 Eq. (8)。Appendix A 显式指明两次求导与积分交换的依据为微积分 Leibniz 积分求导法则（Leibniz Rule），要求被积函数 $p_t(x \mid x_1) q(x_1)$ 与 $u_t(x \mid x_1) p_t(x \mid x_1) q(x_1)$ 满足连续可微与可积控制条件；同时需假定 $p_t(x) > 0$ 使 Eq. (8) 分母良定义。
- **Theorem 2 正则性条件核查**：为保证所有期望积分有限且允许两次调用 Fubini 定理交换 $\int dx$ 与 $\int dx_1$ 次序，Appendix A 显式补充两组假设：(1) 当 $\lVert x \rVert \to \infty$ 时，数据分布 $q(x)$ 与条件路径 $p_t(x \mid x_1)$ 以足够快的速度衰减趋于零；(2) 目标向量场 $u_t$、模型向量场 $v_t$ 及其参数梯度 $\nabla_\theta v_t$ 均有界。在此条件下，二次项与交叉内积项关于 $p_t(x)$ 的期望严格等于关于联合分布 $q(x_1) p_t(x \mid x_1)$ 的期望，而 $\lVert u_t(x) \rVert^2$ 与 $\lVert u_t(x \mid x_1) \rVert^2$ 的期望与 $\theta$ 无关，故 $\nabla_\theta \mathcal{L}_{\mathrm{FM}}(\theta) = \nabla_\theta \mathcal{L}_{\mathrm{CFM}}(\theta)$。
<font color="#ff0000">公式 Eq. (25)（Theorem 3 条件仿射流反解恒等式）</font>：
- 定位与目的：Appendix A Theorem 3 证明中的 Eq. (25)，通过条件仿射流 $\psi_t$ 的可逆性将拉格朗日视角 ODE 反解为欧拉视角条件向量场。
$$
\psi'_t(\psi^{-1}(y)) = w_t(y)
$$
- 符号与逐步推导：为书写简洁，Appendix A 引入局部记号 $w_t(x) = u_t(x \mid x_1)$，由流的定义 ODE Eq. (1) 得 $\frac{d}{dt}\psi_t(x) = w_t(\psi_t(x))$。因条件高斯路径满足 $\sigma_t(x_1) > 0$，仿射映射 $\psi_t(x) = \sigma_t(x_1) x + \mu_t(x_1)$（Eq. 11）对任意 $t \in [0, 1]$ 处处可逆；令 $x = \psi_t^{-1}(y)$（原文 Eq. 25 省略了逆映射的下标 $t$，记作 $\psi^{-1}(y)$）代入，并用撇号 $\psi'_t$ 强调先对 $\psi_t$ 的时间参数 $t$ 求导再在空间点 $\psi_t^{-1}(y)$ 处求值，即得 Eq. (25)。随后显式求逆得 $\psi_t^{-1}(y) = \frac{y - \mu_t(x_1)}{\sigma_t(x_1)}$，并对 $\psi_t(x)$ 关于 $t$ 求偏导得 $\psi'_t(x) = \sigma'_t(x_1) x + \mu'_t(x_1)$；将两式代入 Eq. (25) 立即得出 $w_t(y) = \frac{\sigma'_t(x_1)}{\sigma_t(x_1)}\big(y - \mu_t(x_1)\big) + \mu'_t(x_1)$，从而严格证明 Theorem 3（Eq. 15）。
- 边界说明：该反解的关键前提是 $\sigma_t(x_1) > 0$ 且 $\mu_t(x_1), \sigma_t(x_1)$ 对 $t$ 可微；当扩散路径在 $t = 1$ 处退化为 $\sigma_1(x_1) = 0$ 时 $\psi_1$ 不可逆，需如 Section 4.1 与 Appendix E.1 那样在 $[0, 1 - \epsilon]$ 上截断。

## 10.Appendix B: The Continuity Equation
本节对应原论文 Appendix B（The continuity equation），给出检验任意时变向量场 $v_t$ 是否生成概率密度路径 $p_t$ 的充要偏微分方程判据。
<font color="#ff0000">公式 Eq. (26)（连续性方程）</font>：
- 定位与目的：Appendix B Eq. (26)，引用最优传输经典专著 Villani (2009)，为全文 Theorem 1（Appendix A）、瞬时变量替换对数似然公式（Appendix C）以及时间反转与 Fokker-Planck 概率流等价证明（Appendix D）提供统一理论底座。
$$
\frac{d}{dt}p_t(x) + \mathrm{div}\big(p_t(x) v_t(x)\big) = 0
$$
- 直觉、符号与成立条件：其中散度算子 $\mathrm{div}$ 仅针对空间变量 $x = (x^1, \dots, x^d)$ 定义，即 $\mathrm{div} = \sum_{i=1}^d \frac{\partial}{\partial x^i}$。物理上，$p_t(x) v_t(x)$ 表示位置 $x$ 处的概率质量通量（flux），Eq. (26) 表达概率质量守恒：空间某点密度的瞬时增加率 $\frac{d}{dt}p_t(x)$ 恰好等于通量净流入率 $-\mathrm{div}(p_t(x) v_t(x))$。在 $v_t$ 与 $p_t$ 满足适当光滑性与无穷远处通量衰减条件下（Villani, 2009），Eq. (26) 是流 $\phi_t$ 满足推前方程 Eq. (3) 的充要条件。

## 11.Appendix C: Computing Probabilities of the CNF Model
本节对应原论文 Appendix C（Computing probabilities of the CNF model），系统交代在已知训练好的 CNF 向量场 $v_t$ 后，如何在任意测试数据点 $x_1 \in \mathbb{R}^d$ 上计算模型对数概率 $\log p_1(x_1)$、如何借助 Hutchinson 迹估计器扩展至高维图像，以及如何计入像素缩放变换 $\varphi$ 计算测试集 Bits-Per-Dimension（BPD）。
<font color="#ff0000">公式 Eq. (27)–(33)（瞬时变量替换与逆向增广 ODE 精确对数似然计算）</font>：
- 定位与目的：Appendix C 第一小段（ODE for computing $p_1(x_1)$），从连续性方程导出沿轨迹对数密度的微分演化，并构造由测试点 $x_1$ 逆向积分至先验点 $x_0$ 的耦合 ODE 系统。
$$
\log p_1(\phi_1(x)) - \log p_0(\phi_0(x)) = -\int_0^1 \mathrm{div}\big(v_t(\phi_t(x))\big) dt
$$
$$
\frac{d}{dt}\begin{bmatrix} \phi_t(x) \\ f(t) \end{bmatrix} = \begin{bmatrix} v_t(\phi_t(x)) \\ -\mathrm{div}\big(v_t(\phi_t(x))\big) \end{bmatrix}, \qquad \begin{bmatrix} \phi_0(x) \\ f(0) \end{bmatrix} = \begin{bmatrix} x_0 \\ c \end{bmatrix}
$$
$$
f(1) = c + \log p_1(x_1) - \log p_0(x_0)
$$
$$
\frac{d}{ds}\begin{bmatrix} \phi_{1-s}(x) \\ f(1-s) \end{bmatrix} = \begin{bmatrix} -v_{1-s}(\phi_{1-s}(x)) \\ \mathrm{div}\big(v_{1-s}(\phi_{1-s}(x))\big) \end{bmatrix}, \qquad \begin{bmatrix} \phi_1(x) \\ f(1) \end{bmatrix} = \begin{bmatrix} x_1 \\ 0 \end{bmatrix}
$$
$$
\log p_1(x_1) = \log p_0(x_0) - f(0)
$$
- 完整逐步推导与补推核验：
  1. 起点为连续性方程 Eq. (26) 与流 ODE Eq. (1)，引用瞬时变量替换公式（Chen et al., 2018; Ben-Hamu et al., 2022）：$\frac{d}{dt}\log p_t(\phi_t(x)) + \mathrm{div}(v_t(\phi_t(x))) = 0$（补推依据：由链式法则 $\frac{d}{dt}p_t(\phi_t(x)) = \frac{\partial p_t}{\partial t} + \langle \nabla p_t, v_t \rangle$，结合 Eq. (26) 与散度乘积法则 $\mathrm{div}(p_t v_t) = \langle \nabla p_t, v_t \rangle + p_t \mathrm{div}(v_t)$，化简得 $\frac{d}{dt}p_t(\phi_t(x)) = -p_t(\phi_t(x))\mathrm{div}(v_t(\phi_t(x)))$，两边同除以 $p_t > 0$ 即得）。
  2. 对 $t \in [0, 1]$ 两端积分，直接得到 **Eq. (27)**。
  3. 引入辅助标量函数 $f(t)$ 与轨迹 $\phi_t(x)$ 组成 $(d+1)$ 维正向增广 ODE 系统 **Eq. (28)** 及初值 **Eq. (29)**（其中 $\phi_0(x) = x_0$，$f(0) = c$ 为任意常数）。在向量场 $v_t$ 满足温和正则条件时解 $[\phi_t(x), f(t)]^T$ 唯一；记 $x_1 = \phi_1(x)$，将 Eq. (28) 第二行从 $0$ 积到 $1$ 并对照 Eq. (27) 即得 **Eq. (30)**：$f(1) = c + \log p_1(x_1) - \log p_0(x_0)$。
  4. 评测测试集时已知终端点 $x_1$ 而不知起点 $x_0$，需逆向求解 Eq. (28)：令逆向时间 $s \in [0, 1]$ 对应 $t = 1 - s$，由链式法则 $\frac{d}{ds} = -\frac{d}{dt}$ 得到逆向 ODE **Eq. (31)**，并设 $s = 0$（即 $t = 1$）初值 **Eq. (32)** 为 $\phi_1(x) = x_1, f(1) = 0$。
  5. 由 ODE 解唯一性，逆向解必与正向解在 $c = \log p_0(x_0) - \log p_1(x_1)$ 时完全重合（令 Eq. (30) 中 $f(1) = 0$ 反解 $c$），从而在 $s = 1$（即 $t = 0$）处同时得到回溯先验点 $x_0 = \phi_0(x)$ 与 $f(0) = \log p_0(x_0) - \log p_1(x_1)$，移项即得 **Eq. (33)**：$\log p_1(x_1) = \log p_0(x_0) - f(0)$。
<font color="#ff0000">公式 Eq. (34)–(35)（Hutchinson 迹估计器与无偏对数似然估计）</font>：
- 定位与目的：Appendix C 第二小段（Unbiased estimator to $p_1(x_1)$），解决高维图像空间（如 $d = 128 \times 128 \times 3 = 49152$）下直接计算精确散度 $\mathrm{div}(v_{1-s})$ 需要 $O(d)$ 次反向传播的算力瓶颈。
$$
\frac{d}{ds}\begin{bmatrix} \phi_{1-s}(x) \\ \tilde{f}(1-s) \end{bmatrix} = \begin{bmatrix} -v_{1-s}(\phi_{1-s}(x)) \\ z^T Dv_{1-s}(\phi_{1-s}(x)) z \end{bmatrix}
$$
$$
\log p_0(x_0) - \tilde{f}(0)
$$
- 符号、无偏证明与实用条件：遵循 FFJORD（Grathwohl et al., 2018），采样独立随机向量 $z \in \mathbb{R}^d$ 满足 $\mathbb{E}[z z^T] = I$（如标准高斯或 Rademacher 分布），用单次向量—雅可比积即可算出的 $z^T Dv_{1-s}(\phi_{1-s}(x)) z$ 替代精确散度，构成随机增广 ODE **Eq. (34)**（其中 $Dv_{1-s}$ 为 $v_{1-s}$ 关于空间变量的 $d \times d$ 雅可比矩阵，$\tilde{f}$ 为随机积分累积量，采用与 Eq. (32) 相同的初值 $\phi_1(x) = x_1, \tilde{f}(1) = 0$）。在精确求解 ODE（实践以 `atol=rtol=1e-5` 严格控制数值误差）且满足 Fubini 定理积分换序条件下，对 **Eq. (35)** 取关于 $z$ 的期望：
$$
\mathbb{E}_z\big[\log p_0(x_0) - \tilde{f}(0)\big] = \log p_0(x_0) - \mathbb{E}_z\left[\int_0^1 z^T Dv_{1-s}(\phi_{1-s}(x)) z \, ds\right] = \log p_0(x_0) - \int_0^1 \mathbb{E}_z\big[z^T Dv_{1-s}(\phi_{1-s}(x)) z\big] ds = \log p_0(x_0) - \int_0^1 \mathrm{div}\big(v_{1-s}(\phi_{1-s}(x))\big) ds = \log p_0(x_0) - \big(f(0) - f(1)\big) = \log p_1(x_1)
$$
其中关键一步用到迹恒等式 $\mathbb{E}_z[z^T Dv_{1-s} z] = \mathrm{tr}\big(Dv_{1-s} \mathbb{E}_z[zz^T]\big) = \mathrm{tr}(Dv_{1-s}) = \mathrm{div}(v_{1-s})$，以及 $\tilde{f}(1) = f(1) = 0$ 与 Eq. (30)。由此证明 Eq. (35) 是 $\log p_1(x_1)$ 的无偏估计量；注意需沿整条 ODE 轨迹固定同一随机向量 $z$，且实践存在单样本方差，需结合测试集平均及 Appendix E.2 的 $K$ 次均匀反量化重要性采样（Eq. 47）降低估计方差。
<font color="#ff0000">公式 Eq. (36)–(37)（图像缩放变换的对数雅可比修正与 BPD 计算）</font>：
- 定位与目的：Appendix C 第三、四小段（Transformed data 与 Bits-Per-Dimension computation），将训练在归一化区间 $[-1, 1]$ 上的模型密度精确折算回 $[0, 256]$ 图像域并换算为标准 BPD 指标。
$$
\log p_1(x) = \log \phi_* p_0(\varphi^{-1}(x)) - 7 d \log 2
$$
$$
\mathrm{BPD} = \mathbb{E}_{x_1}\left[-\frac{\log_2 p_1(x_1)}{d}\right] = \mathbb{E}_{x_1}\left[-\frac{\log p_1(x_1)}{d \log 2}\right]
$$
- 逐步推导与原文笔误核查：训练前对原始数据施加变换 $\varphi^{-1} : \mathbb{R}^d \to \mathbb{R}^d$，则在原始数据空间上的完整生成映射为复合流 $\psi(x) = \varphi \circ \phi(x)$（其中 $\phi : \mathbb{R}^d \to \mathbb{R}^d$ 为所训练的 CNF 模型）。由推前公式 Eq. (3)–(4) 与链式法则得 $p_1(x) = \psi_* p_0(x) = \big(\phi_* p_0(\varphi^{-1}(x))\big)\det[D\varphi^{-1}(x)]$，取对数得 $\log p_1(x) = \log \phi_* p_0(\varphi^{-1}(x)) + \log \det[D\varphi^{-1}(x)]$。对 $d = H \times W \times 3$ 图像，将每个像素从 $[-1, 1]$ 映到 $[0, 256]$ 的仿射变换为 $\varphi(y) = 2^7(y + 1)$（核对原文：正文此句误将 $\varphi$ 印作 $\phi$，语境确指 $\varphi$），其逆变换为 $\varphi^{-1}(x) = 2^{-7} x - 1$，雅可比矩阵为对角阵 $D\varphi^{-1}(x) = 2^{-7} I \in \mathbb{R}^{d \times d}$，故 $\det[D\varphi^{-1}(x)] = 2^{-7d}$、$\log \det[D\varphi^{-1}(x)] = -7 d \log 2$，立即导出 **Eq. (36)**。将 Eq. (36) 代入 BPD 定义 **Eq. (37)**（以自然对数 $\log$ 换底），得到测试集计算公式：
$$
\mathrm{BPD} = -\frac{\log \phi_* p_0(\varphi^{-1}(x))}{d \log 2} + 7
$$
常数项为 $+7$ 而非 $+8$，是因为 $[-1, 1]$ 区间宽度为 $2 = 2^1$ 而 $[0, 256]$ 宽度为 $256 = 2^8$，缩放因子恰为 $2^7 = 128$。其中 $\log \phi_* p_0(\varphi^{-1}(x))$ 由 Eq. (35) 在变换后数据 $\varphi^{-1}(x_1)$ 上估计，并在大规模测试集（原文末尾拼作 `test test`）上取平均。

## 12.Appendix D: Diffusion Conditional Vector Fields
本节对应原论文 Appendix D（Diffusion conditional vector fields），从随机微分方程（SDE）与 Fokker-Planck 方程出发，严格证明 Song et al. (2020b) Eq. (13) 的确定性概率流 ODE 向量场在限制于单样本 VE 与 VP 扩散条件路径时，与本文由 Theorem 3 直接反解得到的条件向量场 Eq. (17) 和 Eq. (19) 完全重合（核对原文笔误：Appendix D 首句误写作 `equations 16 and 19`，实际对应 VE 向量场 Eq. 17 与 VP 向量场 Eq. 19）。
**时间反转引理（Lemma 1）**：扩散文献习惯以 $t = 0$ 为数据、$t = 1$ 为噪声，为转换为本文 $t = 0$ 为噪声、$t = 1$ 为数据的约定，Appendix D 先证明 Lemma 1：若向量场 $u_t(x)$ 生成概率路径 $p_t(x)$，则反转向量场 $\tilde{u}_t(x) = -u_{1-t}(x)$ 在初值 $\tilde{p}_0(x) = p_1(x)$ 下生成反转路径 $\tilde{p}_t(x) = p_{1-t}(x)$。证明直接调用连续性方程 Eq. (26)：
$$
\frac{d}{dt}\tilde{p}_t(x) = \frac{d}{dt}p_{1-t}(x) = -p'_{1-t}(x) = \mathrm{div}\big(p_{1-t}(x) u_{1-t}(x)\big) = -\mathrm{div}\big(\tilde{p}_t(x)(-u_{1-t}(x))\big)
$$
其中第 2 步为复合求导，第 3 步代入 $p'_{1-t}(x) = -\mathrm{div}(p_{1-t}(x) u_{1-t}(x))$，第 4 步将负号移入散度内。
<font color="#ff0000">公式 Eq. (38)–(41)（Fokker-Planck 概率流向量场推导及 VE/VP 实例化）</font>：
- 定位与目的：Appendix D 第二至四小段，将标准前向扩散 SDE 的密度演化改写为连续性方程形式，提取等价确定性向量场 $w_t$，并逐一验证 VE 与 VP 特例。
$$
dy = f_t dt + g_t dw
$$
$$
\frac{dp_t}{dt} = -\mathrm{div}(f_t p_t) + \frac{g_t^2}{2}\Delta p_t
$$
$$
w_t = f_t - \frac{g_t^2}{2}\nabla \log p_t
$$
$$
w_t(y \mid y_0) = \frac{T'(t)}{2}\left(\frac{y - e^{-\frac{1}{2}T(t)} y_0}{1 - e^{-T(t)}} - y\right)
$$
- 逐步推导与符号核查：
  1. **一般概率流向量场（Eq. 38–40）**：给定标准 SDE **Eq. (38)**（漂移 $f_t$，与状态 $y$ 无关的标量扩散系数 $g_t$，维纳过程 $dw$），其解 $y_t$ 的概率密度 $p_t$ 满足 Fokker-Planck 方程 **Eq. (39)**，其中拉普拉斯算子 $\Delta = \mathrm{div}\nabla$（对 $y$ 作用）。利用对数导数恒等式 $\nabla p_t = (\nabla \log p_t) p_t$ 且 $g_t$ 不依赖空间坐标 $y$ 可移入散度算子内（Maoutsa et al., 2020a；原文中间行略写 $g_t^2$ 为 $g^2$），改写 Eq. (39) 为连续性方程：
$$
\frac{dp_t}{dt} = -\mathrm{div}\left(f_t p_t - \frac{g_t^2}{2}\frac{\nabla p_t}{p_t}p_t\right) = -\mathrm{div}\left(\left(f_t - \frac{g_t^2}{2}\nabla \log p_t\right)p_t\right) = -\mathrm{div}(w_t p_t)
$$
     从而由连续性方程 Eq. (26) 判定 **Eq. (40)** 定义的确定性向量场 $w_t = f_t - \frac{g_t^2}{2}\nabla \log p_t$ 精确生成同一边缘或条件概率路径 $p_t$。
  2. **VE 路径实例化**：前向 VE SDE 为 $dy = \sqrt{\frac{d}{dt}\sigma_t^2} dw$（即 $f_t = 0$，$g_t^2 = \frac{d}{dt}\sigma_t^2 = 2\sigma_t\sigma'_t$，满足 $\sigma_0 = 0$ 且随 $t \to 1$ 递增趋于无穷），其单样本转移核为 $p_t(y \mid y_0) = \mathcal{N}(y \mid y_0, \sigma_t^2 I)$，对数梯度为 $\nabla \log p_t(y \mid y_0) = -\frac{y - y_0}{\sigma_t^2}$。代入 Eq. (40) 得 $w_t(y \mid y_0) = -\frac{2\sigma_t\sigma'_t}{2}\left(-\frac{y - y_0}{\sigma_t^2}\right) = \frac{\sigma'_t}{\sigma_t}(y - y_0)$。再用 Lemma 1 反转时间，得反转路径 $\tilde{p}_t(y \mid y_0) = \mathcal{N}(y \mid y_0, \sigma_{1-t}^2 I)$ 的生成场 $\tilde{w}_t(y \mid y_0) = -\frac{\sigma'_{1-t}}{\sigma_{1-t}}(y - y_0)$，将记号 $(y, y_0)$ 对应回 $(x, x_1)$ 即与正文 Eq. (17) 完全一致。
  3. **VP 路径实例化与 Eq. (41)**：前向 VP SDE 为 $dy = -\frac{T'(t)}{2}y\,dt + \sqrt{T'(t)}dw$（核对原文笔误：原文该式漏印漂移项后的 $dt$），其中 $T(t) = \int_0^t \beta(s) ds$，对应系数 $f_s(y) = -\frac{T'(s)}{2}y$、$g_s = \sqrt{T'(s)}$，条件密度为 $p_t(y \mid y_0) = \mathcal{N}\big(y \mid e^{-\frac{1}{2}T(t)}y_0, (1 - e^{-T(t)})I\big)$，其分数为 $\nabla \log p_t(y \mid y_0) = -\frac{y - e^{-\frac{1}{2}T(t)}y_0}{1 - e^{-T(t)}}$。代入 Eq. (40) 得 **Eq. (41)**：$w_t(y \mid y_0) = -\frac{T'(t)}{2}y - \frac{T'(t)}{2}\left(-\frac{y - e^{-\frac{1}{2}T(t)}y_0}{1 - e^{-T(t)}}\right) = \frac{T'(t)}{2}\left(\frac{y - e^{-\frac{1}{2}T(t)}y_0}{1 - e^{-T(t)}} - y\right)$。再用 Lemma 1 反转时间并通分合并 $y$ 项：
$$
\tilde{w}_t(y \mid y_0) = -\frac{T'(1-t)}{2}\left(\frac{y - e^{-\frac{1}{2}T(1-t)}y_0}{1 - e^{-T(1-t)}} - y\right) = -\frac{T'(1-t)}{2}\left[\frac{e^{-T(1-t)}y - e^{-\frac{1}{2}T(1-t)}y_0}{1 - e^{-T(1-t)}}\right]
$$
     与正文 Eq. (19) 完全重合。
- 附录配套可视化衔接：原文在 Appendix D 末尾附上了两张补充对照图——展示 VP 扩散条件向量场 Eq. (19) 自身随时间演化形态的 [Fig8 精读](#fig8)，以及补充展示 ScoreFlow 与 DDPM 在 2D 棋盘格上密度演化轨迹的 [Fig9 精读](#fig9)。

## 13.Appendix E: Implementation Details
本节对应原论文 Appendix E（Implementation details，含 E.1 与 E.2 两小节），完整披露模型架构、扩散基线损失与采样公式、训练超参数、反量化 NLL 估计及 FID/IS 评测工具链，是复核 Section 6 比较公平性的核心技术档案。
**通用模型架构与预处理（Appendix E 引言）**：2D 棋盘格任务采用 5 层、每层 512 神经元的 MLP；所有图像任务均采用 Dhariwal & Nichol (2021) 的 U-Net 架构。图像预处理对高分辨率采用中心裁剪并缩放至目标尺寸，而 32×32 与 64×64 分辨率直接沿用 Chrabaszcz et al. (2017) 的下采样预处理。作者声称对比方法（FM-OT、FM-Diffusion、SM-Diffusion）始终在相同架构、相同超参数与相同 Epoch 数下训练（注意此处与 Section 6.1“基线允许更多迭代以更好收敛”在措辞上存在细微出入，实际统一超参数以 [Table3 精读](#table3) 为准）。
**Appendix E.1（Diffusion baselines）与公式 Eq. (42)–(46)**：
<font color="#ff0000">公式 Eq. (42)–(46)（扩散基线训练损失、噪声调度与统一 ODE 采样场）</font>：
- 定位与目的：Appendix E.1，统一在一般高斯条件路径 $p_t(x \mid x_1) = \mathcal{N}(x \mid \mu_t(x_1), \sigma_t^2(x_1)I)$ 记号下写出三大扩散基线（SM、ScoreFlow、DDPM）的训练目标及公平对比所用的确定性 ODE 采样向量场。
$$
\mathcal{L}_{\mathrm{SM}}(\theta) = \mathbb{E}_{t, q(x_1), p_t(x \mid x_1)} \lambda(t) \lVert s_t(x) - \nabla \log p_t(x \mid x_1) \rVert^2
$$
$$
= \mathbb{E}_{t, q(x_1), p_t(x \mid x_1)} \lambda(t) \left\lVert s_t(x) - \frac{x - \mu_t(x_1)}{\sigma_t^2(x_1)} \right\rVert^2
$$
$$
\mathcal{L}_{\mathrm{NM}}(\theta) = \mathbb{E}_{t, q(x_1), p_t(x \mid x_1)} \left\lVert \epsilon_t(x) - \frac{x - \mu_t(x_1)}{\sigma_t(x_1)} \right\rVert^2
$$
$$
= \mathbb{E}_{t, q(x_1), p_0(x_0)} \Big\lVert \epsilon_t\big(\sigma_t(x_1) x_0 + \mu_t(x_1)\big) - x_0 \Big\rVert^2
$$
$$
u_t(x) = -\frac{T'(1-t)}{2}\big[s_t(x) - x\big]
$$
- 逐步解析、符号核查与关键正负号勘误：
  1. **Score Matching 与 ScoreFlow 损失（Eq. 42–43）**：$s_t$ 为可学习分数网络，$\lambda(t)$ 为时间权重函数——取 $\lambda(t) = \sigma_t^2(x_1)$ 对应原始 Score Matching（SM; Song & Ermon, 2019），取 $\lambda(t) = \beta(1 - t)$ 对应以 NLL 上界为动机的 ScoreFlow（SF; Song et al., 2021）。**关键符号核查**：对高斯分布 $p_t(x \mid x_1) = \mathcal{N}(x \mid \mu_t(x_1), \sigma_t^2(x_1)I)$，精确对数梯度应为 $\nabla \log p_t(x \mid x_1) = -\frac{x - \mu_t(x_1)}{\sigma_t^2(x_1)}$；原文 Eq. (43) 写为 $+\frac{x - \mu_t(x_1)}{\sigma_t^2(x_1)}$（缺少负号），说明实际实现中网络 $s_t(x)$ 拟合的是**负分数** $-\nabla \log p_t(x)$。这一点由下文 Eq. (46) 及 DDPM 换算 $s_t(x) = \epsilon_t(x)/\sigma_t$ 得到交叉验证：将 $s_t(x) = +\frac{x - \alpha_{1-t}x_1}{1 - \alpha_{1-t}^2} = -\nabla \log p_t(x \mid x_1)$ 代入 Eq. (46) 恰得到 $-\frac{T'(1-t)}{2}\left(\frac{x - \alpha_{1-t}x_1}{1 - \alpha_{1-t}^2} - x\right)$，与 Appendix D 推导出的精确逆向 VP 概率流场 $\tilde{w}_t$（Eq. 19）符号完全一致！因此 Eq. (43) 与 Eq. (46) 内部自洽，仅 Eq. (42) 中少写了一个负号（或未注明 $s_t$ 拟合负分数）。
  2. **DDPM 噪声匹配损失（Eq. 44–45）**：引用 Ho et al. (2020) Eq. (14)，$\epsilon_t$ 为可学习噪声预测网络；将高斯重参数化 $x = \sigma_t(x_1) x_0 + \mu_t(x_1)$（其中 $x_0 \sim p_0(x_0) = \mathcal{N}(0, I)$）代入 Eq. (44)，满足 $\frac{x - \mu_t(x_1)}{\sigma_t(x_1)} = x_0$，精确化简为标准噪声预测损失 Eq. (45)。
  3. **VP 扩散调度参数**：沿用 Song et al. (2020b) 线性噪声调度 $\beta(s) = \beta_{\min} + s(\beta_{\max} - \beta_{\min})$，积分得 $T(s) = \int_0^s \beta(r) dr = s\beta_{\min} + \frac{1}{2}s^2(\beta_{\max} - \beta_{\min})$，超参数设为 $\beta_{\min} = 0.1$、$\beta_{\max} = 20$；为避开 $t = 1$ 分母奇点，训练、似然评估与采样的时间均截断采样在 $[0, 1 - \epsilon]$，且三者统一取 $\epsilon = 10^{-5}$。
  4. **统一确定性 ODE 采样（Eq. 46）**：为与 FM 进行严格同求解器对比，SM 与 ScoreFlow 训练后均将网络输出 $s_t(x)$ 代入 Eq. (46) 通过 ODE Eq. (1) 采样；DDPM 先做换算 $s_t(x) = \epsilon_t(x) / \sigma_t$（$\sigma_t = \sqrt{1 - \alpha_{1-t}^2}$）再代入 Eq. (46) 采样。
**Appendix E.2（Training & evaluation details）与公式 Eq. (47)**：
- **精度、优化器与学习率调度**：CIFAR-10 与 ImageNet-32 采用 FP32 全精度训练，ImageNet-64/128/256 采用 FP16 混合精度训练。全部模型使用 Adam 优化器：$\beta_1 = 0.9, \beta_2 = 0.999, \text{weight decay} = 0.0, \epsilon = 10^{-8}$。学习率采用恒定策略或分段线性（原文称 polynomial decay）策略：先经指定 Warmup 步数从 $10^{-8}$ 线性升至峰值学习率，随后线性衰减回 $10^{-8}$ 直至终步。完整架构与训练配置见 [Table3 精读](#table3)。
<font color="#ff0000">公式 Eq. (47)（均匀反量化重要性加权对数似然估计）</font>：
- 定位与目的：Appendix E.2 Eq. (47)，在离散整数像素 $x \in \{0, \dots, 255\}^d$ 上计算连续密度模型 $p_1$ 的有效对数似然下界（从而转换为 Table 1 与 Table 4 的测试集 BPD）。
$$
\log \frac{1}{K} \sum_{k=1}^K p_t(x + u_k), \quad \text{where } u_k \sim \mathcal{U}(0, 1)
$$
- 符号核对与性质说明：原文公式下标写作 $p_t(x + u_k)$ 并在随后文字中说明在 $t = 1$ 处用 `torchdiffeq`（Chen, 2018）的自适应 `dopri5`（`atol=rtol=1e-5`）求解；其中 $u_k \sim \mathcal{U}(0, 1)^d$ 为逐像素独立均匀反量化噪声，$K$ 为重要性采样样本数。按 Jensen 不等式，该估计量是对精确离散像素对数概率 $\log \int_{[0, 1]^d} p_1(x + u) du$ 的随机下界，且随 $K$ 增大期望单调升高（对应 NLL / BPD 单调收紧下降），各 $K$ 值结果见 [Table4 精读](#table4)。
- **FID / IS 评测脚本与训练期 NFE**：CIFAR-10 与 ImageNet-32/64 使用 TensorFlow `GAN` 库计算 FID/IS；ImageNet-128 为与 Dhariwal & Nichol (2021) 保持可比，采用 `openai/guided-diffusion` 公开评测脚本。CIFAR-10 训练期间采样 NFE 演化见 [Fig10 精读](#fig10)。

## 14.Appendix F: Additional Tables and Figures
本节对应原论文 Appendix F（Additional tables and figures），同时一并整合排布于 Appendix D 与 Appendix E 的补充图表（Figure 8–9 与 Table 3），按原文 PDF 自上而下出现顺序对全部 12 项附录图表执行六步精读。这些补充材料覆盖了 VP 扩散条件场机理补全、2D 基线补充、完整超参数档案、反量化 $K$ 值敏感性、训练期 NFE 稳定性、大规模无挑选样本（真实展现失败模式）以及高分辨率低 NFE 采样相变证据。
<a id="fig8"></a>
#### Fig8:
1. **位置与目的**：原题为 *VP Diffusion path's conditional vector field. Compare to Figure 2.* 位于 Appendix D 末尾，补全正文 [Fig2 精读](#fig2) 中省略的直接同口径对照——可视化 VP 扩散路径自身对应的条件向量场 $u_t(x \mid x_1)$（Eq. 19），即 `FM w/ Diffusion` 的直接回归目标。
2. **读法**：布局与配色严格复用 Fig2：最左为 2D 空间参照图（原点 $0$ 紫色先验高斯云与右上目标点 $x_1$），右侧 4 个方格按时间依次展示 `Diffusion path – conditional vector field` 在 $t = 0.0, 1/3, 2/3, 1.0$ 的方向箭头与模长着色（<font color="#ff0000">蓝色表示大模长，红色表示小模长</font>）。
3. **逐项展开**：
- **参照面板**：与 Fig2 完全一致的原点 $0$ 与右上目标点 $x_1$ 几何设置。
- $t = 0.0$：整幅方格呈均匀深红，表明全空间模长极小（趋近于零），箭头微弱且大致平行偏向右上，几乎尚未形成指向 $x_1$ 的汇聚中心。
- $t = 1/3$：底色转为橙黄（模长温和增长），箭头开始旋转并向中右偏上方向轻微弯曲汇聚。
- $t = 2/3$：汇点继续向右上移动，外围区域转为蓝绿（模长明显增大），近目标点附近保持浅橙。
- $t = 1.0$：所有箭头急剧汇聚指向 $x_1$，全幅迅速蓝化，表明模长在接近 $t = 1$ 时剧烈发散（对应 Eq. 19 分母 $1 - e^{-T(1-t)} \to 0$）。
4. **趋势与关键对比**：将 Fig8 与 Fig2 并列可见双层洞见：(a) 与 Fig2 中的扩散条件分数相比，VP 条件向量场在 $t = 0$ 不再强烈指向原点 $0$（避免了早期把粒子强行拉向原点再回头拉向 $x_1$ 的剧烈冲突），这直观解释了为何同用 VP 路径时 `FM w/ Diffusion` 训练比 `SM w/ Diffusion` 更稳健；(b) 与 Fig2 中的 OT 条件向量场相比，VP 条件向量场在空间各点的方向仍随时间明显旋转，且时间尺度上呈现“前期近零、末期骤增”的严重不均匀性。
5. **正文对应**：由 Section 4.1 末段直接引用，是连接 Eq. (19)、[Fig2 精读](#fig2)、[Fig3 精读](#fig3) 与 Section 6.2 扩散路径“前期几乎不动、后期骤然去噪”（[Fig6 精读](#fig6)）的核心机理拼图。
6. **结论与边界**：Fig8 补足了单样本条件下“VP 向量场 vs OT 向量场”的公平视觉对照，但同样属于单点 2D 条件场演示，不含多样本边际聚合的交叉干扰。
<a id="fig9"></a>
#### Fig9:
1. **位置与目的**：原题为 *Trajectories of CNFs trained with ScoreFlow (Song et al., 2021) and DDPM (Ho et al., 2020) losses on 2D checkerboard data, using the same learning rate and other hyperparameters as Figure 4.* 位于 Appendix D 末尾，补齐正文 [Fig4 精读](#fig4) 左块中未展示的另两种扩散训练目标（ScoreFlow 与 DDPM）的 2D 边际密度演化路径。
2. **读法**：上下两行分别标注 `ScoreFlow` 与 `DDPM`，每行 10 帧从左（$t = 0$ 标准高斯亮斑）至右（$t = 1$ 目标棋盘格密度），采用与 Fig4 相同的 5 层 512 宽 MLP、学习率、超参数与紫—绿—黄热力配色。
3. **逐项展开**：
- **`ScoreFlow`（上行，10 帧）**：第 1 至第 6 帧始终维持单峰圆形高斯斑块形态；第 7 帧出现十字裂纹初形，第 8–10 帧快速劈分出 4×4 棋盘结构，终态对比度较高但方格边缘存在轻微颗粒噪点。
- **`DDPM`（下行，10 帧）**：前 6 帧同样几乎停留在单峰高斯形态，第 7 帧才开始弱分化，第 8–10 帧迅速塑形出棋盘格；终态方格边界较 ScoreFlow 略微圆润平滑，低密度空洞区域较干净。
4. **趋势与异常**：Fig9 与 Fig4（左）合观揭示了一条贯穿全部四种扩散方法（SM、FM-Dif、ScoreFlow、DDPM）的共性规律——只要沿用 VP 扩散路径，无论采用何种损失重加权或回归目标，边际密度结构都集中推迟到最后 30%–40% 的时间区间才剧烈形成，与 FM-OT 从前期即均匀平滑演化的行为截然不同。
5. **正文对应**：呼应 Section 4.1、Section 6.2 与 Appendix E.1 对 VP 扩散路径固有时间非线性耦合的分析，证明 Fig4 展示的演化节奏差异源于**概率路径本身**而非仅限于 Score Matching 这一种扩散损失。
6. **结论与边界**：Fig9 未补充这两种模型在低 NFE Midpoint 求解器下的对应切片（类似 Fig4 右块），也未报告 2D 分布距离定量指标。
<a id="table3"></a>
#### Table3:
1. **位置与目的**：原题为 *Hyper-parameters used for training each model*，位于 Appendix E.2 顶部，汇总无条件图像实验中 CIFAR-10、ImageNet-32、ImageNet-64 与 ImageNet-128 四大基准的全部 U-Net 架构配置、硬件算力与优化器超参数。
2. **读法**：四列为 `CIFAR10`、`ImageNet-32`、`ImageNet-64`、`ImageNet-128`；14 行依次列出网络容量（Channels、Depth、Channels multiple、Heads、Heads Channels、Attention resolution、Dropout）、训练吞吐与预算（Effective Batch size、GPUs、Epochs、Iterations）以及学习率方案（Learning Rate、Learning Rate Scheduler、Warmup Steps，其中 `-` 表示恒定学习率无预热）。
3. **逐项展开**：
- **网络容量配置**：基础通道数分别为 256 / 256 / 192 / 256，残差块深度为 2 / 3 / 3 / 3，通道倍增系数随分辨率提升从 `1,2,2,2`（CIFAR-10、ImageNet-32）增至 `1,2,3,4`（ImageNet-64）和 `1,1,2,3,4`（ImageNet-128）；多头注意力统一采用 4 头、每头 64 通道，注意力作用分辨率从 16（CIFAR-10）扩展到 `16,8`（ImageNet-32）和 `32,16,8`（ImageNet-64/128）；四项任务 Dropout 均为 `0.0`。
- **算力与训练规模**：GPU 数量按分辨率倍增（2 / 4 / 16 / 32 卡），有效批大小分别为 256 / 1024 / 2048 / 1536；训练轮数与总步数分别为 CIFAR-10（1000 Epochs / 391k Iterations）、ImageNet-32（200 Epochs / 250k）、ImageNet-64（250 Epochs / 157k）、ImageNet-128（571 Epochs / 500k）。
- **学习率调度**：峰值学习率在 CIFAR-10 为 `5e-4`，在三个 ImageNet 任务均为 `1e-4`；ImageNet-64 采用 `Constant` 恒定学习率（无 Warmup），其余三项采用 `Polynomial Decay`（实质为线性预热 + 线性衰减至 $10^{-8}$），Warmup 步数分别为 45k / 20k / 20k。
4. **趋势与关键核查缺口**：Table 3 暴露出三点重要实验边界：(a) 未披露具体 GPU 型号与单次训练挂钟小时数，难以直接换算精确硬件能耗；(b) 正文 Section 6.3 的 64×64→256×256 条件超分辨率模型以及附录 Fig17 展示的无条件 ImageNet-256 模型**均未列入 Table 3**，缺少复现所需架构与训练步数参数；(c) 表格未给出关键超参数 $\sigma_{\min}$ 的取值以及是否使用模型参数指数移动平均（EMA）。
5. **正文对应**：直接支撑 Section 6.1 对 ImageNet-128 训练吞吐量（$500\text{k} \times 1536 \approx 0.768\text{B}$ 对比 Dhariwal & Nichol 的 $4.36\text{M} \times 256 \approx 1.116\text{B}$）与 [Table1 精读](#table1)、[Fig5 精读](#fig5) 的受控实验协议。
6. **结论与边界**：Table 3 保证了 CIFAR-10 与 ImageNet-32/64/128 无条件主实验具备较高的架构与优化器透明度，但在 $\sigma_{\min}$、EMA、超分架构与 ImageNet-256 配置上仍存在明显复现信息缺口。
<a id="table4"></a>
#### Table4:
1. **位置与目的**：原题为 *Negative log-likelihood (in bits per dimension) on the test set with different values of* $K$ *using uniform dequantization.* 浮动排布于 Appendix F 首页顶部，对应 Appendix E.2 Eq. (47)，检验不同重要性采样数 $K$ 对测试集 NLL（BPD）紧致度及各方法相对排名的敏感性。
2. **读法**：横跨 `CIFAR-10`（$K=1, 20, 50$）、`ImageNet 32×32`（$K=1, 5, 15$）与 `ImageNet 64×64`（$K=1, 5, 10$）三组数据集，行分为 `Ablation`（DDPM、Score Matching、ScoreFlow）与 `Ours`（FM w/ Diffusion、FM w/ OT），数值均为测试集 NLL（BPD，越小越优，全表未使用加粗）。
3. **逐项展开**：
- **CIFAR-10**（$K = 1 / 20 / 50$）：DDPM（3.24 / 3.14 / 3.12）、Score Matching（3.28 / 3.18 / 3.16）、ScoreFlow（3.21 / 3.11 / 3.09）、FM w/ Diffusion（3.23 / 3.13 / 3.10）、FM w/ OT（3.11 / 3.01 / 2.99）。随 $K$ 从 1 增至 50，所有方法均单调下降约 0.12–0.13 BPD，FM w/ OT 在全部 $K$ 值上均稳定领先次优 ScoreFlow 约 0.10 BPD。
- **ImageNet 32×32**（$K = 1 / 5 / 15$）：DDPM（3.62 / 3.57 / 3.54）、Score Matching（3.65 / 3.59 / 3.57）、ScoreFlow（3.63 / 3.57 / 3.55）、FM w/ Diffusion（3.64 / 3.58 / 3.56）、FM w/ OT（3.62 / 3.56 / 3.53）。在 $K = 1$ 时 FM w/ OT 与 DDPM 并列 3.62，随 $K$ 增至 5 与 15 后 FM w/ OT 独占最优（领先 DDPM 0.01 BPD）。
- **ImageNet 64×64**（$K = 1 / 5 / 10$）：DDPM（3.36 / 3.33 / 3.32）、Score Matching（3.43 / 3.41 / 3.40）、ScoreFlow（3.39 / 3.37 / 3.36）、FM w/ Diffusion（3.37 / 3.34 / 3.33）、FM w/ OT（3.35 / 3.33 / 3.31）。FM w/ OT 在 $K = 5$ 与 DDPM 并列 3.33，在 $K = 1$ 与 $K = 10$ 领先 0.01 BPD。
4. **趋势、例外与跨表核对异常**：第一，全表 15 行均严格满足“$K$ 越大 BPD 越低”，印证 Eq. (47) 的 Jensen 下界收紧性质；第二，在 CIFAR-10 上 FM w/ OT 优势幅度显著（0.10 BPD），而在 ImageNet-32/64 上与 DDPM 差距极小（仅 0.01 BPD），说明高分辨率似然排序差异较微弱；第三，对照正文 [Table1 精读](#table1) 发现两处微小出入：ImageNet-32 最大 $K = 15$ 列中，Table 4 记 Score Matching 为 3.57、FM w/ Diffusion 为 3.56，而 Table 1 分别记为 3.56 与 3.54（相差 0.01–0.02 BPD），其余 13 项完全吻合，原文未解释该差异。
5. **正文对应**：直接支撑 Appendix E.2 Eq. (47) 的评估协议与 Table 1 NLL 结果的稳健性验证。
6. **结论与边界**：Table 4 证明 FM-OT 的似然领先不依赖于特定 $K$ 值选择，但同时提示在 ImageNet-32/64 上相对 DDPM 的 BPD 增益幅度很窄（0.01 BPD），未报告多种子或多次 Hutchinson 采样的标准差。
<a id="fig10"></a>
#### Fig10:
1. **位置与目的**：原题为 *Function evaluations for sampling during training, for models trained on CIFAR-10 using* `dopri5` *solver with tolerance* $1e^{-5}$. 浮动排布于 Appendix F 首页中部，对应 Section 6.1 末句，验证训练过程中自适应 ODE 求解器所需采样 NFE 的稳定性差异。
2. **读法**：横轴为训练轮数 `Epochs`（范围 0–500），纵轴为对数坐标下的 `NFE`（标注 $10^2$ 与 $10^3$ 刻度，网格线对应对数刻度，底界约 45）。三条折线分别表示 `score_dif`（绿，Score Matching w/ Diffusion）、`fm_dif`（蓝，FM w/ Diffusion）与 `fm_ot`（橙，FM w/ OT）。
3. **逐项展开**：
- **`score_dif`（绿线）**：从训练初期即剧烈飙升，在约 Epoch 30–50 处冲破 $10^3$（峰值超过 1500 NFE），随后缓慢震荡回落，至 Epoch 500 仍停留在约 120–140 NFE 高位。
- **`fm_dif`（蓝线）**：仅在最初约 Epoch 20 处出现温和隆起（峰值约 130 NFE），迅速回落并在 Epoch 50–500 整个区间维持在约 75–95 NFE 的平稳带内。
- **`fm_ot`（橙线）**：全程位于最下方且几乎呈水平直线，自始至终稳定在约 50–60 NFE 之间，无任何尖峰波动。
4. **趋势与跨表核对异常**：Fig10 直观证实了 Score Matching 在训练早中期学到的分数场数值刚性极高，会导致自适应 ODE 采样代价暴涨超过一个数量级；同时需指出一处数据衔接差异——Table 3 记载 CIFAR-10 总计训练 1000 Epochs，而 Fig10 仅绘制至 Epoch 500，且在 Epoch 500 处 `fm_ot` 与 `fm_dif` 的 NFE 分别仅约 55 与 80，显著低于 [Table1 精读](#table1) 报告的终态 50k 样本平均 NFE（142 与 183）；这一倍增差距原文未作解释（可能源于后 500 轮学习率衰减使网络拟合更锐利的高频细节从而提高了向量场刚性，或 Fig10 评测批次/模型配置与最终 1000 轮模型不同）。
5. **正文对应**：直接支撑 Section 6.1“Score Matching 训练期间采样代价剧烈变化，而 Flow Matching 采样代价保持恒定”的论述，并与 [Fig5 精读](#fig5) 共同构成 FM 训练稳定性的双维证据。
6. **结论与边界**：Fig10 仅覆盖 CIFAR-10 前 500 Epochs，未展示后 500 Epochs 趋势，也未在 ImageNet-32/64 上提供同类曲线，且未包含 DDPM 与 ScoreFlow 曲线。
<a id="fig11"></a>
#### Fig11:
1. **位置与目的**：原题为 *Non-curated unconditional ImageNet-32 generated images of a CNF trained with FM-OT.* 位于 Appendix F，由 Section 6.1 引用，提供 Table 1 左表 ImageNet-32（FID 5.02, NLL 3.53）对应的无挑选随机生成视觉检验。
2. **读法**：单幅 15 行 × 10 列共 150 张无条件生成的 32×32 彩色自然图像网格，未经过人工筛选或类别引导。
3. **逐项展开**：网格覆盖丰富的色彩分布、构图视角与语义雏形，可辨认出犬类、鸟类、热气球、火车、船只、汽车、食品餐盘、人物轮廓与自然地貌等多元主题，无明显重复模式或模式坍缩（mode collapse）迹象。
4. **趋势与边界观察**：由于 32×32 分辨率极低且属 1000 类无条件生成，约有相当比例格子呈现抽象纹理或模糊语义混叠，但整体色彩对比与局部结构统计与真实下采样 ImageNet-32 分布高度接近。
5. **正文对应**：作为 [Table1 精读](#table1) 左表 ImageNet-32 组 FM w/ OT（FID 5.02 / NLL 3.53 / NFE 122）的定性佐证，对应 [Table3 精读](#table3) 第 2 列训练配置。
6. **结论与边界**：证实 FM-OT 在 ImageNet-32 上具备良好的分布覆盖度与多样性，但未并排展示同设置下扩散基线的无挑选网格用于直接人眼盲测对比。
<a id="fig12"></a>
#### Fig12:
1. **位置与目的**：原题为 *Non-curated unconditional ImageNet-64 generated images of a CNF trained with FM-OT.* 位于 Appendix F，由 Section 6.1 引用，检验 Table 1 左表 ImageNet-64（FID 14.45, NLL 3.31）的无挑选视觉质量与多样性。
2. **读法**：15 行 × 10 列共 150 张无挑选的无条件 ImageNet 64×64 生成图像网格。
3. **逐项展开**：相比 Fig11，64×64 网格中的物体辨识度大幅提升，清晰出现雀鸟、犬类、红色花朵、卡车/轿车、船只、蘑菇、甲虫、蜥蜴、人物半身、建筑与山川海景等多种实体；同时背景光照与景深层次更为自然。
4. **趋势与失败模式观察**：在无挑选样本中能够诚实观察到无条件高多样性生成模型的典型瑕疵——部分样本呈现半成形动物躯体、畸变面部轮廓、难以归类的混合室内场景或杂乱纹理（与 FID 14.45 的定量水准相符）。
5. **正文对应**：佐证 [Table1 精读](#table1) 左表 ImageNet-64 组（FM w/ OT FID 14.45 / NLL 3.31 / NFE 138）与 [Fig5 精读](#fig5) 收敛终态质量。
6. **结论与边界**：提供了客观真实的 64×64 生成分布快照，避免了仅靠精选图造成的乐观偏差，同样缺少基线模型同网格并排对照。
<a id="fig13"></a>
#### Fig13:
1. **位置与目的**：原题为 *Non-curated unconditional ImageNet-128 generated images of a CNF trained with FM-OT.* 位于 Appendix F，由 Section 6.1 引用，作为开篇精选图 [Fig1 精读](#fig1) 的重要现实对照，检验无条件 ImageNet-128（FID 20.9, NLL 2.90）的真实平均视觉保真度。
2. **读法**：15 行 × 10 列共 150 张无挑选的无条件 128×128 生成图像网格，按默认 `dopri5`（容差 $10^{-5}$）采样。
3. **逐项展开**：高分辨率下既有高度逼真的优质样本（如第 1 行猴子、海边风景、花朵，第 2 行犬只、室内床铺，第 3 行红色车辆、蝴蝶，第 7 行救护车/厢式车，第 10 行左轮手枪、餐盘，第 11 行梗犬，第 13 行悬索桥等），也混杂了相当比例结构扭曲的失败样本（如形变人脸、肢体错位动物、几何崩坏的器物与难以辨识的拼贴纹理）。
4. **趋势与关键对照**：将 Fig13（150 张随机）与 Fig1（36 张精选）对比可见清晰的质量落差——这也与 Table 1 右表 FID 20.9 的客观指标完全吻合，提醒读者在 1000 类无类别条件约束下，单靠纯 CNF 无引导采样虽已刷新当时无条件 ImageNet-128 的 GAN 记录，但仍有明显的语义一致性提升空间。
5. **正文对应**：直接支撑 [Table1 精读](#table1) 右表 FM w/ OT（NLL 2.90 / FID 20.9）并修正 [Fig1 精读](#fig1) 精选图的解释边界。
6. **结论与边界**：验证纯 CNF 确实能无模式坍缩地覆盖 128×128 极高维复杂自然图像分布，但未给出 ImageNet-128 的平均 `dopri5` 采样 NFE。
<a id="fig14"></a>
#### Fig14:
1. **位置与目的**：原题为 *Conditional generation 64×64→256×256. Flow Matching OT upsampled images from validation set.* 位于 Appendix F，由 Section 6.3 引用，定性展示 [Table2 精读](#table2) 中 FM-OT 条件超分辨率模型的细节重建能力（第 1 组 12 对验证集样本）。
2. **读法**：6 行 × 2 列共 12 组左右成对图像；每组左图为模糊的 64×64 低分辨率条件输入（双线性/近邻放大显示），右图为 FM-OT 生成的 256×256 高分辨率输出。
3. **逐项展开**：12 组涵盖多种高频纹理场景——溪石黑犬与白灰毛犬（毛发丝缕与鼻眼高光锐利重建）、黄蝶落花（翅脉斑点与花瓣轮廓极清晰）、紫砂茶壶组（陶土光泽与壶身细微刻痕重建）、野餐篮杂物（包装纹理与编织细节还原）、涉水斑点水鸟与飞翔蛎鹬（羽毛斑纹与水面涟漪精细刻画）、船尾水浪（白沫飞溅质感逼真）、红色机械车架（金属反光与管线清晰）、铁桶花盆、手持单车把手与浅景深贝壳（焦外保持平滑而焦内螺纹清晰）。
4. **趋势与细节观察**：相比低清输入，FM-OT 显著消除了块状模糊并合成出视觉极其自然的逼真高频纹理；但细看野餐篮文字标签、单车把手橘色贴纸小字以及茶壶表面微小刻字可见，生成式模型对极小字符属于“合理纹理幻觉（hallucination）”而非像素级精确复原——这恰恰直观解释了 Table 2 中 FM-OT 为何取得极低 FID（3.4）与高 IS（200.8），却伴随低于 SR3 与 Regression 的 PSNR（24.7）与 SSIM（0.747）。
5. **正文对应**：直接佐证 Section 6.3 与 [Table2 精读](#table2) 中的感知质量—像素失真权衡现象。
6. **结论与边界**：未并排展示对应的原始 256×256 Ground Truth 图像以及 SR3 的同样本输出，因此无法从 Fig14 直接目视核对生成高频细节偏离真值的具体程度。
<a id="fig15"></a>
#### Fig15:
1. **位置与目的**：原题与 Fig14 相同，为 *Conditional generation 64×64→256×256. Flow Matching OT upsampled images from validation set.* 位于 Appendix F，作为 Fig14 的延续展示第 2 组 12 对验证集超分样本，进一步检验不同材质与人造文字场景的重建表现。
2. **读法**：与 Fig14 同为 6 行 × 2 列共 12 组“左低清 64×64 / 右生成 256×256”配对对比图。
3. **逐项展开**：12 组包括迷你杜宾犬、草地旧显示器、蜘蛛猴、汽车后视镜黑白倒影、带椰树穹顶建筑、蛇眼蝶翅膀、红黄绿玻璃高脚杯、木架圆杯、彩色同心圆跑道地面、救护车与建筑招牌、群山碧湖航拍及草丛橘猫。在动物皮毛（猴毛、猫须）、蝶翼眼斑鳞粉、玻璃杯折射高光与远山林木纹理上均呈现出极高清晰度与真实感。
4. **趋势与典型失败细节**：第 5 行右侧救护车背景招牌是最具诊断价值的失败案例——低清输入中已模糊的德文招牌经 FM-OT 超分后被锐化为清晰但拼写扭曲的伪字符（类似 `IGHDEAKLINIK`），表明无文字先验约束的通用流匹配超分在强语义字符重建上容易产生锐利但失真的幻觉，进一步印证 PSNR/SSIM 下降的成因。
5. **正文对应**：与 [Fig14 精读](#fig14) 共同支撑 Section 6.3 与 [Table2 精读](#table2) 的超分实证。
6. **结论与边界**：同样缺少 Ground Truth 与 SR3 对比列，且未标注所用条件网络结构与采样 NFE。
<a id="fig16"></a>
#### Fig16:
1. **位置与目的**：原题为 *Generated samples from the same initial noise, but with varying number of function evaluations (NFE). Flow matching with OT path trained on ImageNet-128.* 位于 Appendix F，回应 Section 6.2 低成本采样议题，定性检验高分辨率（128×128）FM-OT 模型在不同固定 NFE 预算下的视觉收敛过程与语义稳定性。
2. **读法**：左右两大列组、每组 12 行，共展示 24 个随机初始噪声种子；每行固定同一初始噪声 $x_0$，从左至右分 4 列展示 `NFE=10`、`NFE=20`、`NFE=40`、`NFE=100` 的固定步长求解结果（核对 TeX 源码文件名后缀 `_05` / `_10` / `_20` / `_50`，可知采用 2 阶 Midpoint 求解器分别走 5 / 10 / 20 / 50 步，每步 2 次函数评估）。
3. **逐项展开**：
- **低步数可用性（`NFE=10` 与 `NFE=20`）**：几乎所有 24 个样本在仅 10–20 次函数评估时就已经呈现出清晰的物体形态、自然色彩与干净背景，没有出现高强度残余噪点或网格崩坏（如右列第 6 行餐盘菜肴、第 10 行沙鹬水鸟、第 11 行棕色小犬在 `NFE=10` 时主体已成型）。
- **中高步数收敛（`NFE=40` 与 `NFE=100`）**：从 `NFE=40` 到 `NFE=100`，绝大多数行的全局构图与语义内容基本锁定，仅微调局部边缘锐度与高频纹理（如左列第 7 行贵宾犬、左列第 10 行货架、右列第 5 行蒸汽火车、右列第 8 行白色沙发）。
4. **趋势与关键相变观察**：仔细逐行比对发现一项极具深度的数值动力学现象——在多个种子上，极低步数（`NFE=10` 或 `20`）与高步数（`NFE=40` 或 `100`）之间发生了**跨类别语义跳变**（例如左列第 3 行由大象变为草地骑手，左列第 5 行由黑犬变为穿黄衣人物，左列第 8 行由猴子变为海上降落伞，左列第 9 行由乌龟变为巴哥犬，右列第 1 行由鸟类变为雷达/伞状物，右列第 8 行由石头瓢虫变为客厅沙发）。这说明在高度多模态的高维空间中，即便 OT 条件路径是直线，边际向量场在早期分岔区域仍存在曲率敏感性，大步长截断误差足以把粒子推入相邻吸引域，但即便落入不同语义模式，所生成图像仍保持良好自然度。
5. **正文对应**：呼应 Section 6.2（Low-cost samples）与 [Fig7 精读](#fig7) 在 ImageNet-32 上发现的“Midpoint 在 NFE=20–40 快速收敛”趋势，将其直观拓展至 128×128 分辨率。
6. **结论与边界**：Fig16 仅提供视觉定性对比，未报告 ImageNet-128 在 NFE=10/20/40/100 下的定量 FID 曲线，也未并排展示扩散基线在同样低 NFE 下的结果。
<a id="fig17"></a>
#### Fig17:
1. **位置与目的**：原题为 *Generated samples from the same initial noise, but with varying number of function evaluations (NFE). Flow matching with OT path trained on ImageNet 256×256.* 位于 Appendix F 末页，展示本文在最高无条件分辨率（256×256）上训练的 FM-OT 模型随 NFE 变化的采样演化。
2. **读法**：8 行（8 个随机初始噪声种子）× 5 列，自左向右依次为 `NFE=10`、`NFE=20`、`NFE=40`、`NFE=60`、`NFE=100`（核对源码后缀 `_05` / `_10` / `_20` / `_30` / `_50`，同样对应 Midpoint 5 / 10 / 20 / 30 / 50 步）。
3. **逐项展开**：
- **`NFE=10` 与 `NFE=20`**：8 行图像均已形成具象自然场景（容器、斑纹雀鸟、昆虫、草地、野兔、灰白小狗、草地动物、鸟类），画面干净无明显扩散噪点，但局部清晰度与语义稳定性尚不完全。
- **`NFE=40`、`NFE=60` 与 `NFE=100`**：自 `NFE=40` 起全部 8 行样本的主体与细节迅速稳定，第 3 至第 5 列之间肉眼差异极小（如第 2 行枝头雀鸟、第 3 行绿色老爷车、第 4 行白色大白熊犬、第 5 行西高地白梗、第 6 行灰白梗犬、第 7 行黄色校车、第 8 行摩托车骑士）。
4. **趋势与关键缺口观察**：与 Fig16 相比，256×256 空间维度增大 4 倍（$d = 196608$），从 `NFE=20` 跨越到 `NFE=40` 时的语义相变更普遍（8 行中有 6 行发生显著物体转换，如昆虫→老爷车、草地→白犬、草地动物→黄校车、鸟→摩托骑手），而 `NFE=40 → 60 → 100` 则高度收敛，提示 256×256 无条件 FM-OT 用固定步长 Midpoint 的实用收敛阈值约在 NFE=40 附近。必须明确记录原文信息缺口：尽管 Fig17 与 Appendix E.2 证实作者训练了无条件 ImageNet 256×256 FM-OT 模型，但全篇既未在 Table 1 中报告其 FID/NLL 指标，也未在 [Table3 精读](#table3) 中公开其架构与训练步数。
5. **正文对应**：呼应 Section 1“前所未有规模”与 Section 6.2 低成本 ODE 采样主张，并补全 Appendix E.2 提及 FP16 训练 ImageNet-256 的视觉证据。
6. **结论与边界**：Fig17 提供了 FM-OT 可扩展至 256×256 无条件生成且在 40 NFE 即视觉收敛的定性例证，但因缺少定量 FID/NLL、无挑选大网格及完整训练配置，其 256×256 性能尚不能作为严格横向基准结论使用。
# Overall Review

**主要贡献**：本文提出 Flow Matching（FM）及其逐样本无偏等价训练目标 Conditional Flow Matching（CFM），彻底打破了 Continuous Normalizing Flows（CNFs）长期依赖昂贵数值 ODE 模拟、高维积分或有偏梯度而无法扩展到大规模高维数据的瓶颈（Section 3 Theorem 1–2）；同时，为一般高斯条件概率路径族推导出唯一闭式仿射生成向量场公式（Section 4 Theorem 3），不仅将 VE/VP 扩散概率流 ODE 作为特例统一纳入并提供了更稳健的扩散训练替代，更首次摆脱随机扩散过程约束，引入基于最优传输（OT）位移插值的直线恒速条件路径（Section 4.1 Eq. 20–24），在 ImageNet 与 CIFAR-10 上同步改善了似然（BPD）、样本质量（FID）、训练收敛速度与低步数通用 ODE 采样效率（Section 6）。其中 CNF 骨架、连续性方程、去噪分数匹配的条件等价思路、VE/VP 扩散路径、Hutchinson 迹估计与 McCann 位移插值均为已有基础组件，本文的决定性原创组合在于将条件聚合定理、CFM 梯度等价定理、一般高斯向量场母公式与直线 OT 路径融为可扩展的大规模图像生成范式。
**技术优点**：第一，理论与工程高度简洁优雅——在 OT 路径下 CFM 损失化简为不含时间奇点、无需噪声调度与动态重加权 $\lambda(t)$ 的常速度回归 $\lVert v_t(\psi_t(x_0)) - (x_1 - (1 - \sigma_{\min})x_0) \rVert^2$（Eq. 23），且起点精确抵达 $\mathcal{N}(0, I)$，根除了有限时间扩散的先验失配与 $t \to 1$ 分母奇异问题。第二，几何机制解释清晰并与实证环环相扣——OT 条件向量场的时间可分离结构 $u_t(x \mid x_1) = g(t)h(x \mid x_1)$ 使各点方向严格恒定（[Fig2 精读](#fig2)、[Fig8 精读](#fig8)）、条件轨迹笔直无过冲（[Fig3 精读](#fig3)），直接转化为 2D 棋盘格（[Fig4 精读](#fig4)）与 ImageNet-64（[Fig6 精读](#fig6)）的早期平滑去噪、训练期更平稳的 FID 与 NFE 曲线（[Fig5 精读](#fig5)、[Fig10 精读](#fig10)），以及固定步长通用 ODE 求解器下约 40% 的 NFE 节省与远超 Score Matching 的低步数稳定性（[Fig7 精读](#fig7)）。第三，受控消融严谨——CIFAR-10 与 ImageNet-32/64 在统一 Dhariwal & Nichol U-Net 架构与超参数下同步对比了 DDPM、SM、ScoreFlow、FM-Dif 与 FM-OT，并在 Appendix C–E 完整公开了概率流等价证明、反量化 BPD 推导与训练超参数。
**潜在不足**：依据原文披露与交叉核查，存在四类明确边界与缺口：(1) **条件 OT 不等于全局 OT（作者明确承认）**——Section 4.1 末段指出，逐样本条件流的最优传输性不意味着边际向量场 $u_t(x)$ 是先验到数据分布的全局 OT 解；跨样本路径交叉使边际流仍具曲率，在高维极低步数采样（NFE=10–20）下仍会触发跨类别语义跳变（[Fig16 精读](#fig16)、[Fig17 精读](#fig17)）。(2) **实验对比边界与不利指标**——CIFAR-10 绝对 FID 6.35 劣于文献专用架构扩散基线（作者归因于未调优架构）；ImageNet-32/64 上 FM-OT 相比 DDPM 的 BPD 增益仅 0.01（[Table4 精读](#table4)），而 FM-Diffusion 单项并非全面胜过 DDPM/SM；64×64→256×256 超分虽在 FID/IS 领先 SR3，但在像素保真指标上 PSNR 低 1.7 dB、SSIM 低 0.015，且文字细节存在锐利幻觉（[Table2 精读](#table2)、[Fig15 精读](#fig15)）；ImageNet-128 未与同架构重训扩散模型做受控对比，低 NFE 实验（[Fig7 精读](#fig7)）未与 DDIM、DPM-Solver/DEIS 等专用扩散加速采样器同场评测。(3) **复现细节与数据微瑕**——全文未公布核心超参数 $\sigma_{\min}$ 的具体取值、EMA 配置、超分辨率条件架构/训练步数及无条件 ImageNet-256 定量指标与配置；Table 1 与 Table 4 在 ImageNet-32 有两项 0.01–0.02 BPD 数值微差，Fig10 截断于 500 轮而与 Table 1 终态 NFE 存在差距；正文与附录存在数处轻微印刷符号笔误（Eq. 10 定义域 $\mathbb{R}$、Eq. 16 省条件、Eq. 20 误写自变量 $x$、Eq. 42–43 负号约定未明示、Appendix C 误印 $\phi$、Appendix D 漏印 $dt$ 与误指 Eq. 16）。(4) **仅限连续各向同性高斯路径**——理论虽兼容任意条件路径，但推导与实验全部限定于欧氏空间 $\mathbb{R}^d$ 各向同性高斯条件路径，非各向同性高斯、一般核函数与离散/流形数据均留待未来验证。
**相关工作定位**：在生成模型谱系中，本文位于连续归一化流（Chen et al., 2018; Grathwohl et al., 2018; Rozen et al., 2021; Ben-Hamu et al., 2022）与连续时间扩散/分数模型（Ho et al., 2020; Song et al., 2020b; 2021; Kingma et al., 2021）的交汇枢纽：一方面继承去噪分数匹配（Vincent, 2011）的条件无偏回归思想，彻底解决了前驱免模拟 CNF 方法的积分难算与梯度有偏难题；另一方面借确定性概率流 ODE 视角（Maoutsa et al., 2020a; Song et al., 2020b）将传统 VE/VP 扩散收编为特例，超越单参数扩散调度（IDDPM/VDM）迈向直接路径设计。同期工作 Rectified Flow（Liu et al., 2022）与 Stochastic Interpolants（Albergo & Vanden-Eijnden, 2022）从不同视角独立得出了高度相近的直线流/随机插值免模拟训练范式（例如 Rectified Flow 对应本文 OT 损失 Eq. 23 取 $\sigma_{\min} = 0$ 并辅以迭代重流直化），而 Action Matching（Neklyudov et al., 2023）聚焦梯度场情形；本文与上述同期工作共同奠定了现代流匹配与大尺度视觉/多模态生成（如后续 Stable Diffusion 3、Flux 等工业模型所采用的 Rectified Flow / Flow Matching 范式）的理论基石。
**启发与延伸**：第一，**从条件 OT 走向近似全局 OT（Minibatch OT / ReFlow）**——既然本文已揭示逐样本独立采样 $(x_0, x_1)$ 导致条件直线交叉、边际流非最优，直接的延伸方向包括在小批量内先求耦合配对（如 OT-CFM / Minibatch OT）或对已训练流做迭代直化（Reflow），以进一步压低 1–4 步采样误差。第二，**超越各向同性高斯与欧氏空间**——按作者结论展望，可设计依赖数据局部结构的非各向同性高斯路径、一般非高斯核路径，以及将免模拟条件路径构造推广至黎曼流形（如蛋白质结构、分子几何）与离散序列空间（离散流匹配）。第三，**结合逆问题求解与高效条件引导**——FM-OT 向量场全域平滑无奇点、与速度直接线性关联的特性，使其天然适配无训练逆问题求解（如图像复原、超分、医学成像重建）、时间重参数化调度优化以及与分类器自由引导（CFG）结合的大规模文生图/视频生成。第四，**补齐系统工程实证**——在后续复现与应用中，系统消融 $\sigma_{\min}$ 取值（含 $\sigma_{\min} = 0$ 极限）、时间采样分布（如 logit-normal 替代均匀采样）、EMA 以及与现代高阶 ODE 采样器的端到端速度对比具有直接实践价值。
**适合谁读**：适合具备概率论、多元微积分（散度与变量替换）、常微分方程基础及扩散模型/归一化流入门背景的研究生、算法工程师与生成式建模研究者阅读。建议目标如下：(1) **理论与方法研究者**：精读 Section 2–4 的三大定理与 Appendix A–D 的连续性方程、Hutchinson 迹估计及 Fokker-Planck 概率流等价证明，彻底打通扩散 SDE 与 CNF ODE 之间的数学桥梁；(2) **工程复现与大模型实践者**：重点研读 Eq. (22)–(23) 极简训练损失、Appendix E 的扩散基线对齐细节与 [Fig7 精读](#fig7) 的固定步长求解器对比，可直接将现有扩散 U-Net/DiT 代码库以极低改造成本迁移至 FM-OT 训练范式，但在复现高分辨率超分与 $\sigma_{\min}$ 设定时需自行补充消融验证。
