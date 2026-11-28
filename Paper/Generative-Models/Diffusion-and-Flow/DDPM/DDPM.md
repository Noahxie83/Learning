---
title: "Denoising Diffusion Probabilistic Models"
short_name: "DDPM"
year: 2020
venue: "NeurIPS 2020"
arxiv: "2006.11239"
category: "Generative-Models/Diffusion-and-Flow"
topics:
  - 生成模型
  - 扩散模型
  - 变分推断
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 待确认
repro_status: 未复现
tags:
  - 类型/论文精读
  - 论文/生成模型
  - 论文/扩散与流
---

# Denoising Diffusion Probabilistic Models

# First Time

## 1.Title & Authors
原题为 *Denoising Diffusion Probabilistic Models*，自然中文译法为《去噪扩散概率模型》。标题属于<font color="#ff0000">方法与框架命名型标题</font>，直接点明研究对象与核心思路：在 Sohl-Dickstein 等人（2015）提出的扩散概率模型（diffusion probabilistic models）框架上，以“去噪（denoising）”作为核心参数化与训练视角，将扩散概率模型与去噪分数匹配（denoising score matching）相连接。论文聚焦于高保真无条件图像合成任务，兼及对数似然评估、渐进有损压缩解释与隐空间插值，并未在标题中宣称覆盖多模态或条件生成，其适用边界落在连续像素空间（线性缩放到 $[-1, 1]$ 的图像数据）上的离散时间高斯马尔可夫扩散模型。
论文共三位作者，均隶属加州大学伯克利分校（UC Berkeley），原文未标注共同第一作者、同等贡献或随机排序脚注，按标准学术贡献惯例排列：
- <font color="#ff0000">Jonathan Ho</font>（`jonathanho@berkeley.edu`，UC Berkeley）：第一作者。从本文参考文献直接可核实，其此前作为第一作者发表了基于变分去量化改进流模型的代表作 Flow++（Ho et al., ICML 2019），长期深耕似然型深度生成模型与变分推断，本工作是其在生成模型理论与高质量图像合成上的关键突破。
- <font color="#ff0000">Ajay Jain</font>（`ajayj@berkeley.edu`，UC Berkeley）：第二作者，参与本文模型设计、实验与分析。
- <font color="#ff0000">Pieter Abbeel</font>（`pabbeel@cs.berkeley.edu`，UC Berkeley）：通讯与资深作者。从本文参考文献可核实，其共同指导了 PixelSNAIL（Chen et al., ICML 2018）与 Flow++（Ho et al., ICML 2019）等似然型生成模型工作，亦是机器人学习与深度生成模型领域学者。
文中致谢部分注明本研究受 ONR PECASE 与 NSF Graduate Research Fellowship（编号 DGE-1752814）资助，实验算力由 Google TensorFlow Research Cloud（TFRC）提供的 Cloud TPU 支持。

## 2.Abstract
摘要共 5 个句子，按“核心成果与模型定位 → 关键训练机制与理论联系 → CIFAR10 定量突破 → LSUN 高分辨率表现 → 开源实现”的逻辑顺序展开：
- <font color="#ff0000">第 1 句（背景与总成果）：</font> 作者指出，本文使用扩散概率模型（一类受非平衡热力学启发的隐变量模型）展示了高质量的图像合成结果。该句先交代模型家族归属：扩散概率模型并非对抗博弈模型（GAN）或严格可逆变换（Flow），而是通过多层隐变量逐步去噪生成数据的概率隐变量模型，核心定位是把此前仅停留在概念与小规模演示阶段的扩散模型推向高质量图像生成。
- <font color="#ff0000">第 2 句（核心方法与两大理论桥梁）：</font> 作者说明，最佳样本质量来自在一个<font color="#ff0000">加权变分下界</font>上训练，该目标的设计依据是本文建立的一项新联系——扩散概率模型与结合朗之万动力学（Langevin dynamics）的去噪分数匹配（denoising score matching）之间的等价关系；同时，该模型自然导出一套渐进有损解压方案，可被理解为自回归解码（autoregressive decoding）的广义形式。此句承接上句“为何能获得高质量样本”，点出两项理论贡献：一是“加权变分下界 + 噪声预测参数化”驱动生成质量飞跃，二是“率失真渐进解码 + 广义自回归视角”解释模型为何具备优异感知质量。
- <font color="#ff0000">第 3 句（标准基准定量结果）：</font> 在无条件 CIFAR10 数据集上，模型取得 Inception Score（IS，越高越好）为 9.46、FID（越低越好）为 3.17 的当时最优（state-of-the-art）结果。需注意原文正文（Section 4.1）进一步说明该 FID 3.17 按文献惯例相对训练集计算（相对测试集为 5.24），比较范围涵盖当时的无条件生成模型（在 Table 1 中甚至优于多数类别条件模型，但低于类别条件 StyleGAN2 + ADA 的 FID 2.67）。
- <font color="#ff0000">第 4 句（高分辨率扩展证据）：</font> 在 $256 \times 256$ 分辨率的 LSUN 数据集上，模型获得了与 ProgressiveGAN 相近的样本质量。该句用高维自然场景验证扩展性，但措辞克制为“相近（similar）”而非全面超越；对照附录 Table 3 可知，其在 LSUN Bedroom（FID 4.90/6.36 对比 8.34）与 LSUN Cat（19.75 对比 37.52）优于 ProgressiveGAN，但在 LSUN Church（7.89 对比 6.42）略逊，且三个子集均不及 StyleGAN / StyleGAN2。
- <font color="#ff0000">第 5 句（可复现性与工程开源）：</font> 作者公开了官方实现仓库（https://github.com/hojonathanho/diffusion），直接降低后续复现与消融门槛。

| 要素 | 核心内容与证据边界 |
|---|---|
| 问题 | 扩散概率模型定义直观、训练高效，但此前（如 Sohl-Dickstein et al., 2015）从未展现出可与 GAN 等主流模型竞争的高质量图像生成能力；如何设计前向方差调度、逆向高斯转移参数化与变分训练目标以兼顾稳定训练与高感知质量，是核心缺口。 |
| 方法 | 沿用 Sohl-Dickstein et al.（2015）的固定高斯前向扩散链与变分界框架，固定前向方差 $\beta_t$ 与逆向方差 $\sigma_t^2 \mathbf{I}$ 为常量；本文核心新设计是将逆向均值 $\boldsymbol{\mu}_\theta(\mathbf{x}_t, t)$ 参数化为预测前向加入的高斯噪声 $\boldsymbol{\epsilon}$ 的网络 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$，并移除原变分界中随时间剧烈变化的系数，得到加权变分界 $L_{\mathrm{simple}}(\theta)$，显式打通其与多噪声尺度去噪分数匹配及退火朗之万采样的等价关系；同时以最小随机编码为概念工具给出渐进有损压缩与广义自回归解码解释。 |
| 结果 | 在无条件 CIFAR10（$32 \times 32$）上取得 IS $9.46 \pm 0.11$ 与训练集 FID 3.17（测试集 FID 5.24），无损负对数似然上界 $\le 3.75$ bits/dim（测试集，训练集 3.72）；在 $256 \times 256$ LSUN Bedroom/Church/Cat 上分别取得 FID 4.90（大模型）/6.36、7.89 与 19.75，并在 CelebA-HQ $256 \times 256$ 上展示高保真合成与隐空间插值。 |
| 意义 | 作者实证证明纯基于变分推断的扩散概率模型无需对抗训练即可在无条件图像生成上媲美甚至局部超越顶级 GAN；理论层面把扩散模型、去噪分数匹配、朗之万采样、自回归解码与渐进压缩统一到同一框架内，开启了现代扩散生成模型（DDPM 范式）的实用化路径。 |

## 3.Conclusion
原文 Section 6（*Conclusion*）为独立结论节，篇幅凝练，由两句核心论断构成，随后紧接无编号的 *Broader Impact*（社会影响讨论）：
- <font color="#ff0000">已完成工作与理论统一（第 1 句）：</font> 作者总结本文两类成果：其一，用扩散模型展示了高质量图像样本（由 Section 4.1、Table 1、Fig. 1、Fig. 3–4 及 Appendix Table 3 的 CIFAR10/CelebA-HQ/LSUN 实验直接支持）；其二，揭示了扩散模型与四个方向的深层联系——用于训练马尔可夫链的变分推断、去噪分数匹配与退火朗之万动力学（并由此延伸至基于能量的模型 EBM）、自回归模型以及渐进有损压缩。核对摘要与结论可见，结论在摘要基础上<font color="#ff0000">新增了“并延伸至基于能量的模型（and energy-based models by extension）”这一外推定位</font>（正文 Section 5 亦仅通过分数匹配与 EBM 的已知联系简短提及，并未在本文实验中直接构造或评测 EBM）。同时需注意，“渐进有损压缩”在附录 *Extra information* 中被作者明确限定为<font color="#ff0000">概念验证（proof of concept）</font>，因为其依赖高维下不可行的最小随机编码（minimal random coding），并非可落地的实用压缩系统。
- <font color="#ff0000">归纳偏置判断与未来方向（第 2 句）：</font> 作者认为扩散模型对图像数据具备优异的归纳偏置（此为基于 CIFAR10 率失真曲线与高采样质量的实证归纳，尤其表现为比特预算集中在微观细节而宏观语义在极低码率下已形成），并展望将其推广至其他数据模态，以及作为组件嵌入其他类型的生成模型和机器学习系统（此属作者后续研究计划，本文未在音频、文本或下游表征任务上给出实验验证）。
- <font color="#ff0000">局限性披露核对：</font> 原文 Section 6 本身<font color="#ff0000">未单列方法局限性</font>。回查全篇可核实，本文实际限制散见于其他章节：无损对数似然（3.70–3.75 bits/dim）显著弱于主流自回归/稀疏 Transformer 模型（2.80 bits/dim，Section 1 与 Table 1）；采样需串行执行 $T = 1000$ 次网络前向传播，在 TPU v3-8 上生成 128 张 $256 \times 256$ 图像需 300 秒（Appendix B）；渐进压缩算法高维不可行（Appendix *Extra information*）；隐空间插值对眼镜等局部离散属性难以平滑过渡（Section 4.4）；且如 *Broader Impact* 所言，模型会放大训练集中的伪造滥用风险与互联网数据偏置（在 LSUN 样本中甚至复现了商业图库水印）。
- <font color="#ff0000">核心机制类比与边界：</font> 可以将 DDPM 的训练与采样类比为“千步精细修复工坊”：把一张清晰照片送入一条固定配方的褪色与加噪流水线，每一步只撒入极微量、尺度递增的高斯雪花，1000 步后照片彻底变成纯雪花噪声（对应固定前向扩散链 $q$ 与 $L_T \approx 0$）。修复师（神经网络 $\boldsymbol{\epsilon}_\theta$）并不直接盯着一片混沌去凭空画整张人脸，而是在任意指定损毁时刻 $t$ 被训练去识别“当前画面里混入了哪一份标准雪花 $\boldsymbol{\epsilon}$”；而且训练时刻意降低对轻微雪花（小 $t$）的考核权重、把精力集中在严重损毁（中大 $t$）的骨架恢复上（对应简化目标 $L_{\mathrm{simple}}(\theta)$）。真正创作时，修复师从一幅纯随机雪花出发，分 1000 步逐步扣除预测雪花并保留恰到好处的微扰，先勾勒出构图、姿态与光影等大结构，最后才雕琢皮肤纹理与发丝细节（对应渐进生成与率失真特性）。该类比的适用边界在于：真实 DDPM 的每一步逆向转移是概率分布采样而非确定性擦除（除最后一步 $t=1$ 外每步都会重新注入 $\sigma_t \mathbf{z}$），且所有 1000 个修复步骤共享同一套 U-Net 参数，仅通过时间步 $t$ 的正弦位置编码区分噪声尺度。

# Second Time

## 1.Introduction
Section 1（*Introduction*）承担确立研究版图、点明核心缺口与亮明三大贡献的功能，共四段，论证逐层收紧。
<font color="#ff0000">生成模型格局与研究切入点（第 1–2 段）：</font> 作者首先概括深度生成模型在图像与音频上的进展——对抗生成网络（GANs）、自回归模型（PixelRNN/PixelCNN/WaveNet）、流模型（NICE/RealNVP/Glow/WaveGlow）与变分自编码器（VAE/VQ-VAE-2）均已生成高质量样本，同时基于能量的模型（EBM）与分数匹配（score matching，如 Song & Ermon 2019）也在图像质量上逼近 GAN。随后引入本文主角——源自 Sohl-Dickstein 等人（2015）的扩散概率模型（简称为“diffusion model”）：它是一条用变分推断训练的参数化马尔可夫链，目标是在有限步数内从简单噪声分布生成匹配真实数据的样本；其转移核被训练去逆转一条固定的前向扩散马尔可夫链，后者在采样的反方向上逐步向数据加入噪声直至信号彻底淹没。作者随即交代高斯转移假设的理论前提：只要前向每步加入的高斯噪声量足够小，逆向采样链的真实转移核就具有与前向过程相同的条件高斯函数形式，从而只需用结构简洁的神经网络去参数化条件高斯转移。首页展示的视觉预览（[Fig1 精读](#fig1)）率先给出了 CelebA-HQ $256 \times 256$ 与无条件 CIFAR10 的生成样图，直观回应“扩散模型能否生成高保真图像”的悬念。
<font color="#ff0000">核心缺口与三大主线主张（第 3–4 段）：</font> 作者精准切中既有扩散模型的关键短板——尽管扩散模型定义直接、训练高效，但截至本文发表前，尚无实证表明它能够生成高质量样本。围绕这一缺口，作者在引言后两段抛出全文三项递进主张，并清晰区分实证结果与理论联系：
- <font color="#ff0000">主张一（高质量图像合成能力，实证支持见 Section 4）：</font> 扩散模型确实能够生成高质量图像，部分指标甚至优于其他类型生成模型的已发表结果（如 CIFAR10 无条件 FID 3.17）。
- <font color="#ff0000">主张二（与去噪分数匹配及退火朗之万动力学的等价关系，理论推导见 Section 3.2、消融验证见 Section 4.2）：</font> 存在一种特定的扩散模型参数化方式（预测噪声 $\boldsymbol{\epsilon}$），它在训练期等价于多噪声尺度下的去噪分数匹配（denoising score matching），在采样期对应退火朗之万动力学（annealed Langevin dynamics）；由于该参数化结合简化目标产出本文最佳样本质量，作者将其明确列为首要贡献之一。
- <font color="#ff0000">主张三（对数似然短板与渐进有损压缩/广义自回归解释，分析见 Section 4.3）：</font> 作者坦承模型在无损对数似然上不及其他似然型模型（但优于文献报告中用退火重要性采样 AIS 估计的 EBM 与分数匹配大值），并进一步指出原因在于绝大多数无损编码比特消耗在人眼不可察觉的图像微观细节上。据此，作者引入有损压缩视角，证明扩散采样本质上是一种渐进解码过程，可视为沿着无法通过像素坐标重排表达的“广义比特顺序”进行的自回归解码。
<font color="#ff0000">本节小结与衔接：</font> 引言完成了“为什么旧扩散模型被低估 → 本文凭何反转 → 为何高样本质量与中等似然并存”的逻辑闭环，自然过渡到 Section 2 对扩散模型数学定义与变分下界的系统铺陈。

## 2.Background
Section 2（*Background*）负责建立扩散概率模型的完整概率图模型与变分推断基础（主要承袭 Sohl-Dickstein et al., 2015，为 Section 3 的新参数化与简化目标奠基），对应有向图模型 [Fig2 精读](#fig2)。本节包含 1 组段内基本定义及 7 条编号公式（Eqs. (1)–(7)），以下按原序逐一精读并完成六步严谨推导。
<font color="#ff0000">1. 隐变量边际定义与先验（Section 2 段内无编号公式第 1 项，定义式）：</font>
- 定位与目的：Section 2 首段，确立扩散模型属于与数据同维的层级隐变量模型，并固定逆过程起点。
- 数学表达式：
$$
p_\theta(\mathbf{x}_0) := \int p_\theta(\mathbf{x}_{0:T})\,d\mathbf{x}_{1:T}, \qquad p(\mathbf{x}_T) = \mathcal{N}(\mathbf{x}_T; \mathbf{0}, \mathbf{I})
$$
- 直觉与变量定义：观测数据 $\mathbf{x}_0 \sim q(\mathbf{x}_0)$ 与 $T$ 层隐变量 $\mathbf{x}_1, \dots, \mathbf{x}_T$ 具有完全相同的维度 $D$，不像传统 VAE 将数据压缩至低维瓶颈；模型边际似然 $p_\theta(\mathbf{x}_0)$ 通过对全部隐变量路径 $\mathbf{x}_{1:T}$ 积分得到，而顶层先验 $p(\mathbf{x}_T)$ 固定为零均值、单位协方差的标准多元高斯分布（不含参数 $\theta$）。
- 推导性质与条件：此为模型族的定义式，要求联合密度 $p_\theta(\mathbf{x}_{0:T})$ 关于 $\mathbf{x}_{1:T}$ 可积。由于高维积分无法解析计算，该定义直接引出下文 Eq. (3) 的变分下界训练策略。
<font color="#ff0000">2. 逆过程定义（Section 2 Eq. (1)，定义式）：</font>
- 定位与目的：Section 2 Eq. (1)，定义从纯噪声 $\mathbf{x}_T$ 逐步生成数据 $\mathbf{x}_0$ 的参数化马尔可夫链（*reverse process*），对应 [Fig2 精读](#fig2) 中自左向右的实线箭头。
- 数学表达式：
$$
p_\theta(\mathbf{x}_{0:T}) := p(\mathbf{x}_T)\prod_{t=1}^T p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t), \qquad p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t) := \mathcal{N}(\mathbf{x}_{t-1}; \boldsymbol{\mu}_\theta(\mathbf{x}_t, t), \boldsymbol{\Sigma}_\theta(\mathbf{x}_t, t))
$$
- 直觉与变量定义：每一步单步转移 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 仅依赖当前状态 $\mathbf{x}_t$ 与时间步 $t$（一阶马尔可夫性），并设为以神经网络输出均值 $\boldsymbol{\mu}_\theta(\mathbf{x}_t, t) \in \mathbb{R}^D$ 和协方差矩阵 $\boldsymbol{\Sigma}_\theta(\mathbf{x}_t, t) \in \mathbb{R}^{D \times D}$ 刻画的条件高斯分布。
- 性质与适用边界：此为定义式；要求 $\boldsymbol{\Sigma}_\theta(\mathbf{x}_t, t)$ 对称正定。原文随后说明，采用条件高斯转移之所以不失表达力，前提是前向每步噪声方差 $\beta_t$ 足够小（Sohl-Dickstein et al., 2015 基于 Feller 扩散连续极限给出的性质）；若 $\beta_t$ 过大，真实逆向转移将呈多峰非高斯形态，单高斯近似会产生显著误差。另外需注意，Section 3.3 中末步 $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$ 在计算离散对数似然时会特化为基于该高斯的独立离散解码器 Eq. (13)。
<font color="#ff0000">3. 前向扩散过程定义（Section 2 Eq. (2)，定义式）：</font>
- 定位与目的：Section 2 Eq. (2)，定义扩散模型区别于其他层级 VAE 的关键组件——固定的前向过程（*forward process* 或 *diffusion process*）作为近似后验 $q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)$，对应 [Fig2 精读](#fig2) 中自右向左的虚线箭头。
- 数学表达式：
$$
q(\mathbf{x}_{1:T} \mid \mathbf{x}_0) := \prod_{t=1}^T q(\mathbf{x}_t \mid \mathbf{x}_{t-1}), \qquad q(\mathbf{x}_t \mid \mathbf{x}_{t-1}) := \mathcal{N}(\mathbf{x}_t; \sqrt{1 - \beta_t}\mathbf{x}_{t-1}, \beta_t \mathbf{I})
$$
- 直觉与变量定义：给定方差调度 $\beta_1, \dots, \beta_T \in (0, 1)$，每一步把上一时刻状态 $\mathbf{x}_{t-1}$ 乘以衰减系数 $\sqrt{1 - \beta_t}$，再叠加上方差为 $\beta_t \mathbf{I}$ 的各向同性高斯噪声。
- 性质与关键约束：注意系数 $\sqrt{1 - \beta_t}$ 与 $\beta_t$ 满足 $(\sqrt{1 - \beta_t})^2 + \beta_t = 1$：若 $\mathbf{x}_{t-1}$ 各坐标方差为 $1$，则 $\mathbf{x}_t$ 各坐标方差仍保持为 $1$（方差保持型调度，Appendix C 第 2 点特别指出这使神经网络输入尺度始终稳定，区别于 NCSN）。此定义隐含各向同性高斯与条件独立马尔可夫性：$q(\mathbf{x}_t \mid \mathbf{x}_{t-1}, \mathbf{x}_0) = q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$。
<font color="#ff0000">4. 负对数似然的变分上界（Section 2 Eq. (3)，推导式）：</font>
- 定位与目的：Section 2 Eq. (3)，建立可优化的变分目标 $L$，作为数据期望负对数似然 $\mathbb{E}[-\log p_\theta(\mathbf{x}_0)]$ 的上界。
- 数学表达式与六步推导：起点为边际似然定义 $p_\theta(\mathbf{x}_0) = \int p_\theta(\mathbf{x}_{0:T})\,d\mathbf{x}_{1:T}$、前向分布 $q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)$ 的归一性以及凸函数 $-\log(\cdot)$ 的 Jensen 不等式（或等价地，从 KL 散度非负性 $\mathbb{E}_{q(\mathbf{x}_0)}[D_{\mathrm{KL}}(q(\mathbf{x}_{1:T} \mid \mathbf{x}_0) \,\|\, p_\theta(\mathbf{x}_{1:T} \mid \mathbf{x}_0))] \ge 0$ 出发）：
$$
\mathbb{E}[-\log p_\theta(\mathbf{x}_0)] = \mathbb{E}_{q(\mathbf{x}_0)}\!\left[-\log \int q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)\frac{p_\theta(\mathbf{x}_{0:T})}{q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)}\,d\mathbf{x}_{1:T}\right] \le \mathbb{E}_q\!\left[-\log \frac{p_\theta(\mathbf{x}_{0:T})}{q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)}\right]
$$
将 Eq. (1) 的 $p_\theta(\mathbf{x}_{0:T}) = p(\mathbf{x}_T)\prod_{t=1}^T p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 与 Eq. (2) 的 $q(\mathbf{x}_{1:T} \mid \mathbf{x}_0) = \prod_{t=1}^T q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$ 代入对数商并把乘积拆为求和（$\sum_{t \ge 1}$ 指对 $t = 1, \dots, T$ 求和），即得原文 Eq. (3)：
$$
\mathbb{E}[-\log p_\theta(\mathbf{x}_0)] \le \mathbb{E}_q\!\left[-\log \frac{p_\theta(\mathbf{x}_{0:T})}{q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)}\right] = \mathbb{E}_q\!\left[-\log p(\mathbf{x}_T) - \sum_{t \ge 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_t \mid \mathbf{x}_{t-1})}\right] =: L
$$
- 维度、条件与用途：式中 $\mathbb{E}_q$ 表示对完整前向联合分布 $q(\mathbf{x}_{0:T}) = q(\mathbf{x}_0)q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)$ 求期望；不等式成立要求 $q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)$ 关于 $p_\theta(\mathbf{x}_{1:T} \mid \mathbf{x}_0)$ 绝对连续，当且仅当近似后验与真实后验 $p_\theta(\mathbf{x}_{1:T} \mid \mathbf{x}_0)$ 几乎处处相等时取等号。直接按 Eq. (3) 采样单条轨迹估梯度会产生较高蒙特卡洛方差，因此作者接着推导 Eq. (4)–(7) 以实现任意时刻采样与闭式 KL 降方差。
<font color="#ff0000">5. 任意时间步前向边际闭式分布（Section 2 Eq. (4)，推导式）：</font>
- 定位与目的：Section 2 Eq. (4)，证明高斯前向链无需逐步仿真即可一步直接采样任意时刻 $t$ 的 $\mathbf{x}_t$，从而支持随机选取时间步做高效随机梯度下降（SGD）。
- 数学表达式与六步推导：原文定义 $\alpha_t := 1 - \beta_t$ 与 $\bar{\alpha}_t := \prod_{s=1}^t \alpha_s$，结论为：
$$
q(\mathbf{x}_t \mid \mathbf{x}_0) = \mathcal{N}(\mathbf{x}_t; \sqrt{\bar{\alpha}_t}\mathbf{x}_0, (1 - \bar{\alpha}_t)\mathbf{I})
$$
我们仅使用原文符号，通过关于时间步 $t$ 的数学归纳法严谨补推（依据 Eq. (2) 的马尔可夫性与线性高斯变换闭合性）：
- 归纳基础（$t = 1$）：由定义 $\bar{\alpha}_1 = \alpha_1 = 1 - \beta_1$，故 $\beta_1 = 1 - \bar{\alpha}_1$，直接代入 Eq. (2) 得 $q(\mathbf{x}_1 \mid \mathbf{x}_0) = \mathcal{N}(\mathbf{x}_1; \sqrt{\alpha_1}\mathbf{x}_0, (1 - \alpha_1)\mathbf{I}) = \mathcal{N}(\mathbf{x}_1; \sqrt{\bar{\alpha}_1}\mathbf{x}_0, (1 - \bar{\alpha}_1)\mathbf{I})$，成立。
- 归纳步骤（假设 $t - 1$ 成立，证 $t$）：由前向过程马尔可夫性 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1}, \mathbf{x}_0) = q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$，边际分布满足积分 $q(\mathbf{x}_t \mid \mathbf{x}_0) = \int q(\mathbf{x}_t \mid \mathbf{x}_{t-1}) q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)\,d\mathbf{x}_{t-1}$。在给定 $\mathbf{x}_0$ 下，由归纳假设 $\mathbf{x}_{t-1} \mid \mathbf{x}_0 \sim \mathcal{N}(\sqrt{\bar{\alpha}_{t-1}}\mathbf{x}_0, (1 - \bar{\alpha}_{t-1})\mathbf{I})$，而 Eq. (2) 给出 $\mathbf{x}_t \mid \mathbf{x}_{t-1} \sim \mathcal{N}(\sqrt{\alpha_t}\mathbf{x}_{t-1}, (1 - \alpha_t)\mathbf{I})$，这是作用于高斯随机变量的线性加独立高斯噪声通道，其边际仍为高斯分布，均值与协方差分别由全期望公式与全方差公式解析得出：
$$
\mathbb{E}_{q(\mathbf{x}_t \mid \mathbf{x}_0)}[\mathbf{x}_t] = \sqrt{\alpha_t}\,\mathbb{E}_{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}[\mathbf{x}_{t-1}] = \sqrt{\alpha_t}\sqrt{\bar{\alpha}_{t-1}}\mathbf{x}_0 = \sqrt{\bar{\alpha}_t}\mathbf{x}_0
$$
$$
\mathrm{Cov}_{q(\mathbf{x}_t \mid \mathbf{x}_0)}(\mathbf{x}_t) = (\sqrt{\alpha_t})^2 (1 - \bar{\alpha}_{t-1})\mathbf{I} + (1 - \alpha_t)\mathbf{I} = (\alpha_t - \alpha_t \bar{\alpha}_{t-1} + 1 - \alpha_t)\mathbf{I} = (1 - \bar{\alpha}_t)\mathbf{I}
$$
由此归纳得证。等价重参数化形式 $\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) = \sqrt{\bar{\alpha}_t}\mathbf{x}_0 + \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}$（$\boldsymbol{\epsilon} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$）正是 Section 3.2 与 Algorithm 1 实现单步构造加噪样本的直接依据。
- 边界与假设核验：要求 $\beta_s \in (0, 1)$ 对全部 $s = 1, \dots, T$ 成立，从而 $\alpha_s \in (0, 1)$ 且 $1 - \bar{\alpha}_t \in (0, 1)$，保证方差严格为正；当 $t \to T$ 且 $\bar{\alpha}_T \to 0$ 时，$q(\mathbf{x}_T \mid \mathbf{x}_0) \to \mathcal{N}(\mathbf{0}, \mathbf{I}) = p(\mathbf{x}_T)$。
<font color="#ff0000">6. 降方差 KL 分解变分界（Section 2 Eq. (5)，推导式）：</font>
- 定位与目的：Section 2 Eq. (5)，将 Eq. (3) 改写为可解析计算高斯 KL 散度的三部分之和，实现 Rao-Blackwell 降方差，并奠定 Section 3 按项拆解建模的框架。
- 数学表达式：
$$
L = \mathbb{E}_q\!\left[\underbrace{D_{\mathrm{KL}}\!\left(q(\mathbf{x}_T \mid \mathbf{x}_0) \,\|\, p(\mathbf{x}_T)\right)}_{L_T} + \sum_{t > 1} \underbrace{D_{\mathrm{KL}}\!\left(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) \,\|\, p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)\right)}_{L_{t-1}} \underbrace{- \log p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)}_{L_0}\right]
$$
- 推导链与依据：起点为 Eq. (3)。先把求和中 $t = 1$ 一项单独拆出，再对 $t > 1$ 的每一项利用前向马尔可夫性 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1}) = q(\mathbf{x}_t \mid \mathbf{x}_{t-1}, \mathbf{x}_0)$ 与贝叶斯法则改写为 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1}) = q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)\frac{q(\mathbf{x}_t \mid \mathbf{x}_0)}{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}$；对数拆分后，相邻项中的 $\log q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)$ 与 $-\log q(\mathbf{x}_t \mid \mathbf{x}_0)$ 发生望远镜裂项相消，仅余顶端的 $\log q(\mathbf{x}_T \mid \mathbf{x}_0)$ 与底端的 $-\log q(\mathbf{x}_1 \mid \mathbf{x}_0)$，后者恰好与拆出的 $t = 1$ 项分母 $q(\mathbf{x}_1 \mid \mathbf{x}_0)$ 抵消，最终由期望线性性与 KL 散度定义得到 Eq. (5)（精确等式，完整 6 行展开见 Appendix A Eqs. (17)–(22)，后文第 9 节逐行核对）。
- 用途与语义归属：$L_T$ 衡量前向终点与标准高斯先验的匹配度；$L_{t-1}$（$t = 2, \dots, T$）逐时间步监督逆向高斯转移逼近真实前向后验；$L_0$ 为末步像素重建负对数似然。因为 $q(\mathbf{x}_T \mid \mathbf{x}_0)$、$q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)$ 与 $p(\mathbf{x}_T)$、$p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 皆为高斯分布，KL 项可以闭式解析计算，彻底消除对 $\mathbf{x}_{t-1}$ 采样的蒙特卡洛方差（即原文所称 Rao-Blackwellized 计算）。
<font color="#ff0000">7. 条件于</font> $\mathbf{x}_0$ <font color="#ff0000">的前向真实后验分布及闭式均值与方差（Section 2 Eqs. (6)–(7)，推导式）：</font>
- 定位与目的：Section 2 Eqs. (6)–(7)，给出 Eq. (5) 中 $L_{t-1}$ 监督目标 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)$ 的精确高斯闭式表达，直接支撑 Section 3.2 的均值参数化分析。
- 数学表达式：
$$
q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) = \mathcal{N}\!\left(\mathbf{x}_{t-1}; \tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0), \tilde{\beta}_t \mathbf{I}\right)
$$
$$
\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0) := \frac{\sqrt{\bar{\alpha}_{t-1}}\beta_t}{1 - \bar{\alpha}_t}\mathbf{x}_0 + \frac{\sqrt{\alpha_t}(1 - \bar{\alpha}_{t-1})}{1 - \bar{\alpha}_t}\mathbf{x}_t, \qquad \tilde{\beta}_t := \frac{1 - \bar{\alpha}_{t-1}}{1 - \bar{\alpha}_t}\beta_t
$$
- 六步严谨补推（原文略去中间代数步骤，以下由 Eq. (2)、Eq. (4) 与贝叶斯法则精确补推，不引入任何新符号）：对 $t > 1$，由贝叶斯法则及前向马尔可夫性 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1}, \mathbf{x}_0) = q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$，有
$$
q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) = q(\mathbf{x}_t \mid \mathbf{x}_{t-1})\frac{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}{q(\mathbf{x}_t \mid \mathbf{x}_0)}
$$
因分母 $q(\mathbf{x}_t \mid \mathbf{x}_0)$ 不含 $\mathbf{x}_{t-1}$，只需追踪分子两个高斯密度指数中关于 $\mathbf{x}_{t-1}$ 的二次项与一次项。将 Eq. (2) 的 $\mathcal{N}(\mathbf{x}_t; \sqrt{\alpha_t}\mathbf{x}_{t-1}, \beta_t \mathbf{I})$ 与 Eq. (4) 在 $t - 1$ 处的 $\mathcal{N}(\mathbf{x}_{t-1}; \sqrt{\bar{\alpha}_{t-1}}\mathbf{x}_0, (1 - \bar{\alpha}_{t-1})\mathbf{I})$ 代入，得对数密度关于 $\mathbf{x}_{t-1}$ 的依赖项为：
$$
\log q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) = -\frac{1}{2}\!\left[\frac{\|\mathbf{x}_t - \sqrt{\alpha_t}\mathbf{x}_{t-1}\|^2}{\beta_t} + \frac{\|\mathbf{x}_{t-1} - \sqrt{\bar{\alpha}_{t-1}}\mathbf{x}_0\|^2}{1 - \bar{\alpha}_{t-1}}\right] + \text{与 }\mathbf{x}_{t-1}\text{ 无关项}
$$
展开平方项并按 $\mathbf{x}_{t-1}$ 合并同类项：
- 关于 $-\frac{1}{2}\|\mathbf{x}_{t-1}\|^2$ 的系数（即各向同性高斯后验的精度，方差之倒数）利用 $\beta_t = 1 - \alpha_t$ 与 $\alpha_t \bar{\alpha}_{t-1} = \bar{\alpha}_t$ 化简为：
$$
\frac{\alpha_t}{\beta_t} + \frac{1}{1 - \bar{\alpha}_{t-1}} = \frac{\alpha_t(1 - \bar{\alpha}_{t-1}) + \beta_t}{\beta_t(1 - \bar{\alpha}_{t-1})} = \frac{\alpha_t - \bar{\alpha}_t + 1 - \alpha_t}{\beta_t(1 - \bar{\alpha}_{t-1})} = \frac{1 - \bar{\alpha}_t}{(1 - \bar{\alpha}_{t-1})\beta_t} = \frac{1}{\tilde{\beta}_t}
$$
由此直接证得后验方差 $\tilde{\beta}_t = \frac{1 - \bar{\alpha}_{t-1}}{1 - \bar{\alpha}_t}\beta_t$，且协方差矩阵严格各向同性 $\tilde{\beta}_t \mathbf{I}$。
- 关于 $\mathbf{x}_{t-1}^\top$ 的线性项系数为 $\frac{\sqrt{\alpha_t}}{\beta_t}\mathbf{x}_t + \frac{\sqrt{\bar{\alpha}_{t-1}}}{1 - \bar{\alpha}_{t-1}}\mathbf{x}_0$；配方完成后，均值等于方差 $\tilde{\beta}_t$ 乘以该线性系数向量：
$$
\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0) = \frac{1 - \bar{\alpha}_{t-1}}{1 - \bar{\alpha}_t}\beta_t\!\left(\frac{\sqrt{\alpha_t}}{\beta_t}\mathbf{x}_t + \frac{\sqrt{\bar{\alpha}_{t-1}}}{1 - \bar{\alpha}_{t-1}}\mathbf{x}_0\right) = \frac{\sqrt{\alpha_t}(1 - \bar{\alpha}_{t-1})}{1 - \bar{\alpha}_t}\mathbf{x}_t + \frac{\sqrt{\bar{\alpha}_{t-1}}\beta_t}{1 - \bar{\alpha}_t}\mathbf{x}_0
$$
精确还原 Eqs. (6)–(7)。
- 边界条件与物理意义：上述推导严格适用于 $t > 1$（确保 $1 - \bar{\alpha}_{t-1} > 0$，分母不为零）；若形式上令 $t = 1$ 且约定 $\bar{\alpha}_0 = 1$，则 $\tilde{\beta}_1 = 0$、$\tilde{\boldsymbol{\mu}}_1 = \mathbf{x}_0$，后验退化为集中在 $\mathbf{x}_0$ 的点质量，这正是 Eq. (5) 将 $t = 1$ 单独写为负对数似然 $L_0 = -\log p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$ 而非 KL 散度的数学根源。直觉上，$\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0)$ 是干净图像 $\mathbf{x}_0$ 与当前噪声状态 $\mathbf{x}_t$ 的加权组合，后验方差 $\tilde{\beta}_t$ 始终严格小于前向方差 $\beta_t$（因 $1 - \bar{\alpha}_{t-1} < 1 - \bar{\alpha}_t$），仅与时间步 $t$ 有关而与具体数据无关。
<font color="#ff0000">本节小结与衔接：</font> Section 2 把扩散模型的优化问题化归为 Eq. (5) 中三项闭式可算的子目标（$L_T$、$L_{t-1}$、$L_0$）；但正如 Section 3 开篇指出，前向调度 $\beta_t$、逆向协方差 $\boldsymbol{\Sigma}_\theta$、逆向均值 $\boldsymbol{\mu}_\theta$ 的具体参数化以及目标函数权重仍留有巨大设计自由度，这正是 Section 3 重点突破之处。

## <font color="#ff0000">3.Diffusion Models and Denoising Autoencoders</font>
Section 3（*Diffusion models and denoising autoencoders*）是全篇的方法与理论核心，直接对应 Eq. (5) 的三项分解（$L_T$、$L_{1:T-1}$、$L_0$）与最终训练目标，建立扩散模型与去噪分数匹配、退火朗之万动力学之间的显式桥梁，并推出简化无权训练目标 $L_{\mathrm{simple}}(\theta)$。作者在节首坦诚交代方法论依据：扩散模型虽看似结构受限，但在前向方差 $\beta_t$、网络架构、逆向高斯转移参数化与目标加权上均存在大量自由度，本文的最终设计由两条主线共同支撑——理论简洁性（Section 3.2 与 3.4）与实证消融结果（Section 4）。
下面按原文 3.1–3.4 小节顺序逐项完成全部 9 条独立数学关系（含段内式与 Eqs. (8)–(14)）的六步严谨推导：
<font color="#ff0000">3.1 Forward process and</font> $L_T$<font color="#ff0000">（前向过程与先验匹配项）：</font>
本小节处理 Eq. (5) 首项 $L_T = D_{\mathrm{KL}}(q(\mathbf{x}_T \mid \mathbf{x}_0) \parallel p(\mathbf{x}_T))$。尽管 Section 2 指出前向方差 $\beta_t$ 理论上可通过重参数化学习，作者明确放弃学习 $\beta_t$，改为预先固定为常量超参数（Section 4 取线性调度 $\beta_1 = 10^{-4}$ 至 $\beta_T = 0.02$）。由此带来直接结果：近似后验 $q$ 不含任何可学习参数，$L_T$ 相对于模型参数 $\theta$ 恒为常数，因此在训练期完全忽略、不产生梯度。但固定常量并不意味着 $L_T$ 无关紧要——Section 4 与 Appendix C 指出，调度设计仍必须满足 $L_T \approx 0$（实验中约 $10^{-5}$ bits/dim），以确保前向终点 $q(\mathbf{x}_T \mid \mathbf{x}_0)$ 与推理起点先验 $p(\mathbf{x}_T) = \mathcal{N}(\mathbf{0}, \mathbf{I})$ 几乎重合，避免采样起步时的分布偏移。
<font color="#ff0000">3.2 Reverse process and</font> $L_{1:T-1}$<font color="#ff0000">（逆过程参数化与去噪分数匹配桥梁）：</font>
本小节针对 $1 < t \le T$ 的全部中间逆向高斯转移 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t) = \mathcal{N}(\mathbf{x}_{t-1}; \boldsymbol{\mu}_\theta(\mathbf{x}_t, t), \boldsymbol{\Sigma}_\theta(\mathbf{x}_t, t))$，依次确定协方差设计与均值参数化，包含 6 条核心数学关系：
<font color="#ff0000">1. 固定各向同性逆向协方差设定（Section 3.2 段内无编号公式第 1 项，定义式）：</font>
- 定位与目的：Section 3.2 第 1 段，避免学习协方差带来的训练不稳定与质量退化（后续在 [Table2 精读](#table2) 中获得消融验证）。
- 数学表达式：
$$
\boldsymbol{\Sigma}_\theta(\mathbf{x}_t, t) = \sigma_t^2 \mathbf{I}, \qquad \sigma_t^2 = \beta_t \quad \text{或} \quad \sigma_t^2 = \tilde{\beta}_t = \frac{1 - \bar{\alpha}_{t-1}}{1 - \bar{\alpha}_t}\beta_t
$$
- 直觉与边界极值严谨核对（补推依据 Eq. (2)、Eq. (6)–(7) 与贝叶斯法则，不引入任何新符号）：作者指出两档固定常量实验效果相近，分别对应两类极端数据分布下的精确最优逆向方差，也是逐坐标单位方差数据下逆过程熵的上界与下界（Sohl-Dickstein et al., 2015）：
  - 当 $\mathbf{x}_0 \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 时，由 Eq. (2) 的方差保持性归纳可得每一时刻边际分布均满足 $q(\mathbf{x}_{t-1}) = \mathcal{N}(\mathbf{0}, \mathbf{I})$ 与 $q(\mathbf{x}_t) = \mathcal{N}(\mathbf{0}, \mathbf{I})$；代入贝叶斯法则 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t) = q(\mathbf{x}_t \mid \mathbf{x}_{t-1})\frac{q(\mathbf{x}_{t-1})}{q(\mathbf{x}_t)}$，追踪对数密度关于 $-\frac{1}{2}\|\mathbf{x}_{t-1}\|^2$ 的精度系数得 $\frac{1 - \beta_t}{\beta_t} + 1 = \frac{1}{\beta_t}$，故真实逆向条件分布精确为 $\mathcal{N}(\mathbf{x}_{t-1}; \sqrt{1 - \beta_t}\mathbf{x}_t, \beta_t \mathbf{I})$，方差严格等于 $\beta_t \mathbf{I}$。
  - 当 $\mathbf{x}_0$ 确定性坍缩为单一点时，边际逆向后验 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 退化为条件于该单点的后验 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)$，由 Eqs. (6)–(7) 其精确方差严格等于 $\tilde{\beta}_t \mathbf{I}$。
- 适用边界：对于 $t = 1$，$\tilde{\beta}_1 = 0$（约定 $\bar{\alpha}_0 = 1$）会导致退化高斯，因此实际解码与采样对 $t = 1$ 需单独处理（见 Section 3.3 与 [Algorithm2 精读](#algorithm2)）；此外，原文仅定性报告两者“had similar results”，未给出 $\sigma_t^2 = \beta_t$ 与 $\sigma_t^2 = \tilde{\beta}_t$ 的对照数值表。
<font color="#ff0000">2. 固定方差下中间步 KL 项的加权均方误差化简（Section 3.2 Eq. (8)，推导式）：</font>
- 定位与目的：Section 3.2 第 2 段 Eq. (8)（原文前句写作 `analysis of L_t`，实为对 $L_{t-1}$ 的下标笔误），将 Eq. (5) 中的高斯 KL 散度 $L_{t-1}$ 转化为关于逆向均值 $\boldsymbol{\mu}_\theta(\mathbf{x}_t, t)$ 的二次误差目标。
- 数学表达式与六步推导：起点为 Eq. (5) 定义 $L_{t-1} = \mathbb{E}_q[D_{\mathrm{KL}}(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) \parallel p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t))]$、Eq. (6) 的 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) = \mathcal{N}(\mathbf{x}_{t-1}; \tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0), \tilde{\beta}_t \mathbf{I})$ 以及本节固定方差设定 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t) = \mathcal{N}(\mathbf{x}_{t-1}; \boldsymbol{\mu}_\theta(\mathbf{x}_t, t), \sigma_t^2 \mathbf{I})$。应用 $D$ 维各向同性高斯分布间的精确 KL 散度公式（协方差分别为 $\tilde{\beta}_t \mathbf{I}$ 与 $\sigma_t^2 \mathbf{I}$，两者行列式比的对数为 $D \log\frac{\sigma_t^2}{\tilde{\beta}_t}$，迹项为 $D \frac{\tilde{\beta}_t}{\sigma_t^2}$）：
$$
D_{\mathrm{KL}}\!\left(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) \,\|\, p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)\right) = \frac{1}{2}\!\left[D\log\frac{\sigma_t^2}{\tilde{\beta}_t} - D + D\frac{\tilde{\beta}_t}{\sigma_t^2} + \frac{1}{\sigma_t^2}\|\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0) - \boldsymbol{\mu}_\theta(\mathbf{x}_t, t)\|^2\right]
$$
由于 $D$、$\sigma_t^2$ 与 $\tilde{\beta}_t$ 均与网络参数 $\theta$ 及随机变量 $(\mathbf{x}_0, \mathbf{x}_t)$ 无关，记前三项之和为与 $\theta$ 无关的常数 $C = \frac{D}{2}\!\left(\log\frac{\sigma_t^2}{\tilde{\beta}_t} + \frac{\tilde{\beta}_t}{\sigma_t^2} - 1\right)$，取前向期望 $\mathbb{E}_q$ 即精确得 Eq. (8)：
$$
L_{t-1} = \mathbb{E}_q\!\left[\frac{1}{2\sigma_t^2}\|\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0) - \boldsymbol{\mu}_\theta(\mathbf{x}_t, t)\|^2\right] + C
$$
- 维度、条件与用途：要求 $1 < t \le T$ 且 $\sigma_t^2 > 0$、$\tilde{\beta}_t > 0$（确保对数与倒数良定义）。Eq. (8) 直接表明最朴素的参数化就是让网络 $\boldsymbol{\mu}_\theta$ 直接回归前向后验均值 $\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0)$，但这并非最优设计——下文通过重参数化揭示出更简洁的噪声预测形式。
<font color="#ff0000">3. 重参数化改写与后验均值展开（Section 3.2 Eqs. (9)–(10)，推导式）：</font>
- 定位与目的：Section 3.2 Eqs. (9)–(10)，将 Eq. (8) 中依赖不可观测干净数据 $\mathbf{x}_0$ 的回归目标 $\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0)$ 改写为已知输入 $\mathbf{x}_t$ 与标准高斯噪声 $\boldsymbol{\epsilon}$ 的显式线性组合。
- 数学表达式与六步推导：起点为 Eq. (4) 的高斯重参数化 $\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) = \sqrt{\bar{\alpha}_t}\mathbf{x}_0 + \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}$（其中 $\boldsymbol{\epsilon} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 独立于 $\mathbf{x}_0$）。因 $\bar{\alpha}_t > 0$，可逆解出 $\mathbf{x}_0 = \frac{1}{\sqrt{\bar{\alpha}_t}}\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) - \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}\right)$，代入 Eq. (8) 并将期望 $\mathbb{E}_q$ 改为对 $(\mathbf{x}_0, \boldsymbol{\epsilon})$ 求期望，得 Eq. (9)：
$$
L_{t-1} - C = \mathbb{E}_{\mathbf{x}_0, \boldsymbol{\epsilon}}\!\left[\frac{1}{2\sigma_t^2}\left\|\tilde{\boldsymbol{\mu}}_t\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}), \frac{1}{\sqrt{\bar{\alpha}_t}}\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) - \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}\right)\right) - \boldsymbol{\mu}_\theta(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}), t)\right\|^2\right]
$$
接下来将 Eq. (7) 的闭式定义 $\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \mathbf{x}_0) = \frac{\sqrt{\bar{\alpha}_{t-1}}\beta_t}{1 - \bar{\alpha}_t}\mathbf{x}_0 + \frac{\sqrt{\alpha_t}(1 - \bar{\alpha}_{t-1})}{1 - \bar{\alpha}_t}\mathbf{x}_t$ 显式代入（为清晰展示代数化简，以下直接写出 $\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon})$ 并利用恒等式 $\bar{\alpha}_t = \alpha_t \bar{\alpha}_{t-1}$ 与 $\beta_t = 1 - \alpha_t$）：
$$
\frac{\sqrt{\bar{\alpha}_{t-1}}\beta_t}{1 - \bar{\alpha}_t}\cdot\frac{1}{\sqrt{\bar{\alpha}_t}}\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) - \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}\right) + \frac{\sqrt{\alpha_t}(1 - \bar{\alpha}_{t-1})}{1 - \bar{\alpha}_t}\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon})
$$
先利用 $\frac{\sqrt{\bar{\alpha}_{t-1}}}{\sqrt{\bar{\alpha}_t}} = \frac{1}{\sqrt{\alpha_t}}$ 合并 $\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon})$ 的系数：
$$
\frac{\beta_t}{\sqrt{\alpha_t}(1 - \bar{\alpha}_t)} + \frac{\sqrt{\alpha_t}(1 - \bar{\alpha}_{t-1})}{1 - \bar{\alpha}_t} = \frac{\beta_t + \alpha_t(1 - \bar{\alpha}_{t-1})}{\sqrt{\alpha_t}(1 - \bar{\alpha}_t)} = \frac{(1 - \alpha_t) + \alpha_t - \bar{\alpha}_t}{\sqrt{\alpha_t}(1 - \bar{\alpha}_t)} = \frac{1 - \bar{\alpha}_t}{\sqrt{\alpha_t}(1 - \bar{\alpha}_t)} = \frac{1}{\sqrt{\alpha_t}}
$$
再化简 $\boldsymbol{\epsilon}$ 的系数：$-\frac{\beta_t \sqrt{1 - \bar{\alpha}_t}}{\sqrt{\alpha_t}(1 - \bar{\alpha}_t)} = -\frac{1}{\sqrt{\alpha_t}}\frac{\beta_t}{\sqrt{1 - \bar{\alpha}_t}}$。两项合并代回 Eq. (9) 即精确得到 Eq. (10)：
$$
L_{t-1} - C = \mathbb{E}_{\mathbf{x}_0, \boldsymbol{\epsilon}}\!\left[\frac{1}{2\sigma_t^2}\left\|\frac{1}{\sqrt{\alpha_t}}\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) - \frac{\beta_t}{\sqrt{1 - \bar{\alpha}_t}}\boldsymbol{\epsilon}\right) - \boldsymbol{\mu}_\theta(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}), t)\right\|^2\right]
$$
- 边界与关键洞见：精确恒等式，要求 $\alpha_t \in (0, 1)$ 与 $\bar{\alpha}_t \in (0, 1)$。Eq. (10) 一举暴露出均值预测的结构冗余：由于 $\mathbf{x}_t$ 本身作为已知输入提供给网络，真正未知且需要网络从 $\mathbf{x}_t$ 推断的唯一随机量是加入的高斯噪声 $\boldsymbol{\epsilon}$。
<font color="#ff0000">4.</font> $\boldsymbol{\epsilon}$<font color="#ff0000">-预测均值参数化（Section 3.2 Eq. (11)，定义式）：</font>
- 定位与目的：Section 3.2 Eq. (11)，利用已知输入 $\mathbf{x}_t$，把逆向均值网络 $\boldsymbol{\mu}_\theta(\mathbf{x}_t, t)$ 重参数化为噪声预测网络 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$ 的显式解析函数，此为本文核心方法设计。
- 数学表达式：
$$
\boldsymbol{\mu}_\theta(\mathbf{x}_t, t) = \tilde{\boldsymbol{\mu}}_t\!\left(\mathbf{x}_t, \frac{1}{\sqrt{\bar{\alpha}_t}}\!\left(\mathbf{x}_t - \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t)\right)\right) = \frac{1}{\sqrt{\alpha_t}}\!\left(\mathbf{x}_t - \frac{\beta_t}{\sqrt{1 - \bar{\alpha}_t}}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)\right)
$$
- 符号核对与性质说明：核对本地 PDF 可见，原文在 Eq. (11) 中间式将 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$ 简写为 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t)$（省略第二参数 $t$），右式恢复完整写法 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$，两者指同一时间条件化网络。从结构上看，Eq. (11) 中间式等价于先由 $\boldsymbol{\epsilon}_\theta$ 构造出一步干净图像估计 $\frac{1}{\sqrt{\bar{\alpha}_t}}(\mathbf{x}_t - \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t))$（即后文 Eq. (15) 的 $\hat{\mathbf{x}}_0$），再代入后验均值公式 $\tilde{\boldsymbol{\mu}}_t(\mathbf{x}_t, \cdot)$，经与 Eq. (10) 完全相同的代数化简即得右式。原文亦在段末总结了均值网络的三种可选参数化：直接预测 $\tilde{\boldsymbol{\mu}}_t$、本文提出的预测 $\boldsymbol{\epsilon}$、以及直接预测 $\mathbf{x}_0$（作者注明早期实验发现直接预测 $\mathbf{x}_0$ 样本质量更差，但未在 Table 2 报告具体数值）。
<font color="#ff0000">5. 单步逆向采样更新式与朗之万动力学联系（Section 3.2 段内无编号公式第 2 项，定义式）：</font>
- 定位与目的：Section 3.2 Eq. (11) 下方段内式，直接给出推理时从 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 重参数化采样的可执行更新步（完整流程见 [Algorithm2 精读](#algorithm2)），并点明其与退火朗之万动力学的形式对应。
- 数学表达式：
$$
\mathbf{x}_{t-1} = \frac{1}{\sqrt{\alpha_t}}\!\left(\mathbf{x}_t - \frac{\beta_t}{\sqrt{1 - \bar{\alpha}_t}}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)\right) + \sigma_t \mathbf{z}, \qquad \mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})
$$
- 机理与朗之万类比依据：对 Eq. (4) 的高斯条件密度取对数梯度可得 $\nabla_{\mathbf{x}_t}\log q(\mathbf{x}_t \mid \mathbf{x}_0) = -\frac{\mathbf{x}_t - \sqrt{\bar{\alpha}_t}\mathbf{x}_0}{1 - \bar{\alpha}_t} = -\frac{\boldsymbol{\epsilon}}{\sqrt{1 - \bar{\alpha}_t}}$；因此当 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$ 逼近条件期望 $\mathbb{E}[\boldsymbol{\epsilon} \mid \mathbf{x}_t]$ 时，$-\frac{\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)}{\sqrt{1 - \bar{\alpha}_t}}$ 扮演了噪声扰动数据密度梯度（分数函数 $\nabla_{\mathbf{x}_t}\log q(\mathbf{x}_t)$）的角色。于是更新式括号内相当于沿学习到的数据密度梯度方向做一步步长为 $\beta_t$ 的梯度上升，再乘 $\frac{1}{\sqrt{\alpha_t}}$ 做尺度校正并注入高斯随机项 $\sigma_t \mathbf{z}$，整体结构与退火朗之万动力学高度一致；不同之处在于每步缩放因子与噪声系数均由前向方差 $\beta_t$ 严格导出而非事后手工设定（Appendix C 第 4 点）。
<font color="#ff0000">6.</font> $\boldsymbol{\epsilon}$<font color="#ff0000">-预测下的单步变分界与去噪分数匹配等价性（Section 3.2 Eq. (12)，推导式）：</font>
- 定位与目的：Section 3.2 Eq. (12)，将 Eq. (11) 代入 Eq. (10)，化简得到关于噪声预测误差的加权均方损失，严格确立扩散模型变分界与多噪声尺度去噪分数匹配（Song & Ermon, 2019; Vincent, 2011）之间的数学等价。
- 数学表达式与六步推导：将 Eq. (11) 的 $\boldsymbol{\mu}_\theta(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}), t) = \frac{1}{\sqrt{\alpha_t}}\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) - \frac{\beta_t}{\sqrt{1 - \bar{\alpha}_t}}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}), t)\right)$ 代入 Eq. (10) 的差向量中，$\frac{1}{\sqrt{\alpha_t}}\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon})$ 两项精确抵消：
$$
\frac{1}{\sqrt{\alpha_t}}\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) - \frac{\beta_t}{\sqrt{1 - \bar{\alpha}_t}}\boldsymbol{\epsilon}\right) - \frac{1}{\sqrt{\alpha_t}}\!\left(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) - \frac{\beta_t}{\sqrt{1 - \bar{\alpha}_t}}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}), t)\right) = -\frac{\beta_t}{\sqrt{\alpha_t}\sqrt{1 - \bar{\alpha}_t}}\!\left(\boldsymbol{\epsilon} - \boldsymbol{\epsilon}_\theta(\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}), t)\right)
$$
取欧氏范数平方并乘以前置因子 $\frac{1}{2\sigma_t^2}$，再把 $\mathbf{x}_t(\mathbf{x}_0, \boldsymbol{\epsilon}) = \sqrt{\bar{\alpha}_t}\mathbf{x}_0 + \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}$ 展开写出，即精确得到原文 Eq. (12)（即 $L_{t-1} - C$ 的化简结果）：
$$
\mathbb{E}_{\mathbf{x}_0, \boldsymbol{\epsilon}}\!\left[\frac{\beta_t^2}{2\sigma_t^2 \alpha_t (1 - \bar{\alpha}_t)}\left\|\boldsymbol{\epsilon} - \boldsymbol{\epsilon}_\theta(\sqrt{\bar{\alpha}_t}\mathbf{x}_0 + \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}, t)\right\|^2\right]
$$
- 理论意义与验证边界：因为 $\nabla_{\mathbf{x}_t}\log q(\mathbf{x}_t \mid \mathbf{x}_0) = -\frac{\boldsymbol{\epsilon}}{\sqrt{1 - \bar{\alpha}_t}}$，Eq. (12) 在每个时间步 $t$ 上都等价于以 $1 - \bar{\alpha}_t$ 为噪声方差的去噪分数匹配目标（仅差正标量权重系数）。由此得出本文首要理论洞见：优化形如多尺度去噪分数匹配的目标，严格等价于用变分推断去拟合一条有限步类朗之万采样链的终态边际分布。作者同时保持实证克制，明确指出从数学形式看 Eq. (11) 仍只是 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 的一种等价重参数化，其实际增益必须交由 Section 4.2 的受控消融检验（[Table2 精读](#table2)）。
<font color="#ff0000">3.3 Data scaling, reverse process decoder, and</font> $L_0$<font color="#ff0000">（数据缩放与末步离散解码器）：</font>
本小节解决连续高斯扩散链与离散 8-bit 像素数据对接的建模问题，对应 Eq. (5) 的末项 $L_0 = -\log p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$。作者首先将图像整数像素 $\{0, 1, \dots, 255\}$ 线性缩放至 $[-1, 1]$（即 $x \mapsto \frac{2}{255}x - 1$），使神经网络从标准正态先验 $p(\mathbf{x}_T)$ 起步直至末步始终处理尺度一致的输入。随后给出 Eq. (13)：
<font color="#ff0000">7. 独立离散高斯分箱解码器（Section 3.3 Eq. (13)，定义式）：</font>
- 定位与目的：Section 3.3 Eq. (13)，将连续高斯 $\mathcal{N}(\mathbf{x}_0; \boldsymbol{\mu}_\theta(\mathbf{x}_1, 1), \sigma_1^2 \mathbf{I})$ 离散化为逐像素独立的概率质量函数，使变分界 $L$ 直接成为离散图像的无损编码长度（bits/dim）。
- 数学表达式：
$$
p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1) = \prod_{i=1}^D \int_{\delta_{-}(x_0^i)}^{\delta_{+}(x_0^i)} \mathcal{N}(x; \mu_\theta^i(\mathbf{x}_1, 1), \sigma_1^2)\,dx
$$
$$
\delta_{+}(x) = \begin{cases} \infty & \text{if } x = 1 \\ x + \frac{1}{255} & \text{if } x < 1 \end{cases}, \qquad \delta_{-}(x) = \begin{cases} -\infty & \text{if } x = -1 \\ x - \frac{1}{255} & \text{if } x > -1 \end{cases}
$$
- 维度、归一化与设计机理核验：式中 $D$ 为图像总坐标维数，上标 $i$ 提取第 $i$ 个坐标分量，$x$ 为实数积分变量。由于整数 $\{0, 1, \dots, 255\}$ 线性映射到 $[-1, 1]$ 后相邻离散取值间隔为 $\frac{2}{255}$，在每个非边界离散值左右各延伸半个步长 $\frac{1}{255}$ 并在两端点 $-1$、$+1$ 处把积分界延伸至 $-\infty$ 与 $+\infty$，这 $256$ 个区间恰好无重叠、无遗漏地剖分整个实数轴 $(-\infty, +\infty)$，从而保证对每个坐标 $i$ 均有 $\sum_{x_0^i} \int_{\delta_-(x_0^i)}^{\delta_+(x_0^i)} \mathcal{N}(x; \mu_\theta^i(\mathbf{x}_1, 1), \sigma_1^2)\,dx = 1$，进而联合分布 $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$ 严格归一化为合法离散概率质量函数（承袭 Kingma et al., 2016 与 PixelCNN++ 离散化连续分布做法）。该设计无需向离散像素添加均匀/变分去量化噪声，也无需在负对数似然中补偿缩放变换的雅可比行列式。
- 训练/似然评测与推理采样的关键区别：在无损似然评估（Table 1 的 NLL）与理论编解码末步（[Algorithm3 精读](#algorithm3) 第 5 行）中实际计算 Eq. (13) 的积分概率；而在推理生成图像时，作者明确规定在采样结束时直接无噪展示均值 $\boldsymbol{\mu}_\theta(\mathbf{x}_1, 1)$（对应 [Algorithm2 精读](#algorithm2) 在 $t = 1$ 置 $\mathbf{z} = \mathbf{0}$）。此外作者指出可轻松将独立解码器替换为条件自回归解码器以提升无损似然，但留作未来工作。
<font color="#ff0000">3.4 Simplified training objective（简化无权训练目标）：</font>
本小节结合 Eqs. (12)–(13) 与实践经验，提出产出全篇最佳样本质量的简化目标 $L_{\mathrm{simple}}(\theta)$：
<font color="#ff0000">8. 简化训练目标（Section 3.4 Eq. (14)，定义式与加权变分界关系）：</font>
- 定位与目的：Section 3.4 Eq. (14)，去掉 Eq. (12) 中随时间剧烈变化的系数并统一 $t = 1$ 与 $t > 1$ 的监督形式，构成 [Algorithm1 精读](#algorithm1) 的实际优化目标。
- 数学表达式：
$$
L_{\mathrm{simple}}(\theta) := \mathbb{E}_{t, \mathbf{x}_0, \boldsymbol{\epsilon}}\!\left[\left\|\boldsymbol{\epsilon} - \boldsymbol{\epsilon}_\theta(\sqrt{\bar{\alpha}_t}\mathbf{x}_0 + \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}, t)\right\|^2\right]
$$
- 各时间步与原变分界的对应推导：式中 $t \sim \mathrm{Uniform}(\{1, \dots, T\})$，$\mathbf{x}_0 \sim q(\mathbf{x}_0)$，$\boldsymbol{\epsilon} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$。
  - 当 $t > 1$ 时，$L_{\mathrm{simple}}(\theta)$ 直接丢弃了 Eq. (12) 中的前置权重 $\frac{\beta_t^2}{2\sigma_t^2 \alpha_t (1 - \bar{\alpha}_t)}$，得到无权均方噪声误差，与 NCSN 去噪分数匹配中按噪声尺度平衡各项权重的做法相仿（Song & Ermon, 2019）。
  - 当 $t = 1$ 时，作者指出该项对应对 $L_0 = -\log p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$ 做中点矩形近似：忽略边界 $-1, +1$ 的半无限积分效应，将 Eq. (13) 的分箱积分近似为“高斯密度 $\times$ 箱宽 $\frac{2}{255}$”，取负对数后主项为 $\frac{1}{2\sigma_1^2}\|\mathbf{x}_0 - \boldsymbol{\mu}_\theta(\mathbf{x}_1, 1)\|^2$（加上与 $\theta$ 无关常数）；再利用 $\bar{\alpha}_1 = \alpha_1$ 与 $\beta_1 = 1 - \alpha_1$，将 $\mathbf{x}_0 = \frac{1}{\sqrt{\alpha_1}}(\mathbf{x}_1 - \sqrt{1 - \alpha_1}\boldsymbol{\epsilon})$ 及 Eq. (11) 的 $\boldsymbol{\mu}_\theta(\mathbf{x}_1, 1) = \frac{1}{\sqrt{\alpha_1}}(\mathbf{x}_1 - \sqrt{1 - \alpha_1}\boldsymbol{\epsilon}_\theta(\mathbf{x}_1, 1))$ 代入，得 $\frac{1 - \alpha_1}{2\sigma_1^2 \alpha_1}\|\boldsymbol{\epsilon} - \boldsymbol{\epsilon}_\theta(\mathbf{x}_1, 1)\|^2$，最后忽略 $\sigma_1^2$ 与常系数即并入 Eq. (14) 的统一形式（$L_T$ 因 $\beta_t$ 固定不参与优化）。
- 重加权机制的定量验证（数值示例）：以 Section 4 的线性调度（$T = 1000$，$\beta_1 = 10^{-4} \to \beta_T = 0.02$）为例，原变分界 Eq. (12) 的权重 $\frac{\beta_t^2}{2\sigma_t^2 \alpha_t (1 - \bar{\alpha}_t)}$ 在 $\sigma_t^2 = \beta_t$ 时于 $t = 2$ 处约为 $0.273$（在 $\sigma_t^2 = \tilde{\beta}_t$ 时高达 $0.600$），在 $t = 10$ 处约为 $0.074$，而在 $t = 500$ 处降至约 $0.0055$、$t = 1000$ 处约为 $0.0102$。因此，在 Eq. (14) 中将该权重统一置为 $1$，实质上把极小 $t$（轻微噪声去噪任务）的相对损失权重压低了约 $50$ 至 $109$ 倍，迫使有限容量的网络把表达能力集中在更大 $t$ 的高难度全局结构去噪任务上。这类似于 $\beta$-VAE 与 Convolutional DRAW 中通过加权变分界调整重建焦点的思想，也是 Section 4.2（[Table2 精读](#table2)）中 FID 从 $13.51$ 骤降至 $3.17$ 的根本原因。
<font color="#ff0000">本节小结与衔接：</font> Section 3 完整构造出“固定方差调度 $\beta_t$ + 固定各向同性 $\sigma_t^2 \mathbf{I}$ + $\boldsymbol{\epsilon}$-预测参数化 Eq. (11) + 离散末步解码器 Eq. (13) + 简化加权变分界 Eq. (14)”的 DDPM 核心设计。下文先按原非实验正文次序精读 Section 5（相关工作定位）与 Section 6 及 Broader Impact，随后呈现全部正文图表与算法详解，并在第 9–12 节系统展开 Section 4 全部实验与全部附录。

## 4.Related Work
Section 5（*Related Work*）共两段，精准锚定 DDPM 在现代深度生成模型谱系中的位置，厘清其与流模型、VAE、分数匹配/NCSN、马尔可夫链学习、能量模型（EBM）、率失真评估及渐进自回归解码之间的继承与本质差异。
<font color="#ff0000">与流模型、VAE 及分数匹配/马尔可夫链学习的关系（第 1 段）：</font>
- <font color="#ff0000">区别于 Normalizing Flows 与 VAEs：</font> 扩散模型在多步同维隐变量形态上看似接近流模型（NICE、RealNVP、Glow、Neural ODE、FFJORD、Flow++）与深层 VAE（Kingma & Welling, 2013; Rezende et al., 2014; BIVA），但存在两项根本设计差异：其一，前向推断分布 $q$ 固定且零可学习参数；其二，顶层隐变量 $\mathbf{x}_T$ 与原始数据 $\mathbf{x}_0$ 之间几乎为零互信息（因前向过程彻底破坏信号）。
- <font color="#ff0000">与多尺度去噪分数匹配（NCSN / NCSNv2）的双向联系与优势：</font> 本文的 $\boldsymbol{\epsilon}$-预测参数化把扩散模型显式连接到 Song & Ermon（2019, 2020）的多噪声尺度去噪分数匹配与退火朗之万动力学采样。作者指出两项单向增益与一项反向启示：相较 NCSN，DDPM 支持直接评估精确变分对数似然上界，并且训练过程直接用变分推断端到端训练类朗之万采样器本身而非训练后再手工装配采样超参（完整四点逐项对照见后文第 10 节 Appendix C）；反过来，该等价性也意味着“某种特定加权形式的去噪分数匹配，本质上就是用变分推断去训练一个类朗之万采样器”。
- <font color="#ff0000">其他学习马尔可夫链转移算子的方法：</font> 作者将 DDPM 置于更广的“学习马尔可夫转移核”研究脉络中，列出注入训练（infusion training, Bordes et al., 2016）、变分回走（variational walkback, Goyal et al., 2017）、生成随机网络（GSNs, Alain et al., 2016）以及马尔可夫链变分推断、NICE-MC、L2HMC、短程 EBM 等工作（此处属文献脉络归类，本文未在实验中直接与这些方法做同台定量对比）。
<font color="#ff0000">与 EBM、率失真曲线及渐进/子尺度自回归解码的交叉联系（第 2 段）：</font>
- <font color="#ff0000">能量模型（EBM）外推：</font> 基于分数匹配与基于能量建模（EBM）之间的已知理论联系，作者认为本文发现可能对近期 EBM 研究（如 Xie et al. 系列、Gao et al.、Du & Mordatch、Nijkamp et al.、JEM 等）产生启示（注意此为理论延伸判断，本文未直接训练或评测新型 EBM）。
- <font color="#ff0000">单次评估获取率失真曲线：</font> 本文在单次变分界评估中沿时间步 $t$ 同步绘出完整率失真曲线（Section 4.3 与 [Fig5 精读](#fig5)），作者将其类比于 Huang et al.（2020）在单次退火重要性采样（AIS）运行中沿不同失真惩罚同步计算率失真曲线的思路。
- <font color="#ff0000">渐进解码与子尺度自回归排序：</font> 本文的渐进解码观点呼应了 Convolutional DRAW（Gregor et al., 2016）与 VQ-VAE-2 等分层渐进生成模型，并可能启发更广义的自回归子尺度排序（subscale orderings, Menick & Kalchbrenner, 2018）或预测采样策略（Wiggers & Hoogeboom, 2020）。
<font color="#ff0000">本节小结与衔接：</font> Section 5 将前文数学推导织入整个深度生成模型知识图谱，尤其把 DDPM 与 NCSN 的差异引向 Appendix C 的深度对比；随后原文以简短的 Section 6 收束全文并附带 NeurIPS 2020 要求的社会影响讨论（*Broader Impact*）。

## 5.Conclusion and Broader Impact
<font color="#ff0000">6 Conclusion 回指与语境核对：</font> 原文 Section 6（*Conclusion*）已在 First Time `## 3.Conclusion` 完成逐句精读与摘要比对，此处结合 Second Time 已核实的公式与相关工作补充两项证据回核：第一，结论提及的四条理论桥梁中，“变分推断训练马尔可夫链”由 Eqs. (3)–(7) 与 Appendix A 严格支撑，“去噪分数匹配与退火朗之万动力学”由 Eqs. (8)–(12)、Algorithm 2 与 Appendix C 显式推导并经 Table 2 消融验证，“渐进有损压缩与广义自回归模型”由 Section 4.3 的 Algorithms 3–4 与 Eqs. (15)–(16) 建立数学映射（但压缩仅限概念验证），唯独括号内补充的“energy-based models by extension”属于依托文献已知联系的理论外推，无本文独立实验；第二，结论关于“扩散模型对图像具备优异归纳偏置”的判断直接扎根于 Section 4.1 的高样本质量与 Section 4.3 极低码率下失真陡降的实证，而推广到其他模态或嵌入其他机器学习系统仍属未验证的未来展望。
<font color="#ff0000">Broader Impact（社会影响评估，无编号正文节）：</font> 本节共三段，响应 NeurIPS 2020 伦理规范，客观梳理高保真扩散图像生成技术的双重社会后果：
- <font color="#ff0000">第 1 段（影响范围与放大定位）：</font> 作者指出本文在应用影响范围上与既有 GAN、流模型、自回归模型等图像生成质量改进工作一致；由于本文显著推动扩散模型成为该技术家族中真正实用的工具，它会同步放大整个深度生成模型领域对社会既有与未来的正负面影响。
- <font color="#ff0000">第 2 段（两大负面风险——恶意伪造与数据集偏置放大）：</font>
  - 恶意伪造与检测攻防：样本生成技术可被滥用于制作公众/政治人物的虚假图像与视频。尽管手工造假早已存在，此类生成模型大幅降低了造假门槛；作者提及当时 CNN 生成图像仍带有可被检测的细微伪影（Wang et al., 2019），但明确警示生成模型的持续进步会让伪造检测变得更加困难。
  - 训练数据偏置的继承与强化：大规模图像数据集多由自动化系统从互联网抓取且缺乏标注，极难清除其中隐含的社会与内容偏置；生成模型会忠实复现这些偏置，且一旦模型生成样本大量回流互联网，偏置将被进一步循环放大（这一警示在本篇附录无筛选样本中已有直观体现：LSUN Church 与 LSUN Cat 生成图中清晰复现了原始网络抓取数据中的商业图库水印与文字，见后文第 11 节）。
- <font color="#ff0000">第 3 段（三类潜在正向社会价值与证据边界）：</font> 作者列出三个正面应用愿景——其一，面向高分辨率内容与增长网络流量的高效数据压缩，助力提升互联网对广泛人群的可及性；其二，面向无标注原始数据的表征学习，潜在惠及从图像分类到强化学习的广泛下游任务；其三，赋能艺术、摄影与音乐等创意实践。需清晰界定证据边界：这三项正向应用在本文中均属前瞻性愿景（本文仅在有损压缩上给出高维不可行的概念验证，未在下游分类、强化学习或音乐模态上做任何实证评测）。

## 6.Figure & Table
本节按原文版面顺序集中完成正文全部 10 项图表（`Fig1`–`Fig8`、`Table1`–`Table2`）的六步精读，覆盖所有子图与表格分组；其中 `Fig2` 作为最能串联全篇前向扩散与反向去噪核心机制的图示标红重点解读。
<a id="fig1"></a>
#### Fig1:
- **位置与目的**：位于 `1 Introduction`（同时被 `4.1 Sample quality` 引用），原题名为 Generated samples on CelebA-HQ $256 \times 256$ (left) and unconditional CIFAR10 (right)。作者借此在开篇直观展示 DDPM 在高分辨率人脸与低分辨率自然图像两个尺度上均能生成清晰、多样的样本，直接回应“扩散模型此前未展现高质量图像合成能力”的研究缺口。
- **读法**：全图分为左右两个面板，无坐标轴与图例。左面板为 $2 \times 2$ 网格，展示 4 张 CelebA-HQ $256 \times 256$ 生成人脸；右面板为密集网格（$10$ 列 $\times 15$ 行共 $150$ 张局部裁切拼接），展示无条件 CIFAR10 $32 \times 32$ 生成图像，包含汽车、马、蛙、鸟、船、飞机等类别。
- **逐项展开**：
  - 左面板（CelebA-HQ $256 \times 256$）：4 张人脸涵盖不同性别、肤色、发型、光照与表情，五官对称、发丝与皮肤纹理自然，背景过渡连贯，无明显网格状拼接伪影。
  - 右面板（unconditional CIFAR10）：在无类别标签条件下呈现出丰富的对象轮廓、色彩对比与背景多样性，多数缩略图可清晰辨识出具体物体类别。
- **趋势与异常**：左面板仅展示 4 张代表性高分辨率样本（属于精选展示，完整无筛选样本需对照 Appendix D Fig. 11）；右面板局部可见少量语义模糊或结构不完整的低分辨率自然图像，符合 CIFAR10 本身低分辨率特征。
- **正文对应**：对应 Section 4.1 报告的 CIFAR10 无条件 $\mathrm{FID} = 3.17$、$\mathrm{IS} = 9.46 \pm 0.11$，以及 Appendix B 的 35.7M 参数（CIFAR10）与 114M 参数（CelebA-HQ）U-Net 模型。
- **结论与边界**：该图仅提供视觉保真度的定性直觉，不能单独证明模型未记忆训练集或量化分布覆盖度；去过拟合证据需结合 Table 1 训测似然差与 Appendix D 的最近邻检索图（[Fig12 精读](#fig12)、[Fig15 精读](#fig15)）。
<a id="fig2"></a>
#### <font color="#ff0000">Fig2:</font>
- **核心图选择理由与回看重点**：<font color="#ff0000">选定 Fig2 为全篇最核心正文图。</font> 全篇从 Eq. (1)–(7) 的概率图建模、Section 3 的 $L_T / L_{1:T-1} / L_0$ 分解与 $\boldsymbol{\epsilon}$-预测，到 Algorithm 1–4 的训练、采样与渐进编解码，均围绕该有向图模型展开。回看本文时应重点核对两条方向相反的箭头所对应的条件概率定义、固定无参前向核与可学习反向核的职责分工，以及图像如何从最右端 $\mathbf{x}_0$ 退化为最左端纯噪声 $\mathbf{x}_T$ 再逆向重建。
- **位置与目的**：位于 `2 Background`，原题名为 The directed graphical model considered in this work。用于清晰展示 DDPM 的前向扩散链与反向生成链之间的有向马尔可夫结构。
- **读法**：横向排布圆形随机变量节点 $\mathbf{x}_T, \dots, \mathbf{x}_t, \mathbf{x}_{t-1}, \dots, \mathbf{x}_0$（从左到右时间步递减）；节点上方实线向右箭头标示学习到的反向生成转移 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$，下方虚线向左箭头标示固定的前向扩散转移 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$；节点下方附有 3 张示意缩略图，分别展示纯噪声（$\mathbf{x}_T$ 附近）、中度含噪人脸（$\mathbf{x}_{t-1}$ 附近）与清晰人脸（$\mathbf{x}_0$）。
- **逐项展开**：
  - 反向生成流（自左向右实线）：从标准高斯先验 $\mathbf{x}_T \sim p(\mathbf{x}_T) = \mathcal{N}(\mathbf{x}_T; \mathbf{0}, \mathbf{I})$ 起步，经由 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 逐步去噪至观测样本 $\mathbf{x}_0$，对应 Eq. (1) 与 Algorithm 2。
  - 前向扩散流（自右向左虚线）：从真实数据 $\mathbf{x}_0 \sim q(\mathbf{x}_0)$ 出发，按 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$ 逐级注入高斯噪声直至退化为近似各向同性高斯噪声 $\mathbf{x}_T$，对应 Eq. (2)。
  - 状态可视化示意：清晰体现所有隐变量 $\mathbf{x}_1, \dots, \mathbf{x}_T$ 与数据 $\mathbf{x}_0$ 保持相同空间维度与图像格式（无空间下采样瓶颈）。
- **趋势与异常**：图中仅画出单步相邻依赖 $\mathbf{x}_t \leftrightarrow \mathbf{x}_{t-1}$，直观反映一阶马尔可夫假设；需要留意的是，图面未画出训练时常用的闭式捷径 $q(\mathbf{x}_t \mid \mathbf{x}_0)$（Eq. (4)）与条件后验 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)$（Eq. (6)），也未区分网络参数 $\theta$ 在全部时间步上的共享机制与末步离散解码器 Eq. (13)。
- **正文对应**：直接对应 Section 2 的 Eq. (1)–(2)，并在 Section 3 按边分段优化、在 Section 4.3 解释为从 $\mathbf{x}_T$ 到 $\mathbf{x}_0$ 的渐进解压序列。
- **结论与边界**：该图准确表达了 DDPM 的概率图骨架，但未体现具体网络架构（U-Net）或简化训练目标 $L_{\mathrm{simple}}$ 的重加权策略，理解实际训练流程需结合 [Algorithm1 精读](#algorithm1)、[Algorithm2 精读](#algorithm2)。
<a id="table1"></a>
#### Table1:
- **位置与目的**：位于 `4.1 Sample quality`（同时被 `4.3 Progressive coding` 引用），原题名为 CIFAR10 results. NLL measured in bits/dim。用于在标准 CIFAR10 基准上全面对比 DDPM 与条件/无条件两类主流深度生成模型在样本质量（IS、FID）与无损压缩似然（NLL）上的表现。
- **读法与比较协议**：表格共 4 列——Model、IS（越高越好）、FID（越低越好，相对 CIFAR10 训练集 50,000 样本计算，使用 OpenAI 与 TTUR 官方评估代码，见 Appendix B）、NLL Test (Train)（单位 bits/dim，越低越好；括号内为训练集 NLL，带 $\le$ 表示变分上界）。全表按横线划分为 **Conditional**（4 个类条件模型）与 **Unconditional**（12 个无条件模型，末两行为本文模型 `Ours (L, fixed isotropic \boldsymbol{\Sigma})` 与加粗的 `Ours (L_{\mathrm{simple}})`）两大分组；表中粗体标出各自子块内的最优指标，空白单元格表示对应文献未报告该指标。
- **逐组展开（核心对比，不复刻原表）**：
  - 条件基线组（Conditional）：EBM（IS $8.30$ / FID $37.9$）、JEM（$8.76$ / $38.4$）、BigGAN（$9.22$ / $14.73$）、StyleGAN2 + ADA (v1)（$\mathbf{10.06}$ / $\mathbf{2.67}$）。本文无条件 $L_{\mathrm{simple}}$ 模型的 FID（$3.17$）已显著优于 BigGAN、EBM 与 JEM 等类条件模型，仅落后于类条件 StyleGAN2 + ADA (v1)（$2.67$）。
  - 无条件似然与早期扩散基线：原始扩散模型 Diffusion (original) 仅报 NLL $\le 5.40$；自回归模型 Gated PixelCNN（IS $4.60$ / FID $65.93$ / NLL $3.03\ (2.90)$）与 Sparse Transformer（NLL $\mathbf{2.80}$）在无损似然上遥遥领先，但样本质量（如 Gated PixelCNN 的 FID $65.93$）远不如本文。
  - 无条件分数匹配、能量模型与 GAN 基线：PixelIQN（$5.29$ / $49.46$）、EBM（$6.78$ / $38.2$）、NCSNv2（FID $31.75$）、NCSN（$8.87 \pm 0.12$ / $25.32$）、SNGAN（$8.22 \pm 0.05$ / $21.7$）、SNGAN-DDLS（$9.09 \pm 0.10$ / $15.42$）、StyleGAN2 + ADA (v1)（IS $\mathbf{9.74} \pm 0.05$ / FID $3.26$）。
  - 本文两组模型：`Ours (L, fixed isotropic \boldsymbol{\Sigma})` 取得 IS $7.67 \pm 0.13$、FID $13.51$、NLL $\le 3.70\ (3.69)$；`Ours (L_{\mathrm{simple}})` 取得 IS $9.46 \pm 0.11$、无条件最优 FID $\mathbf{3.17}$、NLL $\le 3.75\ (3.72)$。
- **趋势与异常**：表内呈现两处关键权衡与边界现象：第一，从真实变分界 $L$ 切换至简化目标 $L_{\mathrm{simple}}$ 后，FID 暴降 $10.34$（由 $13.51$ 降至 $3.17$），IS 上升 $1.79$，但无损 NLL 上界小幅变差 $0.05$ bits/dim（由 $\le 3.70$ 升至 $\le 3.75$），印证“优化样本质量与优化无损似然存在目标偏置差异”；第二，本文两模型的训练-测试 NLL 差距均 $\le 0.03$ bits/dim（$3.70$ vs. $3.69$；$3.75$ vs. $3.72$），表明模型几乎未过拟合；第三，与 StyleGAN2 + ADA (v1) 无条件版相比，DDPM 虽在 FID 上小幅胜出（$3.17$ vs. $3.26$），但在 IS 上仍落后 $0.28$（$9.46$ vs. $9.74$），且作者在 Appendix B 披露最终分数取自单次训练过程中的最小 FID 检查点，未报告多次随机种子重训方差。
- **正文对应**：直接支撑 Section 4.1 的 SOTA FID 主张（同时正文补充相对测试集 FID 为 $5.24$）与 Section 4.3 对无损似然落后的分析。
- **结论与边界**：Table 1 强有力证明 DDPM 在无条件 CIFAR10 样本质量上已跻身顶流行列，同时客观揭示其在无损压缩率（bits/dim）上较 Sparse Transformer 仍有近 $0.95$ bits/dim 差距，不能支持“扩散模型在所有似然指标全面占优”的结论。
<a id="table2"></a>
#### Table2:
- **位置与目的**：位于 `4.1`–`4.2` 版面右侧（由 `4.2 Reverse process parameterization and training objective ablation` 专门解读），原题名为 Unconditional CIFAR10 reverse process parameterization and training objective ablation. Blank entries were unstable to train and generated poor samples with out-of-range scores。旨在以受控消融验证 Section 3.2 的核心主张：固定各向同性方差、$\boldsymbol{\epsilon}$-预测参数化以及简化无权目标 $L_{\mathrm{simple}}$ 各自对样本质量的贡献。
- **读法与符号核对**：全表 3 列（Objective、IS、FID），分为两大分组：$\tilde{\boldsymbol{\mu}}$ **prediction (baseline)** 与 $\boldsymbol{\epsilon}$ **prediction (ours)**，每组测试 3 种训练设定——真实变分界 $L$ 配可学习对角协方差 $\boldsymbol{\Sigma}$、真实变分界 $L$ 配固定各向同性 $\boldsymbol{\Sigma}$、以及无权均方误差简化目标。表注明确说明破折号 `--`（原文称 Blank entries）代表训练不稳定且生成质量极差、指标超出正常范围。经核对本地 PDF 与源码，表内两处记号与正文略有差异：基线组末行写作 $\|\tilde{\boldsymbol{\mu}} - \tilde{\boldsymbol{\mu}}_\theta\|^2$（为预测器加上了波浪号），本文组末行写作 $\|\tilde{\boldsymbol{\epsilon}} - \boldsymbol{\epsilon}_\theta\|^2\ (L_{\mathrm{simple}})$（为目标噪声加上了波浪号 $\tilde{\boldsymbol{\epsilon}}$，疑为排版笔误，实质即 Eq. (14) 中的 $\boldsymbol{\epsilon}$）。
- **逐组展开**：
  - $\tilde{\boldsymbol{\mu}}$ prediction（预测前向后验均值基线）：学习对角 $\boldsymbol{\Sigma}$ 时 IS $= 7.28 \pm 0.10$、FID $= 23.69$；固定各向同性 $\boldsymbol{\Sigma}$ 时显著改善至 IS $= 8.06 \pm 0.09$、FID $= 13.22$；改用无权均方误差 $\|\tilde{\boldsymbol{\mu}} - \tilde{\boldsymbol{\mu}}_\theta\|^2$ 后直接崩溃（`--`）。
  - $\boldsymbol{\epsilon}$ prediction（本文噪声预测参数化）：学习对角 $\boldsymbol{\Sigma}$ 时直接不稳定崩溃（`--`）；固定各向同性 $\boldsymbol{\Sigma}$ 配真实变分界 $L$ 时取得 IS $= 7.67 \pm 0.13$、FID $= 13.51$；切换至简化目标 $L_{\mathrm{simple}}$ 后跃升至全局最优 IS $= \mathbf{9.46 \pm 0.11}$、FID $= \mathbf{3.17}$。
- **趋势与异常**：该消融揭示了极其关键的<font color="#ff0000">交互效应（而非单一因素单独生效）</font>：第一，在真实变分界 $L$ + 固定方差下，$\boldsymbol{\epsilon}$-预测（FID $13.51$，IS $7.67$）实际上并不优于 $\tilde{\boldsymbol{\mu}}$-预测（FID $13.22$，IS $8.06$），甚至略差；第二，无权简化损失对 $\tilde{\boldsymbol{\mu}}$-预测完全失效（训练崩溃），却与 $\boldsymbol{\epsilon}$-预测产生了决定性的协同增益，将 FID 从 $13.51$ 压缩至 $3.17$；第三，两种参数化下学习对角协方差 $\boldsymbol{\Sigma}_\theta(\mathbf{x}_t)$ 均导致更差或发散的结果（$\tilde{\boldsymbol{\mu}}$ 组 FID 恶化 $10.47$，$\boldsymbol{\epsilon}$ 组直接发散）。此外，表中未纳入 Section 3.2 顺带提及的“直接预测 $\mathbf{x}_0$”消融数值，也未区分固定方差 $\sigma_t^2 = \beta_t$ 与 $\sigma_t^2 = \tilde\beta_t$ 两者的具体数值。
- **正文对应**：直接验证 Section 3.2 与 Section 3.4 的设计逻辑，并完整支撑 Section 4.2 的全部结论。
- **结论与边界**：Table 2 证明 DDPM 取得高质量样本的关键不是孤立地改写为 $\boldsymbol{\epsilon}$-预测，而是“固定各向同性方差 + $\boldsymbol{\epsilon}$-预测参数化 + 去权简化目标 $L_{\mathrm{simple}}$”三者的组合；该消融仅在无条件 CIFAR10 上完成，未在其他数据集上重复。
<a id="fig3"></a>
#### Fig3:
- **位置与目的**：位于 `4.1`–`4.2` 版面顶部左侧（与 Fig. 4 并排），原题名为 LSUN Church samples. FID=7.89。旨在展示 DDPM 在 $256 \times 256$ 高分辨率复杂室外建筑场景上的生成质量。
- **读法**：采用非对称展示排版，左侧并排两列共 4 张较大尺幅教堂图像（$2 \times 2$），右侧排列 2 列 $\times 4$ 行共 8 张较小尺幅样本（共 12 张 $256 \times 256$ 教堂合成图）；图注直接报告 FID $= 7.89$（按 Appendix B 使用 StyleGAN2 评估脚本在 50,000 样本上计算，对应 114M 参数、训练 1.2M 步模型）。
- **逐项展开**：生成样本涵盖尖顶哥特式、圆顶拜占庭式、砖石乡村教堂等多样建筑风格、不同季节植被、晴天与夜景光照以及广角与近景透视；建筑垂直结构、屋顶对称性与塔尖线条整体自然连贯。
- **趋势与异常**：经原页视觉核查，左上方最大展示样本上清晰可见近似 "shutterstock" 的图库水印文字及底部白条网址痕迹（此类水印同样出现在 Appendix D Fig. 16 的多张无筛选教堂样本中），直观反映模型如实拟合了 LSUN Church 互联网原始训练集中夹带版权水印的样本特征；局部小图在远景人群与细碎窗格上仍有轻微扭曲。
- **正文对应**：对应 Section 4.1 文本引用及 Appendix Extra information 的 [Table3 精读](#table3)（LSUN Church FID $= 7.89$，介于 ProgressiveGAN 的 $6.42$ 之上、显著落后于 StyleGAN2 的 $3.86$）。
- **结论与边界**：表明 114M 参数 DDPM 在高分辨率建筑场景能捕捉全局几何与纹理，但定量 FID 尚未追平同类 GAN，且对训练数据噪声（图库水印）缺乏内在过滤能力。
<a id="fig4"></a>
#### Fig4:
- **位置与目的**：位于 `4.1`–`4.2` 版面顶部右侧（与 Fig. 3 并排），原题名为 LSUN Bedroom samples. FID=4.90。展示 DDPM 大规模变体在室内卧室复杂多物体空间布局上的高分辨率生成能力。
- **读法**：采用多尺度拼图布局，包含多张大尺幅精选主图与小尺幅样本拼接，图注报告 FID $= 4.90$。结合 Appendix B 与 Table 3 可知，该结果对应增大卷积通道数后的大模型 `Ours (L_{\mathrm{simple}}, large)`（约 256M 参数，训练 1.15M 步），而非 114M 参数的标准模型（FID $= 6.36$）。
- **逐项展开**：样本呈现出丰富的室内布局（床体、枕被褶皱、床头灯、窗户采光、窗帘、地板与墙壁装饰画），光影反射与透视一致性较高，室内家具比例大体合理。
- **趋势与异常**：左下角大图中可见疑似角落网站水印残留；相比 Fig. 3 教堂，LSUN Bedroom 的 FID（$4.90$）显著优于 ProgressiveGAN（$8.34$），也大幅优于自身 114M 参数版本（$6.36$，见 Appendix D Fig. 18），显示增加模型容量对高分辨率扩散模型收益明显，但仍落后于 StyleGAN 的 $2.65$。
- **正文对应**：对应 Section 4.1 正文、Appendix B 模型规模配置以及 [Table3 精读](#table3) 与 Appendix D Fig. 17。
- **结论与边界**：视觉与 FID 均证实 DDPM 在高分辨率室内场景具备与早期顶尖 GAN 竞争的潜力，但该最优成绩依赖 256M 参数大模型且仅在 Bedroom 子集上进行了扩容训练（Church 与 Cat 未训练 large 版本）。
<a id="fig5"></a>
#### Fig5:
- **位置与目的**：位于 `4.3 Progressive coding`（Progressive lossy compression 段落），原题名为 Unconditional CIFAR10 test set rate-distortion vs. time. Distortion is measured in root mean squared error on a $[0, 255]$ scale. See Table 4 for details。用于通过率失真曲线定量验证作者的核心解释：扩散模型的无损码长绝大部分消耗在人眼难以察觉的极低失真细节上，而在极低码率区间失真便已急剧下降。
- **读法**：横向排列 3 个散点折线子图（均由 $T = 1000$ 步测试集评估逐点绘出，对应无条件 CIFAR10 $L_{\mathrm{simple}}$ 模型）：
  - 左图：横轴为反向过程已执行步数 Reverse process steps ($T - t$)，范围 $0$ 至 $1000$；纵轴为失真 Distortion (RMSE)，按 $[0, 255]$ 像素尺度度量，范围约 $0$ 至 $90$（由 Eq. (15) 一步预测 $\hat{\mathbf{x}}_0$ 与真实 $\mathbf{x}_0$ 计算 $\sqrt{\|\mathbf{x}_0 - \hat{\mathbf{x}}_0\|^2 / D}$ 并缩放至 $[0, 255]$）。
  - 中图：横轴同样为 Reverse process steps ($T - t$)；纵轴为累计码率 Rate (bits/dim)，范围 $0$ 至约 $1.8$（表示截至时间步 $t$ 接收端累计收到的比特数，终点对应 $L_1 + \dots + L_T \approx 1.78$ bits/dim）。
  - 右图：横轴为 Rate (bits/dim)，纵轴为 Distortion (RMSE)，直接消去时间参数 $t$ 构成经典的率失真曲线（Rate-Distortion curve）。
- **逐项展开**：
  - 左图（失真随反向步数变化）：从起点（$T - t = 0$，RMSE 约 $88.4$）开始，RMSE 几乎呈平缓单调近似线性下降——在 $500$ 步处降至约 $38.0$，在 $900$ 步处降至约 $12.0$，最终在 $1000$ 步处降至 $0.95$（对应 $0$–$255$ 灰度级不足 $1$ 个像素值的极微弱误差）。
  - 中图（码率随反向步数变化）：呈现极其陡峭的“L 形/指数翘尾”分布——在前 $500$ 步内累计码率仅 $0.00716$ bits/dim，前 $800$ 步仍仅 $0.05415$ bits/dim，前 $900$ 步仅 $0.11994$ bits/dim；绝大多数比特（超过 $93\%$ 的率项，从 $0.12$ 飙升至 $1.78$ bits/dim）全部集中在最后 $100$ 步（尤其是最后数步）才被传输。
  - 右图（率失真曲线）：在极低码率区域（Rate $< 0.2$ bits/dim），失真 RMSE 几乎垂直坠落（从约 $88.4$ 陡降至 $10$ 以内）；而在 $0.2$ 至 $1.78$ bits/dim 的宽广区间内，曲线几乎贴近水平轴缓慢趋近 $0.95$，再叠加未画入率轴的 $L_0 = 1.97$ bits/dim 才消除最后 $0.95$ RMSE 达到无损重建。
- **趋势与异常**：中图与右图的“极低码率急降 + 高码率长尾”高度一致地证明，前 $90\%$ 反向步骤只花极少比特就决定了整幅图像的宏观内容与绝大部分 RMSE 缩减，而超过一半的总无损码长（仅 $L_0 = 1.97$ bits/dim 就占总长 $3.75$ 的 $52.5\%$）耗费在 RMSE $\approx 0.95$ 的不可察觉像素噪声上。同时需留意坐标标注细节：Fig. 5 横轴标注为 $T - t$，而配套 [Table4 精读](#table4) 首列标注为 $T - t + 1$（相差 $1$ 的离散索引偏移，起点分别为 $0$ 与 $1$）。
- **正文对应**：直接支撑 Section 4.3 对扩散模型“优良有损压缩归纳偏置”的核心解释，并与 Eq. (15)、Algorithm 3–4 及 [Table4 精读](#table4) 相互印证。
- **结论与边界**：该图仅评估确定性单步估计 $\hat{\mathbf{x}}_0$ 的像素级 RMSE，未评估随机解码 $\mathbf{x}_0 \sim p_\theta(\mathbf{x}_0 \mid \mathbf{x}_t)$ 的感知失真；且正如 Appendix Extra information 强调，该率失真曲线基于理论上的 minimal random coding 假设（概念验证），高维下尚不可直接作为实用编解码器运行。
<a id="fig6"></a>
#### Fig6:
- **位置与目的**：位于 `4.3 Progressive coding`（Progressive generation 段落），原题名为 Unconditional CIFAR10 progressive generation ($\hat{\mathbf{x}}_0$ over time, from left to right). Extended samples and sample quality metrics over time in the appendix (Figs. 10 and 14)。用于直观呈现无条件生成过程中，单步预测 $\hat{\mathbf{x}}_0$ 随反向时间推进由粗到细浮现图像结构的现象。
- **读法**：全图为 $4$ 行 $\times 20$ 列的图像网格。每一行代表一条独立的无条件反向采样轨迹（从 Algorithm 2 采样过程中等间隔抽取时间步）；从左到右对应反向步数由小到大（早期接近 $\mathbf{x}_T$，最右端到达最终清晰生成样本 $\mathbf{x}_0$），每个格点显示该时刻由 Eq. (15) 计算出的预测图像 $\hat{\mathbf{x}}_0$。
- **逐项展开**：4 行轨迹分别演化出客机（蓝天背景）、立于草地的鸟类、空中飞行物（浅色背景飞机/鸟）、以及棕黄色蛙类。最左侧前几列呈现近乎均匀的噪点与极模糊色块（反映高噪声下条件期望向均值收缩）；行进至中段（约第 6–10 列），背景色调（天空蓝、草地绿）与前景主体的大尺度轮廓及朝向率先稳定成型；后半段（约第 11–20 列）主体构图不再改变，仅持续锐化边缘、补充羽毛/机身/皮肤等高频纹理细节。
- **趋势与异常**：清晰展示了“大尺度语义特征先出现、细微纹理细节后补齐”的渐进生成顺序，与 Fig. 5 中早期低码率大幅降失真、后期高码率仅修细微失真的定量曲线完全呼应。该图仅截取了 Appendix D Fig. 14 共 20 条轨迹中的前 4 行。
- **正文对应**：呼应 Section 4.3 的渐进解压视角、Eq. (15) 的 $\hat{\mathbf{x}}_0$ 估计，并与定量采样质量曲线 [Fig10 精读](#fig10) 形成定性-定量互补。
- **结论与边界**：Fig. 6 展示的是采样轨迹上一步外推均值 $\hat{\mathbf{x}}_0$ 的平滑演化（早期发灰模糊属条件期望特性），而非直接可视化噪声状态 $\mathbf{x}_t$ 本身；不能把早期模糊误读为模型在低步数即可输出清晰图像（实际 IS/FID 随步数的变化见 [Fig10 精读](#fig10)）。
<a id="fig7"></a>
#### Fig7:
- **位置与目的**：位于 `4.3 Progressive coding`（Progressive generation 段落，并由 Appendix D `Latent structure and reverse process stochasticity` 详述生成协议），原题名为 When conditioned on the same latent, CelebA-HQ $256 \times 256$ samples share high-level attributes. Bottom-right quadrants are $\mathbf{x}_t$, and other quadrants are samples from $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_t)$。用于检验反向过程随机噪声（朗之万式采样随机性）与中间隐变量 $\mathbf{x}_t$ 各自编码的语义层级，验证“概念压缩（conceptual compression）”线索。
- **读法**：横向排布 5 个 $2 \times 2$ 图像块，下方标签从左至右依次为 `Share x_{1000}`、`Share x_{750}`、`Share x_{500}`、`Share x_{250}`、`Share x_0`。每个 $2 \times 2$ 块中，右下角小图为共享的中间含噪隐变量 $\mathbf{x}_t$，其余三个象限（左上、右上、左下）为从同一 $\mathbf{x}_t$ 分叉后独立运行反向链采样得到的 3 张完整人脸 $\mathbf{x}_0 \sim p_\theta(\mathbf{x}_0 \mid \mathbf{x}_t)$。
- **逐项展开（覆盖全部 5 个面板）**：
  - `Share x_{1000}`：右下角为纯随机高斯噪声 $\mathbf{x}_{1000}$；其余 3 个采样结果在性别、年龄、发色、光照、姿态与背景上完全不同，说明初始先验单点几乎不决定最终内容，后续反向链随机性主导全部生成变化。
  - `Share x_{750}`：右下角 $\mathbf{x}_{750}$ 在人眼中依然近似不可辨识的密集噪点，但分叉生成的 3 张样本已稳定共享性别（男性）、大致肤色、姿态朝向、偏深色发系乃至墨镜等高层语义属性，仅在面部细节、背景与局部表情上有差异。
  - `Share x_{500}`：右下角隐约可见模糊人形轮廓；3 张样本的人物身份、墨镜、发型、光照和构图高度一致，变化退缩至局部皮肤纹理、胡茬、衣领与背景细部。
  - `Share x_{250}`：右下角人脸特征已较清晰可见；3 张样本几乎为同一人物的细微局部扰动，仅极细微纹理存在差异。
  - `Share x_0`：右下角即为最终干净图像 $\mathbf{x}_0$，其余三象限与右下角完全一致（无剩余反向步可引入随机性）。
- **趋势与异常**：经逐页核查发现一处轻微文本-图像差异——Appendix D 文字描述实验分叉时刻写作 $t \in \{1000, 750, 500, 250\}$（列出 4 个时刻），而 Fig. 7 实际绘制了包含 `Share x_0` 在内的 5 个面板以作为零随机性的对照终点。最引人注目的现象发生在 `Share x_{750}`：尽管人眼无法从 $\mathbf{x}_{750}$ 看出任何清晰人脸，模型却已将该人物的性别、发型与墨镜等高层概念固化在隐变量之中。
- **正文对应**：直接支撑 Section 4.3 关于“$t$ 小时保留除细微细节外的一切，$t$ 大时仅保留大尺度特征，呈现概念压缩线索”以及 Appendix D 对反向随机性作用的讨论。
- **结论与边界**：该实验仅在 CelebA-HQ 单条主链上展示了定性分叉现象，属于“概念压缩线索（hints）”而非定量解耦或可控编辑指标；论文未量化不同属性在时间轴上的精确锁定分布。
<a id="fig8"></a>
#### Fig8:
- **位置与目的**：位于 `4.4 Interpolation`，原题名为 Interpolations of CelebA-HQ 256x256 images with 500 timesteps of diffusion。用于说明如何将前向扩散 $q$ 作为随机编码器在隐空间做线性插值并经反向过程去噪，展示其相比像素空间直接线性插值的优势以及属性插值的成功与失效边界。
- **读法**：全图分左右两面板。
  - 左面板（流形插值示意图）：下方浅灰/黑色曲面标注为 `Image manifold`，两端贴有两张源人脸 `Source x_0` 与 `Source x'_0`；二者间红色虚线直连并标为 `Pixel-space interpolation`（落在流形之外）；两端经实线箭头向上加噪至 `Diffused source x_t ~ q(x_t | x_0)`，在上方高噪隐空间中以蓝色实线线性连接得到中间点，再经实线箭头向下映射到图像流形上的绿色曲线 `Denoised interpolation`（附中间生成人脸）。
  - 右面板（CelebA-HQ $256 \times 256$ 插值结果网格）：共 3 行 $\times 13$ 列。列标题从左至右依次为 `Source`、`Rec.`、`λ=0.1`、`λ=0.2`、`λ=0.3`、`λ=0.4`、`λ=0.5`、`λ=0.6`、`λ=0.7`、`λ=0.8`、`λ=0.9`、`Rec.`、`Source`，其中扩散步数固定为 $t = 500$，且同一行中不同 $\lambda$ 共用固定前向噪声。
- **逐项展开**：
  - 左面板机理：说明反向去噪过程扮演了将“含噪线性插值结果”重新投影回真实图像流形、消除像素重影伪影的角色。
  - 右面板第 1 行（男性与女性人脸插值）：两端 `Rec.` 与对应 `Source` 高度一致；沿 $\lambda = 0.1 \to 0.9$，脸型、肤色、发型、光照与表情连续平滑过渡，无像素叠影。
  - 右面板第 2 行（不同肤色与发型的两位女性插值）：姿态、肤色、发量与背景色调均自然平滑渐变，重建保真度高。
  - 右面板第 3 行（左侧戴墨镜人物与右侧无墨镜人物插值）：姿态、肤色与背景依旧自然过渡，但<font color="#ff0000">墨镜（eyewear）并未呈现平滑渐变</font>——在 $\lambda = 0.1$–$0.3$ 仍清晰存在墨镜，至 $\lambda = 0.4$–$0.5$ 附近墨镜迅速消失或破碎淡出，随后保持无墨镜状态。
- **趋势与异常**：第 3 行恰恰提供了作者坦承的局部反例（"but not eyewear"），表明 $t = 500$ 下的扩散隐空间线性插值并非对所有离散语义配件都具备平滑流形结构；而两端 `Rec.` 在 $t = 500$ 步去噪后仍保留了极高的身份与细节保真度。不同 $t$ 值（$0$ 至 $1000$ 步）下由细到粗的插值行为进一步在 [Fig9 精读](#fig9) 中展开。
- **正文对应**：直接支撑 Section 4.4 对随机编码器隐空间插值的叙述（包括固定噪声的实验设置与墨镜非平滑过渡的边界观察）。
- **结论与边界**：该图仅展示 $t = 500$ 下的 3 对 CelebA-HQ 人脸，说明扩散隐空间具备可观的语义连续性与重建能力，但属于无监督隐空间插值，缺乏显式语义解耦，离散局部物件（如眼镜）容易出现突变。
## 7.Algorithms
本节集中对正文全部 4 个算法框（`Algorithm1`–`Algorithm4`，涵盖训练、采样与渐进有损编解码）执行五步逐行详解；各算法步骤与原文伪代码缩进、循环范围、分支与数学式逐字核对。
<a id="algorithm1"></a>
#### Algorithm1:
- **编号、原题名、章节与目的**：`Algorithm 1 Training`，版面位于 Section 3.2 所在区域，正文由 `3.4 Simplified training objective` 正式引用。目的是使用简化无权目标 $L_{\mathrm{simple}}(\theta)$（Eq. (14)）以随机梯度下降高效训练时间共享的噪声预测网络 $\boldsymbol{\epsilon}_\theta$。
- **输入、输出、参数与初始化**：
  - 隐式输入：训练数据分布 $q(\mathbf{x}_0)$（像素已按 Section 3.3 线性缩放至 $[-1, 1]$）、总扩散步数 $T$（实验中 $T = 1000$）、预先固定好的方差调度 $\beta_1, \dots, \beta_T$ 及由此预先计算出的 $\bar\alpha_t = \prod_{s=1}^t (1 - \beta_s)$、噪声预测网络 $\boldsymbol{\epsilon}_\theta(\cdot, \cdot)$ 的初始参数 $\theta$。
  - 输出：收敛后的网络参数 $\theta$（用于 Algorithm 2 采样及 Algorithm 3–4 编解码；Appendix B 实际还维护衰减系数 $0.9999$ 的参数 EMA）。
  - 缺失项说明：算法框内省略了学习率、优化器（Adam）、批大小（CIFAR10 为 $128$，大分辨率为 $64$）、dropout 与具体收敛判据（Appendix B 采用固定训练步数如 CIFAR10 800k 步并取最低 FID 检查点）。
- **逐行步骤详解（第 1–6 行）**：
  - 第 1 行 `repeat`：开启训练外循环，持续执行随机小批量（算法以单样本写法表示）参数更新。
  - 第 2 行 $\mathbf{x}_0 \sim q(\mathbf{x}_0)$：从真实数据分布中采样一条原始数据样本 $\mathbf{x}_0 \in \mathbb{R}^D$。
  - 第 3 行 $t \sim \mathrm{Uniform}(\{1, \dots, T\})$：在整数集合 $\{1, \dots, T\}$ 上均匀随机抽取单个扩散时间步 $t$。这一步正是 Eq. (4) 带来的计算红利——每次更新只计算一个随机时间步，而非遍历全部 $T$ 步。
  - 第 4 行 $\boldsymbol{\epsilon} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$：采样与 $\mathbf{x}_0$ 同维度的各向同性标准高斯噪声向量 $\boldsymbol{\epsilon} \in \mathbb{R}^D$，同时充当前向加噪扰动与回归监督目标。
  - 第 5 行 `Take gradient descent step on` $\nabla_\theta \left\| \boldsymbol{\epsilon} - \boldsymbol{\epsilon}_\theta(\sqrt{\bar\alpha_t}\mathbf{x}_0 + \sqrt{1 - \bar\alpha_t}\boldsymbol{\epsilon}, t) \right\|^2$：先按 Eq. (4) 的重参数化闭式构造含噪样本 $\mathbf{x}_t = \sqrt{\bar\alpha_t}\mathbf{x}_0 + \sqrt{1 - \bar\alpha_t}\boldsymbol{\epsilon}$，再将其与时间步 $t$ 输入网络 $\boldsymbol{\epsilon}_\theta$，计算预测噪声与真实噪声之间的平方欧氏距离关于 $\theta$ 的梯度并执行一步梯度下降更新。该目标正是 Eq. (14) $L_{\mathrm{simple}}(\theta)$ 的无偏单样本随机梯度估计。
  - 第 6 行 `until converged`：终止条件，循环直至参数收敛。
- **循环、边界与依赖核对**：时间步采样范围包含 $t = 1$ 与 $t = T$ 两端（其中 $t = 1$ 近似对应 $L_0$，$t > 1$ 对应无权化 Eq. (12)，而常量 $L_T$ 无需参与梯度）。由于 $q$ 不含可学习参数，反向传播仅穿过 $\boldsymbol{\epsilon}_\theta$ 自身，完全不经过前向链。
- **下游作用、正确性与复杂度**：单步训练计算复杂度仅为 $O(1)$ 次网络前向与反向传播（与总步数 $T$ 无关），使 $T = 1000$ 在 TPU v3-8 上仍能以 CIFAR10 $21$ 步/秒（$10.6$ 小时完成 $800\mathrm{k}$ 步）高效收敛；训练所得 $\boldsymbol{\epsilon}_\theta$ 直接喂给 Algorithm 2。其局限在于优化的是重加权界 $L_{\mathrm{simple}}$ 而非严格 NLL 上界 $L$（见 Table 1）。
<a id="algorithm2"></a>
#### Algorithm2:
- **编号、原题名、章节与目的**：`Algorithm 2 Sampling`，版面与 Algorithm 1 并排，正文由 `3.2 Reverse process and L_{1:T-1}` 与 `4.3 Progressive coding` 引用。目的是从纯高斯噪声出发，沿学习到的反向马尔可夫链迭代去噪 $T$ 步生成新样本 $\mathbf{x}_0$。
- **输入、输出、参数与初始化**：
  - 隐式输入：已训练的噪声预测网络 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$、总步数 $T$、固定调度参数 $\alpha_t = 1 - \beta_t$ 与 $\bar\alpha_t = \prod_{s=1}^t \alpha_s$、以及反向固定方差标准差 $\sigma_t$（取 $\sigma_t = \sqrt{\beta_t}$ 或 $\sigma_t = \sqrt{\tilde\beta_t}$，Section 3.2）。
  - 状态与输出：维护当前状态向量 $\mathbf{x}_t \in \mathbb{R}^D$，最终返回生成样本 $\mathbf{x}_0 \in \mathbb{R}^D$（数值位于 $[-1, 1]$ 附近，展示前映射回像素区间）。
- **逐行步骤详解（第 1–6 行）**：
  - 第 1 行 $\mathbf{x}_T \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$：从标准高斯先验 $p(\mathbf{x}_T)$ 采样反向链起点状态 $\mathbf{x}_T$。
  - 第 2 行 `for` $t = T, \dots, 1$ `do`：按时间步严格递减执行 $T$ 次串行迭代。
  - 第 3 行 $\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ `if` $t > 1$, `else` $\mathbf{z} = \mathbf{0}$：条件分支控制是否注入反向随机噪声。对于所有中间步 $t = T, \dots, 2$，独立采样标准高斯向量 $\mathbf{z}$；而在最后一步 $t = 1$ 强制置 $\mathbf{z} = \mathbf{0}$，从而无噪声地输出均值 $\boldsymbol{\mu}_\theta(\mathbf{x}_1, 1)$（精确对应 Section 3.3 末句）。
  - 第 4 行 $\mathbf{x}_{t-1} = \frac{1}{\sqrt{\alpha_t}}\left(\mathbf{x}_t - \frac{1 - \alpha_t}{\sqrt{1 - \bar\alpha_t}}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)\right) + \sigma_t \mathbf{z}$：核心状态更新式。因为 $\beta_t = 1 - \alpha_t$，括号内部分精确等于 Eq. (11) 的 $\boldsymbol{\mu}_\theta(\mathbf{x}_t, t)$；加上 $\sigma_t \mathbf{z}$ 等价于从 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t) = \mathcal{N}(\mathbf{x}_{t-1}; \boldsymbol{\mu}_\theta(\mathbf{x}_t, t), \sigma_t^2 \mathbf{I})$ 精确重参数化采样。该步输出的 $\mathbf{x}_{t-1}$ 直接作为下一轮迭代的输入状态。
  - 第 5 行 `end for`：结束 $T$ 步反向循环，此时已得到 $\mathbf{x}_0$。
  - 第 6 行 `return` $\mathbf{x}_0$：返回最终生成的图像样本 $\mathbf{x}_0$。
- **循环、边界与依赖核对**：循环严格串行（第 $t-1$ 步依赖第 $t$ 步输出），无法跨时间步并行；当 $t = 1$ 时因 $\mathbf{z} = \mathbf{0}$，避免了在 $\sigma_1 = \sqrt{\tilde\beta_1} = 0$ 或 $\sigma_1 = \sqrt{\beta_1}$ 处向最终展示图像引入额外高斯噪点。算法框未写像素裁剪至 $[-1, 1]$ 等后处理细节。
- **下游作用、正确性与复杂度**：Algorithm 2 是全篇生成样本（Fig. 1、3、4、11、13、16–19）、渐进生成监测（在循环中同步计算 Eq. (15) 得 Fig. 6、10、14）、随机分叉解码（Fig. 7，从中间步 $t$ 开始运行循环）以及隐空间插值解码（Fig. 8、9，从 $\bar{\mathbf{x}}_t$ 开始运行至 $t = 1$）的统一执行引擎。采样时间复杂度严格线性于 $T$（需 $T = 1000$ 次完整 U-Net 前向评估），Appendix B 实测在 TPU v3-8 上采样 256 张 CIFAR10 需 17 秒、采样 128 张 $256 \times 256$ 图像需 300 秒，构成了 DDPM 最主要的推理速度瓶颈。
<a id="algorithm3"></a>
#### Algorithm3:
- **编号、原题名、章节与目的**：`Algorithm 3 Sending` $\mathbf{x}_0$，位于 `4.3 Progressive coding`（Progressive lossy compression 段落）。目的是构造一个与 Eq. (5) 变分上界逐项同构的概念性渐进有损/无损编码发送端，用以定量剖析 DDPM 的率失真行为。
- **输入、输出、前提假设与初始化**：
  - 隐式输入：待编码原始数据样本 $\mathbf{x}_0 \sim q(\mathbf{x}_0)$、固定前向分布 $q(\mathbf{x}_T \mid \mathbf{x}_0)$ 与条件后验 $q(\mathbf{x}_t \mid \mathbf{x}_{t+1}, \mathbf{x}_0)$（由 Eq. (4) 与 Eq. (6)–(7) 闭式给出）、收发双方共享的先验 $p(\mathbf{x}_T)$ 与训练好的反向模型 $p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})$ 及离散解码器 $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$。
  - 核心前置假设：假设可调用一个理想随机编码原语（如 minimal random coding），能在仅接收端预先知道分布 $p$ 的条件下，以平均约 $D_{\mathrm{KL}}(q(\mathbf{x}) \parallel p(\mathbf{x}))$ 比特的码长发送来自任意分布 $q(\mathbf{x})$ 的一个随机样本 $\mathbf{x} \sim q(\mathbf{x})$。
  - 输出：依次发送至接收端的隐变量比特流，按时间逆序传递 $\mathbf{x}_T, \mathbf{x}_{T-1}, \dots, \mathbf{x}_1, \mathbf{x}_0$。
- **逐行步骤详解（第 1–5 行）**：
  - 第 1 行 `Send` $\mathbf{x}_T \sim q(\mathbf{x}_T \mid \mathbf{x}_0)$ `using` $p(\mathbf{x}_T)$：发送端按 Eq. (4) 的前向边际分布采样顶层隐变量 $\mathbf{x}_T$，并以共享先验 $p(\mathbf{x}_T)$ 为参考分布发送，平均消耗约 $D_{\mathrm{KL}}(q(\mathbf{x}_T \mid \mathbf{x}_0) \parallel p(\mathbf{x}_T)) = L_T$ 比特。
  - 第 2 行 `for` $t = T - 1, \dots, 2, 1$ `do`：按时间步从 $T - 1$ 递减至 $1$ 遍历全部中间隐变量（共 $T - 1$ 步）。
  - 第 3 行 `Send` $\mathbf{x}_t \sim q(\mathbf{x}_t \mid \mathbf{x}_{t+1}, \mathbf{x}_0)$ `using` $p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})$：利用已发送给接收端的 $\mathbf{x}_{t+1}$ 与发送端独有的原始样本 $\mathbf{x}_0$，按 Eq. (6)–(7) 闭式高斯后验采样 $\mathbf{x}_t$，并以共享反向条件分布 $p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})$ 为先验编码发送，平均消耗约 $D_{\mathrm{KL}}(q(\mathbf{x}_t \mid \mathbf{x}_{t+1}, \mathbf{x}_0) \parallel p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})) = L_t$ 比特。
  - 第 4 行 `end for`：结束中间隐变量传输循环，此时接收端已完整掌握 $\mathbf{x}_1$，累计传输码长约等于 $L_1 + \dots + L_T$（即 Section 4.3 定义的“码率”）。
  - 第 5 行 `Send` $\mathbf{x}_0$ `using` $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$：最后使用离散概率解码器 Eq. (13) 配合常规熵编码无损发送离散样本 $\mathbf{x}_0$，平均消耗 $-\log p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1) = L_0$ 比特（即 Section 4.3 定义的“失真”对应的残留比特）。
- **循环、边界与符号核对**：注意循环变量在此处以 $t$ 标示接收的目标状态 $\mathbf{x}_t$（从 $T - 1$ 到 $1$），其条件状态为 $\mathbf{x}_{t+1}$，这与 Eq. (5) 中 $t$ 从 $T$ 到 $2$ 写为 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)$ 完全等价（仅做了一次下标平移 $t \leftarrow t - 1$）。全部发送步骤的期望总码长精确等于 Eq. (5) 的 $L$。
- **下游作用、正确性与边界**：Algorithm 3 与 Algorithm 4 共同赋予变分界 Eq. (5) 严格的渐进通信语义，直接衍生出 Fig. 5 与 Table 4 的率失真评估。但必须严格强调 Appendix Extra information 给出的边界声明：<font color="#ff0000">Algorithm 3 仅为理论概念验证而非实用压缩算法</font>，因为 minimal random coding 在高维图像空间上不可计算（计算复杂度随 KL 散度呈指数增长）。
<a id="algorithm4"></a>
#### Algorithm4:
- **编号、原题名、章节与目的**：`Algorithm 4 Receiving`，位于 `4.3 Progressive coding`（与 Algorithm 3 并排）。目的是作为 Algorithm 3 的对称接收端，仅利用共享模型 $p_\theta$ 逐步还原 $\mathbf{x}_T, \dots, \mathbf{x}_0$，并在任意中间时刻 $t$ 支持渐进有损重建。
- **输入、输出、参数与初始化**：
  - 隐式输入：来自 Algorithm 3 的比特流、收发双方预先共享的标准高斯先验 $p(\mathbf{x}_T)$、反向条件分布 $p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})$（$t = T-1, \dots, 1$）以及末步离散解码器 $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$；接收端事先**不知道** $\mathbf{x}_0$ 及任何条件于 $\mathbf{x}_0$ 的分布 $q$。
  - 输出：最终无损还原的原始样本 $\mathbf{x}_0$（及传输途中随时可得的中间隐变量 $\mathbf{x}_t$ 与由 Eq. (15) 算出的渐进估计 $\hat{\mathbf{x}}_0$）。
- **逐行步骤详解（第 1–5 行）**：
  - 第 1 行 `Receive` $\mathbf{x}_T$ `using` $p(\mathbf{x}_T)$：接收端借助共享先验 $p(\mathbf{x}_T)$ 解码恢复出与发送端一致的顶层隐变量 $\mathbf{x}_T$。
  - 第 2 行 `for` $t = T - 1, \dots, 1, 0$ `do`：按时间步从 $T - 1$ 递减至 $0$ 循环（注意此处下界直接包含 $t = 0$，将 Algorithm 3 的第 2–4 行与第 5 行合并入同一循环，共 $T$ 步）。
  - 第 3 行 `Receive` $\mathbf{x}_t$ `using` $p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})$：基于上一轮已解码得到的 $\mathbf{x}_{t+1}$ 计算条件分布 $p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})$，并据此解码出当前状态 $\mathbf{x}_t$。在任意时刻 $t$ 完成接收后，接收端已完整持有 $\mathbf{x}_t$，可立即按 Eq. (15) 计算渐进估计 $\hat{\mathbf{x}}_0 = (\mathbf{x}_t - \sqrt{1 - \bar\alpha_t}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t)) / \sqrt{\bar\alpha_t}$ 而无需等待后续比特到达。
  - 第 4 行 `end for`：当 $t = 0$ 完成时结束循环，此时已利用 $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$ 恢复出精确离散样本 $\mathbf{x}_0$。
  - 第 5 行 `return` $\mathbf{x}_0$：返回最终无损还原的 $\mathbf{x}_0$。
- **循环、边界与依赖核对**：$t \ge 1$ 时第 3 行调用连续高斯转移核 $p_\theta(\mathbf{x}_t \mid \mathbf{x}_{t+1})$ 配合随机编码接收，$t = 0$ 时同一记号 $p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)$ 切换为离散概率质量函数 Eq. (13) 配合无损熵解码；算法伪代码简洁地将两者统一写在第 3 行中。此外，若接收端不采用发送端传来的真实比特，而是自行输入随机比特，该接收过程便直接退化为 Section 4.3 所述的“渐进无条件生成”。
- **下游作用、正确性与边界**：Algorithm 4 完整闭环了渐进解压解释并直接支撑 Eq. (15)、Fig. 5 与 Table 4 的中间时刻失真度量；但与 Algorithm 3 相同，受限于 minimal random coding 在高维上的计算不可行性，目前仅具理论解释价值而不具备工程部署条件。
## 8.Experiments
Section 4（*Experiments*）在 CIFAR10（$32 \times 32$）、CelebA-HQ（$256 \times 256$）与 LSUN（Bedroom / Church / Cat，$256 \times 256$）上全面验证 DDPM 的样本质量、参数化与目标函数消融、渐进有损编码及隐空间插值，同时引入 3 条正文数学关系（Eqs. (15)–(16) 及 Section 4.4 隐空间插值式）。
<font color="#ff0000">实验全局设置（Section 4 引言段）：</font> 作者在全部实验中统一设定总扩散步数 $T = 1000$，使其采样期神经网络评估次数与早期扩散模型（Sohl-Dickstein et al., 2015）及 NCSN（Song & Ermon, 2019）保持可比。前向方差固定为从 $\beta_1 = 10^{-4}$ 线性递增至 $\beta_T = 0.02$ 的常量调度：该取值相对于线性缩放到 $[-1, 1]$ 的像素数据足够小，从而满足前向与逆向马尔可夫链具有相同条件高斯函数形式的理论前提；同时将终点信噪比压至极低（实验中 $L_T = D_{\mathrm{KL}}(q(\mathbf{x}_T \mid \mathbf{x}_0) \parallel \mathcal{N}(\mathbf{0}, \mathbf{I})) \approx 10^{-5}$ bits/dim）。网络骨干采用类似未掩码 PixelCNN++ 的 U-Net（基于 Wide ResNet），全程用 GroupNorm 替代 WeightNorm；全部 $T$ 个时间步共享同一套网络参数，时间步 $t$ 通过 Transformer 正弦位置编码注入各残差块，并在 $16 \times 16$ 特征图分辨率处引入自注意力块（完整架构与训练超参详述见后文第 10 节 Appendix B）。
<font color="#ff0000">4.1 Sample quality（样本质量评测）：</font>
本小节汇报无条件图像生成的核心定量与定性证据：
- 在无条件 CIFAR10 上（详见 [Table1 精读](#table1)），使用简化目标训练的 `Ours (L_{\mathrm{simple}})` 取得 Inception Score $9.46 \pm 0.11$ 与训练集 FID $3.17$，在无条件设定下优于当时已发表的大多数生成模型（甚至超过 BigGAN 等多款类别条件模型）；作者同时补充按测试集计算的 FID 为 $5.24$，依然优于文献中许多相对训练集计算的 FID 结果。
- 目标函数权衡验证：使用真实变分界 $L$（固定各向同性 $\boldsymbol{\Sigma}$）训练能获得更低的无损码长（测试集 $\le 3.70$ bits/dim，对比 $L_{\mathrm{simple}}$ 的 $\le 3.75$ bits/dim），符合变分上界直接优化似然的预期；而简化目标 $L_{\mathrm{simple}}$ 则在样本质量上实现跃升（FID 由 $13.51$ 降至 $3.17$）。
- 高分辨率视觉与定量扩展：正文通过 [Fig1 精读](#fig1)（CelebA-HQ $256 \times 256$ 与 CIFAR10）、[Fig3 精读](#fig3)（LSUN Church，FID $= 7.89$）与 [Fig4 精读](#fig4)（LSUN Bedroom 大模型，FID $= 4.90$）展示多尺度生成效果，完整 LSUN 定量对比见 [Table3 精读](#table3)，更多无筛选样本见后文第 11 节 Appendix D。
<font color="#ff0000">4.2 Reverse process parameterization and training objective ablation（逆过程参数化与训练目标消融）：</font>
本小节围绕 [Table2 精读](#table2) 检验 Section 3.2 的三项设计决策，核心实证结论有三点：第一，直接预测前向后验均值 $\tilde{\boldsymbol{\mu}}$ 的基线只有在配合真实变分界 $L$ 时才能有效工作，一旦改为类似 Eq. (14) 的无权均方误差 $\|\tilde{\boldsymbol{\mu}} - \tilde{\boldsymbol{\mu}}_\theta\|^2$ 便直接训练不稳定并崩溃；第二，将可学习对角协方差 $\boldsymbol{\Sigma}_\theta(\mathbf{x}_t)$ 纳入真实变分界 $L$ 优化，在两种均值参数化下均导致训练不稳定或样本质量显著退化（$\tilde{\boldsymbol{\mu}}$ 组 FID 从 $13.22$ 恶化至 $23.69$，$\boldsymbol{\epsilon}$ 组直接崩溃）；第三，本文提出的 $\boldsymbol{\epsilon}$-预测在真实变分界 + 固定方差下与 $\tilde{\boldsymbol{\mu}}$-预测表现相近（FID $13.51$ vs. $13.22$），唯独与简化无权目标 $L_{\mathrm{simple}}$ 结合时才激发出质变（FID 降至 $3.17$、IS 升至 $9.46 \pm 0.11$）。可见高样本质量来源于“固定各向同性方差 + $\boldsymbol{\epsilon}$-预测 + 简化重加权目标”的协同组合。
<font color="#ff0000">4.3 Progressive coding（渐进编码、渐进生成与广义自回归联系）：</font>
本小节从信息论与压缩视角回答核心困惑：“为何 DDPM 拥有顶尖样本质量，却在无损对数似然上落后于自回归模型？”全节分四层推进并引入 Eqs. (15)–(16)：
- <font color="#ff0000">无损码长、泛化性与率失真拆分：</font> 由 [Table1 精读](#table1) 可见，DDPM 训练集与测试集无损码长之差不超过 $0.03$ bits/dim（$3.70$ vs. $3.69$；$3.75$ vs. $3.72$），与其他似然型模型差距相当，表明模型未出现严重过拟合（并由 [Fig12 精读](#fig12) 与 [Fig15 精读](#fig15) 的最近邻检索佐证）。尽管该码长优于 EBM 和分数匹配文献中经 AIS 估计得到的较大数值，但显著弱于 Sparse Transformer（$2.80$ bits/dim）。作者据此把变分界 Eq. (5) 的 $L_1 + \dots + L_T$ 视作码率（rate）、$L_0$ 视作失真（distortion）：在样本质量最优的 CIFAR10 模型上，码率为 $1.78$ bits/dim，失真项 $L_0$ 高达 $1.97$ bits/dim，而该 $L_0$ 仅对应 $[0, 255]$ 像素尺度上 RMSE $= 0.95$ 的微小误差，说明超过一半的无损编码比特耗费在人眼难以察觉的像素级细节上。
- <font color="#ff0000">渐进有损压缩与单步干净图像估计（Section 4.3 Eq. (15)，推导式）：</font> 作者构造与 Eq. (5) 逐项同构的发送与接收协议（详见 [Algorithm3 精读](#algorithm3) 与 [Algorithm4 精读](#algorithm4)），假设存在理想随机编码原语（如 minimal random coding），可用平均约 $D_{\mathrm{KL}}(q(\mathbf{x}) \parallel p(\mathbf{x}))$ 比特发送样本 $\mathbf{x} \sim q(\mathbf{x})$。在任意中间时刻 $t$，接收端已完整掌握 $\mathbf{x}_t$，可立即输出如下渐进重建估计 Eq. (15)：
$$
\mathbf{x}_0 \approx \hat{\mathbf{x}}_0 = \left(\mathbf{x}_t - \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}_\theta(\mathbf{x}_t)\right) / \sqrt{\bar{\alpha}_t}
$$
  - 定位、推导与符号核对：起点为 Eq. (4) 的前向重参数化关系 $\mathbf{x}_t = \sqrt{\bar{\alpha}_t}\mathbf{x}_0 + \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}$。因 $\bar{\alpha}_t \in (0, 1)$ 恒成立，两边移项并除以 $\sqrt{\bar{\alpha}_t}$ 得精确恒等式 $\mathbf{x}_0 = (\mathbf{x}_t - \sqrt{1 - \bar{\alpha}_t}\boldsymbol{\epsilon}) / \sqrt{\bar{\alpha}_t}$；推理与解码时真实噪声 $\boldsymbol{\epsilon}$ 未知，以网络预测 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$ 代入即得 Eq. (15)（原文此处将 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t)$ 简记为 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t)$，省略第二参数 $t$）。从统计最优性看，当网络最小化均方误差 $L_{\mathrm{simple}}$ 达到最优解 $\boldsymbol{\epsilon}_\theta(\mathbf{x}_t, t) = \mathbb{E}[\boldsymbol{\epsilon} \mid \mathbf{x}_t]$ 时，线性性推出 $\hat{\mathbf{x}}_0 = \mathbb{E}[\mathbf{x}_0 \mid \mathbf{x}_t]$，即最小均方误差（MMSE）后验均值估计。
  - 评估指标与边界：在每个时刻 $t$，作者用均方根误差 $\sqrt{\|\mathbf{x}_0 - \hat{\mathbf{x}}_0\|^2 / D}$（并线性映射至 $[0, 255]$ 像素尺度）度量失真，用截至时刻 $t$ 累计收到的比特数度量码率，在 CIFAR10 测试集上绘得 [Fig5 精读](#fig5) 并于 [Table4 精读](#table4) 列出关键数值。作者明确说明随机解码 $\mathbf{x}_0 \sim p_\theta(\mathbf{x}_0 \mid \mathbf{x}_t)$ 同样合法，但因难以度量确定性失真而未在率失真曲线中采用；且附录 Extra information 明确界定该渐进压缩方案仅作概念验证，高维下尚不可工程实现。
- <font color="#ff0000">渐进生成与概念压缩线索：</font> 若将渐进解压的输入替换为纯随机比特，即在 [Algorithm2 精读](#algorithm2) 采样循环的每一步同步按 Eq. (15) 计算 $\hat{\mathbf{x}}_0$，便得到渐进无条件生成过程。定性轨迹（[Fig6 精读](#fig6) 及 Appendix D Fig. 14）与定量曲线（[Fig10 精读](#fig10)）共同呈现“大尺度图像特征先出现、局部纹理细节后补齐”的规律；而冻结中间隐变量 $\mathbf{x}_t$ 进行多次独立随机采样的分叉实验（[Fig7 精读](#fig7)）表明：$t$ 较小时除细微纹理外其余内容全部锁定，$t$ 较大（如 $t = 750$）时即使肉眼看不出轮廓，隐变量仍已编码性别、发型、墨镜等大尺度高层属性，呈现 Gregor et al.（2016）所称“概念压缩（conceptual compression）”的线索。
- <font color="#ff0000">与自回归解码的严格数学联系（Section 4.3 Eq. (16)，推导式）：</font> 作者指出变分界 Eq. (5) 存在另一条等价改写形式 Eq. (16)（完整 4 步推导见后文第 9 节 Appendix A Eqs. (23)–(26)）：
$$
L = D_{\mathrm{KL}}(q(\mathbf{x}_T) \,\|\, p(\mathbf{x}_T)) + \mathbb{E}_q\!\left[\sum_{t \ge 1} D_{\mathrm{KL}}(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t) \,\|\, p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t))\right] + H(\mathbf{x}_0)
$$
  - 符号、条件与性质说明：式中 $q(\mathbf{x}_t)$ 为第 $t$ 步边际前向分布，$q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 为不条件于 $\mathbf{x}_0$ 的真实边际后验，$H(\mathbf{x}_0) = \mathbb{E}_q[-\log q(\mathbf{x}_0)]$ 为数据分布 $q(\mathbf{x}_0)$ 的香农熵（或连续微分熵）。因 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 涉及对未知数据分布积分而不可解析计算，Eq. (16) 不用于训练，但用于揭示扩散模型与自回归模型的包含关系。
  - 退化为标准自回归模型的严格构造：令扩散步数等于数据维度 $T = D$；定义确定性坐标掩码前向过程，使 $q(\mathbf{x}_t \mid \mathbf{x}_0)$ 将全部概率质量放在“把 $\mathbf{x}_0$ 的前 $t$ 个坐标掩去”的状态上（即单步 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$ 恰掩去第 $t$ 个坐标）；令先验 $p(\mathbf{x}_T)$ 将全部概率质量放在空白图像上，此时 $q(\mathbf{x}_T) = p(\mathbf{x}_T)$ 故 $D_{\mathrm{KL}}(q(\mathbf{x}_T) \parallel p(\mathbf{x}_T)) = 0$；再假定逆向转移 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 具备充分条件表达能力。在此设定下，最小化 $D_{\mathrm{KL}}(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t) \parallel p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t))$ 严格迫使 $p_\theta$ 原样复制已观测的第 $t + 1, \dots, T$ 个坐标，并在给定这些坐标的条件下预测第 $t$ 个坐标——这正是标准的逐像素自回归模型训练。
  - 理论诠释与推测边界：据此，高斯扩散模型 Eq. (2) 可被严格解释为沿着一种“无法通过重排数据坐标表达的广义比特顺序”执行的自回归模型；并且高斯扩散长度 $T$ 摆脱了 $T = D$ 的束缚（本文在 $32 \times 32 \times 3 = 3072$ 与 $256 \times 256 \times 3 = 196608$ 维图像上均只需 $T = 1000$），可按需缩短换取更快采样或加长换取更强表达力。需明确区分证明与推测：上述坐标掩码特例属于严格数学构造，而作者关于“高斯噪声对图像比掩码噪声更自然从而带来更优归纳偏置”的论断在文中明确标为推测（"we speculate"），尚无受控掩码-高斯同架构消融直接证实。
<font color="#ff0000">4.4 Interpolation（隐空间语义插值与段内公式精读）：</font>
本小节展示将固定前向过程 $q$ 用作随机编码器、逆向过程 $p_\theta$ 用作流形投影解码器的隐空间插值能力，包含 1 组核心段内数学关系（`Eq4.4-interp`）：
- 定位、原文表达式与笔误核查：位于 Section 4.4 首句。给定两幅真实源图像 $\mathbf{x}_0, \mathbf{x}'_0 \sim q(\mathbf{x}_0)$，作者依次写为随机编码 $\mathbf{x}_t, \mathbf{x}'_t \sim q(\mathbf{x}_t \mid \mathbf{x}_0)$、线性插值 $\bar{\mathbf{x}}_t = (1 - \lambda)\mathbf{x}_0 + \lambda \mathbf{x}'_0$ 以及逆向解码 $\bar{\mathbf{x}}_0 \sim p(\mathbf{x}_0 \mid \bar{\mathbf{x}}_t)$。经逐字回查本地 PDF 与 arXiv TeX 源码，需明确标注三处记号细节与一处显著印刷笔误：
  1. 编码记号 $\mathbf{x}_t, \mathbf{x}'_t \sim q(\mathbf{x}_t \mid \mathbf{x}_0)$ 为紧凑简写，实际含义是两幅源图像分别经过 Eq. (4) 前向扩散 $t$ 步，即 $\mathbf{x}_t \sim q(\mathbf{x}_t \mid \mathbf{x}_0)$ 且 $\mathbf{x}'_t \sim q(\mathbf{x}_t \mid \mathbf{x}'_0)$；
  2. 原文将插值式印作 $\bar{\mathbf{x}}_t = (1 - \lambda)\mathbf{x}_0 + \lambda \mathbf{x}'_0$，<font color="#ff0000">此处存在明显的下标印刷笔误</font>——结合同句前后文字（"decoding the linearly interpolated latent $\bar{\mathbf{x}}_t$"、"linearly interpolating corrupted versions of the source images"）以及 [Fig8 精读](#fig8) 左图流形示意图，实际执行的是含噪隐变量间的线性插值：
$$
\bar{\mathbf{x}}_t = (1 - \lambda)\mathbf{x}_t + \lambda \mathbf{x}'_t, \qquad \lambda \in [0, 1]
$$
  3. 解码式 $\bar{\mathbf{x}}_0 \sim p(\mathbf{x}_0 \mid \bar{\mathbf{x}}_t)$ 省略了模型参数下标 $\theta$，实际指从训练好的逆过程 $p_\theta(\mathbf{x}_0 \mid \bar{\mathbf{x}}_t)$（自时刻 $t$ 递减至 $1$ 运行 [Algorithm2 精读](#algorithm2)）采样解码。
- 实验设置、效果与失败边界：为使同一插值序列保持连续变化，作者对不同权重 $\lambda$ 固定同一份前向采样噪声，确保 $\mathbf{x}_t$ 与 $\mathbf{x}'_t$ 固定不变。在 CelebA-HQ $256 \times 256$ 上取 $t = 500$（[Fig8 精读](#fig8)），模型先通过逆向去噪消除像素混合重影，产出高保真源图重建（`Rec.`）并平滑过渡姿态、肤色、发型、表情与背景；但作者坦承墨镜等局部离散配饰（eyewear）无法平滑过渡。进一步扫描扩散步数 $t \in \{0, 125, \dots, 1000\}$（[Fig9 精读](#fig9)）表明，$t$ 越大破坏的源图细节越多、插值粒度越粗且多样性越强，直至 $t = 1000$ 源信息完全湮没、全部插值点退化为独立新样本。

## 9.Appendix Extra Information and Extended Derivations
本节完整覆盖原文附录 *Extra information*（无编号附录首节）与 *Appendix A Extended derivations*，重点核对高分辨率定量表、概念验证边界及两条核心变分界的全部逐行数学推导（Eqs. (17)–(26)）。
<font color="#ff0000">Extra information（LSUN 定量补充与渐进压缩边界声明）：</font>
- <font color="#ff0000">LSUN</font> $256 \times 256$ <font color="#ff0000">基准补充：</font> 给出完整 LSUN Bedroom、LSUN Church 与 LSUN Cat 的 FID 对比（详见 [Table3 精读](#table3)），并注明表中带星号 $^*$ 的基线成绩（StyleGAN 在 Church 上的 $4.21^*$ 与 Cat 上的 $8.53^*$）引用自 StyleGAN2 论文复测报告，其余分数取自各自原作者论文。
- <font color="#ff0000">渐进有损压缩的概念验证边界：</font> 作者在此明确做出严谨方法学限定——Section 4.3 的有损压缩论证<font color="#ff0000">仅是概念验证（proof of concept）</font>，原因在于 [Algorithm3 精读](#algorithm3) 与 [Algorithm4 精读](#algorithm4) 依赖 minimal random coding（Havasi et al., 2018）一类的理想随机编码原语，而该过程在高维图像空间上计算不可行；因此这两个算法旨在为 Sohl-Dickstein et al.（2015）的变分界 Eq. (5) 提供信息论压缩诠释，而非可直接部署的实用图像压缩系统。同处附出无条件 CIFAR10 测试集 10 个代表时刻的精确率失真对照表（详见 [Table4 精读](#table4)）。
<font color="#ff0000">Appendix A Extended derivations（两条变分界的完整逐行推导）：</font>
本附录补充正文 Eqs. (5) 与 (16) 的完整代数推导链，严格不引入任何新符号。
<font color="#ff0000">1. 降方差变分界 Eq. (5) 的逐行推导（Appendix A Eqs. (17)–(22)，引用自 Sohl-Dickstein et al., 2015）：</font>
原文给出 6 行连续等式（Eqs. (17)–(22)）：
$$
L = \mathbb{E}_q\!\left[-\log \frac{p_\theta(\mathbf{x}_{0:T})}{q(\mathbf{x}_{1:T} \mid \mathbf{x}_0)}\right]
$$
$$
= \mathbb{E}_q\!\left[-\log p(\mathbf{x}_T) - \sum_{t \ge 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_t \mid \mathbf{x}_{t-1})}\right]
$$
$$
= \mathbb{E}_q\!\left[-\log p(\mathbf{x}_T) - \sum_{t > 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_t \mid \mathbf{x}_{t-1})} - \log \frac{p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)}{q(\mathbf{x}_1 \mid \mathbf{x}_0)}\right]
$$
$$
= \mathbb{E}_q\!\left[-\log p(\mathbf{x}_T) - \sum_{t > 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)} \cdot \frac{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}{q(\mathbf{x}_t \mid \mathbf{x}_0)} - \log \frac{p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)}{q(\mathbf{x}_1 \mid \mathbf{x}_0)}\right]
$$
$$
= \mathbb{E}_q\!\left[-\log \frac{p(\mathbf{x}_T)}{q(\mathbf{x}_T \mid \mathbf{x}_0)} - \sum_{t > 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)} - \log p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)\right]
$$
$$
= \mathbb{E}_q\!\left[D_{\mathrm{KL}}(q(\mathbf{x}_T \mid \mathbf{x}_0) \,\|\, p(\mathbf{x}_T)) + \sum_{t > 1} D_{\mathrm{KL}}(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) \,\|\, p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)) - \log p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)\right]
$$
逐行推导依据核对：
- Eq. (17) $\to$ Eq. (18)：代入 Eqs. (1)–(2) 的马尔可夫分解 $p_\theta(\mathbf{x}_{0:T}) = p(\mathbf{x}_T)\prod_{t=1}^T p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 与 $q(\mathbf{x}_{1:T} \mid \mathbf{x}_0) = \prod_{t=1}^T q(\mathbf{x}_t \mid \mathbf{x}_{t-1})$，将对数乘积拆分为求和（$\sum_{t \ge 1}$ 即 $t = 1, \dots, T$）。
- Eq. (18) $\to$ Eq. (19)：将求和中 $t = 1$ 一项 $-\log\frac{p_\theta(\mathbf{x}_0 \mid \mathbf{x}_1)}{q(\mathbf{x}_1 \mid \mathbf{x}_0)}$ 单独分离出来，保留 $t > 1$（即 $t = 2, \dots, T$）在求和内，从而保证后文分母 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)$ 在 $t \ge 2$ 时恒为非退化连续密度。
- Eq. (19) $\to$ Eq. (20)：对全部 $t > 1$，先利用前向马尔可夫性 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1}) = q(\mathbf{x}_t \mid \mathbf{x}_{t-1}, \mathbf{x}_0)$，再应用条件于 $\mathbf{x}_0$ 的贝叶斯法则 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1}, \mathbf{x}_0) = q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)\frac{q(\mathbf{x}_t \mid \mathbf{x}_0)}{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}$，取倒数代入分母得 $\frac{1}{q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)} \cdot \frac{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}{q(\mathbf{x}_t \mid \mathbf{x}_0)}$。
- Eq. (20) $\to$ Eq. (21)：拆分乘积的对数，其中附加项 $-\sum_{t=2}^T \log \frac{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}{q(\mathbf{x}_t \mid \mathbf{x}_0)} = -\log\prod_{t=2}^T \frac{q(\mathbf{x}_{t-1} \mid \mathbf{x}_0)}{q(\mathbf{x}_t \mid \mathbf{x}_0)} = -\log\frac{q(\mathbf{x}_1 \mid \mathbf{x}_0)}{q(\mathbf{x}_T \mid \mathbf{x}_0)} = \log q(\mathbf{x}_T \mid \mathbf{x}_0) - \log q(\mathbf{x}_1 \mid \mathbf{x}_0)$ 发生望远镜裂项相消；其中 $-\log q(\mathbf{x}_1 \mid \mathbf{x}_0)$ 与 Eq. (19) 末项分母的 $+\log q(\mathbf{x}_1 \mid \mathbf{x}_0)$ 精确抵消，而 $+\log q(\mathbf{x}_T \mid \mathbf{x}_0)$ 并入首项构成 $-\log\frac{p(\mathbf{x}_T)}{q(\mathbf{x}_T \mid \mathbf{x}_0)}$。
- Eq. (21) $\to$ Eq. (22)：利用全期望（迭代期望）法则，先分别在给定 $\mathbf{x}_0$ 下对 $\mathbf{x}_T \sim q(\mathbf{x}_T \mid \mathbf{x}_0)$ 取条件期望得 $D_{\mathrm{KL}}(q(\mathbf{x}_T \mid \mathbf{x}_0) \parallel p(\mathbf{x}_T))$，以及在给定 $(\mathbf{x}_0, \mathbf{x}_t)$ 下对 $\mathbf{x}_{t-1} \sim q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0)$ 取条件期望得 $D_{\mathrm{KL}}(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t, \mathbf{x}_0) \parallel p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t))$，精确还原正文 Eq. (5)（精确恒等式，要求各前向与逆向高斯密度支集一致）。
<font color="#ff0000">2. 自回归等价变分界 Eq. (16) 的逐行推导（Appendix A Eqs. (23)–(26)）：</font>
原文给出 4 行连续等式（Eqs. (23)–(26)）：
$$
L = \mathbb{E}_q\!\left[-\log p(\mathbf{x}_T) - \sum_{t \ge 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_t \mid \mathbf{x}_{t-1})}\right]
$$
$$
= \mathbb{E}_q\!\left[-\log p(\mathbf{x}_T) - \sum_{t \ge 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)} \cdot \frac{q(\mathbf{x}_{t-1})}{q(\mathbf{x}_t)}\right]
$$
$$
= \mathbb{E}_q\!\left[-\log \frac{p(\mathbf{x}_T)}{q(\mathbf{x}_T)} - \sum_{t \ge 1}\log \frac{p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t)}{q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)} - \log q(\mathbf{x}_0)\right]
$$
$$
= D_{\mathrm{KL}}(q(\mathbf{x}_T) \,\|\, p(\mathbf{x}_T)) + \mathbb{E}_q\!\left[\sum_{t \ge 1} D_{\mathrm{KL}}(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t) \,\|\, p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t))\right] + H(\mathbf{x}_0)
$$
逐行推导依据核对：
- Eq. (23) $\to$ Eq. (24)：直接从 Eq. (18) 出发，本次不拆出 $t = 1$ 且不条件于 $\mathbf{x}_0$，直接对全部 $t \ge 1$ 应用无条件边际贝叶斯法则 $q(\mathbf{x}_t \mid \mathbf{x}_{t-1}) = q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)\frac{q(\mathbf{x}_t)}{q(\mathbf{x}_{t-1})}$ 并取倒数代入。
- Eq. (24) $\to$ Eq. (25)：对数拆分后的附加项 $-\sum_{t=1}^T \log\frac{q(\mathbf{x}_{t-1})}{q(\mathbf{x}_t)} = -\log\frac{q(\mathbf{x}_0)}{q(\mathbf{x}_T)} = \log q(\mathbf{x}_T) - \log q(\mathbf{x}_0)$ 再次发生望远镜裂项相消；其中 $+\log q(\mathbf{x}_T)$ 并入首项构成 $-\log\frac{p(\mathbf{x}_T)}{q(\mathbf{x}_T)}$，余下 $-\log q(\mathbf{x}_0)$。
- Eq. (25) $\to$ Eq. (26)：首项对 $q(\mathbf{x}_T)$ 求期望即 $D_{\mathrm{KL}}(q(\mathbf{x}_T) \parallel p(\mathbf{x}_T))$（不再需要外层 $\mathbb{E}_q$）；中间和式对每个 $t \ge 1$ 在给定 $\mathbf{x}_t$ 下先对 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 取条件期望化为 $D_{\mathrm{KL}}(q(\mathbf{x}_{t-1} \mid \mathbf{x}_t) \parallel p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t))$；末项 $\mathbb{E}_q[-\log q(\mathbf{x}_0)]$ 按定义即数据分布熵 $H(\mathbf{x}_0)$。该式直观显示 $L$ 的理论下界即为数据熵 $H(\mathbf{x}_0)$（当且仅当 $p(\mathbf{x}_T) = q(\mathbf{x}_T)$ 且每步 $p_\theta(\mathbf{x}_{t-1} \mid \mathbf{x}_t) = q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 时取等），但由于真实边际后验 $q(\mathbf{x}_{t-1} \mid \mathbf{x}_t)$ 不可解析获取，仅具理论分析价值（直接支撑 Section 4.3 自回归归约）。

## 10.Appendix Experimental Details and Related Work Discussion
本节完整覆盖 *Appendix B Experimental details* 与 *Appendix C Discussion on related work*，补齐复现所需的全部架构、算力、超参筛选、评测协议以及 DDPM 与 NCSN 的逐项机制对比。
<font color="#ff0000">Appendix B Experimental details（网络结构、算力耗时、超参与评测协议）：</font>
- <font color="#ff0000">网络架构与参数规模：</font>
  - 骨干基于 PixelCNN++（本质是以 Wide ResNet 为构建块的 U-Net），并将原 WeightNorm 替换为 GroupNorm 以简化实现。
  - 多尺度分辨率层级：$32 \times 32$ 图像模型使用 $4$ 个特征图分辨率层级（$32 \times 32$ 至 $4 \times 4$）；$256 \times 256$ 图像模型使用 $6$ 个分辨率层级。
  - 块配置与时间条件注入：每个分辨率层级设置 $2$ 个卷积残差块；在 $16 \times 16$ 分辨率的卷积残差块之间插入自注意力块（参考 PixelSNAIL）；扩散时间步 $t$ 通过 Transformer 正弦位置编码加性注入到每一个残差块中。
  - 模型参数量：CIFAR10 模型为 $35.7\text{M}$ 参数；标准 LSUN 与 CelebA-HQ 模型为 $114\text{M}$ 参数；作者另通过增加卷积通道（filter count）训练了一版约 $256\text{M}$ 参数的 LSUN Bedroom 大模型（即 Table 3 中的 `Ours (L_{\mathrm{simple}}, large)`）。
- <font color="#ff0000">硬件、吞吐速率与训练步数：</font>
  - 全部实验运行在 TPU v3-8（作者注明算力约等同于 $8$ 张 V100 GPU）。
  - CIFAR10（$32 \times 32$）：批大小 $128$，训练速度 $21$ 步/秒，训满 $800\mathrm{k}$ 步耗时 $10.6$ 小时；推理采样一批 $256$ 张图像需 $17$ 秒（约 $0.066$ 秒/张）。
  - CelebA-HQ / LSUN（$256 \times 256$）：批大小 $64$，训练速度 $2.2$ 步/秒；推理采样一批 $128$ 张图像需 $300$ 秒（约 $2.34$ 秒/张），直观暴露 $T = 1000$ 串行采样的推理成本瓶颈。
  - 各高分辨率模型训练步数：CelebA-HQ 为 $0.5\mathrm{M}$ 步、LSUN Bedroom（$114\mathrm{M}$）为 $2.4\mathrm{M}$ 步、LSUN Cat 为 $1.8\mathrm{M}$ 步、LSUN Church 为 $1.2\mathrm{M}$ 步、LSUN Bedroom 大模型（$256\mathrm{M}$）为 $1.15\mathrm{M}$ 步。
- <font color="#ff0000">超参数搜索与跨数据集迁移规则：</font> 除早期为适应显存约束调整模型尺寸外，几乎全部超参搜索均在 CIFAR10 上以样本质量为目标完成，随后直接迁移至其余数据集：
  1. 方差调度 $\beta_t$：在满足 $L_T \approx 0$ 的约束下从常数、线性、二次三种调度中筛选，选定线性调度 $\beta_1 = 10^{-4}$ 至 $\beta_T = 0.02$；$T = 1000$ 未做扫描。
  2. Dropout：在 CIFAR10 上扫描 $\{0.1, 0.2, 0.3, 0.4\}$ 选定 $0.1$；作者指出不加 dropout 时 CIFAR10 样本明显退化并出现类似无正则 PixelCNN++ 的过拟合伪影；其余高分辨率大数据集未做扫描直接设 dropout $= 0$。
  3. 数据增强：CIFAR10 对比有无随机水平翻转后确认翻转小幅提升样本质量；其余数据集除 LSUN Bedroom 外均启用随机水平翻转（原文未说明 Bedroom 关闭翻转的原因）。
  4. 优化器与学习率：早期对比 Adam 与 RMSProp 后选用标准默认超参的 Adam；CIFAR10 学习率未扫描设为 $2 \times 10^{-4}$，在 $256 \times 256$ 上因该学习率训练不稳定而下调至 $2 \times 10^{-5}$。
  5. 批大小与参数 EMA：批大小（CIFAR10 $128$、大图 $64$）及参数指数移动平均 EMA 衰减系数 $0.9999$ 均未做超参扫描。
- <font color="#ff0000">评测协议与方法学限制：</font> 最终模型仅执行<font color="#ff0000">单次训练</font>，在训练全程定期评估样本质量，最终报告的 IS、FID 与对数似然均取自<font color="#ff0000">全程最低 FID 对应的检查点</font>（这意味着存在一定检查点选择偏置，且全篇无多次随机种子重训的方差估计）。定量指标均基于 $50{,}000$ 张生成样本计算：CIFAR10 使用 OpenAI 官方代码算 IS、TTUR 官方代码算 FID；LSUN 使用 StyleGAN2 官方代码算 FID。数据加载采用 TensorFlow Datasets（CIFAR10、CelebA-HQ）与 StyleGAN 预处理脚本（LSUN），沿用生成模型文献标准划分。
<font color="#ff0000">Appendix C Discussion on related work（DDPM 与 NCSN / NCSNv2 的四项核心差异）：</font>
本附录深化 Section 5 的核心论点，逐点剖析 DDPM 在架构、前向过程、先验匹配与采样器训练范式上相比 Song & Ermon（2019, 2020）NCSN / NCSNv2 的四个微妙却关键的设计差异：
1. <font color="#ff0000">网络骨干与全层时间条件化：</font> DDPM 采用带 $16 \times 16$ 自注意力的 U-Net，并将 Transformer 正弦位置编码加性注入**每一层**残差块；而 NCSN 采用带空洞卷积的 RefineNet，且仅在归一化层（NCSNv1）或网络输出端（NCSNv2）注入噪声尺度条件。
2. <font color="#ff0000">方差保持型信号缩放：</font> DDPM 在每个前向步骤将上一时刻状态乘以缩放系数 $\sqrt{1 - \beta_t}$，确保加噪过程中隐变量总方差不会随步数膨胀，从而使神经网络输入尺度跨时间步保持一致；NCSN 省略了该缩放因子（纯叠加递增方差高斯噪声）。
3. <font color="#ff0000">彻底信号销毁与小步长高斯可逆性：</font> DDPM 的前向过程确保顶层近乎彻底销毁信号（$D_{\mathrm{KL}}(q(\mathbf{x}_T \mid \mathbf{x}_0) \parallel \mathcal{N}(\mathbf{0}, \mathbf{I})) \approx 0$），使采样先验与聚合后验严密对齐；同时 $\beta_t$ 取值极小，保障前向链可被条件高斯马尔可夫链准确逆转。这两点共同防止采样时的分布偏移；而 NCSN 并不满足这两项条件。
4. <font color="#ff0000">端到端变分训练采样器 vs. 事后手工调参采样器：</font> DDPM 类朗之万采样器（Algorithm 2）的全部系数（步长、信号校正与噪声尺度）均由前向方差 $\beta_t$ 严格推导得出，因此训练过程是用变分推断直接优化这条 $T$ 步采样链以匹配数据分布；相反，NCSN 的退火朗之万采样超参是在训练完成后手工设定的，训练目标本身并不直接保证采样器输出分布的质量指标。
（证据边界提示：Appendix C 四点均属机制层面的精准对比，其中并未在本文实验中做逐项隔离消融——例如把 RefineNet 换入 DDPM 或把 $\sqrt{1 - \beta_t}$ 缩放移入 NCSN——因此每项差异各自贡献了多少 FID 差距在本文中未单独量化。）

## 11.Appendix Samples and Supplementary Figures & Tables
本节完整覆盖 *Appendix D Samples* 的全部文本说明与大规模无筛选生成样图，并对全部 6 项已登记附录核心图表（`Table3`、`Table4`、`Fig9`、`Fig10`、`Fig12`、`Fig15`）逐一执行六步精读。
<font color="#ff0000">Appendix D 文本内容与无筛选样图组总览（Figs. 11, 13, 14, 16–19）：</font>
Appendix D 正文由三段组成：其一，`Additional samples` 指出 Figs. 11、13、16、17、18、19 展示 CelebA-HQ、CIFAR10 与 LSUN 模型的无筛选（uncurated）生成样本；其二，`Latent structure and reverse process stochasticity` 详述了正文 [Fig7 精读](#fig7) 的分叉采样协议——从单个标准高斯先验样本启动一条反向链，分别在 $t \in \{1000, 750, 500, 250\}$ 处分叉为多条独立反向采样分支，以剥离先验噪声 $\mathbf{x}_T$ 与过程朗之万随机噪声的作用，发现即便人眼完全看不出轮廓的 $\mathbf{x}_{750}$ 也已编码性别、发色、墨镜、饱和度、姿态与表情等高层属性；其三，`Coarse-to-fine interpolation` 说明改变前向扩散步数即可连续调节隐空间插值的语义粒度，对应下方 [Fig9 精读](#fig9)。经逐图核查 7 组纯样图网格，核心视觉证据与边界如下：
- `Fig. 11`（CelebA-HQ $256 \times 256$，$10 \times 10 = 100$ 张无筛选生成人脸）：绝大多数人脸在五官对称性、光照层次、皮肤质感与背景虚化上具备高保真度；少数无筛选边缘样本存在背景杂乱文字碎片、耳饰/发际线不对称或局部表情轻微扭曲，相比首页精选的 [Fig1 精读](#fig1) 更真实地反映模型分布尾部的质量波动。
- `Fig. 13`（无条件 CIFAR10，$20 \times 20 = 400$ 张无筛选样本）：高密度展示飞机、汽车、鸟、猫、鹿、狗、蛙、马、船、卡车全谱系自然图像，色彩与构图丰富且无模式坍塌迹象，[Fig1 精读](#fig1) 右面板即从此图裁切而来。
- `Fig. 14`（无条件 CIFAR10，$20$ 行 $\times 20$ 列渐进生成轨迹）：正文 [Fig6 精读](#fig6)（仅展示前 $4$ 行）的完整扩展版，覆盖全部 $20$ 条独立反向采样轨迹（包含飞机、鸟、蛙、鹿、狗、马、船、卡车、汽车等），一致验证每条轨迹均先定背景大色调与主体轮廓、后段仅锐化局部高频纹理。
- `Fig. 16`（LSUN Church，$2$ 行 $\times 5$ 张大图 $+ 9$ 行 $\times 10$ 张小图共 $100$ 张无筛选样本，FID $= 7.89$）：建筑类型与光照变化丰富，但多张样本明显带有商业图库版权水印（如第一行最右大图清晰可见水平镜像翻转的 shutterstock 水印与底部白边网址条），直接构成模型忠实拟合互联网抓取训练数据噪声的实证案例。
- `Fig. 17`（LSUN Bedroom 大模型 $256\text{M}$，FID $= 4.90$）与 `Fig. 18`（LSUN Bedroom 标准模型 $114\text{M}$，FID $= 6.36$）：两者同采用 $100$ 张（$10$ 大 $+ 90$ 小）无筛选排版，对比可见大模型在床体透视连贯性、灯具与窗户几何规整度及室内光影一致性上明显更稳健，而 $114\text{M}$ 小模型在复杂家具遮挡处更容易出现局部结构粘连。
- `Fig. 19`（LSUN Cat，$100$ 张无筛选样本，FID $= 19.75$）：大尺幅正面猫脸特写毛发纹理细腻，但在中远景及多姿态全身猫像中频繁出现肢体比例扭曲、背景人物畸变以及复现自互联网猫图集的粗体表情包文字与网站水印，直观解释了为何 LSUN Cat 在三个子集中 FID 最高。
下面按原文出现顺序对 6 项已登记附录核心图表展开六步精读：
<a id="table3"></a>
#### Table3:
- **位置与目的**：位于附录 *Extra information*（LSUN 段落），原题名为 FID scores for LSUN $256 \times 256$ datasets。用于补充正文 Section 4.1 与摘要对“LSUN $256 \times 256$ 样本质量与 ProgressiveGAN 相近”的定量依据。
- **读法与比较协议**：表格共 4 列（Model、LSUN Bedroom、LSUN Church、LSUN Cat），指标均为 $50{,}000$ 样本 FID（越低越好；本文模型使用 StyleGAN2 官方脚本计算，见 Appendix B）。表中粗体标注各数据集最优结果，破折号 `-` 表示该模型未在对应子集报告结果，上标星号 $^*$ 表示该数字取自 StyleGAN2 论文复测基线（而非 StyleGAN 原文），其余由原作者报告。
- **逐组展开（核心对比，不复刻原表）**：
  - 基线 GAN 组：ProgressiveGAN 在 Bedroom / Church / Cat 上分别取得 FID $8.34$ / $6.42$ / $37.52$；StyleGAN 分别取得 $\mathbf{2.65}$ / $4.21^*$ / $8.53^*$；StyleGAN2 在 Church 与 Cat 上进一步压低至 $\mathbf{3.86}$ 与 $\mathbf{6.93}$（Bedroom 为 `-`）。
  - 本文 DDPM 组：标准 $114\text{M}$ 模型 `Ours (L_{\mathrm{simple}})` 在 Bedroom / Church / Cat 上取得 $6.36$ / $7.89$ / $19.75$；扩容至约 $256\text{M}$ 参数的 `Ours (L_{\mathrm{simple}}, large)` 在 Bedroom 上将 FID 进一步降至 $4.90$（Church 与 Cat 为 `-`）。
- **趋势与异常**：在 3 个子集中，DDPM 在 Bedroom（$4.90$、$6.36$ vs. $8.34$）与 Cat（$19.75$ vs. $37.52$）上大幅领先 ProgressiveGAN，但在 Church（$7.89$ vs. $6.42$）上略落后 $1.47$；同时在全部 3 个子集上均明显落后于 StyleGAN / StyleGAN2（尤其在复杂非刚体类别 Cat 上，$19.75$ 对比 StyleGAN2 的 $6.93$ 存在近三倍差距）。Bedroom 扩容从 $114\text{M}$ 增至 $256\text{M}$ 即换来 $1.46$ FID 下降，提示扩散模型在高分辨率上仍处于容量受限区间。
- **正文对应**：直接支撑摘要第 4 句、Section 4.1 及 [Fig3 精读](#fig3)、[Fig4 精读](#fig4)，并呼应 Appendix D Figs. 16–19 的无筛选视觉表现。
- **结论与边界**：Table 3 证实 DDPM 在 $256 \times 256$ 自然场景上已达到与 ProgressiveGAN 相当的量级，但尚未在高分辨率 FID 上追平同期顶级 StyleGAN2，且大容量变体仅在 Bedroom 单一子集上验证。
<a id="table4"></a>
#### Table4:
- **位置与目的**：位于附录 *Extra information*（Progressive compression 段落下方），原题名为 Unconditional CIFAR10 test set rate-distortion values (accompanies Fig. 5)。为正文 [Fig5 精读](#fig5) 的连续散点曲线提供 10 个等距时间节点的精确 5 位小数数值。
- **读法**：全表 3 列——Reverse process time ($T - t + 1$)（从 $1000$ 递减至 $100$，步长 $100$）、Rate (bits/dim)（截至该步接收端累计收到的比特数）、Distortion (RMSE $[0, 255]$)（由 Eq. (15) 一步估计 $\hat{\mathbf{x}}_0$ 与真实 $\mathbf{x}_0$ 在 $[0, 255]$ 像素尺度上算出的均方根误差）。需注意首列表头写为 $T - t + 1$（范围 $1$ 至 $1000$），与 Fig. 5 横轴标签 $T - t$ 相差 $1$ 的离散索引写法。
- **逐区间展开**：
  - 极早期区间（$100 \to 400$ 步）：码率几乎为零（$0.00000$、$0.00013$、$0.00081$、$0.00282$ bits/dim），但失真 RMSE 已从起步时的 $88.44$（第 $1$ 步，见 Fig. 5）迅速降至 $67.60125 \to 60.97170 \to 54.18826 \to 46.12765$。
  - 中期区间（$500 \to 800$ 步）：码率仍保持在极低水平（$0.00716 \to 0.01507 \to 0.02866 \to 0.05415$ bits/dim），而失真已大幅收窄至 $38.03236 \to 30.80948 \to 24.43656 \to 18.47482$。
  - 后期与末段区间（$900 \to 1000$ 步）：在 $900$ 步时累计码率仅 $0.11994$ bits/dim，失真已降至 $12.02277$；而最后 $100$ 步内码率暴增 $14.8$ 倍至 $1.77581$ bits/dim，对应失真从 $12.02277$ 压至 $0.95136$（结合原文作图数据，仅最后一步 $999 \to 1000$ 的 $L_1$ 就消耗 $0.36653$ bits/dim，随后未列于 Rate 列的 $L_0 = 1.97$ bits/dim 才把这最后 $0.95136$ 像素级 RMSE 清零）。
- **趋势与异常**：定量核算显示，前 $900$ 步仅消耗总码率（$1.77581$ bits/dim）的 $6.8\%$，却完成了约 $87\%$ 的总 RMSE 降幅；最后 $100$ 步吞噬了 $93.2\%$ 的码率，若再计入 $L_0 = 1.97$ bits/dim，整幅图像总无损码长（$3.75$ bits/dim）中有高达 $96.8\%$ 用在最后 $100$ 步及离散收尾上。
- **正文对应**：精确支撑 Section 4.3 的率失真论证、[Fig5 精读](#fig5) 以及 [Algorithm3 精读](#algorithm3)、[Algorithm4 精读](#algorithm4)。
- **结论与边界**：该表给出 DDPM 比特预算高度偏斜于人眼不可察觉微观细节的最硬核定量证据，但其评测对象仅限 CIFAR10 测试集上的单步确定性估计 $\hat{\mathbf{x}}_0$，且依赖高维不可行的理想随机编码假设。
<a id="fig9"></a>
#### Fig9:
- **位置与目的**：位于 *Appendix D Samples*（Coarse-to-fine interpolation 段落），原题名为 Coarse-to-fine interpolations that vary the number of diffusion steps prior to latent mixing。用于系统展示前向扩散步数 $t$ 如何连续控制隐空间插值的保留粒度与创造性自由度，扩展正文固定 $t = 500$ 的 [Fig8 精读](#fig8)。
- **读法**：全图为 $9$ 行 $\times 13$ 列的 CelebA-HQ $256 \times 256$ 人脸插值矩阵。行标签自上而下依次递减扩散步数：`1000 steps`、`875 steps`、`750 steps`、`625 steps`、`500 steps`、`375 steps`、`250 steps`、`125 steps`、`0 steps`（步长 $125$）；列标签自左向右依次为 `Source`（男性源图）、`Rec.`、`λ=0.1` 至 `λ=0.9`、`Rec.`、`Source`（女性源图）。同一组源图像在所有 9 行保持不变。
- **逐区间展开（覆盖全部 9 行）**：
  - `0 steps`（底行）：零步扩散直接退化为像素空间线性叠加；两端 `Rec.` 与 `Source` 恒等，中间 $\lambda = 0.3$–$0.7$ 出现明显的半透明重影与双耳/双眉叠影伪影。
  - `125 steps` 与 `250 steps`：微弱扩散已消除大部分像素重影，但去噪链改动幅度有限；中间过渡高度忠实于两幅源图的局部像素与构图，偏向细粒度图像变形，且在 $\lambda = 0.5$ 附近仍略有生硬拼接感。
  - `375 steps`、`500 steps` 与 `625 steps`（最佳语义插值带）：两端 `Rec.` 保持高身份保真度，中间 $\lambda = 0.1 \to 0.9$ 在性别、发际线、肤色、笑容、光照与背景上实现自然平滑的语义流形过渡；其中 `625 steps` 开始出现更丰富的面部变化。
  - `750 steps` 与 `875 steps`（粗粒度重组带）：大量源图细部结构在前向扩散中被破坏，即便两端 `Rec.` 也开始显著偏离对应 `Source`（如 `875 steps` 左侧 `Rec.` 已变为长发女性，偏离男性源图），中间样本仅保留粗略色调与朝向，呈现高度多样化的人物变体。
  - `1000 steps`（顶行）：源图信息已完全销毁（$L_T \approx 0$），`Rec.` 与全部 $\lambda$ 列彼此间均呈现完全独立的全新生成人脸，丧失连续插值关系。
- **趋势与异常**：全图清晰勾勒出“像素重影（$t=0$）$\to$ 细粒度平滑（$t \approx 250$–$500$）$\to$ 粗粒度语义重组（$t \approx 625$–$750$）$\to$ 完全独立新样本（$t = 1000$）”的连续相变谱；同时可见 `Rec.` 保真度在 $t \ge 750$ 处急剧下降，直观呼应 [Fig7 精读](#fig7) 中 $\mathbf{x}_{750}$ 仅保留高层概念而丢失具体身份的结论。
- **正文对应**：直接验证 Section 4.4 末句与 Appendix D `Coarse-to-fine interpolation` 段落的全部论断。
- **结论与边界**：证明扩散步数 $t$ 天然提供了无需重新训练即可调节“保真 vs. 创造性”的旋钮；但该实验仅展示单对 CelebA-HQ 人脸，未给出重建误差或感知平滑度的定量曲线。
<a id="fig10"></a>
#### Fig10:
- **位置与目的**：位于 *Appendix D Samples*（紧接 Fig. 9 下方），原题名为 Unconditional CIFAR10 progressive sampling quality over time。为正文 [Fig6 精读](#fig6) 的渐进生成可视化补充严格的定量样本质量演化曲线，衡量在反向采样途中任意时刻截断输出 $\hat{\mathbf{x}}_0$ 的视觉质量。
- **读法**：横向并排 2 个散点图，横轴均为反向过程已执行步数 Reverse process steps ($T - t$)，从 $50$ 至 $1000$ 每隔 $50$ 步采样一个评估点（共 $20$ 个点，基于无条件 CIFAR10 $L_{\mathrm{simple}}$ 模型在每个步数对单步预测 $\hat{\mathbf{x}}_0$ 评测）：
  - 左子图：纵轴为 Inception Score（越高越好），范围约 $1$ 至 $10$。
  - 右子图：纵轴为 FID（越低越好），范围约 $0$ 至 $380$。
- **逐子图展开（对照原文作图数据核实）**：
  - 左子图（Inception Score vs. $T - t$）：前 $250$ 步几乎贴底停滞（$50$ 步为 $1.30$，$100$ 步微降至 $1.26$，$250$ 步仅 $1.74$）；$300$–$400$ 步缓慢抬升至 $2.52$；在 $450$–$650$ 步迎来最陡峭的爬坡相变（$3.22 \to 4.33 \to 5.44 \to 6.25 \to 6.78$）；随后 $700$–$950$ 步稳步线性上升至 $8.65$，并在最后 $50$ 步（$950 \to 1000$）出现一次明显跃升，从 $8.65$ 直抵最终的 $9.46$。
  - 右子图（FID vs. $T - t$）：前 $350$ 步居高不下，维持在 $300$ 以上（$50$ 步 $353.4$，$100$ 步见峰 $361.0$，$350$ 步仍高达 $303.6$）；$400$–$600$ 步发生断崖式暴跌（$249.3 \to 171.1 \to 110.3 \to 77.8 \to 57.9$）；随后 $650$–$950$ 步平缓收敛至 $10.14$；最后 $50$ 步（$950 \to 1000$）再次实现关键收口，将 FID 削减近七成至最终的 $3.17$。
- **趋势与异常**：将 Fig. 10 与 [Fig5 精读](#fig5) 对照揭示出一个极为关键的辩证现象——在 Fig. 5 中，像素级 RMSE 在前 $350$ 步已大幅下降，但在 Fig. 10 中，$350$ 步前 $\hat{\mathbf{x}}_0$ 因高度模糊导致 Inception 特征完全不可辨识（FID $> 300$、IS $< 2.3$）；而到了最后 $50$ 步（$950 \to 1000$），虽然像素 RMSE 仅再降数个灰度级，但补齐的高频纹理却使 FID 从 $10.14$ 暴降至 $3.17$、IS 提升 $0.81$。可见感知质量（FID/IS）对最后 $5\%$ 步数的高频细节极度敏感，并不等价于像素级 RMSE。
- **正文对应**：呼应 Section 4.3 `Progressive generation` 与 [Fig6 精读](#fig6)，也为解释为何 DDPM 难以简单截断步数直接提速提供了实证注脚。
- **结论与边界**：Fig. 10 证明 DDPM 渐进生成在 $400$–$650$ 步确立类别可辨识语义，但必须走完最后 $50$ 步才能达到顶级 FID/IS；该曲线仅评测单步条件均值估计 $\hat{\mathbf{x}}_0$，未测试加速采样器或跳步调度下的质量变化。
<a id="fig12"></a>
#### Fig12:
- **位置与目的**：位于 *Appendix D Samples*，原题名为 CelebA-HQ $256 \times 256$ nearest neighbors, computed on a $100 \times 100$ crop surrounding the faces. Generated samples are in the leftmost column, and training set nearest neighbors are in the remaining columns。用于为高分辨率 CelebA-HQ 模型提供定性非过拟合/非记忆化证据，回应深度生成模型是否仅在“复制训练人脸”的质疑。
- **读法**：上下排布 2 个子图——`(a) Pixel space nearest neighbors` 与 `(b) Inception feature space nearest neighbors`。每个子图均为 $5$ 行 $\times 10$ 列图像网格：最左第 $1$ 列为相同的 $5$ 张模型生成人脸，右侧 $9$ 列依次为在训练集人脸中心 $100 \times 100$ 裁切区域上按对应空间距离检索出的前 $9$ 个最近邻训练样本。
- **逐子图展开（覆盖全部 2 个子图）**：
  - `(a) Pixel space nearest neighbors`：在像素空间欧氏距离下，检索出的训练人脸主要在整体肤色明暗、头发轮廓位置、光照方向与背景颜色上与生成图接近，但人物五官结构、年龄、性别（例如第 $2$ 行生成男性检索出多位女性与不同光照面孔、第 $5$ 行检索出不同发色人脸）均存在显著差异，无任何复制样本。
  - `(b) Inception feature space nearest neighbors`：在 Inception 语义特征空间下，检索出的 $9$ 张训练人脸在性别、种族、笑容、妆容、发型与拍摄视角上与最左生成人脸明显更接近，但逐项细看每一行的眼睛、鼻型、唇形、配饰与背景环境，生成人脸均为训练集内不存在的全新个体。
- **趋势与异常**：对比 (a) 与 (b) 可见，像素空间近邻极易被背景色块与肤色亮度主导，因而语义检验力较弱；Inception 特征空间近邻能召回强语义相似面孔，更有说服力地排除了逐像素或浅层拷贝。
- **正文对应**：直接支撑 Section 4.3 提及的“在 Appendix D 中通过最近邻可视化验证模型未过拟合”。
- **结论与边界**：该图展示的 $5$ 个人脸案例均未记忆训练图像，但样本量仅 $5$ 张且仅检查人脸中心 $100 \times 100$ 裁切，属于定性抽检而非全数据集成员推断或隐私记忆化严格审计。
<a id="fig15"></a>
#### Fig15:
- **位置与目的**：位于 *Appendix D Samples*，原题名为 Unconditional CIFAR10 nearest neighbors. Generated samples are in the leftmost column, and training set nearest neighbors are in the remaining columns。用于在核心基准 CIFAR10 上配合 Table 1 极小的训练-测试似然差（$\le 0.03$ bits/dim），提供无记忆化与泛化生成能力的视觉佐证。
- **读法**：上下排布 2 个子图——`(a) Pixel space nearest neighbors` 与 `(b) Inception feature space nearest neighbors`。每个子图均为 $10$ 行 $\times 20$ 列网格：最左第 $1$ 列为相同的 $10$ 张无条件生成 CIFAR10 样本（自上而下依次近似为客机、大鸟/鸵鸟、白底飞机、猫/动物、绿蛙、鹿、黑狗、棕马/鹿、红船、立鸟），右侧 $19$ 列为在 CIFAR10 训练集中按对应空间距离检索出的前 $19$ 个最近邻训练样本。
- **逐子图展开（覆盖全部 2 个子图）**：
  - `(a) Pixel space nearest neighbors`：像素空间 L2 最近邻高度受制于背景大面积颜色与亮度分布，甚至跨类别召回——例如第 $3$ 行白底飞机召回大量白底猫、狗、马、蛙与鸟；第 $6$–$8$ 行深色/草地背景动物召回混杂多种不同类别的暗色样本，未见与生成图雷同的训练图。
  - `(b) Inception feature space nearest neighbors`：在 Inception 特征空间下，每一行右侧 $19$ 张近邻几乎全部精准命中同一语义类别（如第 $1$ 行客机、第 $3$ 行白底侧视飞机、第 $5$ 行绿色青蛙、第 $7$ 行黑白宠物狗、第 $9$ 行红色快艇），同时在机翼涂装、姿态角度、背景细节与物体局部纹理上与最左生成样本明显不同，验证了模型在保持类内语义连贯的同时具备真正的新样本泛化能力。
- **趋势与异常**：与 Fig. 12 一致，Inception 特征空间近邻比像素空间近邻更能有效检验语义层面的潜在记忆化；10 类代表样本在两种度量下均未发现直接拷贝或简单裁剪粘贴的训练集原图。
- **正文对应**：直接支撑 Section 4.3 与 [Table1 精读](#table1) 关于 CIFAR10 扩散模型未过拟合的结论。
- **结论与边界**：与训练-测试 NLL 差 $\le 0.03$ bits/dim 相互印证，共同构成强泛化证据；但仅展示 $10$ 条随机样本的最近邻，仍无法单独给出全生成分布上零训练样本记忆的概率保证。
# Overall Review

- <font color="#ff0000">主要贡献：</font> 沿用 Sohl-Dickstein 等人（2015）的固定高斯前向扩散链与 Rao-Blackwell 化变分界框架，本文完成了两项开启现代扩散生成范式的核心突破：其一，提出固定各向同性逆向方差 $\sigma_t^2 \mathbf{I}$ 与预测前向高斯噪声 $\boldsymbol{\epsilon}$ 的逆向均值参数化 $\boldsymbol{\mu}_\theta(\mathbf{x}_t, t)$（Eq. (11)），并丢弃原变分界中随时间剧烈变化的系数得到简化加权变分界 $L_{\mathrm{simple}}(\theta)$（Eq. (14)），在无条件 CIFAR10 上以无需对抗训练的纯变分概率模型取得当时 SOTA FID $3.17$ 与 IS $9.46 \pm 0.11$，并在 $256 \times 256$ LSUN 上媲美 ProgressiveGAN；其二，严格推导出该参数化在训练期等价于多噪声尺度去噪分数匹配（Eq. (12)）、在采样期对应端到端变分训练的类朗之万动力学（Algorithm 2），并通过理想渐进有损编解码（Algorithms 3–4、Eq. (15)）与广义自回归改写（Eq. (16)）阐明了扩散模型“高感知质量与中等无损似然并存”的率失真机理。
- <font color="#ff0000">技术优点：</font> 数学推导闭环严密且工程落地极度简洁——方差保持型固定前向调度（$\beta_1 = 10^{-4} \to \beta_T = 0.02$）保证任意步闭式一步加噪（Eq. (4)）、跨步稳定输入尺度与近零终点 KL（$L_T \approx 10^{-5}$ bits/dim），使单步随机梯度更新复杂度恒为 $O(1)$（与总步数 $T$ 无关）；$\boldsymbol{\epsilon}$-预测与无权目标 $L_{\mathrm{simple}}$ 的协同把极小 $t$ 噪声任务的权重压低数十倍，集中网络容量攻克高难度中大噪声结构恢复（Table 2 消融证实 FID 从 $13.51$ 骤降至 $3.17$）；独立离散高斯分箱解码器（Eq. (13)）无须去量化噪声即可给出精确离散无损码长上界；时间共享的 PixelCNN++/Wide ResNet U-Net 配合 $16 \times 16$ 自注意力与正弦位置编码，在 CIFAR10 上展现极低过拟合（训测 NLL 差 $\le 0.03$ bits/dim，Figs. 12、15 最近邻检验通过）。
- <font color="#ff0000">潜在不足：</font> 区分原文坦承、实验暴露与未充分验证三类边界：（1）**采样速度瓶颈**（Appendix B 实证）：串行执行 $T = 1000$ 次 U-Net 前向传播在 TPU v3-8 上生成 $128$ 张 $256 \times 256$ 图像需 $300$ 秒，且 Fig. 10 显示最后 $50$ 步对 FID/IS 至关重要（$10.14 \to 3.17$），难以直接粗暴截断；（2）**无损似然与高分辨率顶尖 GAN 仍有差距**（Table 1、Table 3 实证）：CIFAR10 无损 NLL（$\le 3.70$–$3.75$ bits/dim）显著弱于 Sparse Transformer（$2.80$），LSUN 三个 $256^2$ 子集 FID 均落后于 StyleGAN / StyleGAN2（如 LSUN Cat $19.75$ vs. $6.93$ 且 Fig. 19 出现明显肢体畸变）；（3）**概念验证与编辑边界**（原文坦承）：渐进压缩算法依赖高维不可计算的 minimal random coding 仅作理论诠释（Appendix Extra information），隐空间插值对墨镜等离散局部属性无法平滑过渡（Section 4.4、Fig. 8），且无筛选样图（Figs. 16、19）暴露出模型会直接复现网络数据中的图库水印与文字；（4）**评测与消融完备性缺口**（审读发现）：最终指标取自单次训练全程最低 FID 检查点，未报多种子方差（Appendix B）；未给出直接预测 $\mathbf{x}_0$ 与两种固定方差 $\beta_t$ vs. $\tilde{\beta}_t$ 的消融表格数值；$256\text{M}$ 大模型仅在 LSUN Bedroom 单子集训练；未验证类别条件生成、文本/音频等非图像模态或表征学习下游任务。
- <font color="#ff0000">相关工作定位：</font> 直接承袭并彻底激活了 Sohl-Dickstein 等人（2015）的扩散概率模型框架；通过 $\boldsymbol{\epsilon}$-预测与 Song & Ermon（2019, 2020）的 NCSN / NCSNv2 去噪分数匹配实现理论合流，同时以方差保持前向缩放、$L_T \approx 0$ 匹配、全层正弦时间注入 U-Net 及端到端变分训练采样器在样本质量与似然可计算性上拉开显著代差（Section 5、Appendix C）；相对 GAN（ProgressiveGAN / StyleGAN2）摆脱了极小极大对抗博弈不稳定性与模式坍塌，以推理耗时换取稳定似然训练；相对自回归模型（PixelCNN++ / Sparse Transformer）以无损压缩率换取任意步长 $T$ 与全局并行由粗到细生成；相对深层 VAE 与 Flow 省去了编码器参数与严格可逆雅可比约束。
- <font color="#ff0000">启发与延伸：</font> 本文暴露的各项边界直接指明了后续扩散模型演进的多条主线（属有依据的研究方向而非本文已验证结论）：针对 $T = 1000$ 采样瓶颈，衍生出确定性隐式采样、连续时间 SDE/概率流 ODE 求解器与一致性蒸馏以实现数十步甚至单步采样；针对无损似然偏弱与固定方差限制，启发可学习逆向方差混合目标与余弦噪声调度（Improved DDPM）；针对高分辨率算力开销与语义可控性，引出潜空间扩散（Latent Diffusion）以及分类器/无分类器引导条件生成与精准语义编辑；针对概念验证级渐进压缩与跨模态愿景，持续推动可计算神经压缩近似与音频、视频、3D 及科学计算领域的扩散建模。
- <font color="#ff0000">适合谁读：</font> 极力推荐给所有研究生成模型（扩散模型、流匹配、分数模型、逆问题求解与多模态生成）的研究生、工程师与算法研究者作为必读奠基文献；前置基础需具备多元高斯分布、贝叶斯法则、KL 散度与变分推断（ELBO/VAE）知识。若目标为打通现代扩散模型第一性原理与手推全套公式，建议精读 Section 2–3、Appendix A 与 Algorithms 1–2；若关注工程复现与调参陷阱，应重点核对 Table 2 消融交互效应与 Appendix B–C 的架构、EMA、dropout 与方差保持设计细节。
