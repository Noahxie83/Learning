---
title: "FlowDPS: Flow-Driven Posterior Sampling for Inverse Problems"
short_name: "FlowDPS"
year: 2025
venue: "arXiv"
arxiv: "2503.08136"
category: "Generative-Models/Inverse-Problems"
topics:
  - 生成模型
  - 逆问题求解
  - 后验采样
  - Flow-Matching
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 待确认
repro_status: 未复现
tags:
  - 类型/论文精读
  - 论文/生成模型
  - 论文/逆问题求解
---

# FlowDPS : Flow-Driven Posterior Sampling for Inverse Problems

# First Time

## 1.Title & Authors
原题名为 `FlowDPS : Flow-Driven Posterior Sampling for Inverse Problems`，可自然译为《FlowDPS：面向逆问题的流驱动后验采样》。题名直接提出新求解器名称 FlowDPS，并以“流驱动后验采样（Flow-Driven Posterior Sampling）”点明其核心路线：将扩散模型中的后验采样思想（尤其是 Diffusion Posterior Sampling，即 DPS）系统迁移至基于流匹配（Flow Matching）的生成模型中，用于解决逆问题（Inverse Problems）。
研究对象为流匹配生成模型（正文实验依托 Stable Diffusion 3.0-medium，附录 11.2 扩展至 FLUX 1.0-schnell），任务类型为逆问题图像复原。题名中的“Inverse Problems”表述偏宽泛，实际正文定量与定性实验聚焦于四类含高斯测量噪声的线性图像逆问题（12 倍平均池化超分辨、12 倍双三次插值超分辨、高斯去模糊、运动去模糊；附录 FLUX 实验覆盖 8 倍超分辨与去模糊），未覆盖非线性逆问题或非图像模态。
作者按原文署名顺序列出：Jeongsol Kim（共同第一作者，原注 `* Equal contribution`，韩国科学技术院 KAIST 生物与脑工程系）、Bryan Sangwoo Kim（共同第一作者，原注 `* Equal contribution`，KAIST 金宰哲人工智能研究生院）与 Jong Chul Ye（末位作者，KAIST 金宰哲人工智能研究生院），联系邮箱为 `{jeongsol, bryanswkim, jong.ye}@kaist.ac.kr`。依论文自身参考文献可核实，Jong Chul Ye 与 Jeongsol Kim 等同课题组成员此前连续提出了 MCG、DPS、P2L、DDS、TReg 与 DreamSampler 等扩散及潜扩散逆问题求解器；本文延续同一技术脉络，将分解采样与潜空间文本引导反演扩展至大规模 Transformer 潜流模型。本笔记锁定版本为 `arXiv:2503.08136v1`（2025 年 3 月 11 日预印本，本地 PDF 与同版本 arXiv 源码完全一致），摘要与 Sec. 8 声明开源代码地址为 `https://github.com/FlowDPS-Inverse/FlowDPS`。

## 2.Abstract
本节按原文顺序逐句精读摘要，厘清研究逻辑链与证据边界。
1. **背景（句 1）**：“Flow matching is a recent state-of-the-art framework for generative modeling based on ordinary differential equations (ODEs).” 流匹配是近年基于常微分方程（ODE）的前沿生成建模框架。它通过学习时变速度场将源分布（通常为高斯噪声）沿确定性轨迹映射至目标数据分布。
2. **背景延伸（句 2）**：“While closely related to diffusion models, it provides a more general perspective on generative modeling.” 承接句 1，说明流匹配虽与扩散模型在数学上紧密相连，但不再局限于特定随机微分方程（SDE）噪声调度，可从更一般概率路径与速度场视角统一生成建模。
3. **研究缺口（句 3）**：“Although inverse problem solving has been extensively explored using diffusion models, it has not been rigorously examined within the broader context of flow models.” 转折引出问题：扩散模型用于逆问题求解已有成熟方法谱系，但在更广义的流模型框架内，逆问题求解尚未获得严谨的理论推导与系统研究。
4. **总思路（句 4）**：“Therefore, here we extend the diffusion inverse solvers (DIS) — which perform posterior sampling by combining a denoising diffusion prior with an likelihood gradient — into the flow framework.” 提出本文目标：将把“去噪扩散先验”与“似然梯度”结合以执行后验采样的扩散逆问题求解器（DIS）体系正式推广到流模型框架（注：原文此处存在冠词笔误 `an likelihood gradient`）。
5. **核心机制一（句 5）**：“Specifically, by driving the flow-version of Tweedie's formula, we decompose the flow ODE into two components: one for clean image estimation and the other for noise estimation.” 具体切入点在于推导流模型版本的 Tweedie 公式（原文此处将 `deriving` 误拼为 `driving`），从而将流 ODE 的单步更新严格拆分为“干净图像估计分量”与“噪声估计分量”。
6. **核心机制二（句 6）**：“By integrating the likelihood gradient and stochastic noise into each component, respectively, we demonstrate that posterior sampling for inverse problem solving can be effectively achieved using flows.” 紧接上句的分解结果，采取“分而治之”的干预策略：向干净图像估计分量注入似然梯度以施加测量数据一致性，向噪声估计分量混入随机噪声以抑制确定性伪影并维持生成质量，从而在流模型中有效实现后验采样。
7. **架构适配（句 7）**：“Our proposed solver, Flow-Driven Posterior Sampling (FlowDPS), can also be seamlessly integrated into a latent flow model with a transformer architecture.” 给出求解器命名 FlowDPS，并强调其可直接接入采用 Transformer 架构的潜流基础模型（避免像素空间高算力开销，支持高分辨率与文本条件引导）。
8. **实验结果与条件（句 8）**：“Across four linear inverse problems, we confirm that FlowDPS outperforms state-of-the-art alternatives, all without requiring additional training.” 报告验证结论：在四类线性逆问题上，FlowDPS 在零额外训练（zero-shot）条件下优于现有 SOTA 基线。需预先说明，该“全面领先”主张在正文 Table 1 中主要体现于感知指标（FID、LPIPS 全部最优）与 PSNR（12 项中 11 项最优），而像素结构相似度 SSIM 在多组任务上低于容易产生过平滑模糊的基线。

| 要素 | 提取内容与边界 |
|---|---|
| 问题 | 如何在不重新训练生成模型的前提下，将扩散模型中成熟的后验采样逆问题求解范式严谨推广到更广义的流匹配 ODE 与 Transformer 潜流模型中；直接迁移 LDM 求解器效果欠佳，而现有流求解器缺少清晰的贝叶斯后验采样联系。 |
| 方法 | 已有组件包括预训练流匹配模型、仿射/线性条件流、DPS/DDS 似然近似与 VAE 编解码器；本文新增组合为推导流版 Tweedie 公式将流 ODE 拆解为干净估计与噪声估计两项，分别注入似然梯度（数据一致性）与随机噪声（生成保真），并适配至潜流 Transformer 模型。 |
| 结果 | 基于预训练 Stable Diffusion 3.0-medium，在 AFHQ 1k、FFHQ 1k、DIV2K 0.8k（$768\times 768$）上的四类含噪线性逆问题（$\sigma_n = 0.03$）中，无需额外训练即在 FID 与 LPIPS 上全部最优，PSNR 上 11/12 项最优；附录定性展示 $1024\times 1408$ 高分辨及 FLUX 1.0-schnell 迁移效果。 |
| 意义 | 作者主张本文打通了扩散后验采样与流匹配 ODE 之间的几何与理论桥梁，使现代大规模流基础模型可直接作为高分辨率逆问题求解先验；该意义受限于当前仅在线性高斯噪声模型与依赖文本提示词的场景中得到实证验证。 |

## 3.Conclusion
原文独立结论位于 Sec. 5（`5. Conclusion`），全文为一段紧凑论述，可按四个论点逐层拆解并核对证据归属。
1. **研究缺口与定位**：作者指出本文回应了对通用流模型逆问题求解器的迫切需求，弥补了基于潜扩散模型（LDM）的方法在流框架上未能解决的空白。该论断有正文 Table 1 与 Fig. 3 实证支撑：将 PSLD、ReSample、LatentDAPS 移植至 Stable Diffusion 3.0 后，在高分辨率严重退化任务上均出现明显模糊或噪点伪影。
2. **方法与核心结果**：作者总结 FlowDPS 通过将流 ODE 拆解为干净图像分量与噪声分量，并对两分量施加针对性操作，从而在不损生成质量的前提下融入数据一致性，在多种线性逆问题（包括严重退化的高分辨率图像）上取得优异重建效果。需明确区分已验证范围与外延条件：正文定量指标覆盖 $768\times 768$ 分辨率、四类含噪线性退化（$\sigma_n = 0.03$）且借助文本条件（AFHQ/FFHQ 为固定短语，DIV2K 依赖 DAPE 从退化测量提取提示词）；超过 1K 的 $1024\times 1408$ 运动去模糊（Fig. 8，改用 LLaVA 提取提示词）与 FLUX 1.0-schnell（Fig. 9–Fig. 10，分辨率 $512\times 512$、关闭随机噪声 $\eta_t = 0$）仅有定性样例，未给出定量指标或与基线的横向对照。
3. **理论与实践贡献**：作者主张该通用框架同时提供了理论视角与实用方法，澄清了流模型中后验采样的工作机理。从讲解者审核视角看，该框架确实用 Tweedie 分解揭示了流 ODE 与 DDIM/扩散后验采样的几何同构性，但 Sec. 3.2 理论推导（存在一处系数笔误）到 Sec. 3.4 潜空间实用算法之间存在显著工程化桥接（以 3 步梯度下降加线性插值 $\gamma = \sigma_t$ 模拟理论步长 $\beta_t$ 的衰减趋势），需在 Second Time 严格拆清。
4. **作者展望与局限缺失**：末句预期 FlowDPS 将启发更广泛应用领域的后续研究，属于作者展望而非已证结论。原文 Sec. 5 未单独讨论方法局限性或失败案例（例如对已知前向算子 $\boldsymbol{A}$、准确文本提示词的依赖，反向传播通过 VAE 解码器 $\mathcal{D}$ 的显存开销，以及非线性逆问题未验证等），这些边界将在后续章节与 Overall Review 中依据正文及附录证据系统补齐。
与摘要核对可见，结论未引入新的实验数字，但在措辞上将范围略微拓宽为“general flow-based inverse problem solver”与“wide range of applications”，同时弱化了摘要中明确给出的“四类线性逆问题”与“无需额外训练”前提。
为了直觉把握本文核心机制，可做一个生活类比：把流模型从纯噪声走向清晰图像的过程，看作画师逐层揭开浓雾来复原一幅古画。早期流求解器（如 FlowChef）相当于在雾气和画面还混在一起时，直接对着整张带雾画布涂改（直接对 $\boldsymbol{x}_t$ 施加梯度），容易把雾气纹理也固化成伪影；FlowDPS 则先用“透视拆分镜”（流版 Tweedie 公式）把当前画面拆成“画师估计的清晰底稿 $\hat{\boldsymbol{x}}_{0|t}$”和“当前剩余雾气 $\hat{\boldsymbol{x}}_{1|t}$”两层——前期大形未定时重手对照残缺原件把底稿轮廓对齐测量 $\boldsymbol{y}$，后期大形已定则松手让画师依据先验精修高频笔触，同时在重新叠雾推进下一步时故意撒入受控的随机细颗粒（随机噪声 $\boldsymbol{\epsilon}$）消除刻板条纹。该类比仅对应“分解—分治—前期重结构、后期重细节”的采样直觉，无法涵盖潜空间解码器 $\mathcal{D}$ 非线性反传误差、测量噪声 $\sigma_n$ 放大效应，以及连续理论步长 $\beta_t$ 与离散插值权重 $\gamma = \sigma_t$ 之间的近似差距。

# Second Time

## 1.Introduction
原文 Sec. 1（`1. Introduction`）的核心职责是界定线性逆问题的病态本质、梳理从传统正则化到扩散与潜扩散逆问题求解器的演进脉络，指出它们向流匹配基础模型迁移时的失效与理论空白，从而引出 FlowDPS 的分解后验采样框架与实证定位（整体定性效果预览见 [Fig1 精读](#fig1)）。
**一、线性逆问题的数学定义与病态挑战（Eq. (1)）**。逆问题的目标是从经由前向物理、计算或统计过程退化得到的观测测量 $\boldsymbol{y}$ 中恢复真实信号 $\boldsymbol{x}_0$。该过程通常引入噪声、畸变或信息损失。原文以典型含噪线性逆问题作为形式化起点，给出 Eq. (1)：
$$
\boldsymbol{y} = \boldsymbol{A}\boldsymbol{x}_0 + \boldsymbol{n} \in \mathbb{R}^m
$$
对 Eq. (1) 执行完整六步数学剖析：
1. **定位与目的**：位于 Sec. 1，作为全篇的观测生成模型（forward model），后续 Sec. 3.2 的后验速度场与 Sec. 3.4 的高斯似然梯度 Eq. (36)–(37) 均以此式为根基。
2. **直觉与变量界定**：$\boldsymbol{x}_0 \in \mathbb{R}^d$ 是待恢复的未知干净信号（输入/目标），$\boldsymbol{A} \in \mathbb{R}^{m\times d}$ 是已知的线性测量矩阵（固定已知算子，如降采样或模糊卷积），$\boldsymbol{n} \in \mathbb{R}^m \sim \mathcal{N}(0, \sigma_n^2 \boldsymbol{I}_m)$ 是各向同性高斯随机测量噪声，$\boldsymbol{y} \in \mathbb{R}^m$ 是已知观测输出。需核对一处原文措辞瑕疵：正文写“Gaussian noise with variance $\sigma_n$”，而分布协方差写为 $\sigma_n^2 \boldsymbol{I}_m$，故严格意义上 $\sigma_n$ 是标准差、$\sigma_n^2$ 才是方差。
3. **关系性质**：属于模型定义式，直接导出给定 $\boldsymbol{x}_0$ 时观测的条件分布 $p(\boldsymbol{y} \mid \boldsymbol{x}_0) = \mathcal{N}(\boldsymbol{y} \mid \boldsymbol{A}\boldsymbol{x}_0, \sigma_n^2 \boldsymbol{I}_m)$。
4. **维度与病态性核对**：当 $m \lt d$（如 $12\times$ 超分辨）或 $\boldsymbol{A}$ 病态/奇异（如大核模糊卷积导致高频信息衰减）时，方程 $\boldsymbol{A}\boldsymbol{x} \approx \boldsymbol{y}$ 存在无穷多解，不存在唯一逆映射。
5. **在算法中的作用**：决定了数据一致性约束子空间 $\boldsymbol{y} - \boldsymbol{A}\boldsymbol{x}_0 = 0$（无噪极限）及潜空间数据保真目标 $\|\boldsymbol{y} - \boldsymbol{A}\mathcal{D}(\boldsymbol{z})\|^2$。
6. **边界**：该定义限定了线性且算子 $\boldsymbol{A}$ 已知、加性独立高斯噪声的逆问题范围；盲去模糊（$\boldsymbol{A}$ 未知）与非线性相位恢复等不在 Eq. (1) 直接刻画范围内。
**二、从 MAP 到扩散与潜扩散逆问题求解器的脉络**。为约束病态解空间，传统方法在最大后验（MAP）框架下加入显式正则项（如 ADMM）。随后，像素空间扩散逆问题求解器（如 MCG、DPS、DDNM、$\Pi$GDM）利用预训练扩散模型学得的数据分布先验 $q(\boldsymbol{x}_0)$，在反向采样中引入引导项执行后验采样，在流形先验与测量子空间 $\boldsymbol{y} - \boldsymbol{A}\boldsymbol{x}_0 = 0$ 之间寻找兼具真实感与一致性的解。随着在大规模多模态数据（如 LAION-5B）上预训练的潜扩散模型（LDM）兴起，研究者利用潜空间的灵活性与显存效率提出了零样本潜扩散求解器（PSLD、ReSample、DAPS），以及进一步借助文本条件约束解空间的 P2L（学习空文本嵌入）、TReg（文本正则化）与 DreamSampler（潜空间优化融合文本引导）。
**三、流模型兴起后的缺口与现有流求解器的局限**。当前生成建模主流已转向流匹配（Flow Matching）与 Rectified Flow，并与可扩展的 Diffusion Transformer 架构结合（如 DiT、Stable Diffusion 3.0）。作者指出两层现实缺口：第一，将既有 LDM 逆问题求解器直接迁移到流模型时效果往往退化（正文 Table 1 实证了 PSLD、ReSample、LatentDAPS 在 SD3.0 上的表现不足）；第二，针对流模型的专用求解器仍屈指可数——FlowChef 在局部线性向量场与局部常雅可比假设下，直接用干净估计上的条件损失梯度去推动流 ODE 中间状态；PnP-Flow 则将预训练流模型当作即插即用（Plug-and-Play）复原框架中的去噪器。作者认为这些既有方法未能充分揭示流模型逆问题求解与贝叶斯后验采样之间的内在理论联系。
**四、本文贡献与章节衔接**。基于上述缺口，本文提出 Flow-Driven Posterior Sampling（FlowDPS），其主线论点分为四步：（1）推导流版 Tweedie 公式，将流 ODE 单步更新分解为干净图像估计与噪声估计两部分；（2）在分解结构下向干净估计注入似然梯度、向噪声估计混入随机噪声，从而显式建立流 ODE 与扩散模型后验采样的几何同构关系；（3）将 FlowDPS 无缝拓展至潜流 Transformer 模型（以 SD3.0-medium 为主实验主干，附录拓展至 FLUX）；（4）在四类含噪线性逆问题上实现零额外训练的高分辨率重建。下文 Sec. 2 先建立流匹配与仿射条件流的符号与数学基础。

## 2.Background
原文 Sec. 2（`2. Background`）旨在统一全篇的流模型数学表述，特别注意作者为贴合 SD3.0/FLUX 实际代码实现而**颠倒了常规流匹配的时间方向**（Footnote 1 声明：传统记号常设 $p_0 = p$ 为噪声、$p_1 = q$ 为数据，本文交换为 $p_1 = p$ 为源噪声分布、$p_0 = q$ 为目标数据分布，使得采样从 $t = 1$ 反向积分至 $t = 0$，与扩散模型时间轴一致）。本节完整覆盖并六步推导 Eq. (2)–(10)。
**一、流模型、流 ODE 与流匹配目标（Eq. (2)–(6)）**。给定 $\mathbb{R}^d$ 上的源分布 $p$ 与目标分布 $q$，流模型目标是从初始样本 $X_1 \sim p$ 生成目标样本 $X_0 \sim q$。定义时变流映射 $\psi: (\boldsymbol{x}, t) \to \psi_t(\boldsymbol{x})$，使得 $\psi_t(X_1) := X_t \sim p_t$，其中 $p_t(\boldsymbol{x})$（$0 \le t \le 1$）是满足边界条件 $p_1 = p$ 与 $p_0 = q$ 的概率路径。该流由带速度场 $v_t$ 的常微分方程唯一确定，即 Eq. (2)：
$$
\frac{d\psi_t(\boldsymbol{x})}{dt} = v_t(\psi_t(\boldsymbol{x})), \quad \text{where} \quad \psi_1(\boldsymbol{x}) = \boldsymbol{x}
$$
对 Eq. (2) 的六步剖析：（1）位于 Sec. 2，定义生成流与速度场的微分等价关系；（2）直觉上，$v_t(\cdot)$ 规定了空间中任意位置在时刻 $t$ 的瞬时移动方向与速率，粒子从 $t=1$ 处初始位置 $\boldsymbol{x}$ 出发沿速度场流动，在 $t=0$ 到达目标分布；（3）为流 ODE 定义式，初值条件在 $t=1$ 处设定为恒等映射 $\psi_1(\boldsymbol{x}) = \boldsymbol{x}$；（4）存在唯一性要求速度场 $v_t$ 对空间变量满足局部 Lipschitz 连续等常规 ODE 正则条件（原文未显式写出），$\psi_t(\boldsymbol{x}), v_t(\cdot) \in \mathbb{R}^d$；（5）推理生成时只需从 $t=1$ 到 $t=0$ 数值积分 Eq. (2)（步长 $dt \lt 0$）；（6）为后续 Sec. 3.1 的 Euler 离散化 Eq. (12) 提供起点。
若已知流映射 $\psi_t$ 且其在每个时刻 $t$ 可逆（微分同胚），作变量替换 $\boldsymbol{x} = \psi_t^{-1}(\boldsymbol{x}')$（将轨迹上时刻 $t$ 到达点 $\boldsymbol{x}'$ 对应的初值反解出来），代入 Eq. (2) 即得 Eq. (3)：
$$
v_t(\boldsymbol{x}') = v_t(\psi_t(\boldsymbol{x})) = \frac{d}{dt}\psi_t(\boldsymbol{x}) = \dot{\psi}_t(\psi_t^{-1}(\boldsymbol{x}'))
$$
对 Eq. (3) 的六步剖析：（1）位于 Sec. 2，用于从解析流映射反推对应速度场；（2）直觉上，要获知当前位置 $\boldsymbol{x}'$ 处的速度，只需先回溯起点 $\boldsymbol{x} = \psi_t^{-1}(\boldsymbol{x}')$，再读取起点轨迹在时刻 $t$ 的切向量 $\dot{\psi}_t(\boldsymbol{x})$（其中 $\dot{\psi}_t = d\psi_t / dt$）；（3）推导链由 $\boldsymbol{x}' = \psi_t(\boldsymbol{x})$ 与 Eq. (2) 直接代换完成，为精确等式；（4）隐含条件为 $\psi_t$ 对空间变量可逆且对 $t$ 可微；（5）该公式将随后套用到条件流以推出可计算的闭式条件速度场 Eq. (5) 与 Eq. (9)；（6）属于流匹配标准推导。
在生成模型训练阶段，利用参数为 $\theta$ 的神经网络 $v_t^\theta(\boldsymbol{x}_t)$ 拟合真实边际速度场 $v_t(\boldsymbol{x}_t)$，得到边际流匹配损失 Eq. (4)：
$$
\min_\theta \mathbb{E}_{t, \boldsymbol{x}_t \sim p_t} \|v_t(\boldsymbol{x}_t) - v_t^\theta(\boldsymbol{x}_t)\|^2
$$
对 Eq. (4) 的六步剖析：（1）位于 Sec. 2，是流匹配的理想回归目标；（2）直觉上是在时间 $t$ 与边际分布 $p_t$ 上最小化预测速度与真实边际速度的均方误差；$t$ 通常取 $[0, 1]$ 上均匀或加权分布，范数为欧氏 $L_2$ 范数平方；（3）为目标函数定义式；（4）实际训练中无法直接计算 $v_t(\boldsymbol{x}_t)$，因其涉及对所有未知数据样本 $\boldsymbol{x}_0$ 的难解边际积分；（5）作用在于为下方的条件流匹配提供理论等价锚点；（6）引自 Lipman 等人的 Flow Matching 框架。
为绕开不可计算的边际速度，引入以单个干净样本 $\boldsymbol{x}_0$ 为条件的条件流 $\psi_t(\boldsymbol{x} \mid \boldsymbol{x}_0)$ 及其生成的条件概率路径 $p_t(\boldsymbol{x} \mid \boldsymbol{x}_0)$。把 Eq. (3) 应用于条件流映射，得到条件速度场 Eq. (5)：
$$
v_t(\boldsymbol{x} \mid \boldsymbol{x}_0) = \dot{\psi}_t(\psi_t^{-1}(\boldsymbol{x} \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_0)
$$
对 Eq. (5) 的六步剖析：（1）位于 Sec. 2，用于从解析条件流构造显式回归靶标；（2）给定具体目标样本 $\boldsymbol{x}_0$ 后，固定路径上的瞬时速度无需积分即可闭式求得；（3）由 Eq. (3) 将 $\psi_t(\cdot)$ 替换为 $\psi_t(\cdot \mid \boldsymbol{x}_0)$ 直接得出，精确成立；（4）要求 $\psi_t(\cdot \mid \boldsymbol{x}_0)$ 对首参数可逆且对 $t$ 可微（在仿射条件下即 $b_t \ne 0$）；（5）为 Eq. (6) 提供可直接采样的监督标签；（6）是联系单样本路径与全局边际速度的桥梁。
由此构成可计算的条件流匹配（CFM）训练损失 Eq. (6)：
$$
\min_\theta \mathbb{E}_{t, \boldsymbol{x} \sim p_{t|0}(\boldsymbol{x}_t|\boldsymbol{x}_0)} \|v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) - v_t^\theta(\boldsymbol{x}_t)\|^2
$$
对 Eq. (6) 的六步剖析：（1）位于 Sec. 2，是流模型的实际训练目标；（2）直觉上是用单样本条件速度 $v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)$ 作为无偏代理监督信号来训练网络 $v_t^\theta(\boldsymbol{x}_t)$（注：原文期望下标写作 $\boldsymbol{x} \sim p_{t|0}(\boldsymbol{x}_t \mid \boldsymbol{x}_0)$ 是简写，完整联合采样为 $\boldsymbol{x}_0 \sim q$ 且 $\boldsymbol{x}_t \sim p_t(\cdot \mid \boldsymbol{x}_0)$）；（3）引用标准结论（Lipman 等人）：展开平方项后，$\theta$ 相关项为 $\|v_t^\theta(\boldsymbol{x}_t)\|^2 - 2\langle v_t^\theta(\boldsymbol{x}_t), v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)\rangle$，由重期望定律 $\mathbb{E}[v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_t] = v_t(\boldsymbol{x}_t)$ 可知 Eq. (6) 与 Eq. (4) 关于 $\theta$ 的梯度完全一致，仅差一个与 $\theta$ 无关的条件方差常数项；（4）成立条件为 $p_t(\boldsymbol{x}) \gt 0$ 处条件与边际路径可积且梯度可与期望交换；（5）用于离线预训练流模型，本文推理阶段直接冻结预训练得到的 $v_t^\theta$；（6）引自既有文献，解释了为何用条件目标训练出的网络输出仍是边际速度。
**二、仿射条件流与线性条件流特例（Eq. (7)–(10)）**。实践中最常用的流框架采用独立耦合 $\pi_{0,1}(\boldsymbol{x}_0, \boldsymbol{x}_1) = q(\boldsymbol{x}_0)p(\boldsymbol{x}_1)$（其中 $p(\boldsymbol{x}_1) = \mathcal{N}(0, \boldsymbol{I})$）以及仿射条件流 Eq. (7)：
$$
\psi_t(\boldsymbol{x} \mid \boldsymbol{x}_0) = a_t \boldsymbol{x}_0 + b_t \boldsymbol{x}
$$
对 Eq. (7) 的六步剖析：（1）位于 Sec. 2，定义宽泛的仿射高斯概率路径族；（2）将任意点 $\boldsymbol{x}$ 与干净样本 $\boldsymbol{x}_0$ 作时间加权线性组合，系数 $a_t, b_t$ 满足边界条件 $a_0 = 1, b_0 = 0$ 与 $a_1 = 0, b_1 = 1$，从而 $\psi_0(\boldsymbol{x} \mid \boldsymbol{x}_0) = \boldsymbol{x}_0$、$\psi_1(\boldsymbol{x} \mid \boldsymbol{x}_0) = \boldsymbol{x}$；（3）为流路径定义式；（4）要求 $a_t, b_t$ 对 $t$ 可微且在开区间 $t \in (0, 1)$ 上 $b_t \gt 0$ 以保证条件分布非退化；（5）涵盖扩散 VP/VE 调度与线性 Rectified Flow 等多种路径；（6）是 FlowDPS 理论推导（Sec. 3.1–3.2）保持一般性的基础假设。
将源噪声样本 $\boldsymbol{x}_1 \sim \mathcal{N}(0, \boldsymbol{I})$ 代入 Eq. (7)，得到给定 $\boldsymbol{x}_0$ 时的前向加噪路径 Eq. (8)：
$$
\boldsymbol{x}_t = \psi_t(\boldsymbol{x}_1 \mid \boldsymbol{x}_0) = a_t \boldsymbol{x}_0 + b_t \boldsymbol{x}_1
$$
对 Eq. (8) 的六步剖析：（1）位于 Sec. 2，刻画任意时刻中间样本的显式生成式；（2）直觉上 $\boldsymbol{x}_t$ 是干净信号 $\boldsymbol{x}_0$ 与高斯噪声 $\boldsymbol{x}_1$ 的加权叠加，隐含高斯条件转移核 $p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = \mathcal{N}(\boldsymbol{x}_t \mid a_t \boldsymbol{x}_0, b_t^2 \boldsymbol{I})$；（3）由 Eq. (7) 取 $\boldsymbol{x} = \boldsymbol{x}_1$ 精确得到；（4）对任意 $t \in (0, 1]$ 可反解 $\boldsymbol{x}_1 = \psi_t^{-1}(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = (\boldsymbol{x}_t - a_t \boldsymbol{x}_0) / b_t$；（5）既用于训练时无模拟（simulation-free）采样 $\boldsymbol{x}_t$，更是 Sec. 3.1 推导 Tweedie 公式的直接代数起点；（6）严格依赖独立高斯源分布设定。
将 Eq. (8) 及其逆映射代入 Eq. (5)，对时间 $t$ 求导即得仿射条件速度场 Eq. (9)：
$$
v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = \dot{\psi}_t(\boldsymbol{x}_1 \mid \boldsymbol{x}_0) = \dot{a}_t \boldsymbol{x}_0 + \dot{b}_t \boldsymbol{x}_1
$$
对 Eq. (9) 的六步剖析：（1）位于 Sec. 2，建立条件速度与 $\boldsymbol{x}_0, \boldsymbol{x}_1$ 的线性组合关系；（2）直觉上，因为路径是 $a_t\boldsymbol{x}_0 + b_t\boldsymbol{x}_1$，固定端点 $(\boldsymbol{x}_0, \boldsymbol{x}_1)$ 对 $t$ 求导即得瞬时速度 $\dot{a}_t\boldsymbol{x}_0 + \dot{b}_t\boldsymbol{x}_1$；（3）由 Eq. (5) 中 $\psi_t^{-1}(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = \boldsymbol{x}_1$ 及 Eq. (7) 对 $t$ 求导 $\frac{d}{dt}(a_t\boldsymbol{x}_0 + b_t\boldsymbol{x}_1) = \dot{a}_t\boldsymbol{x}_0 + \dot{b}_t\boldsymbol{x}_1$ 精确推出；（4）依赖 $a_t, b_t$ 在 $t$ 处可微，且与 Eq. (8) 联立构成关于 $(\boldsymbol{x}_0, \boldsymbol{x}_1)$ 的二元线性方程组；（5）该线性结构是 Sec. 3.1 推出流版 Tweedie 公式（Proposition 1）的核心杠杆；（6）完全精确，无额外近似。
在最流行的线性条件流（Rectified Flow / SD3.0 / FLUX 所用路径）中，取 $a_t = 1 - t$ 与 $b_t = t$，则 $\dot{a}_t = -1, \dot{b}_t = 1$，前向路径为 $\boldsymbol{x}_t = (1-t)\boldsymbol{x}_0 + t\boldsymbol{x}_1$，条件速度简化为常数向量 $v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = \boldsymbol{x}_1 - \boldsymbol{x}_0$（注：原文此处行内写 $\dot{\psi}_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)$，实应为 Eq. (9) 中的 $\dot{\psi}_t(\boldsymbol{x}_1 \mid \boldsymbol{x}_0)$，属局部记号笔误）。代入 Eq. (6) 得到线性条件流匹配目标 Eq. (10)：
$$
\min_\theta \mathbb{E}_{t, \boldsymbol{x} \sim p_{t|0}} \|v_t^\theta(\boldsymbol{x}_t) - (\boldsymbol{x}_1 - \boldsymbol{x}_0)\|^2
$$
对 Eq. (10) 的六步剖析：（1）位于 Sec. 2 末尾，是 Stable Diffusion 3.0 与 FLUX 预训练阶段的核心损失形式；（2）网络仅需预测从数据指向噪声的直线方向 $\boldsymbol{x}_1 - \boldsymbol{x}_0$；（3）将 $a_t = 1-t, b_t = t$ 代入 Eq. (9) 再代入 Eq. (6) 精确得到；（4）原文在式后着重强调一个关键辨析：尽管训练采用条件目标 Eq. (10)，最小均方误差最优解对应的神经网络输出 $v_t^\theta(\boldsymbol{x}_t)$ 逼近的是**边际速度** $v_t(\boldsymbol{x}_t) = \mathbb{E}[\boldsymbol{x}_1 - \boldsymbol{x}_0 \mid \boldsymbol{x}_t]$，而非单样本条件速度 $v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)$；（5）正因 $v_t^\theta(\boldsymbol{x}_t) \approx v_t(\boldsymbol{x}_t)$ 是条件期望，Sec. 3.1 才得以反推出给定 $\boldsymbol{x}_t$ 下的干净后验均值 $\mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t]$ 与噪声后验均值 $\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]$；（6）衔接下一章核心方法推导。

## <font color="#ff0000">3.Main Contribution</font>
原文 Sec. 3（`3. Main Contribution`）是全文理论与算法核心，按四个子节依次推进：Sec. 3.1 由边际速度场导出流版 Tweedie 公式与流 ODE 的双分量分解及随机噪声注入（Eq. (11)–(16)）；Sec. 3.2 建立后验流速度场、利用 DPS 与流形正交投影近似绕开网络雅可比反传，给出 FlowDPS 通用形式与线性流特化（Eq. (17)–(31)）；Sec. 3.3 对比 FlowChef 等已有流求解器阐明自适应步长与分解架构的机理优势（Eq. (32)）；Sec. 3.4 将框架推广至冻结 VAE 的潜空间，结合多步数据一致性梯度下降与轨迹对齐插值形成最终实用算法（Eq. (33)–(37) 与 [Algorithm1 精读](#algorithm1)）。
**一、Sec. 3.1：流 ODE 的分解（Decomposition of Flow ODE，Eq. (11)–(16)）**。本小节要解决的核心问题是：如何将黑盒式的流速度场 $v_t(\boldsymbol{x}_t)$ 拆解为“去噪干净图像估计”与“噪声方向估计”两个可独立操控的几何分量，从而为注入似然梯度与随机性打开入口。
首先，根据流匹配与 Rectified Flow 的基本定理，边际速度场等于给定当前状态 $\boldsymbol{x}_t = \boldsymbol{x}$ 下条件速度场的条件期望。将仿射条件速度 Eq. (9) 代入并利用条件期望的线性性，得到 Eq. (11)：
$$
v_t(\boldsymbol{x}) = \mathbb{E}[v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_t = \boldsymbol{x}] = \mathbb{E}[\dot{\psi}_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_t = \boldsymbol{x}] = \dot{a}_t \mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t = \boldsymbol{x}] + \dot{b}_t \mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t = \boldsymbol{x}]
$$
对 Eq. (11) 的六步剖析：（1）位于 Sec. 3.1 开篇，将边际速度拆解为干净后验均值与噪声后验均值的线性组合；（2）直觉上，流在点 $\boldsymbol{x}$ 的平均行进速度恰好等于“向平均干净图像收缩的速率”加上“向平均噪声漂移的速率”；（3）起点为边际速度定义 $v_t(\boldsymbol{x}) = \mathbb{E}[v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_t = \boldsymbol{x}]$ 与 Eq. (9) $\dot{a}_t \boldsymbol{x}_0 + \dot{b}_t \boldsymbol{x}_1$（原文中间项再次将 $\dot{\psi}_t(\boldsymbol{x}_1 \mid \boldsymbol{x}_0)$ 简写为 $\dot{\psi}_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)$），利用 $\dot{a}_t, \dot{b}_t$ 仅依赖 $t$ 的确定性直接提到期望外，精确成立；（4）隐含各条件期望存在且有限；（5）把网络学到的边际速度 $v_t(\boldsymbol{x}_t)$ 直接与两个核心后验估计 $\mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t]$、$\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]$ 挂钩；（6）为紧接的 Proposition 1 铺路。
接着，作者提出流版 Tweedie 公式 **Proposition 1（Tweedie Formula）**（正文无编号独立双式，证明位于附录 Sec. 7 Eq. (41)–(42)）：
$$
\mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t] = \left[a_t - \dot{a}_t \frac{b_t}{\dot{b}_t}\right]^{-1}\left(\boldsymbol{x}_t - \frac{b_t}{\dot{b}_t}v_t(\boldsymbol{x}_t)\right)
$$
$$
\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t] = \left[b_t - \dot{b}_t \frac{a_t}{\dot{a}_t}\right]^{-1}\left(\boldsymbol{x}_t - \frac{a_t}{\dot{a}_t}v_t(\boldsymbol{x}_t)\right)
$$
对 Proposition 1 的六步剖析：（1）位于 Sec. 3.1，是全篇最核心的代数桥梁，使任意仿射流模型无需额外去噪头即可在单步前向中同时解析给出干净估计与噪声估计；（2）直觉上，Eq. (8) 与 Eq. (11) 对条件均值 $(\mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t], \mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t])$ 构成一个二元线性方程组，消元求解即得闭式逆表达；（3）推导链（对应附录 Eq. (41)–(42)）：由 Eq. (9) 解出 $\boldsymbol{x}_1 = (v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) - \dot{a}_t \boldsymbol{x}_0) / \dot{b}_t$ 并代入 Eq. (8)，整理得 $\boldsymbol{x}_t = (a_t - \dot{a}_t b_t / \dot{b}_t)\boldsymbol{x}_0 + (b_t / \dot{b}_t)v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)$；两端取给定 $\boldsymbol{x}_t$ 的条件期望（$\boldsymbol{x}_t$ 本身可提至期望外，$\mathbb{E}[v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_t] = v_t(\boldsymbol{x}_t)$）再移项除以前置标量系数即得第一式；同理消去 $\boldsymbol{x}_0 = (v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) - \dot{b}_t \boldsymbol{x}_1) / \dot{a}_t$ 即得第二式；（4）成立条件（原文未显式写出）包括 $\dot{b}_t \ne 0$、$\dot{a}_t \ne 0$ 以及二阶行列式 $a_t \dot{b}_t - \dot{a}_t b_t \ne 0$（对线性流 $a_t = 1-t, b_t = t$，该行列式恒等于 $1 \ne 0$，全局良态！）；（5）在推理中用预训练网络 $v_t^\theta(\boldsymbol{x}_t)$ 替代 $v_t(\boldsymbol{x}_t)$，可直接算出 $\hat{\boldsymbol{x}}_{0|t} := \mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t]$ 与 $\hat{\boldsymbol{x}}_{1|t} := \mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]$；（6）理论精确，实际误差仅来源于网络逼近误差 $v_t^\theta \approx v_t$。
利用 Proposition 1，作者将流 ODE Eq. (2) 的显式 Euler 步进展开为 Eq. (12)–(13)：
$$
\boldsymbol{x}_{t+dt} = \boldsymbol{x}_t + v_t(\boldsymbol{x}_t)dt
$$
$$
\boldsymbol{x}_{t+dt} = C_1(t)\hat{\boldsymbol{x}}_{0|t} + C_2(t)\hat{\boldsymbol{x}}_{1|t}
$$
其中 $dt \lt 0$，$C_1(t) = a_t + \dot{a}_t dt$，$C_2(t) = b_t + \dot{b}_t dt$，$\hat{\boldsymbol{x}}_{0|t} := \mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t]$，$\hat{\boldsymbol{x}}_{1|t} := \mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]$。对 Eq. (12)–(13) 的六步剖析：（1）位于 Sec. 3.1，首次将确定性流 ODE 单步迭代改写为与 DDIM 完全同形的双项加权组合；（2）直觉上，每一步 Euler 积分都在隐式执行“先去噪估计 $\hat{\boldsymbol{x}}_{0|t}$、再按下一时刻权重 $C_1(t), C_2(t)$ 重新加回确定性噪声 $\hat{\boldsymbol{x}}_{1|t}$”的过程；（3）补全原文省略的关键中间步骤：对 Eq. (8) 两端取给定 $\boldsymbol{x}_t$ 的条件期望，立得 $\boldsymbol{x}_t = a_t \hat{\boldsymbol{x}}_{0|t} + b_t \hat{\boldsymbol{x}}_{1|t}$；再与 Eq. (11) $v_t(\boldsymbol{x}_t) = \dot{a}_t \hat{\boldsymbol{x}}_{0|t} + \dot{b}_t \hat{\boldsymbol{x}}_{1|t}$ 一并代入 Eq. (12)，合并同类项即精确得到 $(a_t + \dot{a}_t dt)\hat{\boldsymbol{x}}_{0|t} + (b_t + \dot{b}_t dt)\hat{\boldsymbol{x}}_{1|t} = C_1(t)\hat{\boldsymbol{x}}_{0|t} + C_2(t)\hat{\boldsymbol{x}}_{1|t}$；（4）需注意 Eq. (12) 本身是对连续 ODE 的一阶 Euler 离散近似，而 Eq. (12) 到 Eq. (13) 的代数恒等变形在精确边际速度下完全精确；（5）说明了 Eq. (13) 第二项 $\hat{\boldsymbol{x}}_{1|t}$ 在几何角色上等价于 DDIM 采样中的确定性噪声项；（6）为引入随机噪声与似然梯度奠定分解基底。
受扩散反向采样中随机噪声有助于纠偏、消除伪影的启发，作者将 Eq. (13) 中的确定性噪声估计 $\hat{\boldsymbol{x}}_{1|t}$ 替换为与独立高斯噪声混合后的 $\tilde{\boldsymbol{x}}_{1|t}$，提出 Eq. (14)–(15)：
$$
\boldsymbol{x}_{t+dt} = C_1(t)\hat{\boldsymbol{x}}_{0|t} + C_2(t)\tilde{\boldsymbol{x}}_{1|t}
$$
$$
\tilde{\boldsymbol{x}}_{1|t} = \sqrt{1 - \eta_t}\hat{\boldsymbol{x}}_{1|t} + \sqrt{\eta_t}\boldsymbol{\epsilon}, \quad \boldsymbol{\epsilon} \sim \mathcal{N}(0, \boldsymbol{I})
$$
对 Eq. (14)–(15) 的六步剖析：（1）位于 Sec. 3.1，是 FlowDPS 向流 ODE 注入随机性的机制定义；（2）直觉上，通过系数 $\eta_t \in [0, 1]$ 在保留原轨迹确定性噪声（$\eta_t = 0$ 退回原确定性流 ODE）与注入全新各向同性高斯噪声（$\eta_t = 1$ 为完全重采噪声）之间连续插值；（3）属于采样器设计定义式，使用 $\sqrt{1-\eta_t}$ 与 $\sqrt{\eta_t}$ 的平方和为 1 结构旨在维持噪声分量的二阶矩量级（若假设 $\hat{\boldsymbol{x}}_{1|t}$ 与 $\boldsymbol{\epsilon}$ 独立且具有单位协方差，则 $\tilde{\boldsymbol{x}}_{1|t}$ 仍保持单位协方差）；（4）需指明边界：$\eta_t$ 须满足 $0 \le \eta_t \le 1$；更关键的是，尽管这模仿了 DDIM 的边际分布不变构造，但原文在最终稿中**并未给出** Eq. (14)–(15) 对任意非高斯数据分布与有限步长 $dt$ 严格保持边际密度 $p_t$ 不变的正式证明（实证效果由 Sec. 4.3 Table 2 与 Fig. 5 验证）；（5）在推理中用于抑制纯确定性采样在数据一致性扰动下产生的伪影；（6）接下来通过 Eq. (16) 揭示其与广义 DDIM 的结构一致性。
将 Eq. (15) 代入 Eq. (14) 并令 $k_t = C_2(t)\sqrt{\eta_t}$（详见附录 Sec. 6 Eq. (38)–(40)），得到 Eq. (16)：
$$
\boldsymbol{x}_{t+dt} = C_1(t)\hat{\boldsymbol{x}}_{0|t} + \sqrt{C_2(t)^2 - k_t^2}\hat{\boldsymbol{x}}_{1|t} + \sqrt{k_t^2}\boldsymbol{\epsilon}
$$
对 Eq. (16) 的六步剖析：（1）位于 Sec. 3.1 末尾，显式展示随机化流更新与广义 DDIM 更新的同构性；（2）直觉上将 $C_2(t)$ 收入根号内后，确定性噪声系数与随机噪声系数的平方和恒为 $C_2(t)^2$，与 DDIM 系数形式完全一致；（3）推导链：由 $C_2(t) \ge 0$ 与 $k_t = C_2(t)\sqrt{\eta_t}$ 得 $C_2(t)\sqrt{1-\eta_t} = \sqrt{C_2(t)^2 - C_2(t)^2\eta_t} = \sqrt{C_2(t)^2 - k_t^2}$ 且 $C_2(t)\sqrt{\eta_t} = \sqrt{k_t^2}$，精确等价；（4）需核查正文随后附注的 $C_1(t) = a_t + \dot{a}_t dt = a_{t+dt}$ 与 $C_2(t) = b_t + \dot{b}_t dt = b_{t+dt}$：对线性条件流（$a_t = 1-t, b_t = t$），一阶展开与真值精确相等；但对非线性仿射调度，这仅是一阶泰勒近似而非精确等式；（5）说明了为何扩散逆问题求解器的几何视角可直接迁移至流模型；（6）由此顺理成章转入 Sec. 3.2 的后验速度场推导。
**二、Sec. 3.2：基于流模型的后验采样（Posterior Sampling via Flow Models，Eq. (17)–(31)）**。本小节要解决的核心问题是：给定观测 $\boldsymbol{y}$，如何把含噪线性逆问题的贝叶斯后验分数 $\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t \mid \boldsymbol{y})$ 转化为流模型的后验速度场 $v_t(\boldsymbol{x}_t \mid \boldsymbol{y})$，并在无需对大规模神经网络反向传播的条件下高效求解。
首先建立边际速度场与得分函数（score function）的等价关系，给出 Eq. (17) 与 Eq. (18)：
$$
v_t(\boldsymbol{x}_t) = \frac{\dot{a}_t}{a_t}\boldsymbol{x}_t + \left[\dot{b}_t - b_t\frac{\dot{a}_t}{a_t}\right]\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t] = \frac{\dot{a}_t}{a_t}\boldsymbol{x}_t - \left[\dot{b}_t b_t - b_t^2\frac{\dot{a}_t}{a_t}\right]\nabla \log p_t(\boldsymbol{x}_t)
$$
$$
\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t) = \mathbb{E}_{\boldsymbol{x}_0 \sim q}[\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_t] = -\frac{1}{b_t}\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]
$$
对 Eq. (17)–(18) 的六步剖析：（1）位于 Sec. 3.2 开篇，把流速度场改写为“线性漂移项 + 得分函数项”，是连接流模型与扩散得分模型的关键纽带；（2）直觉上，仿射高斯路径的边际得分直接与条件噪声均值 $\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]$ 成反比，因此边际速度可唯一用得分函数表示；（3）推导链分两步：先证 Eq. (18)，对边际密度 $p_t(\boldsymbol{x}_t) = \int p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)q(\boldsymbol{x}_0)d\boldsymbol{x}_0$ 求对数梯度得 $\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t) = \int \frac{\nabla_{\boldsymbol{x}_t}p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)}{p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)} \frac{p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)q(\boldsymbol{x}_0)}{p_t(\boldsymbol{x}_t)}d\boldsymbol{x}_0 = \mathbb{E}_{\boldsymbol{x}_0 \sim q}[\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) \mid \boldsymbol{x}_t]$；又由高斯条件核 $p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = \mathcal{N}(\boldsymbol{x}_t \mid a_t\boldsymbol{x}_0, b_t^2\boldsymbol{I})$ 知 $\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = -\frac{1}{b_t^2}(\boldsymbol{x}_t - a_t\boldsymbol{x}_0) = -\frac{1}{b_t}\boldsymbol{x}_1$，取条件期望即得 Eq. (18)；再证 Eq. (17)，由 Proposition 1 第二式（或直接由 $\boldsymbol{x}_t = a_t\hat{\boldsymbol{x}}_{0|t} + b_t\hat{\boldsymbol{x}}_{1|t}$ 解出 $\hat{\boldsymbol{x}}_{0|t} = \frac{1}{a_t}(\boldsymbol{x}_t - b_t\hat{\boldsymbol{x}}_{1|t})$ 代入 Eq. (11)），立得 $v_t(\boldsymbol{x}_t) = \frac{\dot{a}_t}{a_t}\boldsymbol{x}_t + (\dot{b}_t - b_t\frac{\dot{a}_t}{a_t})\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]$，再代入 $\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t] = -b_t \nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t)$ 即精确得 Eq. (17)；（4）要求 $a_t \ne 0$ 且 $b_t \gt 0$（即开区间 $t \in (0, 1)$）；（5）此关系使我们能通过替换先验得分为后验得分来直接构造后验流速度场；（6）Eq. (17) 与 Eq. (18) 推导完全精确无误，尤其需牢记 Eq. (17) 得分前的精确系数为 $\dot{b}_t b_t - b_t^2 \frac{\dot{a}_t}{a_t}$。
紧接着，作者将 Eq. (17) 中的无条件得分 $\nabla \log p_t(\boldsymbol{x}_t)$ 替换为给定测量 $\boldsymbol{y}$ 后的后验得分 $\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t \mid \boldsymbol{y})$，写出后验速度场 Eq. (19)、贝叶斯得分分解 Eq. (20) 与后验速度分解 Eq. (21)：
$$
v_t(\boldsymbol{x}_t \mid \boldsymbol{y}) = \frac{\dot{a}_t}{a_t}\boldsymbol{x}_t - \left[\dot{a}_t b_t - b_t^2\frac{\dot{a}_t}{a_t}\right]\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t \mid \boldsymbol{y})
$$
$$
\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t \mid \boldsymbol{y}) = \nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{y} \mid \boldsymbol{x}_t) + \nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t)
$$
$$
v_t(\boldsymbol{x}_t \mid \boldsymbol{y}) = v_t(\boldsymbol{x}_t) - \zeta_t \nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{y} \mid \boldsymbol{x}_t)
$$
其中原文在 Eq. (21) 下方记 $\zeta_t = \dot{a}_t b_t - b_t^2 \frac{\dot{a}_t}{a_t}$。对 Eq. (19)–(21) 的六步剖析与**关键原文笔误核查**：（1）位于 Sec. 3.2，旨在给出驱动后验概率路径 $p_t(\boldsymbol{x}_t \mid \boldsymbol{y})$ 的条件速度场；（2）直觉上，由贝叶斯公式 $p_t(\boldsymbol{x}_t \mid \boldsymbol{y}) \propto p_t(\boldsymbol{y} \mid \boldsymbol{x}_t)p_t(\boldsymbol{x}_t)$ 取对数梯度即得 Eq. (20)，代入速度-得分关系即把后验速度拆为“先验无条件速度 $v_t(\boldsymbol{x}_t)$”减去“缩放后的测量似然梯度 $\zeta_t \nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{y} \mid \boldsymbol{x}_t)$”；（3）**重大核查发现**：对比 Eq. (17) 与 Eq. (19) 方括号内第一项可见，Eq. (17) 是正确的 $\dot{b}_t b_t - b_t^2 \frac{\dot{a}_t}{a_t}$，而原文在 Eq. (19) 误将 $\dot{b}_t b_t$ 写成了 $\dot{a}_t b_t$，并一路沿用至 Eq. (21) 下方的 $\zeta_t = \dot{a}_t b_t - b_t^2 \frac{\dot{a}_t}{a_t}$、Eq. (26) 下方的 $\frac{\zeta_t}{a_t} = \dot{a}_t\frac{b_t}{a_t}(1 - \frac{b_t}{a_t})$ 以及附录 Eq. (56)–(57)！按 Eq. (17) 严格替换得出的正确系数应为 $\dot{b}_t b_t - b_t^2 \frac{\dot{a}_t}{a_t}$：在线性条件流 $a_t = 1-t, b_t = t, \dot{a}_t = -1, \dot{b}_t = 1$ 下，正确系数等于 $t - t^2\frac{-1}{1-t} = \frac{t}{1-t} \gt 0$（整个 $t \in (0, 1)$ 上严格为正！）；而按原文笔误 $\dot{a}_t b_t - b_t^2 \frac{\dot{a}_t}{a_t}$ 算得 $-t + \frac{t^2}{1-t} = \frac{t(2t-1)}{1-t}$，在 $t \lt 0.5$ 时竟会变号为负（导致似然项在采样后半段变为反向排斥数据一致性）！（4）同时注意 Eq. (19) 隐含前向条件分布 $p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0, \boldsymbol{y}) = p_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)$（给定干净图像 $\boldsymbol{x}_0$ 时，前向加噪 $\boldsymbol{x}_t$ 与观测噪声生成的 $\boldsymbol{y}$ 条件独立），因而同一仿射加噪核应用于后验初始分布 $q(\boldsymbol{x}_0 \mid \boldsymbol{y})$ 时，精确后验速度场方括号系数必须与 Eq. (17) 一致；（5）幸运的是，由于实际潜空间算法（Sec. 3.4 与 Algorithm 1）并未直接使用该笔误公式数值，而是改用恒正的线性插值系数 $\gamma = \sigma_t$，所以工程实现未受该符号翻转影响；而且按 Eq. (17) 修正后的步长反而真正满足作者主张的“整个采样过程严格正值并单调递减至 0”；（6）这一核查精确区分了原文数学表述瑕疵与底层正确直觉。
由于精确似然 $p_t(\boldsymbol{y} \mid \boldsymbol{x}_t) = \int p(\boldsymbol{y} \mid \boldsymbol{x}_0)p(\boldsymbol{x}_0 \mid \boldsymbol{x}_t)d\boldsymbol{x}_0$ 涉及对高维后验积分而无法计算，作者引入扩散模型中经典的 DPS 近似，给出 Eq. (22)：
$$
\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{y} \mid \boldsymbol{x}_t) \approx \nabla_{\boldsymbol{x}_t}\log p(\boldsymbol{y} \mid \mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t])
$$
对 Eq. (22) 的六步剖析：（1）位于 Sec. 3.2，以点估计似然替代不可计算的边际似然；（2）直觉上，把积分符号搬进观测似然内部，用 Tweedie 干净均值 $\hat{\boldsymbol{x}}_{0|t} = \mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t]$ 直接评估与测量 $\boldsymbol{y}$ 的匹配度；（3）引用 DPS [3] 结论，误差由 Jensen 间隙刻画，随 $t \to 0$ 时后验方差收窄而减小；（4）该近似直接计算时仍需对神经网络 $v_t^\theta(\boldsymbol{x}_t)$ 反向传播（计算 $\partial \hat{\boldsymbol{x}}_{0|t} / \partial \boldsymbol{x}_t$），在大型 Transformer 流模型上显存开销大且梯度易不稳定；（5）作为引出下一步雅可比旁路近似的过渡；（6）是零样本后验采样的核心近似来源之一。
为规避对流网络求反向梯度，作者对 Eq. (22) 右端应用链式法则，写出 Eq. (23)：
$$
\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t}) = J_\theta(\boldsymbol{x}_t)\nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})
$$
其中 $\hat{\boldsymbol{x}}_{0|t} := \mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t]$，$J_\theta(\boldsymbol{x}_t) = \partial \hat{\boldsymbol{x}}_{0|t} / \partial \boldsymbol{x}_t$ 表示干净估计对当前状态的雅可比矩阵（严格记号下梯度为列向量时链式法则前乘转置 $J_\theta(\boldsymbol{x}_t)^\top$，因下述 Proposition 2 中 $\mathcal{P}_{\mathcal{M}}$ 对称故两者一致；注：Eq. (23) 左侧原文仍保留下标 $p_t(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})$）。随后提出受 DDS [5] 启发的流版 **Proposition 2（Eq. (24)）**：假设干净数据流形 $\mathcal{M}$ 可表示为仿射子空间且其上服从均匀分布，则
$$
J_\theta(\boldsymbol{x}_t) = \frac{\partial \hat{\boldsymbol{x}}_{0|t}}{\partial \boldsymbol{x}_t} = \frac{1}{a_t}\mathcal{P}_{\mathcal{M}}
$$
其中 $\mathcal{P}_{\mathcal{M}}$ 为向 $\mathcal{M}$ 的正交投影算子（完整证明及推导细节核查见附录 Sec. 7 Eq. (43)–(55)）。进一步，若假定在干净估计处计算的似然梯度 $\nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})$ 不离开干净流形 $\mathcal{M}$，则正交投影作用为恒等映射，由此得到 Eq. (25) 与近似后验速度场 Eq. (26)：
$$
\nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t}) = \frac{1}{a_t}\mathcal{P}_{\mathcal{M}}\nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t}) = \frac{1}{a_t}\nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})
$$
$$
v_t(\boldsymbol{x}_t \mid \boldsymbol{y}) \approx v_t(\boldsymbol{x}_t) - \frac{\zeta_t}{a_t}\nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})
$$
其中原文在 Eq. (26) 下方继续沿用 Eq. (19) 的笔误写出 $\frac{\zeta_t}{a_t} = \dot{a}_t\frac{b_t}{a_t}(1 - \frac{b_t}{a_t})$（若按 Eq. (17) 修正则为 $\frac{b_t}{a_t}(\dot{b}_t - \frac{b_t \dot{a}_t}{a_t})$）。对 Eq. (23)–(26) 的六步剖析：（1）位于 Sec. 3.2，核心目标是消除对大型流网络 $v_t^\theta$ 的反向传播成本；（2）直觉上，流形局部平坦时去噪算子近似把带噪点按 $1/a_t$ 缩放并正交投影回流形，若似然更新本身停留在切空间内，则无需计算神经网络雅可比，只需乘以标量 $1/a_t$；（3）由 Eq. (23) 代入 Eq. (24) 得 Eq. (25) 第一等式，再由“似然梯度不离流形”假设得第二等式，最终代入 Eq. (21) 得 Eq. (26)；（4）须明确审视两重强假设：第一，真实自然图像流形是非线性且非均匀分布的，Proposition 2 仅在局部仿射近似与大方差极限下成立；第二，线性逆问题的似然梯度 $\boldsymbol{A}^\top(\boldsymbol{y} - \boldsymbol{A}\hat{\boldsymbol{x}}_{0|t}) / \sigma_n^2$ 一般包含垂直于流形 $\mathcal{M}$ 的法向分量，并不自动满足 $\mathcal{P}_{\mathcal{M}}\nabla = \nabla$，这正是后续 Sec. 3.4 必须引入插值拉回流轨迹的根本动因；（5）大幅降低显存与耗时，使 SD3.0 与 FLUX 这类十亿级 Transformer 流模型得以运行零样本后验采样；（6）为下一段将后验速度映射回流 ODE 分解结构奠基。
**三、后验流采样与线性条件流特化（Eq. (27)–(31)）**。将近似后验速度 Eq. (26) 代入 Euler 步进 $\boldsymbol{x}_{t+dt} = \boldsymbol{x}_t + v_t(\boldsymbol{x}_t \mid \boldsymbol{y})dt$，并利用 Eq. (12)–(13) 的无条件分解 $\boldsymbol{x}_t + v_t(\boldsymbol{x}_t)dt = C_1(t)\hat{\boldsymbol{x}}_{0|t} + C_2(t)\hat{\boldsymbol{x}}_{1|t}$，把似然梯度项全部吸收到干净估计系数 $C_1(t)$ 内部，得到 Eq. (27) 与 Eq. (28)：
$$
\boldsymbol{x}_{t+dt} = \boldsymbol{x}_t + v_t(\boldsymbol{x}_t \mid \boldsymbol{y})dt = \boldsymbol{x}_t + \left(v_t(\boldsymbol{x}_t) - \frac{\zeta_t}{a_t}\nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})\right)dt = C_1(t)\tilde{\boldsymbol{x}}_{0|t} + C_2(t)\hat{\boldsymbol{x}}_{1|t}
$$
$$
\tilde{\boldsymbol{x}}_{0|t} = \hat{\boldsymbol{x}}_{0|t} - \beta_t \nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})
$$
其中 $\beta_t := \frac{\zeta_t}{a_t}\frac{dt}{C_1(t)}$。再仿照 Eq. (13) 到 Eq. (14) 的随机化步骤，把确定性噪声 $\hat{\boldsymbol{x}}_{1|t}$ 替换为 Eq. (15) 的混合噪声 $\tilde{\boldsymbol{x}}_{1|t}$，即得广义随机后验流采样公式 **FlowDPS（Eq. (29)）**：
$$
\boldsymbol{x}_{t+dt} = C_1(t)\tilde{\boldsymbol{x}}_{0|t} + C_2(t)\tilde{\boldsymbol{x}}_{1|t}
$$
对 Eq. (27)–(29) 的六步剖析：（1）位于 Sec. 3.2，是本文核心方法 FlowDPS 的像素空间完整数学形式；（2）直觉上，Eq. (27)–(29) 展现了流后验采样清晰的几何交替结构：先由 $\boldsymbol{x}_t$ 去噪得到 $\hat{\boldsymbol{x}}_{0|t}$，在干净流形 $\mathcal{M}_0$ 上沿测量似然梯度执行数据一致性偏移得到 $\tilde{\boldsymbol{x}}_{0|t}$，再以混合噪声 $\tilde{\boldsymbol{x}}_{1|t}$ 按比例重加噪投影回 $\mathcal{M}_{t+dt}$——这一核心几何图像直观呈现在 [Fig2 精读](#fig2) 中（本文将 `Fig2` 选为全篇唯一标红核心图，因为它一图串起了无条件流采样分解、后验似然偏移、与扩散后验采样的几何同构以及 Algorithm 1 的全部直觉，回看重点在于图 (a)/(b) 中 $\mathcal{M}_0$ 上的橙色似然偏移向量）；（3）推导链由 Eq. (26) 乘以 $dt$ 后，利用 Eq. (13) 并将 $-\frac{\zeta_t}{a_t}dt \nabla$ 提出公因子 $C_1(t)$，精确得 $\tilde{\boldsymbol{x}}_{0|t} = \hat{\boldsymbol{x}}_{0|t} - \frac{\zeta_t}{a_t}\frac{dt}{C_1(t)}\nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})$；注意由于 $dt \lt 0$ 且按 Eq. (17) 修正后的 $\zeta_t / a_t \gt 0, C_1(t) \gt 0$，必有 $\beta_t \lt 0$，从而 $-\beta_t \gt 0$，即 Eq. (28) 对对数似然做梯度上升（对数据失配 $\|\boldsymbol{y} - \boldsymbol{A}\hat{\boldsymbol{x}}_{0|t}\|^2$ 做梯度下降）；（4）边界条件要求 $C_1(t) \ne 0$（当 $t \to 1$ 初始步附近 $a_t \to 0$，则 $\zeta_t/a_t$ 趋于无穷大，需在离散化时避开 $t=1$ 奇点或使用有界替代权重）；（5）在推理中统一了数据一致性修正与随机性注入两个正交自由度；（6）Eq. (29) 构成整个 FlowDPS 框架的理论核心。
随后将 Eq. (29) 特化到线性条件流（$a_t = 1 - t, b_t = t, \sigma_t = t$），此时 $C_1(t) = 1 - \sigma_{t+dt}, C_2(t) = \sigma_{t+dt}$。将 $a_t = 1-t, b_t = t, \dot{a}_t = -1, \dot{b}_t = 1$ 代入 Proposition 1：第一式前置因子 $[1 - t - (-1)\frac{t}{1}]^{-1} = [1]^{-1} = 1$，第二式前置因子 $[t - (1)\frac{1-t}{-1}]^{-1} = [1]^{-1} = 1$，立即化简得到 Eq. (30) 与线性流版 FlowDPS 更新式 Eq. (31)：
$$
\hat{\boldsymbol{x}}_{0|t} = \boldsymbol{x}_t - t v_t(\boldsymbol{x}_t), \quad \hat{\boldsymbol{x}}_{1|t} = \boldsymbol{x}_t + (1 - t)v_t(\boldsymbol{x}_t)
$$
$$
\boldsymbol{x}_{t+dt} = (1 - \sigma_{t+dt})\tilde{\boldsymbol{x}}_{0|t} + \sigma_{t+dt}\tilde{\boldsymbol{x}}_{1|t}
$$
对 Eq. (30)–(31) 的六步剖析：（1）位于 Sec. 3.2 末尾，是 Stable Diffusion 3.0 与 FLUX 实际执行的线性流公式原型；（2）直觉极为直观：沿直线流从 $\boldsymbol{x}_t$ 退回 $t$ 倍速度就到达 $t=0$ 处的干净估计 $\hat{\boldsymbol{x}}_{0|t}$，向前推进 $1-t$ 倍速度就到达 $t=1$ 处的噪声估计 $\hat{\boldsymbol{x}}_{1|t}$；（3）由 Proposition 1 与 Eq. (29) 代入 $a_t = 1-t, b_t = t$ 精确得出；（4）恒等验证：$(1-t)\hat{\boldsymbol{x}}_{0|t} + t\hat{\boldsymbol{x}}_{1|t} = \boldsymbol{x}_t$ 且 $\hat{\boldsymbol{x}}_{1|t} - \hat{\boldsymbol{x}}_{0|t} = v_t(\boldsymbol{x}_t)$，不存在 $a_t \to 0$ 时的分母奇点；（5）直接对应 Algorithm 1 的 Line 4、Line 5 与 Line 13；（6）完全精确。
**四、Sec. 3.3：与其他流求解器的比较（Comparison with other methods，Eq. (32)）**。本节聚焦与直接竞争对手 FlowChef [16] 及 PnP-Flow [15] 的机理差异。FlowChef 直接对流 ODE 中间状态施加条件损失梯度，即 Eq. (32)：
$$
\boldsymbol{x}_t \leftarrow \boldsymbol{x}_t - s\nabla_{\boldsymbol{x}_{0|t}}\mathcal{L}(\boldsymbol{A}\hat{\boldsymbol{x}}_{0|t}, \boldsymbol{y})
$$
其中 $\mathcal{L}(\boldsymbol{A}\hat{\boldsymbol{x}}_{0|t}, \boldsymbol{y}) = \|\boldsymbol{A}\hat{\boldsymbol{x}}_{0|t} - \boldsymbol{y}\|^2$，$s$ 为常数步长（注：原文 Eq. (32) 求导下标简写为 $\nabla_{\boldsymbol{x}_{0|t}}$，与括号内 $\hat{\boldsymbol{x}}_{0|t}$ 指代同一干净估计）。对 Eq. (32) 的六步剖析：（1）位于 Sec. 3.3，引自 FlowChef 用作结构对照；（2）直觉上，FlowChef 把整张带噪状态 $\boldsymbol{x}_t$ 当作整体去平移，且全程采用固定步长 $s$；（3）属引用基线更新式；（4）需要针对不同任务网格搜索合适的常数 $s$（附录 Sec. 8 中超分辨设 $s=200$，去模糊设 $s=50$）；（5）在严重退化任务上易在后期过度牵拉轨迹或残留伪影；（6）由此凸显 FlowDPS 的四项结构性改进：第一，FlowDPS 将流 ODE 显式拆为 $\hat{\boldsymbol{x}}_{0|t}$ 与 $\hat{\boldsymbol{x}}_{1|t}$，只对干净分量施加似然梯度；第二，理论推导天然给出时变自适应步长 $\beta_t$，如图 [Fig6 精读](#fig6)（附录 Sec. 9.1）所示，$-\beta_t$ 在早期很大并迅速衰减至 $0$，对应“前期强力对齐测量结构、后期回归无约束生成流精修高频细节”的平滑过渡（再次提醒：如 Sec. 3.2 核查所指，原文 Eq. (57) 因 Eq. (19) 笔误在 $\sigma_t \lt 0.5$ 处出现微小负值，而按 Eq. (17) 修正后的表达式才在整个区间严格为正并单调趋零）；第三，分解后的 $\hat{\boldsymbol{x}}_{1|t}$ 可自然融入随机噪声 $\boldsymbol{\epsilon}$，这在 FlowChef 框架下难以平凡引入；第四，建立了与贝叶斯后验采样的清晰理论联系，而非仅靠启发式向 ODE 注入引导向量。
**五、Sec. 3.4：潜空间 FlowDPS（Latent FlowDPS，Eq. (33)–(37) 与插值机制）**。本节将像素空间理论落地至高分辨率、支持文本引导的潜流基础模型（如 Stable Diffusion 3.0 与 FLUX）。设冻结的 VAE 编码器 $\mathcal{E}_\phi$ 与解码器 $\mathcal{D}_\varphi$（下文省去下标写作 $\mathcal{E}, \mathcal{D}$）连接干净图像 $\boldsymbol{x}_0$ 与潜编码 $\boldsymbol{z}_0$，满足自编码器循环一致性假设 Eq. (33)：
$$
\boldsymbol{z}_0 = \mathcal{E}_\phi(\boldsymbol{x}_0) = \mathcal{E}_\phi(\mathcal{D}_\varphi(\boldsymbol{z}_0))
$$
对 Eq. (33) 的六步剖析：（1）位于 Sec. 3.4 开篇，界定潜空间映射接口；（2）直觉上假定预训练 VAE 编解码器对自然图像几乎无损可逆；（3）为建模定义与假设；（4）实际 VAE 存在高频重建误差（尤其微小文字与精细纹理），这是潜空间求解器的固有上限；（5）定义潜编码分布为目标分布 $p_0$ 后，条件流 $\psi_t(\boldsymbol{z} \mid \boldsymbol{z}_0)$ 与条件速度场 $v_t(\boldsymbol{z} \mid \boldsymbol{z}_0)$ 完全沿用 Sec. 2–3.2 的全部公式，从而可处理高像素分辨率并接入文本条件；（6）冻结 $\mathcal{E}, \mathcal{D}$ 不做任何微调。
在潜空间中，Eq. (28) 的干净潜编码后验更新写作 Eq. (34)：
$$
\tilde{\boldsymbol{z}}_{0|t} = \hat{\boldsymbol{z}}_{0|t} - \beta_t \nabla_{\hat{\boldsymbol{z}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{z}}_{0|t})
$$
为计算潜空间似然梯度 $\nabla_{\hat{\boldsymbol{z}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{z}}_{0|t})$，作者在图像变量 $\boldsymbol{x}_0$ 上展开边际积分，并借助“近乎完美自编码器”的狄拉克点质量假设 $p(\boldsymbol{x}_0 \mid \boldsymbol{z}_0) := \delta(\boldsymbol{x}_0 - \mathcal{D}(\boldsymbol{z}_0))$，推得 Eq. (35)：
$$
\nabla_{\hat{\boldsymbol{z}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{z}}_{0|t}) = \nabla_{\hat{\boldsymbol{z}}_{0|t}}\log \int p(\boldsymbol{y} \mid \boldsymbol{x}_0)p(\boldsymbol{x}_0 \mid \hat{\boldsymbol{z}}_{0|t})d\boldsymbol{x}_0 \simeq \nabla_{\hat{\boldsymbol{z}}_{0|t}}\log p(\boldsymbol{y} \mid \mathcal{D}(\hat{\boldsymbol{z}}_{0|t}))
$$
再结合前向含噪线性模型 Eq. (1)，写出高斯观测似然 Eq. (36) 并对其取对数求梯度，得到显式可微的潜空间似然梯度 Eq. (37)：
$$
p(\boldsymbol{y} \mid \boldsymbol{x}_0) = \mathcal{N}(\boldsymbol{y} \mid \boldsymbol{A}\boldsymbol{x}_0, \sigma_n^2 \boldsymbol{I}_m)
$$
$$
\nabla_{\hat{\boldsymbol{z}}_{0|t}}\log p(\boldsymbol{y} \mid \mathcal{D}(\hat{\boldsymbol{z}}_{0|t})) = -\nabla_{\hat{\boldsymbol{z}}_{0|t}}\frac{\|\boldsymbol{y} - \boldsymbol{A}\mathcal{D}(\hat{\boldsymbol{z}}_{0|t})\|^2}{2\sigma_n^2}
$$
对 Eq. (34)–(37) 的六步剖析：（1）位于 Sec. 3.4，完成从像素观测 $\boldsymbol{y}$ 到潜空间干净估计 $\hat{\boldsymbol{z}}_{0|t}$ 的可计算梯度链路；（2）直觉上是先用解码器 $\mathcal{D}$ 把潜空间干净估计还原到像素域，再施加前向算子 $\boldsymbol{A}$ 与观测 $\boldsymbol{y}$ 计算均方残差，并将梯度仅反传通过解码器 $\mathcal{D}$ 回到 $\hat{\boldsymbol{z}}_{0|t}$；（3）推导链：Eq. (34) 是 Eq. (28) 的潜空间直接对应；Eq. (35) 第一等式为全概率公式，将 $p(\boldsymbol{x}_0 \mid \hat{\boldsymbol{z}}_{0|t}) \approx \delta(\boldsymbol{x}_0 - \mathcal{D}(\hat{\boldsymbol{z}}_{0|t}))$ 代入积分即消去积分得第二近似式；Eq. (36) 来自 Eq. (1) 的高斯噪声定义；对 $\log p(\boldsymbol{y} \mid \mathcal{D}(\hat{\boldsymbol{z}}_{0|t})) = -\frac{m}{2}\log(2\pi\sigma_n^2) - \frac{\|\boldsymbol{y} - \boldsymbol{A}\mathcal{D}(\hat{\boldsymbol{z}}_{0|t})\|^2}{2\sigma_n^2}$ 关于 $\hat{\boldsymbol{z}}_{0|t}$ 求梯度，常数项消去精确得 Eq. (37)；（4）计算复杂度与可微性：只要求 $\mathcal{D}$ 与 $\boldsymbol{A}$ 可微，完全绕开流 Transformer $\boldsymbol{v}_\theta$ 的雅可比反传，因此附录 Sec. 10 指出解码器反传是主要耗时瓶颈；（5）构成潜空间数据一致性更新的梯度来源；（6）其近似误差受 VAE 编解码重构误差和点质量替换影响。
**关键工程桥接（Sec. 3.4 无编号插值公式）**：在落地到潜空间时，作者借鉴 DDS（注：原文此处误引为 `[3]` 即 DPS，实际 DDS 对应参考文献 `[5]`）采用多步迭代优化加速收敛的思想，不再只做 Eq. (34) 的单步梯度更新，而是从 $\hat{\boldsymbol{z}}_{0|t}$ 出发执行多步梯度下降（SD3.0 为 3 步、步长 15）得到数据一致性优化后的 $\hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y})$。然而，多步像素残差优化容易使潜编码明显偏离预训练流模型的采样轨迹，导致解码模糊或失真。为此，作者在初始估计 $\hat{\boldsymbol{z}}_{0|t}$ 与优化估计 $\hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y})$ 之间引入轨迹对齐线性插值（原文此处存在单词重复笔误 `initial initial`）：
$$
\tilde{\boldsymbol{z}}_{0|t} = (1 - \gamma)\hat{\boldsymbol{z}}_{0|t} + \gamma \hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y})
$$
并最终选定 $\gamma = \sigma_t$ 以及随机噪声权重 $\eta = 1 - \sigma_{t+dt}$。对这一无编号核心公式的六步剖析：（1）位于 Sec. 3.4 末段并在 Sec. 4.3 做专题消融，是连接理论步长 $\beta_t$ 与实际 Algorithm 1 的关键工程机制；（2）直觉上，$\tilde{\boldsymbol{z}}_{0|t}$ 是“完全听从流先验的 $\hat{\boldsymbol{z}}_{0|t}$”与“强行贴合观测的 $\hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y})$”的凸组合；（3）为何选 $\gamma = \sigma_t$？作者明确说明这是为了模仿理论步长 $-\beta_t$ 在早期大、随后单调递减至 $0$ 的行为：早期（$\sigma_t$ 接近 $1$）赋予 $\hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y})$ 高权重以快速锁定符合测量的全局结构，后期（$\sigma_t$ 趋近 $0$）赋予 $\hat{\boldsymbol{z}}_{0|t}$ 高权重以释放生成先验补全高频细节；（4）为何选 $\eta = 1 - \sigma_{t+dt}$？当 $t$ 较大时 $\sigma_{t+dt}$ 较大、$\eta$ 较小，前期偏重确定性噪声 $\hat{\boldsymbol{z}}_{1|t}$ 稳住主结构；当 $t$ 变小时 $\eta$ 增大，在后期噪声权重占比中混入更高比例的随机噪声 $\boldsymbol{\epsilon}$ 消除确定性伪影（需注意实际叠加到 $\boldsymbol{z}$ 上的随机噪声幅值为 $\sigma_{t+dt}\sqrt{1 - \sigma_{t+dt}}$，在采样末端 $\sigma_{t+dt} \to 0$ 时仍自然归零，不会在最终成图中残留高频噪点）；（5）直接组装为完整的 [Algorithm1 精读](#algorithm1)；（6）必须明确证据边界：将理论单步步长 $\beta_t$ 替换为“固定步长 3 步梯度下降 + $\gamma = \sigma_t$ 插值”属于受理论启发的启发式工程映射，不再保持严格数学等价，其有效性由 Sec. 4.3 消融实验（[Fig4 精读](#fig4)、[Fig5 精读](#fig5)、[Table2 精读](#table2)）实证支撑。

## 4.Algorithms
正文仅包含一个算法框（位于 Sec. 3.4 后部，给出面向 Stable Diffusion 3.0 与 FLUX 线性潜流模型的完整在线推理流程）。以下按五步逐行详述其输入、步骤、边界条件与原文伪代码细节核查。
<a id="algorithm1"></a>
#### Algorithm1:
**一、定位与目的**。原题名为 `Algorithm of FlowDPS (SD3.0, FLUX)`，位于 Sec. 3.4（正文表格与实验设置衔接处）。该算法是潜空间线性条件流模型上的零样本后验采样推理主循环，无需对预训练模型做任何微调或重训练，直接将 Sec. 3.1–3.4 的 Tweedie 分解、数据一致性梯度更新、轨迹对齐插值与随机噪声混合组装为可执行迭代流程。
**二、输入、输出与状态初始化**。`Require` 声明 9 项输入：观测测量 $\boldsymbol{y} \in \mathbb{R}^m$、线性前向算子 $\boldsymbol{A} \in \mathbb{R}^{m\times d}$、预训练潜流速度模型 $\boldsymbol{v}_\theta$、VAE 编码器与解码器 $\mathcal{E}, \mathcal{D}$、空文本与条件文本嵌入 $c_\varnothing, c$、无分类器引导尺度 $\lambda$（主实验设 $2.0$）、随机性水平 $\eta$、噪声调度 $\sigma_t$（SD3.0 时间调度器设 shift factor 为 $4.0$）。核查发现两处伪代码声明与循环体不一致：第一，VAE 编码器 $\mathcal{E}$ 列于 `Require`，但 Line 1–14 全程未调用 $\mathcal{E}$（算法直接从纯高斯潜噪声起采，仅在数据一致性项调用解码器 $\mathcal{D}$）；第二，输入参数 $\eta$ 未以变量形式出现在 Line 11，而是直接硬编码代入了 $\eta_t = 1 - \sigma_{t+dt}$。此外，算法框在 Line 14 `end for` 后省略了最终输出语句，结合 Sec. 3.4 语境应补理解为返回解码后的重建图像 $\mathcal{D}(\boldsymbol{z})$。状态初始化在 **Line 1** 完成：从标准高斯先验采样初始潜变量 $\boldsymbol{z} \sim \mathcal{N}(0, \boldsymbol{I}_d)$（此处维度下标沿用 $d$ 指代潜空间维度，而非像素空间维度）。
**三、逐行与逻辑块详解（Line 2–14）**：
- **主循环控制（Line 2、Line 14）**：`for t : 1 -> 0 do ... end for`，沿反向时间网格从纯噪声 $t = 1$ 迭代至干净端 $t = 0$，对应负步长 $dt = \sigma_{t+dt} - \sigma_t \lt 0$，主实验总步数 $\text{NFE} = 28$。
- **CFG 边际速度计算（Line 3）**：执行 $\boldsymbol{v}_t(\boldsymbol{z}) \leftarrow \boldsymbol{v}_\theta(\boldsymbol{z}, c_\varnothing) + \lambda(\boldsymbol{v}_\theta(\boldsymbol{z}, c) - \boldsymbol{v}_\theta(\boldsymbol{z}, c_\varnothing))$。在每一步以当前潜变量 $\boldsymbol{z}$ 分别做无条件（$c_\varnothing$）与文本条件（$c$）两次流网络前向推理，按 $\lambda$ 外推得到文本引导后的边际速度估计 $\boldsymbol{v}_t(\boldsymbol{z})$（注：正文对速度场写非粗体 $v_t, v_t^\theta$，Algorithm 1 改为粗体 $\boldsymbol{v}_t, \boldsymbol{v}_\theta$）。
- **线性流 Tweedie 双分量分解（Line 4–5）**：对应 Eq. (30)，Line 4 计算干净潜编码估计 $\hat{\boldsymbol{z}}_{0|t} \leftarrow \boldsymbol{z} - \sigma_t \boldsymbol{v}_t(\boldsymbol{z})$，Line 5 计算确定性噪声估计 $\hat{\boldsymbol{z}}_{1|t} \leftarrow \boldsymbol{z} + (1 - \sigma_t)\boldsymbol{v}_t(\boldsymbol{z})$。该分解仅需线性加减，不增加额外神经网络前向调用。
- **块 1：似然梯度与轨迹对齐插值（Line 6 注释 `1. Likelihood Gradient`、Line 7–8）**：Line 7 写作 $\hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y}) \leftarrow \arg\min_{\boldsymbol{z}} \|\boldsymbol{y} - \boldsymbol{A}\mathcal{D}(\boldsymbol{z})\|^2$，对应 Eq. (37) 的高斯似然最大化目标。需特别注意：实际工程并不把该非凸目标精确求解到全局极小，而是按 Sec. 3.4 与附录 Sec. 8 以 Line 4 所得 $\hat{\boldsymbol{z}}_{0|t}$ 为初值，仅执行 **3 步梯度下降、步长 15**（SD3.0 全任务统一；附录 Sec. 11.2 的 FLUX 改为 10 步，超分辨步长 7.0、去模糊步长 12.0），反向传播仅穿过冻结的解码器 $\mathcal{D}$ 与已知线性算子 $\boldsymbol{A}$。Line 8 执行 $\tilde{\boldsymbol{z}}_{0|t} \leftarrow \sigma_t \hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y}) + (1 - \sigma_t)\hat{\boldsymbol{z}}_{0|t}$，即取插值权重 $\gamma = \sigma_t$ 在优化解与流先验估计间做凸组合：采样初期 $\sigma_t$ 接近 $1$，优先对齐观测结构；后期 $\sigma_t$ 趋近 $0$，回归先验估计以精修高频纹理。
- **块 2：随机噪声混合（Line 9 注释 `2. Stochasticity`、Line 10–11）**：Line 10 独立采样高斯噪声 $\epsilon \sim \mathcal{N}(0, \boldsymbol{I}_d)$；Line 11 计算 $\tilde{\boldsymbol{z}}_{1|t} \leftarrow \sqrt{\sigma_{t+dt}}\boldsymbol{z}_{1|t} + \sqrt{1 - \sigma_{t+dt}}\epsilon$。核查发现两处明显印刷笔误：第一项 $\boldsymbol{z}_{1|t}$ 漏写了 Line 5 定义的尖帽符号（实应为 $\hat{\boldsymbol{z}}_{1|t}$），$\epsilon$ 漏掉了粗体（对应 Eq. (15) 的 $\boldsymbol{\epsilon}$）。该式正是将 $\eta_t = 1 - \sigma_{t+dt}$ 代入 Eq. (15) 的结果（$\sqrt{1 - \eta_t} = \sqrt{\sigma_{t+dt}}$，$\sqrt{\eta_t} = \sqrt{1 - \sigma_{t+dt}}$），前期侧重确定性噪声、后期提高随机噪声占比以消除伪影。
- **块 3：后验 Euler 更新（Line 12 注释 `3. Euler update`、Line 13）**：执行 $\boldsymbol{z} \leftarrow (1 - \sigma_{t+dt})\tilde{\boldsymbol{z}}_{0|t} + \sigma_{t+dt}\tilde{\boldsymbol{z}}_{1|t}$，对应 Eq. (31)，将更新后的干净分量与随机化噪声分量按下一时刻调度权重线性重组为新状态 $\boldsymbol{z}$，进入下一轮循环。
**四、循环边界与分支核对**。当时间推进至最后一步（$t + dt = 0$，即 $\sigma_{t+dt} = 0$）时，Line 11 给出 $\tilde{\boldsymbol{z}}_{1|t} = \epsilon$，但 Line 13 中系数 $\sigma_{t+dt} = 0$ 会将其完全乘零，最终状态精确等于 $\tilde{\boldsymbol{z}}_{0|t}$，不会在终态残留原始随机噪点。当切换主干至 FLUX 1.0-schnell 时（附录 Sec. 11.2），虽然算法标题列出 FLUX，但实际执行需覆盖 Line 11 令 $\eta_t = 0$（关闭随机噪声，保留 $\tilde{\boldsymbol{z}}_{1|t} = \hat{\boldsymbol{z}}_{1|t}$），并修改 Line 7 的梯度下降步数与步长。
**五、输出用途、复杂度与适用边界**。循环结束后需对最终潜编码 $\boldsymbol{z}$ 调用冻结解码器 $\mathcal{D}(\boldsymbol{z})$ 获得像素域复原图像。计算复杂度方面，每步消耗 2 次 $\boldsymbol{v}_\theta$ 前向推理（因 CFG）加 3 次（FLUX 为 10 次）VAE 解码器 $\mathcal{D}$ 的前向与反向传播，但完全省去了对十亿级流 Transformer $\boldsymbol{v}_\theta$ 求雅可比的昂贵显存与时间开销（Sec. 10 确认 $\mathcal{D}$ 反传为主要耗时瓶颈）。算法严格依赖三个前提：前向算子 $\boldsymbol{A}$ 已知且可微、文本提示词 $c$ 与真实场景语义基本一致、预训练 VAE 编解码失真可控。
## 5.Figure & Table
本节按原文正文版面顺序混排并执行全部 7 项正文图表（5 图 + 2 表，含实验章图表）的完整六步精读。其中 `Fig2` 被选为全篇唯一标红核心图（理由与回看重点详见该条目及 Sec. 3.2）。附录关键图表（Fig. 6–Fig. 10）在 `## 8.Appendix Figures` 接续详解。
<a id="fig1"></a>
#### Fig1:
**一、位置与目的**。原题名为 `(Top) Super-resolution and deblurring results for linear inverse problems before and after FlowDPS. (Bottom) Results for motion deblurring on a high-resolution image.`，置于首页标题下方、摘要之前，作为开篇视觉总览，向读者直观展示 FlowDPS 在四类严重线性退化及超 1K 非方形高分辨率图像上的复原能力。
**二、读法**。整图分为上下两部分：Top 为横向并排的 4 张方形分屏图，每张中间以垂直黑线分割，左侧为退化测量、右侧为 FlowDPS 重建，顶部分别标注任务名；Bottom 为单张高分辨率横向场景（左右分置 `Measurement (1024x1408)` 与 `Reconstruction (1024x1408)`），底部嵌有对应黄框与蓝框的局部放大图。
**三、逐项展开**：
- `Top-1 Super-resolution (avg-pool)`：柯基犬图像，左侧 12 倍平均池化退化呈强烈马赛克像素块，右侧恢复出清晰毛发、湿润鼻头与舌面质感。
- `Top-2 Super-resolution (bicubic)`：虎斑猫图像，左侧双三次下采样后边缘糊成一片，右侧重现锐利瞳孔反光、耳毛与胡须。
- `Top-3 Deblurring (Gaussian)`：男性人像，左侧重度高斯模糊抹平了眉眼与皮肤纹理，右侧重建出清晰的眼睑、胡茬与面部光影。
- `Top-4 Deblurring (motion)`：戴帽幼童，左侧大尺度运动模糊造成方向性拖影，右侧完整消除了拖影并恢复五官轮廓与帽檐褶皱。
- `Bottom Measurement / Reconstruction (1024x1408)`：加拿大雁母子场景，黄框放大雏雁绒毛与眼喙，蓝框放大成年雁喙部边缘；重建后原本完全糊化失焦的雏雁眼睛与羽毛绒丝均变得高度锐利自然。
**四、趋势与异常**。五组对比均展示出从严重信息损失到高感知锐度的显著跨越；需留意图内完全未给出 Ground Truth 与其他基线结果，难以凭此图判断高频毛发与绒毛是精确恢复还是生成先验合理补全。
**五、正文对应**。Top 四项对应 Sec. 4.2 的四类标准线性逆问题；Bottom 的 $1024\times 1408$ 运动去模糊实际上对应附录 Sec. 11.1 的高分辨率实验设置（采用 LLaVA 提取文本提示词，而非正文的 DAPE）。
**六、结论与边界**。该图仅用于建立直观任务印象，展示 FlowDPS 可在潜流基础模型上应对高倍率降采样、大核模糊及非方形高分辨率图像；严格定量与公平对照必须依赖 [Table1 精读](#table1) 与 [Fig3 精读](#fig3)。
<a id="fig2"></a>
#### <font color="#ff0000">Fig2:</font>
**一、位置与目的（核心标红图）**。原题名为 `Geometry of FlowDPS. (a) Unconditional sampling of flow models where denoising and renoising are performed alternatively. (b) Posterior sampling of flow models where the data consistency offset is added to the denoised estimate. Orange arrow denotes the likelihood gradient in Eq. (35).`，位于 Sec. 3.2。作者用该图回答核心理论问题：为何基于 ODE 的流模型在经过 Tweedie 分解后，其采样与后验引导的几何结构与扩散模型（如 DPS、DDS）高度同构。**选择理由与回看重点**：本文将 `Fig2` 选为全篇最核心图示，是因为它一图浓缩了整篇论文的核心方法论——流 ODE 的双分量分解、仅在干净流形 $\mathcal{M}_0$ 施加似然偏移的设计，以及与扩散后验采样的几何统一；回看时应重点聚焦子图 (b) 中 $\mathcal{M}_0$ 上的橙色似然偏移箭头及其后重新投影回 $\mathcal{M}_{t-1}$ 的闭环。
**二、读法**。图内并排给出 `(a)` 与 `(b)` 两个水平分层流形示意图：从上到下各条黑色横线依次代表噪声明确递减的中间流形 $\mathcal{M}_t$、$\mathcal{M}_{t-1}$、$\mathcal{M}_{t-2}$、$\dots$ 直至底部的干净图像流形 $\mathcal{M}_0$；黑色实心圆点代表各时刻样本 $\boldsymbol{x}_t, \boldsymbol{x}_{t-1}, \boldsymbol{x}_{t-2}$；向下实线箭头表示流版 Tweedie 去噪投影至 $\mathcal{M}_0$，斜向上实线箭头表示叠加噪声分量重加噪至下一时刻流形；子图 (b) 右侧的倾斜橙线标为 $\boldsymbol{y} = \boldsymbol{A}\boldsymbol{x}$，代表满足测量一致性的线性子空间，底部横向橙色箭头标示沿似然梯度的数据一致性偏移。
**三、逐项展开**：
- **子图 (a) 无条件流采样**：从 $\mathcal{M}_t$ 上的 $\boldsymbol{x}_t$ 出发，先向下投影到 $\mathcal{M}_0$ 得到缩放干净估计 $C_1(t)\hat{\boldsymbol{x}}_{0|t}$，再经由噪声项斜向上推进到 $\mathcal{M}_{t-1}$ 上的 $\boldsymbol{x}_{t-1}$；下一步再由 $\boldsymbol{x}_{t-1}$ 投影到 $\mathcal{M}_0$ 的 $C_1(t-1)\hat{\boldsymbol{x}}_{0|t-1}$，进而重加噪至 $\mathcal{M}_{t-2}$ 的 $\boldsymbol{x}_{t-2}$。如此“去噪—重加噪”交替逼近 $\mathcal{M}_0$，直观呈现 Eq. (13)–(14) 的分解几何。
- **子图 (b) 后验流采样**：从 $\mathcal{M}_t$ 上的 $\boldsymbol{x}_t$ 向下投影至 $\mathcal{M}_0$ 得到干净估计后，不再直接重加噪，而是先在 $\mathcal{M}_0$ 上沿橙色箭头朝测量超平面 $\boldsymbol{y} = \boldsymbol{A}\boldsymbol{x}$ 移动一步得到 $C_1(t)\tilde{\boldsymbol{x}}_{0|t}(\boldsymbol{y})$，随后再从该数据一致性修正点斜向上重加噪回到 $\mathcal{M}_{t-1}$ 上的 $\boldsymbol{x}_{t-1}$，开启下一步迭代。这对应 Eq. (27)–(29) 与 FlowChef（直接移动 $\mathcal{M}_t$ 上的 $\boldsymbol{x}_t$）的本质分界。
**四、趋势与异常（图文一致性核查）**。细致核对发现三处示意性简化或记号差异：第一，图注称橙色箭头代表 Eq. (35)（潜空间似然梯度 $\nabla_{\hat{\boldsymbol{z}}_{0|t}}\log p(\boldsymbol{y} \mid \mathcal{D}(\hat{\boldsymbol{z}}_{0|t}))$），但图中全部符号均使用像素空间变量 $\boldsymbol{x}_t, \boldsymbol{y} = \boldsymbol{A}\boldsymbol{x}$；第二，图中对无条件与后验时间步采用了离散下标 $t-1, t-2$ 而非正文连续记号 $t+dt$，且在 $\mathcal{M}_0$ 底线上标注的 $C_1(t)\hat{\boldsymbol{x}}_{0|t}$ 与 $C_1(t)\tilde{\boldsymbol{x}}_{0|t}(\boldsymbol{y})$ 带上了缩放系数 $C_1(t)$（严格而言 $\hat{\boldsymbol{x}}_{0|t}$ 本身才位于 $\mathcal{M}_0$，$C_1(t)\hat{\boldsymbol{x}}_{0|t}$ 是按比例缩放后的分量）；第三，图中未画出实际潜空间算法中的多步梯度下降、$\gamma = \sigma_t$ 轨迹对齐插值与随机噪声 $\boldsymbol{\epsilon}$ 带来的采样发散/纠偏。
**五、正文对应**。对应 Sec. 3.1 Eq. (13)–(15)、Sec. 3.2 Proposition 2 与 Eq. (27)–(29)，以及 Sec. 3.3 对 FlowChef 的机理区分。
**六、结论与边界**。该图准确传达了 FlowDPS“分解流 ODE → 在干净流形端注入似然偏移 → 重加噪推进”的核心几何机制；但它属于理想化流形示意，默认线性似然梯度大致沿 $\mathcal{M}_0$ 切向移动（对应 Eq. (25) 假设），未体现真实高维图像流形弯曲导致的离流形误差。
<a id="fig3"></a>
#### Fig3:
**一、位置与目的**。原题名为 `Qualitative comparison for linear inverse problems with DIV2K validation set. Insets show an enlarged view of the highlighted yellow boxes`，排版位于 Sec. 3.4 顶部，实为 Sec. 4.2 的核心定性对比证据，用于在复杂多物体自然场景上横向检验 FlowDPS 与四类基线（3 个 LDM 移植方法 + 1 个流基线）的视觉质量。
**二、读法**。采用 4 行 × 7 列矩阵排版：7 列依次为 `Measurement`、`Resample`、`PSLD`、`LatentDAPS`、`FlowChef`、`Ours`、`Ground Truth`；4 行依次为 `SRx12 (avg-pool)`、`SRx12 (bicubic)`、`Deblur (Gaussian)`、`Deblur (motion)`。每张小图内以黄色方框标出关键高频细节区，并在右下角嵌入对应放大图。
**三、逐项展开**：
- **行 1 `SRx12 (avg-pool)`（红熊猫面部，放大眼部）**：`Measurement` 呈粗糙块状马赛克；`PSLD` 几乎失去红熊猫面部色彩与结构，呈现灰白噪声网纹；`LatentDAPS` 仍遗留明显的块状网格与过饱和色块；`Resample` 恢复了轮廓但眼周毛发模糊且布满细碎噪点；`FlowChef` 结构较清晰但毛发粗糙生硬；`Ours` 还原了逼真的眼神高光与柔顺绒毛，最贴近 `Ground Truth`。
- **行 2 `SRx12 (bicubic)`（雪山森林与蓝天云层，放大云朵与山巅）**：`PSLD` 彻底坍塌为灰色龟裂伪影；`LatentDAPS` 云层发糊且山体纹理丢失；`Resample` 与 `FlowChef` 整体轮廓尚可，但放大框中云层质感仍显得模糊发虚；`Ours` 清晰恢复山脊、针叶林与自然云层层次。
- **行 3 `Deblur (Gaussian)`（栖息枝叶上的蝴蝶，放大蝶翅斑纹）**：`PSLD` 几乎全糊且无法去模糊；`LatentDAPS` 边缘发虚、色彩偏暗；`Resample` 虽有一定锐度但叠加显著高频噪点；`FlowChef` 蝶翅脉络出现生硬振铃与过锐伪影；`Ours` 干净还原了翅脉黑边与叶片纹理。
- **行 4 `Deblur (motion)`（企鹅群，放大企鹅头部与喙部）**：`PSLD` 严重糊化拖影未除；`LatentDAPS` 依然极度模糊；`Resample` 伴随明显噪点与重影残留；`FlowChef` 边缘呈块状涂抹感；`Ours` 干净利落地消除运动拖影，恢复出锐利的头部轮廓与羽毛过渡。
**四、趋势与异常（图文一致性核查）**。视觉差距清晰呈三梯队：PSLD 全面崩溃、LatentDAPS/Resample 严重模糊或带噪、FlowChef 虽较 LDM 基线显著改善但在困难退化下仍留模糊/振铃，FlowDPS 综合视觉质量最高。特别核查出一处**图文表述矛盾**：Fig. 3 图注写 `DIV2K validation set`，而正文 Sec. 4.1 明确声明 DIV2K 评测集为 `0.8k training images of DIV2K`（附录 Sec. 11.1 亦写 `DIV2K training set`），二者口径不一致。
**五、正文对应**。直接呼应 Sec. 4.2 的“Comparison results”论述，直观解释了为何 Table 1 中模糊结果反而可能拿到偏高的 SSIM，而 FID/LPIPS 才能真实反映视觉劣势。
**六、结论与边界**。在 DIV2K 复杂多物体图像上（借助 DAPE 从退化图自动提取文本提示词），FlowDPS 的视觉保真与高频清晰度明显领先所有对比基线；但仅展示 4 张精选样例，无法体现最差失败案例或跨样本方差。
<a id="table1"></a>
#### Table1:
**一、位置与目的**。原题名为 `Quantitative comparison for linear inverse problems. For each dataset, we evaluate inverse problem solvers using 1k, 1k, and 0.8k image sets of AHFQ, FFHQ and DIV2K. Bold: the best, Underline: the second best.`（注：图注将 `AFHQ` 误拼为 `AHFQ`），位于 Sec. 4.1–4.2，是全文核心定量主表，用于验证 FlowDPS 在不同领域数据集与四类含噪线性逆问题上是否全面超越 LDM 与流基线。
**二、读法**。表格纵向分为 3 个水平数据集区块（`AFHQ 1k (768 x 768)`、`FFHQ 1k (768 x 768)`、`DIV2K 0.8k (768 x 768)`）；横向首列为 5 种方法（`ReSample`、`LatentDAPS`、`PSLD`、`FlowChef`、`Ours`），后接 4 大任务列组（`Super-resolution x12 (Avgpool)`、`Super-resolution x12 (Bicubic)`、`Deblurring (Gauss)`、`Deblurring (Motion)`），每组下设 4 项指标：像素保真度 `PSNR↑`（单位 dB，越高越好）、`SSIM↑`（越高越好），以及感知质量 `FID↓`、`LPIPS↓`（越低越好）。所有方法共享同一预训练主干 Stable Diffusion 3.0-medium，所有任务统一注入 $\sigma_n = 0.03$ 高斯测量噪声，粗体标示当列最优、下划线标示次优。
**三、逐项展开**：
- **AFHQ 1k 区块**：FlowDPS 在全部 4 任务的感知指标上拿下绝对第 1——FID 分别为 16.85、15.71、23.00、19.99（显著优于次优 FlowChef 的 21.14、21.31 与 39.19，以及高斯去模糊次优 LatentDAPS 的 27.89），LPIPS 分别为 0.198、0.188、0.238、0.222（全面压低次优 FlowChef 的 0.249、0.256、0.267、0.246）。PSNR 上 FlowDPS 拿下前 3 项最优（25.88、26.07、25.33），但在 Motion Deblurring 上 **FlowChef（26.16）超越 FlowDPS（25.61，次优）**。SSIM 上 FlowDPS 未获任何最优：两项 SR（0.661、0.662）次于 ReSample（0.677、0.676），两项去模糊（0.653、0.657）落后于 FlowChef（0.703、0.732）与 ReSample（0.665、0.688）。
- **FFHQ 1k 区块**：FlowDPS 全面领跑 PSNR（26.81、27.00、26.23、26.62）、FID（33.78、33.75、41.31、38.14）与 LPIPS（0.159、0.154、0.197、0.182）。尤为突出的是两项去模糊任务的 FID：FlowDPS 分别为 41.31 与 38.14，而次优 LatentDAPS 为 72.97 与 81.63、FlowChef 更退化至 112.8 与 104.7，差距超过一倍。但 SSIM 呈现显著反转：两项 SR 上 ReSample（0.734、0.732）居首、FlowDPS（0.703、0.702）次之；两项去模糊上 FlowChef 分别拿下 0.767 与 0.772 居首，ReSample（0.724、0.745）与 LatentDAPS（0.714、0.722）亦高于 FlowDPS（0.702、0.699）。
- **DIV2K 0.8k 区块**：由于场景开放且含多物体，所有方法绝对指标均较人脸/动物人脸明显下降，但 FlowDPS 仍包揽全部 4 任务的 PSNR（20.84、21.10、20.46、21.04）、FID（58.29、56.19、72.13、62.68）与 LPIPS（0.258、0.252、0.319、0.291）第 1，FID 相对次优方法大幅降低 11.6 至 43.5 分。SSIM 再次由 ReSample（SR 两项 0.505、0.504）与 FlowChef（去模糊两项 0.520、0.546）居首，FlowDPS 为 0.488、0.492（次优）、0.473、0.495。
**四、趋势与异常**。第一，存在全表一致的 **SSIM 与感知指标背离现象**：FlowDPS 在 12 个任务-数据集组合上拿下 12/12 的 FID 最优、12/12 的 LPIPS 最优与 11/12 的 PSNR 最优，却在 SSIM 上拿下 0/12 最优；尤其 FlowChef 在 FFHQ 两种去模糊上 PSNR 同为 23.14、FID 高达 112.8/104.7（视觉严重模糊/伪影，见附录 Fig. 17–18），SSIM 却高达 0.767/0.772。作者在 Sec. 4.2 援引经典文献指出，过度平滑的模糊重建容易虚高 SSIM 等局部结构相似度指标，必须结合 FID/LPIPS 综合判断。第二，三个 LDM 移植基线分化剧烈：PSLD 几乎全线崩溃（FID 81.42–268.1）；LatentDAPS 在 $12\times$ 超分辨上显著崩塌（PSNR 14.34–18.62）但在高斯去模糊尚可；ReSample 像素保真最稳但生成感知受限。第三，AFHQ 运动去模糊是 FlowDPS 唯一未拿 PSNR 第 1 的项（低于 FlowChef 0.55 dB），说明在部分相对规整的动物人脸去模糊场景下，FlowChef 的直接损失下降仍能保持较高像素均方误差贴合度，只是以显著牺牲分布真实感（FID 39.19 vs 19.99）为代价。
**五、正文对应**。对应 Sec. 4.1–4.2 的全部设置与分析，并需结合附录 Sec. 8 的超参数实现细节解读公平性：各基线并非统一 NFE（PSLD 用 200 NFE，LatentDAPS 称 120 NFE，FlowDPS 用 28 NFE，ReSample 与 FlowChef 未公布精确 NFE，且 FlowChef 针对超分辨/去模糊分别网格搜索了步长 200 与 50，而 FlowDPS 全任务统一 3 步 GD、步长 15）。
**六、结论与边界**。Table 1 提供了强有力的证据，证明在 SD3.0-medium 潜流主干与四类含噪线性逆问题上，FlowDPS 在感知质量（FID、LPIPS）与综合像素误差（PSNR）上显著优于既有 LDM 移植求解器与 FlowChef；其边界在于未提供多次运行方差/显著性检验、未提供同表对比的精确运行时间与显存占用、且未涵盖非线性逆问题或无文本提示场景。
<a id="table2"></a>
#### Table2:
**一、位置与目的**。原题名为 `Ablation of stochastic noise on AFHQ and FFHQ images.`，排版于 Sec. 4.1–4.2 右栏，服务于 Sec. 4.3 消融实验，专门量化验证 Sec. 3.1 与 Algorithm 1 中向噪声估计分量混入随机噪声 $\boldsymbol{\epsilon}$ 的真实贡献。
**二、读法**。表格分 `AFHQ` 与 `FFHQ` 上下两组，每组对比 Ours (w/o $\epsilon$)（即 $\eta_t = 0$，仅使用确定性流分解噪声 $\hat{\boldsymbol{z}}_{1|t}$）与 Ours (w/ $\epsilon$)（本文默认 $\eta = 1 - \sigma_{t+dt}$）；列组覆盖 `Super-resolution x12 (Avgpool)` 与 `Super-resolution x12 (Bicubic)` 两项任务，每项均给出 `PSNR↑`、`SSIM↑`、`FID↓`、`LPIPS↓`，粗体标示更优结果。
**三、逐项展开**：
- **AFHQ**：Avgpool 下，引入 $\boldsymbol{\epsilon}$ 使 PSNR 从 24.75 升至 25.88（+1.13 dB）、SSIM 从 0.609 升至 0.661（+0.052）、FID 从 32.85 骤降至 16.85（降幅 48.7%）、LPIPS 从 0.251 降至 0.198（-0.053）；Bicubic 下，PSNR 从 24.80 升至 26.07（+1.27 dB）、SSIM 从 0.602 升至 0.662（+0.060）、FID 从 34.81 骤降至 15.71（降幅 54.9%）、LPIPS 从 0.268 降至 0.188（-0.080）。
- **FFHQ**：Avgpool 下，PSNR 从 25.61 升至 26.81（+1.20 dB）、SSIM 从 0.668 升至 0.703（+0.035）、FID 从 78.67 骤降至 33.78（降幅 57.1%）、LPIPS 从 0.249 降至 0.159（-0.090）；Bicubic 下，PSNR 从 25.53 升至 27.00（+1.47 dB）、SSIM 从 0.656 升至 0.702（+0.046）、FID 从 82.07 骤降至 33.75（降幅 58.9%）、LPIPS 从 0.275 降至 0.154（-0.121）。
**四、趋势与异常**。所有 16 项指标对比中，Ours (w/ $\epsilon$) **无一例外全部大幅胜出**，而且像素保真（PSNR 普遍提升超 1.1 dB、SSIM 提升 0.035–0.060）与感知质量（FID 均接近或超过腰斩）呈现罕见的同向改善，说明随机噪声在流后验采样中起到了抑制确定性伪影并纠正早期轨迹偏差的双重作用，而非简单用“随机幻觉细节”牺牲像素精度。
**五、正文对应**。直接量化支撑 Sec. 4.3 “Importance of stochastic noise”论点，并与 [Fig5 精读](#fig5) 的视觉去伪影现象高度一致；同时与 Table 1 中 `Ours` 在 AFHQ/FFHQ SRx12 上的数值完全一致，说明两表来自同一次评测。
**六、结论与边界**。在 SD3.0 的 $12\times$ 超分辨任务上，随机噪声注入是 FlowDPS 性能大幅跃升的关键组件；但边界在于该表未涵盖高斯/运动去模糊任务、未涵盖开放域 DIV2K，且未对比不同 $\eta_t$ 调度函数（如常数 $\eta$ 或反向调度 $\sigma_{t+dt}$）；值得联系附录 Sec. 11.2 注意，在 FLUX 1.0-schnell 上作者反而主动设 $\eta_t = 0$ 关闭了随机噪声，表明最优随机性调度强依赖具体主干流模型的训练与步数特性。
<a id="fig4"></a>
#### Fig4:
**一、位置与目的**。原题名为“Sampling trajectories for various choices of interpolation scale $\gamma$. Insets show an enlarged view of the highlighted yellow boxes.”，位于 Sec. 4.2–4.3 顶部，专门可视化验证 Sec. 3.4 与 Sec. 4.3 中轨迹对齐插值权重 $\gamma$ 的三种选择（$\gamma = 1$、$\gamma = 1 - \sigma_t$、$\gamma = \sigma_t$）对整个采样过程及终态质量的影响。
**二、读法**。整图横向三段式排版：最左列为严重降采样的 `Measurement` 人脸图及其下方嘴唇黄框放大；中部为 3 行（上行 $\gamma = 1$、中行 $\gamma = 1 - \sigma_t$、下行 $\gamma = \sigma_t$）× 5 列采样过程快照（顶标 `T = 28`、`T = 21`、`T = 14`、`T = 7`、`T = 0`，代表从总步数 28 倒数至 0 的轨迹演化，对应 $\sigma_t$ 从接近 $1$ 递减至 $0$）；右侧两列依次为三种配置各自终态的嘴唇局部放大 `Reconstruction` 与真值 `Ground Truth`（含对应嘴唇黄框放大）。
**三、逐项展开**：
- **行 1**（$\gamma = 1$，全程直接用优化解 $\hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y})$）：在 `T = 28` 至 `T = 14` 较快确立与测量吻合的脸部布局，但由于后期依然强制用数据一致性优化解完全覆盖流先验估计 $\hat{\boldsymbol{z}}_{0|t}$，导致样本偏离预训练流轨迹；终态 `Reconstruction` 的唇边与肌肤明显发糊欠缺微纹理。
- **行 2**（$\gamma = 1 - \sigma_t$，前期轻测量、后期重测量）：由于前期权重极小，`T = 28` 几乎是一团模糊灰影，`T = 21` 与 `T = 14` 已按无约束文本先验生成了一张姿态、发际线与五官均偏离观测的另一张人脸；直到后半程 `T = 7` 与 `T = 0` 测量权重骤增时，模型被迫强行扭转已定型的全局结构，导致终态脸部比例生硬、唇部与下颌留有明显模糊拖影。
- **行 3**（$\gamma = \sigma_t$，前期重测量、后期重先验）：在最早步 `T = 28` 就已锁定与 `Measurement` 严格对齐的姿态、眉眼与唇位，随后在 `T = 21 → 0` 期间逐步将主导权交还给预训练流先验 $\hat{\boldsymbol{z}}_{0|t}$ 补充高频细节；最终 `Reconstruction` 唇部光泽、肌理与轮廓清晰自然，最逼近 `Ground Truth`。
**四、趋势与异常**。三行对比清晰暴露了生成轨迹的阶段分工规律：全局几何结构在最早数步（`T = 28` 至 `T = 21`）即已定型，后期主要负责高频细节精修；这一机制与 Sec. 3.3 理论推得的 $-\beta_t$ 前高后低趋势一致。异常/缺口在于原文并未给出这三种 $\gamma$ 选择在 AFHQ/FFHQ/DIV2K 上的定量对比表。
**五、正文对应**。直接验证 Sec. 3.4 的插值公式 $\tilde{\boldsymbol{z}}_{0|t} = (1-\gamma)\hat{\boldsymbol{z}}_{0|t} + \gamma\hat{\boldsymbol{z}}_{0|t}(\boldsymbol{y})$ 与 Sec. 4.3 “Interpolation parameter $\gamma$” 的全部结论。
**六、结论与边界**。该图直观证成了“前期大权重对齐观测、后期小权重释放生成先验”的 $\gamma = \sigma_t$ 策略合理性；但证据仅限于单张 FFHQ 风格人脸超分辨的定性轨迹，缺少多种非线性衰减调度（如 $\sigma_t^2$ 或分段阈值）及大样本定量指标的横向比较。
<a id="fig5"></a>
#### Fig5:
**一、位置与目的**。原题名为 `Qualitative results regarding ablation of stochastic noise.`，位于 Sec. 4.3 左侧，与 Table 2 配套，直观揭示关闭随机噪声（纯确定性流分解）时具体会产生何种视觉伪影，以及引入随机噪声 $\boldsymbol{\epsilon}$ 如何消除这些伪影。
**二、读法**。采用 4 列（`Measurement`、`No Stochastic Noise`、`Ours`、`Ground Truth`）× 2 张高分辨率人脸样本（上行幼童，以红框标出右眼；下行年轻女性，以黄框标出嘴唇），图片最底部一行横向并列给出 4 列各自对应的红框（左半）与黄框（右半）局部裁剪放大图。
**三、逐项展开**：
- **样本 1（幼童眼部，红框放大）**：`Measurement` 极度模糊糊成像素块；`No Stochastic Noise` 虽还原出眼球位置，但放大框中眼皮、睫毛与鼻梁边缘充斥着明显的块状色斑、锯齿感与不自然锐化伪影；`Ours` 引入随机噪声后伪影完全消失，眼睛清澈、眼睑过渡与皮肤质感极其接近 `Ground Truth`。
- **样本 2（年轻女性唇部，黄框放大）**：`No Stochastic Noise` 的嘴唇轮廓生硬、唇面出现不自然的斑驳亮纹与粗糙涂抹痕迹；`Ours` 重建出细腻平滑的嘴唇微结构与自然高光，与 `Ground Truth` 高度吻合。
**四、趋势与异常**。两例一致表明，确定性流分解在叠加潜空间数据一致性梯度后容易积累高频网格/斑驳伪影，而适度随机噪声能有效“打散”并平滑掉这类确定性误差，这与 Table 2 中 PSNR/SSIM/FID/LPIPS 四项全线跃升的现象相互印证。
**五、正文对应**。对应 Sec. 3.1 Eq. (14)–(15)、Algorithm 1 Line 10–11 及 Sec. 4.3 “Importance of stochastic noise”。
**六、结论与边界**。与 Table 2 共同确立了随机噪声分量对 SD3.0 上 FlowDPS 复原质量的决定性作用；边界在于仅呈现 2 张人脸特写样例，未展示复杂自然场景或去模糊任务下的确定性伪影形态。
## 6.Experiments
本节按原序系统梳理 Sec. 4（`4. Experiments`）中除已在 `## 5.Figure & Table` 精读的图表外的全部实验协议、任务定义、基线配置、文本条件机制与消融结论，并回指 First Time 已精读的 Sec. 5 Conclusion。
**一、Sec. 4.1 实验设置（Experimental setup）**：
- **数据集与分辨率**：跨三个领域选取评估集——AFHQ 1k 验证集（动物人脸）、FFHQ 1k 验证集（人脸）与 DIV2K 0.8k 训练集（复杂自然场景），统一缩放至高分辨率 $768 \times 768$。定量指标兼顾像素保真度（PSNR、SSIM）与感知分布质量（FID、LPIPS）。
- **对比基线与主干模型**：对比 3 类近期潜扩散逆问题求解器（PSLD、LatentDAPS、ReSample）与 1 类流模型条件引导框架（FlowChef）。为控制生成先验变量，全部方法统一采用预训练的线性潜流模型 Stable Diffusion 3.0-medium 作为主干（具体移植方式与超参数见附录 Sec. 8），附录 Sec. 11.2 另展示 FLUX 版本结果。
- **文本条件与 CFG 设置**：为利用多模态潜流模型的语义先验进一步约束解空间，作者对三类数据分场景提供文本提示词：AFHQ 统一用 `"a photo of a closed face of a dog (cat)"`（注：原文括号写法指按猫狗类别分别使用对应提示词），FFHQ 统一用 `"a photo of a closed face"`；面对每张图含多物体、难以用固定短语概括的真实开放域 DIV2K，作者采用退化感知文本提示词提取器 DAPE 直接从退化测量 $\boldsymbol{y}$ 中自动提取文本描述。全部主实验统一设置无分类器引导尺度 $\lambda = 2.0$。需明确该设置的实用边界：FlowDPS 在高难度自然图像上的优异效果部分依托于 DAPE 从严重退化测量中提取出合理语义描述的能力，本文未报告无文本条件（$\lambda = 0$）下的全数据集定量指标（仅附录 Fig. 7 在单张狗图上定性展示 $\lambda = 0.0$ 显著变糊）。
**二、Sec. 4.2 逆问题实验结果（Experimental Results with Inverse Problems）**：
- **四类含噪线性退化算子**：（1）平均池化超分辨（$12\times$ 降采样）；（2）双三次插值超分辨（$12\times$ 降采样）；（3）高斯去模糊（卷积核尺寸 $61 \times 61$，标准差 $3.0$）；（4）运动去模糊（卷积核尺寸 $61 \times 61$，强度值 $0.5$）。全部四项任务均向测量值加入标准差 $\sigma_n = 0.03$ 的独立高斯噪声。上述退化组合在 $768\times 768$ 高分辨率下属于极具挑战性的严重病态线性逆问题。
- **核心对比发现**：结合 [Table1 精读](#table1) 与 [Fig3 精读](#fig3) 可归纳三条结论：（1）原本面向 LDM 设计的求解器（ReSample、LatentDAPS、PSLD）直接迁移至线性流主干 SD3.0 时均表现不佳，输出残留严重模糊、噪点或结构崩溃，证明不能将 LDM 求解器朴素套用到流模型上；（2）模糊重建会使部分基线的 SSIM 出现反常偏高（符合 Ledig 等与 Zhang 等揭示的感知-失真权衡），但糟糕的 FID 与 LPIPS 暴露了其视觉缺陷；（3）专为流模型设计的 FlowChef 虽较 LDM 基线显著改善，但在严重退化下视觉质量仍不合格，而 FlowDPS 在所有数据集与任务上均取得最强的综合保真与感知质量。
**三、Sec. 4.3 消融实验（Ablation study）**：
- **插值参数** $\gamma$：如 [Fig4 精读](#fig4) 所示，对比 $\gamma = 1$（轨迹偏离导致模糊）、$\gamma = 1 - \sigma_t$（前期放任生成导致后期轨迹冲突）与 $\gamma = \sigma_t$（前期保结构、后期保细节），确立 $\gamma = \sigma_t$ 为最终方案。
- **随机噪声的重要性**：如 [Table2 精读](#table2) 与 [Fig5 精读](#fig5) 所示，移除随机噪声（纯确定性流）会引发明显伪影并使 PSNR、SSIM、FID、LPIPS 四项全面恶化，证明向分解后的噪声分量混入受控随机噪声不可或缺。
- **NFE 与 CFG 尺度的耦合关系**（$\lambda$）：正文报告 $\text{NFE} = 28$ 与 $\lambda = 2.0$ 已足以生成含丰富高频细节的高质量重建结果，更详细的 NFE（28、50、100）与 $\lambda$（0.0、2.0、7.5）交互分析见附录 Sec. 9.2 与 [Fig7 精读](#fig7)。
**四、与 Sec. 5 Conclusion 的核对回指**：Sec. 5 结论已在 First Time `## 3.Conclusion` 完整精读；结合 Sec. 4 全部实证细节可知，结论关于“零训练超越 LDM 与现有流求解器”的主张在 $768\times 768$ 四类含噪线性逆问题及 SD3.0 + 文本引导协议下证据扎实，但其通用性外延（高分辨、FLUX、运行时对比）则需进一步审查下文补充材料。

## 7.Supplementary Material
本节按原文补充材料原序（Sec. 6 至 Sec. 11）完整覆盖全部推导、定理证明、实现细节、补充消融、运行时间分析与额外定性结果，并对数学证明中的细微笔误及跨主干边界进行严格核验。
**一、Sec. 6：DDIM 形式的推导（Derivation of DDIM form，Eq. (38)–(40)）**。本节为正文 Sec. 3.1 Eq. (16) 补齐显式代数变换。起点为 Eq. (14)–(15) 中的随机化噪声项 $C_2(t)\tilde{\boldsymbol{x}}_{1|t}$，展开得 Eq. (38)：
$$
C_2(t)\tilde{\boldsymbol{x}}_{1|t} = C_2(t)(\sqrt{1 - \eta_t}\hat{\boldsymbol{x}}_{1|t} + \sqrt{\eta_t}\boldsymbol{\epsilon}) = \sqrt{C_2(t)^2 - C_2(t)^2 \eta_t}\hat{\boldsymbol{x}}_{1|t} + \sqrt{C_2(t)^2 \eta_t}\boldsymbol{\epsilon}
$$
令 $k_t = C_2(t)\sqrt{\eta_t}$，上式化简为 Eq. (39)，进而得到完整单步更新 Eq. (40)：
$$
\sqrt{C_2(t)^2 - k_t^2}\hat{\boldsymbol{x}}_{1|t} + \sqrt{k_t^2}\boldsymbol{\epsilon}
$$
$$
\boldsymbol{x}_{t+dt} = C_1(t)\hat{\boldsymbol{x}}_{0|t} + \sqrt{C_2(t)^2 - k_t^2}\hat{\boldsymbol{x}}_{1|t} + \sqrt{k_t^2}\boldsymbol{\epsilon}
$$
推导核查：在 $C_2(t) \ge 0$ 与 $\eta_t \in [0, 1]$ 条件下，Eq. (38)–(40) 为精确代数恒等变形。末尾作者指出其与广义 DDIM 形式一致，但系数为 $C_1(t) = a_t + \dot{a}_t dt = a_{t+dt}$ 与 $C_2(t) = b_t + \dot{b}_t dt = b_{t+dt}$——再次提醒，对线性条件流（$a_t = 1-t, b_t = t$）该等号严格成立，对一般非线性仿射调度则是一阶泰勒近似；此外，形式同构本身并不自动构成“有限步长下严格保持边际密度 $p_t$”的完备证明。
**二、Sec. 7：定理证明（Proofs，Eq. (41)–(55)）**。本节给出 Proposition 1 与 Proposition 2 的完整证明。
1. **Proposition 1（Tweedie Formula）证明（Eq. (41)–(42)）**：起点为 Eq. (9) $v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = \dot{a}_t \boldsymbol{x}_0 + \dot{b}_t \boldsymbol{x}_1$ 与 Eq. (8) $\boldsymbol{x}_t = a_t \boldsymbol{x}_0 + b_t \boldsymbol{x}_1$。先由 Eq. (9) 解出 $\boldsymbol{x}_1 = \frac{v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) - \dot{a}_t \boldsymbol{x}_0}{\dot{b}_t}$ 代入 Eq. (8)，整理得 Eq. (41)：
$$
\boldsymbol{x}_t = a_t \boldsymbol{x}_0 + b_t\left(\frac{v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) - \dot{a}_t \boldsymbol{x}_0}{\dot{b}_t}\right) = \left(a_t - \dot{a}_t \frac{b_t}{\dot{b}_t}\right)\boldsymbol{x}_0 + \frac{b_t}{\dot{b}_t}v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)
$$
两端对给定 $\boldsymbol{x}_t$ 取条件期望（注：原文中间步省略了条件竖线写作 $\mathbb{E}[v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)]$，语境实指给定 $\boldsymbol{x}_t$ 的条件期望，等于边际速度 $v_t(\boldsymbol{x}_t)$），移项除以前置系数即得 $\mathbb{E}[\boldsymbol{x}_0 \mid \boldsymbol{x}_t]$ 的闭式公式。对称地，解出 $\boldsymbol{x}_0 = \frac{v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) - \dot{b}_t \boldsymbol{x}_1}{\dot{a}_t}$ 代入 Eq. (8) 得 Eq. (42)：
$$
\boldsymbol{x}_t = a_t\left(\frac{v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0) - \dot{b}_t \boldsymbol{x}_1}{\dot{a}_t}\right) + b_t \boldsymbol{x}_1 = \left(b_t - \dot{b}_t \frac{a_t}{\dot{a}_t}\right)\boldsymbol{x}_1 + \frac{a_t}{\dot{a}_t}v_t(\boldsymbol{x}_t \mid \boldsymbol{x}_0)
$$
再取给定 $\boldsymbol{x}_t$ 的条件期望即得 $\mathbb{E}[\boldsymbol{x}_1 \mid \boldsymbol{x}_t]$。核查：在 $\dot{a}_t \ne 0, \dot{b}_t \ne 0, a_t\dot{b}_t - \dot{a}_t b_t \ne 0$ 条件下，Eq. (41)–(42) 完全严谨无误。
2. **Proposition 2（干净流形雅可比投影）证明与严谨核查（Eq. (43)–(55)）**：证明路线分为三步：（a）将雅可比 $J_\theta(\boldsymbol{x}_t) = \partial\hat{\boldsymbol{x}}_{0|t}/\partial\boldsymbol{x}_t$ 用得分函数 $\nabla_{\boldsymbol{x}_t}\log p(\boldsymbol{x}_t)$ 表达（Eq. (43)）；（b）假定干净图像位于 $l$ 维子空间 $\mathcal{M}$ 上，先以零均值各向同性高斯先验 $p(\boldsymbol{x}_0) = \frac{1}{(2\pi\sigma^2)^{l/2}}\exp(-\frac{\|\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_0\|^2}{2\sigma^2})$（Eq. (46)，满足 $\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_0 = \boldsymbol{x}_0$）配合高斯转移核 $p(\boldsymbol{x}_t \mid \boldsymbol{x}_0) = \frac{1}{(2\pi b_t^2)^{d/2}}\exp(-\frac{\|\boldsymbol{x}_t - a_t\boldsymbol{x}_0\|^2}{2b_t^2})$（Eq. (44)–(45)），在 $\mathcal{M}$ 上对 $\boldsymbol{x}_0$ 配方并积分求边际密度 $p(\boldsymbol{x}_t)$（Eq. (47)–(50)）与边际得分（Eq. (51)）；（c）令 $\sigma \to \infty$ 模拟子空间上的均匀分布，求得极限得分 $\lim_{\sigma \to \infty}\nabla_{\boldsymbol{x}_t}\log p(\boldsymbol{x}_t) = -\frac{1}{b_t^2}\mathcal{P}_{\mathcal{M}}^\perp \boldsymbol{x}_t$（Eq. (52)），回代求偏导得 $J_\theta(\boldsymbol{x}_t) = \frac{1}{a_t}\mathcal{P}_{\mathcal{M}}$（Eq. (53)–(55)）。
原文 Eq. (43)、Eq. (49)–(51) 与 Eq. (53)–(55) 的关键写法如下：
$$
J_\theta(\boldsymbol{x}) = \frac{1}{a_t}\frac{\partial(\boldsymbol{x}_t - b_t^2\nabla_{\boldsymbol{x}_t}\log p(\boldsymbol{x}_t))}{\partial \boldsymbol{x}_t}, \quad c_t = \frac{b_t^2}{b_t^2 + \sigma^2 + a_t^2}
$$
$$
\log p(\boldsymbol{x}_t) = -\frac{\|\mathcal{P}_{\mathcal{M}}^\perp \boldsymbol{x}_t\|^2 - c_t \|\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_t\|^2}{2b_t^2} + \text{const.}, \quad \lim_{\sigma \to \infty}\nabla_{\boldsymbol{x}_t}\log p(\boldsymbol{x}_t) = -\frac{1}{b_t^2}\mathcal{P}_{\mathcal{M}}^\perp \boldsymbol{x}_t
$$
$$
J_\theta(\boldsymbol{x}_t) = \frac{1}{a_t}\frac{\partial(\boldsymbol{x}_t - b_t^2\nabla_{\boldsymbol{x}_t}\log p(\boldsymbol{x}_t))}{\partial \boldsymbol{x}_t} = \frac{1}{a_t}\frac{\partial(\boldsymbol{x}_t - \mathcal{P}_{\mathcal{M}}^\perp \boldsymbol{x}_t)}{\partial \boldsymbol{x}_t} = \frac{1}{a_t}\frac{\partial \mathcal{P}_{\mathcal{M}}\boldsymbol{x}_t}{\partial \boldsymbol{x}_t} = \frac{1}{a_t}\mathcal{P}_{\mathcal{M}}
$$
**逐行数学核查（发现三处中间代数笔误，但最终命题结论依然成立）**：
- **核查 1（Eq. (43) 与 Eq. (53)–(54) 的双重负号抵消笔误）**：由 $\boldsymbol{x}_t = a_t\hat{\boldsymbol{x}}_{0|t} + b_t\hat{\boldsymbol{x}}_{1|t}$ 与 Eq. (18) $\hat{\boldsymbol{x}}_{1|t} = -b_t \nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t)$，反解应得 $\hat{\boldsymbol{x}}_{0|t} = \frac{1}{a_t}(\boldsymbol{x}_t + b_t^2 \nabla_{\boldsymbol{x}_t}\log p_t(\boldsymbol{x}_t))$（括号内为**加号**，而非 Eq. (43) 与 Eq. (53) 所写的减号！）。当将正确的极限得分 Eq. (52) $-\frac{1}{b_t^2}\mathcal{P}_{\mathcal{M}}^\perp \boldsymbol{x}_t$ 代入正确加号表达式时，恰好得到 $\boldsymbol{x}_t + b_t^2(-\frac{1}{b_t^2}\mathcal{P}_{\mathcal{M}}^\perp \boldsymbol{x}_t) = \boldsymbol{x}_t - \mathcal{P}_{\mathcal{M}}^\perp \boldsymbol{x}_t = \mathcal{P}_{\mathcal{M}}\boldsymbol{x}_t$；而原文 Eq. (53) 误写减号后，又在 Eq. (53) 到 Eq. (54) 代入负号时再次漏掉负负得正，两次笔误恰好互相抵消，回到了正确结果 Eq. (55) $\frac{1}{a_t}\mathcal{P}_{\mathcal{M}}$。
- **核查 2（Eq. (48)–(51) 配方项的三处印刷错误）**：将 $\frac{\|\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_t - a_t\boldsymbol{x}_0\|^2}{2b_t^2} + \frac{\|\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_0\|^2}{2\sigma^2}$ 严格按 $\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_0 = \boldsymbol{x}_0$ 展开配方，二次项系数应为 $\frac{a_t^2}{2b_t^2} + \frac{1}{2\sigma^2} = \frac{b_t^2 + a_t^2\sigma^2}{2b_t^2\sigma^2}$，因此（i）Eq. (49) 分母应为乘积形式 $b_t^2 + a_t^2\sigma^2$（而非和形式 $b_t^2 + \sigma^2 + a_t^2$）；（ii）配方余项中 $\|\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_t\|^2$ 前应带**正号** $+\frac{b_t^2}{b_t^2 + a_t^2\sigma^2}\|\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_t\|^2$（而非 Eq. (49)–(50) 中的负号，否则 $\log p(\boldsymbol{x}_t)$ 在 $\mathcal{M}$ 方向会随范数增大而发散至 $+\infty$）；（iii）完整平方项分母应为 $2\sigma^2 \frac{b_t^2}{b_t^2 + a_t^2\sigma^2}$（漏掉了因子 $2$）。幸运的是，在 $\sigma \to \infty$ 极限下，正确系数 $\frac{b_t^2}{b_t^2 + a_t^2\sigma^2} \to 0$ 依然成立，因此极限得分 Eq. (52) 与 Proposition 2 最终结论不受影响。
- **核查 3（仿射子空间与线性子空间边界）**：Proposition 2 题设称 $\mathcal{M}$ 为仿射子空间，而 Eq. (46) 按过原点的线性子空间（$\mathcal{P}_{\mathcal{M}}\boldsymbol{x}_0 = \boldsymbol{x}_0$）书写；若 $\mathcal{M}$ 存在常平移偏置，平移常量在最终对 $\boldsymbol{x}_t$ 求偏导时导数为零，故 Proposition 2 对仿射子空间同样成立。
**三、Sec. 8：实现细节（Implementation details）**。本节交代所有对比方法在 Stable Diffusion 3.0-medium（时间调度器 shift factor 统一设为 $4.0$）上的移植改造与超参数：
- **PSLD**：因梯度直接对中间潜变量 $\boldsymbol{x}_t$ 求导，作者直接在 Euler 求解器中实现；沿用原论文 $\eta = 1.0, \gamma = 0.1$，并按 TReg 设置使用 $200$ NFEs。
- **ReSample（含重参数化公式）**：作者为将原 LDM 调度映射至线性流，设定等价扩散信噪比参数与重采样系数如下：
$$
\bar{\alpha}_t = \frac{(1 - \sigma_t)^2}{\sigma_t^2 + (1 - \sigma_t)^2}, \quad \gamma\left(\frac{1 - \bar{\alpha}_{t-1}}{\bar{\alpha}_t}\right)\left(1 - \frac{\bar{\alpha}_t}{\bar{\alpha}_{t-1}}\right)
$$
其中 $\gamma = 40$。作者发现原 ReSample 的三阶段“软/硬数据一致性”划分在 Euler 少步数下表现极差，因此经实验调优将跳跃步长改为 $1$（每一步均执行硬数据一致性优化）。
- **LatentDAPS**：基于官方代码改用 SD3.0 与 Euler 求解器；设置 $N_{ODE} = 5$、退火调度步数 $N_A = 28$、朗之万动力学步数 $N = 50$（核查两处文本瑕疵：正文将 `correct errors` 误写为 `create errors`，且称 $N_{ODE} = 5$ 与 $N_A = 28$ 带来总计 `120` NFE，而乘积 $5 \times 28 = 140$，存在算术不一致）。
- **FlowChef**：在 100 张图像上网格搜索最优常数步长，最终设超分辨 $s = 200$、去模糊 $s = 50$。
- **FlowDPS**：全部四类任务与三个数据集统一使用 3 步梯度下降、步长 $15$，不按任务单独调参。
**四、Sec. 9：补充消融研究（Ablation Study，Eq. (56)–(57)）**：
1. **Sec. 9.1：步长与插值分析**（$\beta_t$ 与 $\gamma_t$，Eq. (56)–(57)）。本节以线性条件流（$\sigma_t = t, a_t = 1 - \sigma_t, b_t = \sigma_t, \dot{a}_t = -1$）推导自适应步长 $\beta_t = \frac{\zeta_t}{a_t}\frac{dt}{C_1(t)}$ 的显式函数形式，并用于佐证选择 $\gamma_t = \sigma_t$（注：本节将更新后的干净估计记为 $\hat{\boldsymbol{x}}_{0|t}(\boldsymbol{y}) = \hat{\boldsymbol{x}}_{0|t} - \beta_t \nabla_{\hat{\boldsymbol{x}}_{0|t}}\log p(\boldsymbol{y} \mid \hat{\boldsymbol{x}}_{0|t})$，与正文 Eq. (28) 的 $\tilde{\boldsymbol{x}}_{0|t}$ 记号略有变动）。原文给出的 Eq. (56)–(57) 为：
$$
\frac{\zeta_t}{a_t} = \dot{a}_t\frac{b_t}{a_t}\left(1 - \frac{b_t}{a_t}\right) = \frac{-\sigma_t}{1 - \sigma_t}\left(1 - \frac{\sigma_t}{1 - \sigma_t}\right)
$$
$$
\beta_t = \frac{dt\,\sigma_t(2\sigma_t - 1)}{(1 - \sigma_t)^2(1 - \sigma_{t+dt})}
$$
其中 $dt = \sigma_{t+dt} - \sigma_t \lt 0$。**与 Sec. 3.2 联动的严谨核查**：Eq. (56)–(57) 直接继承了 Eq. (19) 将 $\dot{b}_t b_t$ 误作 $\dot{a}_t b_t$ 的笔误，导致分子出现因子 $(2\sigma_t - 1)$——当 $\sigma_t \in (0, 0.5)$ 时，$(2\sigma_t - 1) \lt 0$ 且 $dt \lt 0$，于是 Eq. (57) 算得的 $-\beta_t$ 实际变为**负值**（只是因为 [Fig6 精读](#fig6) 纵轴量程高达 $5500$ 以上，后半段微小的负值在视觉上贴近 $0$ 轴不易察觉）；相反，若采用 Eq. (17) 的精确系数 $\dot{b}_t b_t - b_t^2 \frac{\dot{a}_t}{a_t} = \frac{\sigma_t}{1 - \sigma_t}$，则除以 $a_t = 1 - \sigma_t$ 并乘以 $\frac{dt}{1 - \sigma_{t+dt}}$ 精确得出 $\frac{dt\,\sigma_t}{(1 - \sigma_t)^2(1 - \sigma_{t+dt})} \lt 0$，其相反数在整个区间 $\sigma_t \in (0, 1)$ 上才真正**严格为正且单调快速衰减至零**，完美契合“前期大步长强对齐测量、后期小步长回归先验”的定性规律与 $\gamma_t = \sigma_t$ 的设计动机。
2. **Sec. 9.2：CFG 尺度与 NFE 的交互**（$\lambda$ 与 NFE）。分析 [Fig7 精读](#fig7) 表明：$\lambda$ 过低会导致重建模糊丢失高频细节，过高则会把生成推离观测指向错误方向；而且随着 NFE 从 28 增至 50、100，模型需要更高的 $\lambda$ 才能维持同等高频锐度。因此正文选用 $\text{NFE} = 28$ 搭配 $\lambda = 2.0$ 兼顾画质与推理速度。
**五、Sec. 10：运行时间比较（Runtime Comparison）**。本节仅做定性复杂度分析，**未报告任何硬件型号、单图秒数或显存峰值实测表**。作者分析指出：PSLD 耗时最长，因为需要计算大型 Transformer 去噪网络的雅可比反传；ReSample、FlowChef 与 FlowDPS 均绕开了去噪网络雅可比，其主要计算瓶颈均为通过 VAE 解码器 $\mathcal{D}$ 的反向传播，作者据此称三者理论上运行时间几乎相同；LatentDAPS 虽不需神经网络反传，但需在每个退火阶段反复求解流 ODE 并运行 50 步朗之万采样，总体耗时高于 FlowDPS。讲解者需提醒证据边界：每步中 FlowDPS 执行 3 次解码器反传、FlowChef 执行 1 次、ReSample 执行多步硬优化且各方法 NFE 未对齐，因此“三者运行时间几乎相同”的判断仍缺乏实测壁钟时间验证。
**六、Sec. 11：额外结果（Additional Results）**：
- **Sec. 11.1 更高像素分辨率（Higher pixel resolution）**：利用 SD3.0 支持超 1K 非方形分辨率的能力，在中心裁剪得到的 $1024 \times 1408$ DIV2K 训练集图像上测试运动去模糊，结果见 [Fig8 精读](#fig8)。需注意此处文本提示词提取器由正文的 DAPE 换成了多模态大模型 LLaVA，且仅给予定性展示，无定量指标或基线对照。
- **Sec. 11.2 基于 FLUX 的逆问题求解（Inverse problem solving with FLUX）**：为验证框架对不同线性潜流主干的通用性，作者将 FlowDPS 接入开源模型 FLUX 1.0-schnell，在 DIV2K $512 \times 512$ 图像上使用 DAPE 提示词演示了 $8\times$ 超分辨（[Fig9 精读](#fig9)）与高斯/运动去模糊（[Fig10 精读](#fig10)）。此处暴露出一项关键的**跨主干超参数迁移边界**：在 FLUX 1.0-schnell 上，作者**主动关闭随机噪声**（$\eta_t = 0$），同时把数据一致性优化迭代步数由 SD3.0 的 3 步大幅提高至 **10 步**，并按任务拆分步长（超分辨 $7.0$、去模糊 $12.0$）。这表明 FlowDPS 虽在架构接口上兼容不同线性流模型，但其随机性调度与内部优化步数仍需随具体主干（尤其是少步蒸馏流模型）重新适配，且 FLUX 部分同样缺少定量指标表。
- **Sec. 11.3 更多定性对比（Figures 11–18）**：补充材料给出 8 整页 AFHQ 与 FFHQ 四任务定性对比网格（AFHQ：Fig. 11 Avgpool SRx12、Fig. 12 Bicubic SRx12、Fig. 13 高斯去模糊、Fig. 14 运动去模糊；FFHQ：Fig. 15 Avgpool SRx12、Fig. 16 Bicubic SRx12、Fig. 17 高斯去模糊、Fig. 18 运动去模糊）。每页含 8 组样本 × 6 列（`Measurement`、`Resample`、`LatentDAPS`、`FlowChef`、`Ours`、`Ground Truth`；注意全 8 页均省略了因严重崩溃而无需展示的 PSLD）。逐页核对原图可见极为一致的失败模式对比：ReSample 在绝大多数动物毛发与人脸皮肤上叠加了显著的细颗粒噪点；LatentDAPS 在 SRx12 Avgpool 中残留块状格子、在去模糊中极度平滑且伴随肤色偏红/偏暗；FlowChef 在 AFHQ Avgpool（如 Fig. 11 第 2 行猫须出现网格条纹）及 FFHQ 两项去模糊（Fig. 17–18 多张人脸皮肤与背景布满粗糙斑驳/振铃伪影）上劣化明显；FlowDPS（Ours）在全部 64 组跨任务样例中均保持最干净的纹理与最忠实的身份结构，甚至在 Fig. 18 第 5–6 行的运动模糊人像中清晰恢复了背景海报与前景纸牌上的英文字母轮廓。

## 8.Appendix Figures
本节对补充材料中 5 张直接支撑方法机理、消融规律与跨分辨率/跨主干泛化的关键附录图（`Fig6`–`Fig10`，沿用原文连续编号）执行完整六步精读。
<a id="fig6"></a>
#### Fig6:
**一、位置与目的**。原题名为“Evolution of $-\beta_t$ during sampling.”，位于附录 Sec. 9.1（并在正文 Sec. 3.3 直接引用），用于直观展示理论推导所得似然步长 $-\beta_t$ 随反向采样进程的变化形态，从而为实用潜空间算法选取单调递减的插值系数 $\gamma = \sigma_t$ 提供理论动机。
**二、读法**。单面板折线散点图：横轴为 `Timestep t`，从左端 `1.0` 反向递减至右端 `0.0`（对应反向采样推进方向），纵轴为 $-\beta_t$（量程 $0$ 至超过 $5500$）；橙色圆点标示各离散时间步的采样取值（约 28 个步点）。
**三、逐项展开**。在最左端接近 $t = 1.0$ 的首步，曲线出现极大峰值（高于 $5500$），随后在 $t = 1.0 \to 0.75$ 的最初数步内急剧垂直跌落（依次跌至约 $900$、$300$、$100$ 量级）；从 $t \approx 0.75$ 直至终点 $t = 0.0$，曲线视觉上几乎水平贴合于纵轴 $0$ 线。
**四、趋势与异常（核心数学核查）**。曲线整体呈现出极端的“初始极高、随后迅速坍缩至零”的 L 型衰减走势。需特别指出：如 Sec. 3.2 与 Sec. 8 核查所述，原文 Eq. (57) 因 Eq. (19) 系数笔误在 $\sigma_t \lt 0.5$ 时实际会产生绝对值极小的负值（例如 $dt \approx -0.036, \sigma_t = 0.25$ 时 $-\beta_t \approx -0.01$），由于本图纵轴跨越 $0$–$5500$ 的巨大尺度，该微小符号反转在图中被彻底视觉掩盖；而按 Eq. (17) 修正后的正确表达式在 $t \to 1$ 同样因分母 $(1-\sigma_t)^2 \to 0$ 呈现极大峰值，并在整个 $(0, 1)$ 区间保持严格正值平滑衰减至 $0$。
**五、正文对应**。直接支撑 Sec. 3.3 关于“FlowDPS 相比 FlowChef 的固定步长 $s$ 具有天然自适应衰减步长”的核心论点，并解释为何 Sec. 3.4 不能直接照搬未截断的理论 $\beta_t$（首步 $>5500$ 极易数值爆炸），而需改用有界插值系数 $\gamma = \sigma_t \in [0, 1]$ 模仿其衰减趋势。
**六、结论与边界**。清晰揭示了理论步长在采样初期主导数据一致性、后期交由先验主导的定性特征；但 $\gamma = \sigma_t$ 呈线性缓慢下降，而图中 $-\beta_t$ 呈超指数陡降，两者仅共享单调递减方向而非同形曲线。
<a id="fig7"></a>
#### Fig7:
**一、位置与目的**。原题名为 “Relation between NFE and CFG scale $\lambda$. For varying NFEs (28, 50, 100), we study the impact of $\lambda$ (0.0, 2.0, 7.5).”，位于附录 Sec. 9.2（正文 Sec. 4.3 引用），用于揭示采样步数 NFE 与文本无分类器引导尺度 $\lambda$ 之间的耦合规律，论证正文默认取 $\text{NFE} = 28, \lambda = 2.0$ 的合理性。
**二、读法**。顶部并排给出边境牧羊犬的 `Measurement` 与 `Ground Truth` 参考图（右侧附红框眼部与黄框口鼻毛发局部放大）；下方为 $3 \times 3$ 消融网格，行方向为 $\text{NFE} = 28$、$\text{NFE} = 50$、$\text{NFE} = 100$，列方向为 $\lambda = 0.0$、$\lambda = 2.0$、$\lambda = 7.5$，每格同样配有红框与黄框放大图。
**三、逐项展开**：
- **左列**（$\lambda = 0.0$，关闭文本 CFG 引导）：无论 NFE 为 28、50 还是 100，红框中的眼睛与黄框中的胡须毛发均显著发虚模糊、缺乏高频毛丝细节，说明仅靠无条件潜流先验与测量梯度在严重退化下难以产出足够锐利的细节。
- **中列**（$\lambda = 2.0$，中等 CFG 引导）：在 `NFE = 28` 时效果最均衡，眼珠光泽与黑白毛发自然贴近 Ground Truth；当步数增至 `NFE = 50` 与 `NFE = 100` 时，放大框中的毛发反而略显平滑发软。
- **右列**（$\lambda = 7.5$，强 CFG 引导）：在 `NFE = 28` 时出现轻微过锐与眼部色偏（过度受文本先验拉扯）；但在 `NFE = 100` 时，较高 $\lambda$ 提供的强高频驱动反倒比同步数下的 $\lambda = 2.0$ 保留了更清晰的毛发纹理。
**四、趋势与异常**。网格呈现出清晰的斜向耦合规律：NFE 越高，采样轨迹越平滑，因而需要更高的 CFG 尺度 $\lambda$ 来补偿高频细节生成；反之在低步数 `NFE = 28` 下，温和的 $\lambda = 2.0$ 既省算力又避免了强 CFG 的语义过冲。
**五、正文对应**。直接呼应 Sec. 4.3 “Relation between NFE and CFG scale $\lambda$” 与附录 Sec. 9.2，为全篇主实验统一锁定 $\text{NFE} = 28, \lambda = 2.0$ 提供实证依据。
**六、结论与边界**。有效说明了 NFE 与 $\lambda$ 需联合调配；但仅基于单张 AFHQ 狗图定性展示，缺少 $3\times 3$ 网格上的全数据集 PSNR/FID/LPIPS 定量热图，无法排除该最优组合对不同数据集（如多物体 DIV2K）的敏感度差异。
<a id="fig8"></a>
#### Fig8:
**一、位置与目的**。原题名为 `Motion deblur results by FlowDPS with SD3.0 for DIV2K images (1024x1408)`，位于附录 Sec. 11.1，用于检验 FlowDPS 结合潜流基础模型 SD3.0 在超越 1K 像素的非方形高分辨率真实场景上的运动去模糊表现。
**二、读法**。纵向排列 3 组 $1024 \times 1408$ 高分辨率横图，左半列为 `Measurement`，右半列为 `Reconstruction`；每张图内置蓝框与黄框标注两处细节区域，并在图像右侧上下并排展示对应蓝框与黄框的放大裁剪。
**三、逐项展开**：
- **行 1（叶片上的斑点毛虫）**：左侧剧烈运动模糊使毛虫黑黄斑点与绒毛拖成斜向色带；右侧精准去除了拖影，蓝框与黄框清晰还原出黑色斑点、体表细毛与叶片边缘。
- **行 2（手持白色咖啡杯的蓝发女性）**：左侧闭眼睫毛糊化、杯身绿色商标文字完全不可辨认；右侧蓝框恢复了细腻的眼睑与睫毛，黄框恢复出杯身绿白环形商标与清晰印刷字母（细致放大观察可见字母略呈 `ARBUCC` 等近似补全特征，属于生成先验在极端模糊信息彻底擦除处的合理补写）。
- **行 3（涉水行走的老虎）**：左侧虎头与身侧条纹完全模糊成片；右侧蓝框还原出锐利的虎眼、耳部与面部斑纹，黄框还原出清晰的身躯虎纹与水花边界。
**四、趋势与异常**。三组高分辨率非方形图像均未出现分块拼接痕迹或全局结构崩塌，展现了潜流 Transformer 对高分辨率任意长宽比的天然适配优势；咖啡杯商标字母的细微字符变形则直观暴露了生成先验在面对无先验约束的微小印刷文字时的幻觉风险。
**五、正文对应**。对应附录 Sec. 11.1，并补充说明了首页 Fig. 1 底部大雁样例背后的同套实验配置（DIV2K 训练集中心裁剪 + LLaVA 提取图像描述作为文本提示）。
**六、结论与边界**。定性证明了 FlowDPS 可直接扩展至 $1024 \times 1408$ 非方形高分辨率复原；边界在于图中未提供 `Ground Truth` 与基线对照，无法评估像素保真度与相比原图的内容忠实度，且额外引入了 LLaVA 描述器。
<a id="fig9"></a>
#### Fig9:
**一、位置与目的**。原题名为 `Super-resolution (x8) results by FlowDPS with Flux for DIV2K images (512x512)`，位于附录 Sec. 11.2，用于验证 FlowDPS 框架不仅绑定于 Stable Diffusion 3.0，还可迁移至另一主流开源线性潜流模型 FLUX 1.0-schnell 执行超分辨任务。
**二、读法**。左右两大栏分别为 `SRx8 (avg-pool)` 与 `SRx8 (bicubic)`，每栏纵向含 3 组 $512 \times 512$ DIV2K 样例；每组上方左右并置 `Measurement` 与 `Reconstruction`，下方横排 4 个局部放大框（依次为测量图黄框、测量图红框、重建图黄框、重建图红框）。
**三、逐项展开**：
- **左栏 `SRx8 (avg-pool)`**：3 组场景依次为雪山湖泊（黄框松树轮廓、红框雪峰岩壁）、滨海小镇（黄框远岸、红框海边红顶建筑）与老虎特写（黄框毛发、红框白色胡须）；所有放大框均从粗糙马赛克恢复出极高锐度的自然细节与清晰胡须线条。
- **右栏 `SRx8 (bicubic)`**：3 组场景依次为凤蝶（黄框翅斑、红框蝶头复眼）、手举啤酒杯的女性（黄框袖口蕾丝、红框微笑人脸）与涂鸦墙前行人（黄框袖口褶皱、红框侧脸眼镜）；重建后人像五官、牙齿、眼镜框与蝶翅鳞片清晰自然。
**四、趋势与异常**。在 FLUX 1.0-schnell 主干下，FlowDPS 依然能从严重降采样中恢复极具真实感的高频纹理；需注意此处超分辨倍率为 $8\times$、分辨率为 $512 \times 512$（均较正文 SD3.0 的 $12\times$ 与 $768 \times 768$ 难度更低），且按 Sec. 11.2 已关闭随机噪声（$\eta_t = 0$）并将数据一致性迭代增至 10 步、步长 $7.0$。
**五、正文对应**。对应 Sec. 4.1 预告与附录 Sec. 11.2，验证了 Algorithm 1 对线性流家族的跨主干适用性。
**六、结论与边界**。定性证明了 FlowDPS 向 FLUX 的可迁移性；但由于缺少 Ground Truth、定量指标与基线对比，且更改了分辨率、降采样倍率与核心超参数（关闭 $\eta_t$、增加迭代步数），不能直接与 Table 1 中 SD3.0 的量化水平等同比较。
<a id="fig10"></a>
#### Fig10:
**一、位置与目的**。原题名为 `Deblurring results by FlowDPS with Flux for DIV2K images (512x512)`，位于附录 Sec. 11.2，作为 Fig. 9 的配套定性证据，检验 FlowDPS 结合 FLUX 1.0-schnell 在高斯去模糊与运动去模糊两类卷积退化任务上的恢复能力。
**二、读法**。与 Fig. 9 排版完全对称：左栏 `Deblur (Gaussian)`、右栏 `Deblur (Motion)`，每栏 3 组 $512 \times 512$ DIV2K 场景，每组上方并排 `Measurement` 与 `Reconstruction`，下方并排测量与重建对应的黄框、红框局部放大图。
**三、逐项展开**：
- **左栏 `Deblur (Gaussian)`**：3 组场景依次为古石桥（黄框桥墩砖纹、红框桥面远景行人剪影）、日式城堡与松树（黄框屋檐瓦片、红框松枝阴影）与举枪士兵（黄框人脸表情、红框战术腰包）；重建后建筑立面、瓦片与织物扣具极度清晰，士兵面部也从一团模糊中重建出立体五官。
- **右栏 `Deblur (Motion)`**：3 组场景依次为水面绿头鸭（黄框体羽、红框绿头眼喙）、泰姬陵（黄框拱门浮雕、红框穹顶尖塔）与雪山松林（黄框山脊线、红框针叶林）；运动拖影消除干净，羽毛、建筑几何对称性与针叶层次分明。
**四、趋势与异常**。与 Fig. 9 一致，FLUX 展现出极强的高频生成先验；但观察左栏第 3 组士兵人脸放大框可见，原测量图中人脸几乎无有效身份高频信息，重建出的清晰侧脸在很大程度上依赖 FLUX 强生成先验的合理补全（缺少 Ground Truth 时无法核验身份一致性）。
**五、正文对应**。对应附录 Sec. 11.2（FLUX 1.0-schnell、$\eta_t = 0$、10 步数据一致性梯度下降、去模糊步长 $12.0$、DAPE 提示词）。
**六、结论与边界**。进一步佐证 FlowDPS 在 FLUX 线性流模型上应对卷积模糊退化的跨主干能力；边界同 Fig. 9，仅含定性视觉展示，无 Ground Truth 与定量保真指标，且依赖按任务重调步长与关闭随机噪声。
# Overall Review

- <font color="#ff0000">主要贡献：</font> 提出零样本流模型逆问题求解器 FlowDPS，核心新增有两点：（1）在一般仿射条件流框架下推导流版 Tweedie 公式（Proposition 1），将流 ODE 的单步 Euler 更新严格分解为干净估计 $\hat{\boldsymbol{x}}_{0|t}$ 与确定性噪声估计 $\hat{\boldsymbol{x}}_{1|t}$ 两个几何分量，分别向干净估计注入似然梯度、向噪声估计混入随机噪声 $\boldsymbol{\epsilon}$，显式打通流匹配 ODE 与扩散后验采样（DDIM/DPS/DDS）的理论与几何桥梁；（2）结合流形正交投影雅可比近似（Proposition 2）、多步解码器梯度下降与轨迹对齐插值（$\gamma = \sigma_t$、$\eta = 1 - \sigma_{t+dt}$），无需微调即可无缝集成到预训练 Transformer 潜流模型（Stable Diffusion 3.0-medium，附录扩展至 FLUX 1.0-schnell），在 AFHQ 1k、FFHQ 1k、DIV2K 0.8k（$768\times 768$）四类含噪线性逆问题（$\sigma_n = 0.03$）上取得 12/12 FID 与 LPIPS 最优及 11/12 PSNR 最优（[Table1 精读](#table1)）。预训练潜流主干、仿射/线性流匹配目标、DPS 似然近似、DDS 多步梯度思想与冻结 VAE 均为已有组件，本文贡献在于经由流 ODE 双分量分解将其统一为免去噪网络雅可比反传的后验采样求解器。
- <font color="#ff0000">技术优点：</font> 第一，双分量分解实现数据一致性与生成随机性的清晰解耦：仅对干净估计施加似然更新避免直接扭曲带噪轨迹，而向噪声分量混入随机噪声使 Table 2 全部 16 项像素与感知指标同步显著跃升（PSNR 提升 1.13–1.47 dB、FID 降幅 48.7%–58.9%，[Table2 精读](#table2)、[Fig5 精读](#fig5)）。第二，轨迹对齐插值 $\gamma = \sigma_t$ 顺应生成过程“早期定全局结构、后期补高频细节”的规律（[Fig4 精读](#fig4)），在 SD3.0 上以单一超参数组（3 步梯度下降、步长 15、$\text{NFE}=28$、$\lambda=2.0$）跨 3 个数据集与 4 类严重退化保持稳定，省去类似 FlowChef 按任务网格搜步长的繁琐调参。第三，借由 Proposition 2 完全绕过大型 Transformer 速度模型 $\boldsymbol{v}_\theta$ 的反向传播，仅经冻结 VAE 解码器 $\mathcal{D}$ 反传梯度，使 $768\times 768$ 乃至 $1024\times 1408$（[Fig8 精读](#fig8)）高分辨率复原在 28 步内高效运行。
- <font color="#ff0000">潜在不足：</font> 原文 Sec. 5 未单独讨论局限性；综合公式推导、实验与补充材料核查存在六方面不足与未验证边界：（1）理论表述含局部笔误且与工程落地存在桥接差距——Eq. (19) 误将 Eq. (17) 的 $\dot{b}_t b_t$ 写作 $\dot{a}_t b_t$ 并传递至 $\zeta_t$ 与附录 Eq. (56)–(57)（使原文式在 $\sigma_t \lt 0.5$ 变号，仅被 [Fig6 精读](#fig6) 超过 $5500$ 的纵轴尺度视觉掩盖），附录 Proposition 2 证明中 Eq. (43)/(49)/(50)/(53)/(54) 亦有多处配方与负号印刷瑕疵（极限结论仍成立）；同时实用算法用启发式插值 $\gamma = \sigma_t$ 替代理论步长 $\beta_t$，且未提供随机化更新 Eq. (14)–(15) 保持边际密度不变的严格证明。（2）任务验证局限于已知前向算子 $\boldsymbol{A}$ 与加性高斯噪声 $\sigma_n = 0.03$ 的 4 类线性图像逆问题，未覆盖非线性逆问题、盲去模糊或噪声水平失配情形。（3）依赖外部文本条件与强生成先验的保真风险——DIV2K 依赖 DAPE、高分辨 Fig. 8 依赖 LLaVA 提取提示词，未给出 $\lambda = 0$ 无文本全集定量对照；在重度模糊抹除细节处（如 Fig. 8 商标字符与 Fig. 10 士兵面部）存在生成补全失真风险，且 Table 1 中 SSIM 0/12 最优体现了锐利感知与像素结构指标之间的权衡。（4）跨主干超参数迁移不具备即插即用性——迁移到少步蒸馏模型 FLUX 1.0-schnell 时须关闭随机噪声（$\eta_t = 0$）、将梯度下降增至 10 步并按任务重调步长（7.0 vs 12.0），且 FLUX 与 $1024\times 1408$ 实验均缺少定量表、Ground Truth 与基线对照。（5）评测协议与效率统计存在缺口——Sec. 10 运行时间仅作定性分析而无实测秒数或显存峰值表，Table 1 中各方法 NFE 未对齐且缺多种子方差，$\gamma$ 与 NFE/CFG 消融均无定量数据。（6）每步需 3–10 次经由 VAE 解码器 $\mathcal{D}$ 的反向传播，在超高分辨率下仍是显著显存与耗时瓶颈。
- <font color="#ff0000">相关工作定位：</font> 本文位于扩散逆问题求解器与现代流匹配基础模型的交界处，直接继承同课题组在像素与潜扩散模型上的技术积累：借鉴 DPS 的点估计似然近似（Eq. (22)）、DDS 的仿射流形正交投影雅可比近似（Proposition 2）与多步梯度思想，以及 TReg/DreamSampler 利用文本引导约束潜空间解空间的策略。与强行移植至 SD3.0 的 LDM 求解器相比（PSLD 因对去噪网络求雅可比在流主干下严重失效且最慢，ReSample 与 LatentDAPS 需重参数化或更多步数且高频感知落后），FlowDPS 原生建立在仿射条件流 ODE 之上；与同期流求解器 FlowChef（直接对整体状态 $\boldsymbol{x}_t$ 施加固定步长梯度，难以自然引入自适应衰减权重与随机噪声）及 PnP-Flow（将流模型用作即插即用去噪器，缺乏后验采样几何联系）相比，FlowDPS 给出了更贴近贝叶斯后验采样主线的统一分解框架。
- <font color="#ff0000">启发与延伸：</font> 第一，基于修正 Eq. (19) 笔误后在整个 $(0,1)$ 上严格为正且单调衰减的真实理论步长 $\frac{\lvert dt\rvert \sigma_t}{(1-\sigma_t)^2(1-\sigma_{t+dt})}$，可探索带截断或正则化的理论自适应步长及更一般插值调度，并与共轭梯度/近端步结合进一步缩小理论与工程实现的鸿沟。第二，将潜空间似然梯度拓展至非线性逆问题（如相位恢复、高动态范围重建）与盲退化核联合估计，检验流形切空间近似与随机噪声纠偏在非凸观测下的稳定性。第三，探索降低对外部文本提取器（DAPE/LLaVA）依赖的无提示或自举条件机制，以及免解码器全图反传的轻量潜空间数据一致性近似以支撑更高分辨率视频/三维逆问题。第四，针对 SD3.0 强烈受益于随机噪声而 FLUX-schnell 反而需关闭随机噪声（$\eta_t = 0$）的反差现象，系统研究蒸馏少步流模型与标准流匹配模型在后验采样随机性注入上的理论差异。
- <font color="#ff0000">适合谁读：</font> 适合从事流匹配/扩散生成模型、零样本图像复原与计算成像逆问题研究的研究生、算法工程师及开源复现者阅读。建议具备 Flow Matching / Rectified Flow、DDIM/DPS 逆问题与潜扩散模型基础。若旨在快速吸收核心机理，重点精读 `## 3.Main Contribution`、核心图 [Fig2 精读](#fig2) 与 [Algorithm1 精读](#algorithm1)；若计划动手复现或基于 SD3.0/FLUX 二次开发，务必细读 `## 7.Supplementary Material` 中对原文公式笔误的核查、Sec. 8 实现细节及 SD3.0 与 FLUX 的超参数差异。
