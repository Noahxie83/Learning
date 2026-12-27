<!-- learning-vault-navigation:v1 -->
<details>
<summary>笔记导航</summary>

目录：[论文阅读 · 索引](../README.md)

</details>

# Generative-Models：生成模型论文资料

> **当前主线**：[基于扩散/流模型的逆问题求解（HDPS / FLAIR）](./Inverse-Problems/README.md)

本目录按研究脉络归档生成模型相关论文笔记与实验配置，分为**生成基础（Foundations）**、**扩散/分数与流匹配（Diffusion-and-Flow）**、**逆问题求解（Inverse-Problems）**三个子专题。具体阅读与复现状态以各笔记 YAML 元数据为准；资料归档不等于已读完或已完成复现。论文原文 PDF 仅留本地归档，GitHub 公开页统一提供 arXiv / 出版方原文链接。

## 一、精读笔记总览（9 篇）

### 生成模型基础（Foundations）

| 论文 | 阅读笔记 | 原文链接 | 阅读状态 | 复现状态 |
| --- | --- | --- | --- | --- |
| Generative Adversarial Nets（GAN） | [阅读笔记](./Foundations/GAN/GAN.md) | [arXiv:1406.2661](https://arxiv.org/abs/1406.2661) | 待确认 | 未复现 |

### 扩散、分数与流匹配（Diffusion-and-Flow）

| 论文 | 阅读笔记 | 原文链接 | 配套资料 | 阅读状态 | 复现状态 |
| --- | --- | --- | --- | --- | --- |
| Denoising Diffusion Probabilistic Models（DDPM） | [阅读笔记](./Diffusion-and-Flow/DDPM/DDPM.md) | [arXiv:2006.11239](https://arxiv.org/abs/2006.11239) | — | 待确认 | 未复现 |
| Score-Based Generative Modeling through SDEs（Score-SDE） | [阅读笔记](./Diffusion-and-Flow/Score-SDE/Score-SDE.md) | [arXiv:2011.13456](https://arxiv.org/abs/2011.13456) | [CIFAR-10 训练配置](./Diffusion-and-Flow/Score-SDE/CIFAR10_Score_SDE_Training_Config.md) | 待确认 | 已完成（CIFAR-10 基线，2026-12-06 确认） |
| Flow Matching for Generative Modeling | [阅读笔记](./Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) | [arXiv:2210.02747](https://arxiv.org/abs/2210.02747) · [Guide & Code (2412.06264)](https://arxiv.org/abs/2412.06264) | [OT-CFM 训练配置](./Diffusion-and-Flow/Flow-Matching/CIFAR10_OTCFM_Training_Config.md) | 已完成（2026-11-03 确认） | 已完成（CIFAR-10 基线，2026-12-06 确认） |
| Flow Straight and Fast with Rectified Flow | [阅读笔记](./Diffusion-and-Flow/Rectified-Flow/Rectified-Flow.md) | [arXiv:2209.03003](https://arxiv.org/abs/2209.03003) | [Rectified Flow 训练配置](./Diffusion-and-Flow/Rectified-Flow/CIFAR10_Rectified_Flow_Training_Config.md) | 待确认 | 已完成（CIFAR-10 基线，2026-12-06 确认） |

### 基于扩散/流的逆问题求解（Inverse-Problems）

详见子专题入口：[逆问题求解总览](./Inverse-Problems/README.md)。

| 论文 | 阅读笔记 | 原文链接 | 配套资料 | 阅读状态 | 复现状态 |
| --- | --- | --- | --- | --- | --- |
| Hybrid-Domain Posterior Sampling（HDPS） | [阅读笔记](./Inverse-Problems/HDPS/HDPS.md) | [arXiv:2608.00537](https://arxiv.org/abs/2608.00537) | [作者代码库](https://github.com/74587887/HDPS) | 阅读中（当前主线） | 进行中（Table 1 审计完成，2026-11-15） |
| Solving Inverse Problems with FLAIR | [阅读笔记](./Inverse-Problems/FLAIR/FLAIR.md) | [arXiv:2506.02680](https://arxiv.org/abs/2506.02680) | — | 阅读中（当前主线） | 未复现 |
| FlowDPS: Flow-Driven Posterior Sampling | [阅读笔记](./Inverse-Problems/FlowDPS/FlowDPS.md) | [arXiv:2503.08136](https://arxiv.org/abs/2503.08136) | — | 待确认 | 未复现 |
| FlowLPS: Langevin-Proximal Sampling | [阅读笔记](./Inverse-Problems/FlowLPS/FlowLPS.md) | [arXiv:2512.07150](https://arxiv.org/abs/2512.07150) | — | 待确认 | 未复现 |

## 二、扩散与流待读/参考论文（按子方向分组，共 27 篇）

> 原文 PDF 仅留本地 `Diffusion-and-Flow/PDFs/` 归档，仓库不分发 PDF 原文件；决定精读时按 [Paper/AGENTS.md](../AGENTS.md) 升格为独立短名目录。

### 1. 扩散与 Score 基础理论（7 篇）

| 论文 | 原文链接 |
| --- | --- |
| Deep Unsupervised Learning using Nonequilibrium Thermodynamics | [arXiv:1503.03585](https://arxiv.org/abs/1503.03585) |
| Estimation of Non-Normalized Statistical Models by Score Matching | [JMLR 2005](https://jmlr.org/papers/v6/hyvarinen05a.html) |
| A Connection Between Score Matching and Denoising Autoencoders | [Neural Computation 2011](https://doi.org/10.1162/NECO_a_00142) |
| Generative Modeling by Estimating Gradients of the Data Distribution（NCSN） | [arXiv:1907.05600](https://arxiv.org/abs/1907.05600) |
| Understanding Diffusion Models: A Unified Perspective | [arXiv:2208.11970](https://arxiv.org/abs/2208.11970) |
| Elucidating the Design Space of Diffusion-Based Generative Models（EDM） | [arXiv:2206.00364](https://arxiv.org/abs/2206.00364) |
| Generative AI and Stochastic Thermodynamics: A Tale of Free Energies（Welling, Lu, Holdijk；专著参考） | [Cambridge University Press](https://www.cambridge.org/core/product/587CF490D44BAF5A763EFA90F2E9AB2B) |

### 2. 连续流 / ODE / 随机插值统一框架（4 篇）

| 论文 | 原文链接 |
| --- | --- |
| Neural Ordinary Differential Equations | [arXiv:1806.07366](https://arxiv.org/abs/1806.07366) |
| Building Normalizing Flows with Stochastic Interpolants | [arXiv:2209.15571](https://arxiv.org/abs/2209.15571) |
| Stochastic Interpolants: A Unifying Framework for Flows and Diffusions | [arXiv:2303.08797](https://arxiv.org/abs/2303.08797) |
| Improving and Generalizing Flow-Based Generative Models with Minibatch Optimal Transport（OT-CFM） | [arXiv:2302.00482](https://arxiv.org/abs/2302.00482) |

### 3. 加速采样 / 蒸馏 / 少步与一步生成（9 篇）

| 论文 | 原文链接 |
| --- | --- |
| Denoising Diffusion Implicit Models（DDIM） | [arXiv:2010.02502](https://arxiv.org/abs/2010.02502) |
| DPM-Solver: A Fast ODE Solver for Diffusion Probabilistic Model Sampling in Around 10 Steps | [arXiv:2206.00927](https://arxiv.org/abs/2206.00927) |
| Progressive Distillation for Fast Sampling of Diffusion Models | [arXiv:2202.00512](https://arxiv.org/abs/2202.00512) |
| Consistency Models | [arXiv:2303.01469](https://arxiv.org/abs/2303.01469) |
| Consistency Flow Matching: Defining Straight Flows with Velocity Consistency | [arXiv:2407.02398](https://arxiv.org/abs/2407.02398) |
| Isokinetic Flow Matching for Pathwise Straightening of Generative Flows | [arXiv:2604.04491](https://arxiv.org/abs/2604.04491) |
| Mean Flows for One-step Generative Modeling | [arXiv:2505.13447](https://arxiv.org/abs/2505.13447) |
| One Step Diffusion via Shortcut Models | [arXiv:2410.12557](https://arxiv.org/abs/2410.12557) |
| PeRFlow: Piecewise Rectified Flow as Universal Plug-and-Play Accelerator | [arXiv:2405.07510](https://arxiv.org/abs/2405.07510) |

### 4. 条件引导与规模化主干架构（4 篇）

| 论文 | 原文链接 |
| --- | --- |
| Classifier-Free Diffusion Guidance（CFG） | [arXiv:2207.12598](https://arxiv.org/abs/2207.12598) |
| High-Resolution Image Synthesis with Latent Diffusion Models（LDM） | [arXiv:2112.10752](https://arxiv.org/abs/2112.10752) |
| Scalable Diffusion Models with Transformers（DiT） | [arXiv:2212.09748](https://arxiv.org/abs/2212.09748) |
| FLUX（`FLUX_2506.15742v2`） | [arXiv:2506.15742](https://arxiv.org/abs/2506.15742) |

### 5. 特征涌现、临界窗口与可解释性（3 篇）

| 论文 | 原文链接 |
| --- | --- |
| Critical windows: non-asymptotic theory for feature emergence in diffusion models（ICML 2024） | [arXiv:2403.01633v1](https://arxiv.org/abs/2403.01633v1) |
| Emergence and Evolution of Interpretable Concepts in Diffusion Models | [arXiv:2504.15473v1](https://arxiv.org/abs/2504.15473v1) |
| Measuring Semantic Information Production in Generative Diffusion Models（ICLR DeLTa 2025） | [arXiv:2506.10433v1](https://arxiv.org/abs/2506.10433v1) |

## 三、逆问题求解待读/参考论文（10 篇）

详见 [逆问题求解总览](./Inverse-Problems/README.md)（含 DPS、RED-Diff、PSLD、MPGD、DAPS、PnP-Flow、FLOWER、Posterior-Transport-View、CLIMB-Flow、StrDiffusion）。

## 资料来源

论文标题按原文标注；作者、出版信息及许可说明以原始材料为准，归档不改变原作者权利。

上级入口：[论文总览](../README.md) · [Learning](../../README.md)。
