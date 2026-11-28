---
title: "Score-Based Generative Modeling through Stochastic Differential Equations"
short_name: "Score-SDE"
year: 2021
venue: "ICLR 2021"
arxiv: "2011.13456"
category: "Generative-Models/Diffusion-and-Flow"
topics:
  - 生成模型
  - Score-Matching
  - 随机微分方程
  - 扩散模型
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 待确认
repro_status: 待确认
tags:
  - 类型/论文精读
  - 论文/生成模型
  - 论文/扩散与流
---

# Score-Based Generative Modeling through Stochastic Differential Equations

# First Time

## 1.Title & Authors
论文原题为 *Score-Based Generative Modeling through Stochastic Differential Equations*，自然中译为《基于随机微分方程的分数生成建模》。题名直指研究对象（分数生成模型，score-based generative modeling）与核心数学工具（随机微分方程，stochastic differential equations，SDE），属于典型的<font color="#ff0000">统一方法论与连续时间框架建构类标题</font>。该标题聚焦于用连续时间扩散 SDE 统合离散多尺度加噪生成范式，并依托逆时间 SDE 推导新采样器、精确似然计算与可控逆问题求解；其适用边界集中在连续状态空间中的概率密度建模（文中以图像生成与图像逆问题为主体实证）。
原文署名顺序依次为：Yang Song\*（Stanford University）、Jascha Sohl-Dickstein（Google Brain）、Diederik P. Kingma（Google Brain）、Abhishek Kumar（Google Brain）、Stefano Ermon（Stanford University）、Ben Poole（Google Brain）。作者页脚注仅标注 Yang Song 的星号说明：`Work partially done during an internship at Google Brain`，未声明共同第一作者、等贡献或随机排序。结合论文参考文献与公开一手学术脉络，核心作者的相关代表工作直接构成本文的技术源头：Yang Song 与 Stefano Ermon 先后提出基于分数匹配与朗之万动力学的生成模型 NCSN/SMLD（NeurIPS 2019）、NCSNv2（NeurIPS 2020）、切片分数匹配 SSM（UAI 2019）及可逆网络 MintNet（NeurIPS 2019）；Jascha Sohl-Dickstein 是扩散概率模型（ICML 2015）与 RealNVP（2016）的奠基作者；Diederik P. Kingma 在变分推断、可逆流模型 Glow（NeurIPS 2018）及表示线性可识别性（Roeder et al., 2020）方面有直接关联工作；Abhishek Kumar 与 Ben Poole 参与了 Google Brain 侧的深度生成建模合作研究。这一作者阵容本身即对应“分数匹配（SMLD）与扩散概率模型（DDPM）两大流派合流”的学术背景。

## 2.Abstract
摘要共 9 句，按原文语义顺序逐句精读如下：
1. 【背景与直觉】*Creating noise from data is easy; creating data from noise is generative modeling.* 将数据变成噪声很容易，而从噪声中重建数据才是生成建模。本句以极简对照点出扩散类生成模型的哲学支点：前向破坏过程天然容易构造，核心挑战在于可逆地重建数据分布。
2. 【核心方法】*We present a stochastic differential equation (SDE) that smoothly transforms a complex data distribution to a known prior distribution by slowly injecting noise, and a corresponding reverse-time SDE that transforms the prior distribution back into the data distribution by slowly removing the noise.* 作者提出一个连续时间前向 SDE，通过缓慢注入噪声将复杂数据分布平滑映射至已知先验分布；同时构造对应的逆时间 SDE，通过逐步去噪将先验分布映射回数据分布。这一句与前句形成承接，把“加噪—去噪”从有限离散步推广为连续时间随机过程。
3. 【理论支点】*Crucially, the reverse-time SDE depends only on the time-dependent gradient field (a.k.a., score) of the perturbed data distribution.* 逆时间 SDE 的构造仅依赖于扰动数据分布在各时刻的对数密度梯度场，即时间相关分数（score，记作 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$）。本句说明为何逆过程可学习：无需显式建模归一化常数，只要估计分数函数即可唯一确定逆动力学。
4. 【训练与采样路径】*By leveraging advances in score-based generative modeling, we can accurately estimate these scores with neural networks, and use numerical SDE solvers to generate samples.* 借助分数生成建模的已有进展，可用时间条件神经网络高精度估计分数场，再用数值 SDE 求解器积分逆时间 SDE 以生成样本。此处明确区分了训练阶段（神经网络分数估计）与推理阶段（数值 SDE 求解）。
5. 【统一视角】*We show that this framework encapsulates previous approaches in score-based generative modeling and diffusion probabilistic modeling, allowing for new sampling procedures and new modeling capabilities.* 该 SDE 框架将此前的分数生成模型（SMLD）与扩散概率模型（DDPM）统一纳入其中，从而催生新的采样流程与建模能力。这是全文最重要的理论定位：离散方法退化为不同连续 SDE 的特定离散化。
6. 【新采样机制一】*In particular, we introduce a predictor-corrector framework to correct errors in the evolution of the discretized reverse-time SDE.* 作者提出预测-校正（Predictor-Corrector，PC）采样框架，用于在离散化逆时间 SDE 的演化过程中修正累积误差。其中预测器执行数值 SDE 步进，校正器利用基于分数的 MCMC 将边缘分布拉回目标分布。
7. 【新机制二：概率流 ODE】*We also derive an equivalent neural ODE that samples from the same distribution as the SDE, but additionally enables exact likelihood computation, and improved sampling efficiency.* 作者导出一个与逆时间 SDE 具有完全相同边缘分布的确定性神经常微分方程（probability flow ODE），在保留采样能力的同时额外支持精确对数似然计算与更高效的自适应采样。
8. 【可控生成与逆问题】*In addition, we provide a new way to solve inverse problems with score-based models, as demonstrated with experiments on class-conditional generation, image inpainting, and colorization.* 该框架提供了一类利用分数模型求解逆问题的新范式，并在类别条件生成、图像修复（inpainting）与图像上色（colorization）三类任务上给出实验展示。其中后两项任务无需重新训练条件模型，仅凭无条件分数模型即可实现。
9. 【架构改进与实证成绩】*Combined with multiple architectural improvements, we achieve record-breaking performance for unconditional image generation on CIFAR-10 with an Inception score of 9.89 and FID of 2.20, a competitive likelihood of 2.99 bits/dim, and demonstrate high fidelity generation of* $1024 \times 1024$ *images for the first time from a score-based generative model.* 结合多项网络架构改进，在 CIFAR-10 无条件图像生成上取得当时刷新纪录的 Inception Score 9.89 与 FID 2.20（两者均为无条件设置下的采样质量指标，FID 越低越好、IS 越高越好），在均匀去量化 CIFAR-10 上取得 2.99 bits/dim 的负对数似然，并首次使用分数生成模型生成高保真 $1024 \times 1024$ 分辨率图像（CelebA-HQ）。

| 要素 | 摘要提取与边界界定 |
|---|---|
| 问题 | 既有 SMLD 与 DDPM 仅采用有限离散噪声尺度，彼此割裂；离散逆向采样存在累积误差，且缺乏精确对数似然计算、快速自适应采样与通用的无重训练逆问题求解接口。 |
| 方法 | 以无参数前向 Itô SDE 统一加噪过程，借 Anderson (1982) 逆时间 SDE 仅靠神经网络分数估计实现反向生成；在已有分数匹配与神经 ODE 工具之上，本文核心新增或组合了连续时间 VE/VP/sub-VP SDE 统一表述、Predictor-Corrector 混合采样器、概率流 ODE 精确似然与隐编码、基于条件逆 SDE 的逆问题求解，以及 NCSN++/DDPM++ 架构组合。 |
| 结果 | 在 CIFAR-10 无条件生成上取得 IS 9.89、FID 2.20（使用 NCSN++ cont. deep VE 与 PC 采样）；在均匀去量化 CIFAR-10 测试集上取得 NLL 2.99 bits/dim（使用 DDPM++ cont. deep sub-VP 与 RK45 ODE 求解器）；在 $256 \times 256$ LSUN 上验证修复与上色、在 $32 \times 32$ CIFAR-10 上验证类别条件生成，并在 $1024 \times 1024$ CelebA-HQ 上首次展示分数模型高分辨率生成。 |
| 意义 | 作者明确主张该框架打通了分数模型、扩散模型与连续归一化流/神经 ODE 三大生成范式，使无对抗训练的分数模型在样本质量、似然估计与可控生成三端同时达到当时前沿水准；需注意摘要将似然 2.99 bits/dim 谦称为“competitive”，正文 Section 4.3 与 4.4 则进一步限定其为“均匀去量化 CIFAR-10 上的新纪录”。 |

## 3.Conclusion
原文 Section 6（`CONCLUSION`）为独立结论节，共分两段，分别承担“成果收束”与“诚实局限及未来方向”职责。
第一段收束全文工作：作者总结所提出的基于 SDE 的分数生成建模框架带来了六项具体收益——深化对既有方法（SMLD 与 DDPM）的统一理解、催生新采样算法（reverse diffusion 与 PC 采样器）、实现精确似然计算、提供唯一可识别编码（uniquely identifiable encoding）、支持隐码操纵（latent code manipulation），以及为分数模型赋予新的条件生成与逆问题求解能力。对照摘要与正文核查可见，结论段相较摘要<font color="#ff0000">新增强调了两项正文能力</font>：“唯一可识别编码”与“隐码操纵”，这两项均在 Section 4.3 及 Appendix D.4–D.5 中提供了理论解释与实证检验（不同架构 Model A/B 在 CIFAR-10 上编码高度相关、CelebA-HQ 球面插值与温度缩放），并非无据扩增，但需注意“唯一可识别性”的严格成立依赖充分训练数据、模型容量与精确优化这一理想假设，实证仅在 CIFAR-10 的 16 张图像与两种深度的 NCSN++ 之间检验。
第二段坦承两项核心局限并指明后续方向，证据归属清晰：
- <font color="#ff0000">采样速度仍慢于 GAN</font>（作者承认并受正文 NFE 与步骤数证实）：尽管概率流 ODE 配合自适应黑盒求解器可将 NFE 降低 90% 以上，但在相同数据集上仍需数十至上千次神经网络前向评估，无法匹敌 GAN 的单步前向生成速度。作者由此提出未来方向：将分数模型的稳定训练与隐式模型（如 GAN）的快速采样相结合（这一判断后续直接催生了扩散蒸馏与一致性模型等方向）。
- <font color="#ff0000">采样器超参数空间显著扩大</font>（作者承认并受 Appendix G 中网格搜索信噪比 $r$、时间截断 $\epsilon$、插值策略等实验证实）：获得分数函数后可选的预测器、校正器、离散步数 $N$、每步校正次数 $M$ 与信噪比 $r$ 众多，且不同 SDE（VE vs VP/sub-VP）在似然与 FID 上存在明显权衡。作者指出未来需要自动选择与调优采样超参数的方法，并对各类采样器的优劣边界做更系统研究。
- <font color="#ff0000">原文未在结论中点明但需补充的边界</font>（讲解者分析）：结论未讨论高维连续状态空间之外（如离散文本或图结构）的 SDE 扩展难度，也未展开 Appendix H.3 中 $1024 \times 1024$ 生成仍存在面部对称性瑕疵以及 Appendix I.4 逆问题近似在强非线性或大噪声步下的误差界问题。
【机制类比与边界】可将本文框架类比为“依据全域实时风场地图复原一幅被风暴吹散的沙画”：前向 SDE 是按固定物理规律吹起沙暴、把清晰图案均匀打散成无序沙云（先验噪声）；由于沙暴风向与扩散强度已知，只要训练神经网络绘出每个时刻空间各点的“沙粒密度梯度指向”（即分数场 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$），便能沿逆时间 SDE 逆风把沙粒聚回原画；Predictor-Corrector 相当于每逆风迈出一步（预测器），就在当前时刻停下微调沙粒局部站位使其严丝合缝贴合该时刻应有的分布（校正器）；而概率流 ODE 则像是把带随机抖动的逆风路径平均成一张光滑无抖动的确定性流线网，既能快速滑行，又能通过测量流管伸缩精确算清出发与终点的概率体积变化（精确似然）。该类比的适用边界在于：真实像素空间维度高达 $d = 32 \times 32 \times 3$ 至 $1024 \times 1024 \times 3$，神经分数网络存在近似误差且高维分布集中在低维流形上，因此数值离散误差与终末去噪步骤（Tweedie 公式）对 FID 的敏感度远超三维物理沙粒直觉。

# Second Time

## 1.Introduction
原文 Section 1（`INTRODUCTION`）建立全篇的问题语境与统一视角，核心目标是打通此前并行的两类逐步加噪—去噪生成模型，并指明连续时间 SDE 框架带来的三组理论与实践红利。
作者首先将两类代表方法归并到同一伞形术语“score-based generative models”之下：第一类是 Score Matching with Langevin Dynamics（SMLD，Song & Ermon, 2019），它在多个递增噪声尺度上显式估计扰动分布的分数函数，并在采样时按递减噪声尺度顺序执行退火朗之万动力学；第二类是 Denoising Diffusion Probabilistic Modeling（DDPM，Sohl-Dickstein et al., 2015; Ho et al., 2020），它训练变分逆向马尔可夫链逐步反转加噪过程，在连续状态空间中其训练目标实质上隐式估计各噪声尺度下的分数。尽管两类方法已在图像、音频（WaveGrad、DiffWave）、图（EDP-GNN）与三维形状生成上取得进展，但二者停留在有限离散噪声尺度的各自表述中，限制了采样算法设计与模型能力拓展。
为突破有限离散步的束缚，作者提出用连续时间扩散过程取代有限噪声序列：令无数据依赖、无任何可训练参数的前向 SDE 将数据平滑扩散至简单先验噪声，再依据 Anderson (1982) 的逆时间扩散定理，仅凭各时刻边缘密度的分数函数 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$ 即可写出精确逆时间 SDE；训练阶段只需用时间条件神经网络估计该分数场，推理阶段用数值 SDE 求解器积分即可生成样本，整体思路汇总于 [Fig1 精读](#fig1)。
基于这一抽象，作者在引言中提炼出三项贡献并明确其证据范围：
1. <font color="#ff0000">灵活采样与精确似然计算</font>：不仅能直接套用任意通用数值 SDE 求解器（如 Euler-Maruyama、随机 Runge-Kutta），还提出两类一般 SDE 无法使用的专用方法——结合数值 SDE 预测与分数 MCMC 校正的 Predictor-Corrector（PC）采样器（统一并改进既有 SMLD/DDPM 采样），以及与 SDE 共享相同边缘分布的概率流 ODE（支持黑盒自适应快速采样、隐码操纵、唯一可识别编码与精确对数似然计算）。
2. <font color="#ff0000">无需重训练的可控生成</font>：条件逆时间 SDE 可由无条件分数与似然梯度直接叠加构造，从而用单个无条件分数模型实现类别条件生成、图像修复、图像上色等逆问题（其中类别条件需额外训练时间相关分类器，修复与上色则完全无需辅助模型）。
3. <font color="#ff0000">统一框架与破纪录性能</font>：将 SMLD 与 DDPM 分别识别为两类不同 SDE 的离散化；尽管此前 DDPM 报告的图像生成质量显著优于 SMLD，作者借新采样器与架构改进令 SMLD 所属的 VE SDE 反超，在 CIFAR-10 无条件生成上取得 IS 9.89、FID 2.20，并首次由分数模型生成 $1024 \times 1024$ 高保真图像；同时新提出的 sub-VP SDE 在均匀去量化 CIFAR-10 上取得 2.99 bits/dim 的新纪录似然。
本节完成了从离散噪声序列到连续扩散过程的动机铺垫，紧接着 Section 2 回顾 SMLD 与 DDPM 的精确数学定义，为 Section 3 推导连续极限做好符号与目标对齐。

## 2.Background: SMLD and DDPM
原文 Section 2（`BACKGROUND`）系统整理了 SMLD（Section 2.1）与 DDPM（Section 2.2）的前向扰动核、训练目标与离散采样更新，核心目的是将两者的损失重写为统一形式的加权去噪分数匹配，以便在 Section 3 中自然过渡到连续时间 SDE。本节涵盖正文 7 项独立数学关系（含 4 条编号公式 Eq. (1)–(4) 与 3 组实质性无编号定义/关系），以下依原序逐项精读与六步推导。
Section 2.1 回顾 SMLD（Song & Ermon, 2019）。作者先给出高斯扰动核与边缘扰动分布定义（无编号公式第 1 项，`Eq2.1_unnum1`）：
$$
p_\sigma(\tilde{\mathbf{x}} \mid \mathbf{x}) := \mathcal{N}(\tilde{\mathbf{x}}; \mathbf{x}, \sigma^2 \mathbf{I}), \qquad p_\sigma(\tilde{\mathbf{x}}) := \int p_{\mathrm{data}}(\mathbf{x}) p_\sigma(\tilde{\mathbf{x}} \mid \mathbf{x})\mathrm{d}\mathbf{x}
$$
1. 定位与目的：Section 2.1 首段，定义单尺度各向同性高斯加噪核及对应的平滑数据分布，用于解决高维流形数据密度支撑测度为零导致标准分数匹配失效的问题。
2. 直觉与变量性质：$\mathbf{x} \in \mathbb{R}^d$ 为服从未知数据分布 $p_{\mathrm{data}}(\mathbf{x})$ 的干净样本，$\sigma > 0$ 为预设常数噪声标准差，$\mathbf{I} \in \mathbb{R}^{d \times d}$ 为单位阵，$\tilde{\mathbf{x}} \in \mathbb{R}^d$ 为加噪随机变量；$p_\sigma(\tilde{\mathbf{x}})$ 是数据分布与高斯核卷积后的严格正光滑密度。噪声序列取 $\sigma_{\min} = \sigma_1 < \sigma_2 < \dots < \sigma_N = \sigma_{\max}$，满足 $p_{\sigma_{\min}}(\mathbf{x}) \approx p_{\mathrm{data}}(\mathbf{x})$ 且 $p_{\sigma_{\max}}(\mathbf{x}) \approx \mathcal{N}(\mathbf{x}; \mathbf{0}, \sigma_{\max}^2\mathbf{I})$。
3. 性质与推导说明：此项为定义式；由高斯密度显式形式可得条件对数密度梯度（精确等式）：
$$
\nabla_{\tilde{\mathbf{x}}}\log p_\sigma(\tilde{\mathbf{x}} \mid \mathbf{x}) = \nabla_{\tilde{\mathbf{x}}}\left(-\frac{d}{2}\log(2\pi\sigma^2) - \frac{\|\tilde{\mathbf{x}} - \mathbf{x}\|_2^2}{2\sigma^2}\right) = -\frac{\tilde{\mathbf{x}} - \mathbf{x}}{\sigma^2}
$$
4. 边界与隐含条件：要求 $\sigma > 0$ 保证高斯核非退化与可微性；“$p_{\sigma_{\max}} \approx \mathcal{N}(\mathbf{0}, \sigma_{\max}^2\mathbf{I})$”隐含 $\sigma_{\max}$ 远大于数据分布的特征直径。
5. 训练与推理用途：训练时提供可解析计算的目标分数 $-\frac{\tilde{\mathbf{x}} - \mathbf{x}}{\sigma_i^2}$；推理时通过退火序列把容易采样的 $p_{\sigma_{\max}}$ 过渡至近似真实的 $p_{\sigma_{\min}}$。
6. 证据边界：两端的近似相等为工程设计假设，若 $\sigma_{\max}$ 过小则先验失配，若 $\sigma_{\min}$ 过大则终末样本保留可见残余噪声（后文 Appendix G 借 Tweedie 去噪缓解）。
接着引入噪声条件分数网络（NCSN）$\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, \sigma)$ 的训练目标 Eq. (1)：
$$
\boldsymbol{\theta}^* = \arg\min_{\boldsymbol{\theta}} \sum_{i=1}^N \sigma_i^2 \mathbb{E}_{p_{\mathrm{data}}(\mathbf{x})} \mathbb{E}_{p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})} \left[ \left\| \mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, \sigma_i) - \nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) \right\|_2^2 \right]
$$
1. 定位与目的：Section 2.1 Eq. (1)，以加权去噪分数匹配（Vincent, 2011）联合训练单一神经网络拟合全部 $N$ 个尺度的边缘分数场。
2. 直觉与变量性质：$\boldsymbol{\theta}$ 为待优化网络参数，$\boldsymbol{\theta}^*$ 为最优参数；$\sigma_i^2$ 为第 $i$ 尺度的正标量权重；$\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, \sigma_i) \in \mathbb{R}^d$ 为模型预测分数，$\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) \in \mathbb{R}^d$ 为条件高斯分数监督目标。
3. 推导依据（依据 Vincent, 2011 补推最优性）：对任意固定尺度 $\sigma_i$，展开平方范数并按联合分布 $p_{\mathrm{data}}(\mathbf{x})p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) = p_{\sigma_i}(\tilde{\mathbf{x}})p(\mathbf{x} \mid \tilde{\mathbf{x}})$ 重排期望（精确等式，要求积分与求导可交换）：
$$
\begin{aligned}
&\mathbb{E}_{p_{\mathrm{data}}(\mathbf{x})}\mathbb{E}_{p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})}\left[\|\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, \sigma_i) - \nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\|_2^2\right] \\
&= \mathbb{E}_{p_{\sigma_i}(\tilde{\mathbf{x}})}\left[\|\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, \sigma_i)\|_2^2\right] - 2\int \mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, \sigma_i)^\top \left(\int p_{\mathrm{data}}(\mathbf{x})\nabla_{\tilde{\mathbf{x}}}p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\mathrm{d}\mathbf{x}\right)\mathrm{d}\tilde{\mathbf{x}} + \mathbb{E}\left[\|\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\|_2^2\right] \\
&= \mathbb{E}_{p_{\sigma_i}(\tilde{\mathbf{x}})}\left[\|\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, \sigma_i) - \nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}})\|_2^2\right] + \mathbb{E}\left[\|\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\|_2^2\right] - \mathbb{E}_{p_{\sigma_i}(\tilde{\mathbf{x}})}\left[\|\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}})\|_2^2\right]
\end{aligned}
$$
其中第二行利用了 $\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) = \nabla_{\tilde{\mathbf{x}}} p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})$ 以及边缘定义 $\int p_{\mathrm{data}}(\mathbf{x})\nabla_{\tilde{\mathbf{x}}} p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\mathrm{d}\mathbf{x} = \nabla_{\tilde{\mathbf{x}}} p_{\sigma_i}(\tilde{\mathbf{x}}) = p_{\sigma_i}(\tilde{\mathbf{x}})\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}})$。最后两项均与 $\boldsymbol{\theta}$ 无关，且 $\sigma_i^2 > 0$，故总体最小化等价于令 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}, \sigma_i) = \nabla_{\mathbf{x}}\log p_{\sigma_i}(\mathbf{x})$ 几乎处处成立。
4. 维度与正则条件：内积与 $L_2$ 范数均为 $\mathbb{R}^d$ 向量运算；需假定边缘密度处处正且可微、二阶矩有限，并具有充分数据与无限模型容量。
5. 用途与行为控制：仅用于训练阶段；乘权 $\sigma_i^2$ 使不同尺度的损失量级均衡（因条件分数范数平方尺度为 $O(1/\sigma_i^2)$），防止极小噪声尺度梯度主导优化。
6. 证据边界：有限样本与有限参数容量下无法保证精确恢复真实分数，尤其在低密度区域分数估计误差会在采样阶段被放大。
训练完毕后，SMLD 采用退火朗之万动力学 Eq. (2) 顺序采样：
$$
\mathbf{x}_i^m = \mathbf{x}_i^{m-1} + \epsilon_i \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i^{m-1}, \sigma_i) + \sqrt{2\epsilon_i}\mathbf{z}_i^m, \qquad m = 1, 2, \dots, M
$$
1. 定位与目的：Section 2.1 Eq. (2)，利用最优分数网络在固定噪声尺度 $\sigma_i$ 下执行 $M$ 步朗之万 MCMC，再逐级从 $i = N$ 退火到 $i = 1$ 生成样本。
2. 直觉与变量性质：$\mathbf{x}_i^m \in \mathbb{R}^d$ 为第 $i$ 噪声尺度第 $m$ 步状态；$\epsilon_i > 0$ 为步长超参数；$\mathbf{z}_i^m \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 为独立标准高斯噪声。初始化 $\mathbf{x}_N^0 \sim \mathcal{N}(\mathbf{x} \mid \mathbf{0}, \sigma_{\max}^2\mathbf{I})$，尺度衔接条件为 $\mathbf{x}_i^0 = \mathbf{x}_{i+1}^M$（$i < N$）。直觉上沿分数方向爬向高概率密度区域，同时注入 $\sqrt{2\epsilon_i}\mathbf{z}_i^m$ 保持平稳分布的熵与探索性。
3. 性质与依据：此式为过阻尼朗之万扩散方程 $\mathrm{d}\mathbf{x} = \nabla_{\mathbf{x}}\log p_{\sigma_i}(\mathbf{x})\mathrm{d}t + \sqrt{2}\mathrm{d}\mathbf{w}$ 的 Euler-Maruyama 离散化（无 Metropolis-Hastings 接受拒绝步，即 ULA）。该连续朗之万 SDE 的 Fokker-Planck 稳态解满足 $-\nabla\cdot(p_{\sigma_i}\nabla\log p_{\sigma_i}) + \Delta p_{\sigma_i} = -\Delta p_{\sigma_i} + \Delta p_{\sigma_i} = 0$，故平稳分布正是 $p_{\sigma_i}(\mathbf{x})$。
4. 收敛条件与边界：仅在 $M \to \infty$、$\epsilon_i \to 0$ 且满足正则条件及分数估计无误差时，$\mathbf{x}_1^M$ 才是 $p_{\sigma_{\min}} \approx p_{\mathrm{data}}$ 的精确样本。
5. 推理用途与后续关联：纯粹属于推理采样器；在 Section 4.2 的 PC 统一视角下，Eq. (2) 将被重新识别为“恒等预测器 + 退火朗之万校正器”的特殊情形。
6. 证据边界：有限步长与有限步数 $M$ 带来不可忽视的离散偏差，这正是后文 Table 1 中纯校正器（C2000）FID 显著劣于 PC1000 的实证根源。
Section 2.2 转向 DDPM（Sohl-Dickstein et al., 2015; Ho et al., 2020），先给出离散前向链、闭式扰动核与变分逆向核（无编号公式第 1 项，`Eq2.2_unnum1`）：
$$
p(\mathbf{x}_i \mid \mathbf{x}_{i-1}) = \mathcal{N}(\mathbf{x}_i; \sqrt{1-\beta_i}\mathbf{x}_{i-1}, \beta_i\mathbf{I}), \qquad p_{\alpha_i}(\mathbf{x}_i \mid \mathbf{x}_0) = \mathcal{N}(\mathbf{x}_i; \sqrt{\alpha_i}\mathbf{x}_0, (1-\alpha_i)\mathbf{I}), \qquad \alpha_i := \prod_{j=1}^i(1-\beta_j)
$$
$$
p_{\alpha_i}(\tilde{\mathbf{x}}) := \int p_{\mathrm{data}}(\mathbf{x})p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\mathrm{d}\mathbf{x}, \qquad p_{\boldsymbol{\theta}}(\mathbf{x}_{i-1} \mid \mathbf{x}_i) = \mathcal{N}\left(\mathbf{x}_{i-1}; \frac{1}{\sqrt{1-\beta_i}}(\mathbf{x}_i + \beta_i \mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}_i, i)), \beta_i\mathbf{I}\right)
$$
1. 定位与目的：Section 2.2 首段，建立 DDPM 的有限步方差保持前向马尔可夫链与分数参数化逆向变分转移核。
2. 直觉与变量性质：$0 < \beta_1, \beta_2, \dots, \beta_N < 1$ 为递增正噪声调度，$\alpha_i \in (0, 1)$ 为信号保留方差比例；前向每步将上一状态缩小 $\sqrt{1-\beta_i}$ 并加入方差 $\beta_i\mathbf{I}$ 的高斯噪声，使末端 $\mathbf{x}_N \approx \mathcal{N}(\mathbf{0}, \mathbf{I})$。逆向核用分数网络 $\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}_i, i)$ 参数化均值，协方差固定为 $\beta_i\mathbf{I}$。
3. 闭式核推导：从前向递推 $\mathbf{x}_i = \sqrt{1-\beta_i}\mathbf{x}_{i-1} + \sqrt{\beta_i}\mathbf{z}_{i-1}$（独立 $\mathbf{z}_{j-1} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$）对 $i$ 归纳：当 $i=1$ 时 $\alpha_1 = 1-\beta_1$，显然 $\mathbf{x}_1 \mid \mathbf{x}_0 \sim \mathcal{N}(\sqrt{\alpha_1}\mathbf{x}_0, (1-\alpha_1)\mathbf{I})$；若 $i-1$ 成立，则 $\mathbf{x}_i$ 为两个独立高斯之和，均值为 $\sqrt{1-\beta_i}\sqrt{\alpha_{i-1}}\mathbf{x}_0 = \sqrt{\alpha_i}\mathbf{x}_0$，方差为 $[(1-\beta_i)(1-\alpha_{i-1}) + \beta_i]\mathbf{I} = (1 - \alpha_{i-1} + \beta_i\alpha_{i-1})\mathbf{I} = (1 - (1-\beta_i)\alpha_{i-1})\mathbf{I} = (1-\alpha_i)\mathbf{I}$（精确等式）。
4. 边界条件：要求 $0 < \beta_i < 1$ 以确保 $\sqrt{1-\beta_i}$ 与 $\sqrt{\beta_i}$ 为实数正值；末端近似 $\mathbf{x}_N \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 要求 $\alpha_N \approx 0$。
5. 用途：闭式 $p_{\alpha_i}(\mathbf{x}_i \mid \mathbf{x}_0)$ 使训练可直接一步采样任意时刻 $\mathbf{x}_i$ 而不必串行模拟马尔可夫链；逆向核 $p_{\boldsymbol{\theta}}(\mathbf{x}_{i-1} \mid \mathbf{x}_i)$ 则定义离散生成图形模型 $\prod_{i=1}^N p_{\boldsymbol{\theta}}(\mathbf{x}_{i-1} \mid \mathbf{x}_i)$。
6. 证据边界：逆向核方差固定为 $\beta_i\mathbf{I}$ 是 Ho et al. (2020) 的特定选择之一，仅当步长足够小（$\beta_i \ll 1$）时才与精确逆向条件高斯方差吻合。
在此基础上，作者将 Ho et al. (2020) 的重加权 ELBO 目标 $L_{\mathrm{simple}}$ 改写为分数匹配形式 Eq. (3)：
$$
\boldsymbol{\theta}^* = \arg\min_{\boldsymbol{\theta}} \sum_{i=1}^N (1-\alpha_i)\mathbb{E}_{p_{\mathrm{data}}(\mathbf{x})}\mathbb{E}_{p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x})}\left[\left\|\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, i) - \nabla_{\tilde{\mathbf{x}}}\log p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\right\|_2^2\right]
$$
1. 定位与目的：Section 2.2 Eq. (3)，显式揭示 DDPM 的 $L_{\mathrm{simple}}$ 实质上与 SMLD 的 Eq. (1) 同属加权去噪分数匹配。
2. 直觉与变量性质：权重 $(1-\alpha_i) > 0$ 为第 $i$ 步扰动核的噪声方差；$\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, i) \in \mathbb{R}^d$ 以离散步索引 $i$ 为条件输出分数估计。
3. 等价性推导（补推与 $L_{\mathrm{simple}}$ 的对应）：由 $p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) = \mathcal{N}(\tilde{\mathbf{x}}; \sqrt{\alpha_i}\mathbf{x}, (1-\alpha_i)\mathbf{I})$ 可写重参数化 $\tilde{\mathbf{x}} = \sqrt{\alpha_i}\mathbf{x} + \sqrt{1-\alpha_i}\mathbf{z}$（$\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$），因此条件分数为精确等式：
$$
\nabla_{\tilde{\mathbf{x}}}\log p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) = -\frac{\tilde{\mathbf{x}} - \sqrt{\alpha_i}\mathbf{x}}{1-\alpha_i} = -\frac{\mathbf{z}}{\sqrt{1-\alpha_i}}
$$
将其代入 Eq. (3) 得 $(1-\alpha_i)\|\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, i) + \mathbf{z}/\sqrt{1-\alpha_i}\|_2^2 = \|-\sqrt{1-\alpha_i}\mathbf{s}_{\boldsymbol{\theta}}(\tilde{\mathbf{x}}, i) - \mathbf{z}\|_2^2$，这正是 Ho et al. (2020) 中预测标准高斯噪声向量 $\mathbf{z}$ 的无权均方误差损失 $L_{\mathrm{simple}}$。再按与 Eq. (1) 相同的 Vincent (2011) 展开，可知在充分数据与容量下最优解 $\mathbf{s}_{\boldsymbol{\theta}^*}(\tilde{\mathbf{x}}, i) = \nabla_{\tilde{\mathbf{x}}}\log p_{\alpha_i}(\tilde{\mathbf{x}})$ 几乎处处成立。
4. 边界条件：需要 $1-\alpha_i > 0$（即 $i \ge 1$ 且 $\beta_1 > 0$）以避免除以零。
5. 训练用途：作为 DDPM 离散基线（Table 1、Table 2、Table 3 中无 `cont.` 后缀模型）的训练目标，也是 Section 3.3 连续目标 Eq. (7) 的离散原型之一。
6. 证据边界：重加权 ELBO 放弃了严格变分下界的理论权重，因此虽提升采样质量（FID 3.17 优于严格 ELBO 的 13.51），但并非直接优化负对数似然。
对应 Eq. (3) 的采样规则为祖先采样（ancestral sampling）Eq. (4)：
$$
\mathbf{x}_{i-1} = \frac{1}{\sqrt{1-\beta_i}}\left(\mathbf{x}_i + \beta_i \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i, i)\right) + \sqrt{\beta_i}\mathbf{z}_i, \qquad i = N, N-1, \dots, 1
$$
1. 定位与目的：Section 2.2 Eq. (4)，从先验 $\mathbf{x}_N \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 出发沿变分逆向图模型 $\prod_{i=1}^N p_{\boldsymbol{\theta}^*}(\mathbf{x}_{i-1} \mid \mathbf{x}_i)$ 逐步采样回数据空间。
2. 直觉与变量性质：$\mathbf{z}_i \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 独立同分布；每步先沿最优分数修正当前状态并按 $1/\sqrt{1-\beta_i}$ 放大（抵消前向收缩），再注入标准差 $\sqrt{\beta_i}$ 的高斯噪声。
3. 推导来源：直接将 $p_{\boldsymbol{\theta}^*}(\mathbf{x}_{i-1} \mid \mathbf{x}_i) = \mathcal{N}(\mathbf{x}_{i-1}; \frac{1}{\sqrt{1-\beta_i}}(\mathbf{x}_i + \beta_i \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i, i)), \beta_i\mathbf{I})$ 做高斯重参数化即得 Eq. (4)（精确等式）。
4. 边界与索引核对：逆向索引从 $i = N$ 递减至 $i = 1$；实际在 $i=1$ 步时是否加噪声涉及终末去噪（Appendix G 指出 DDPM 在最后一步不加噪声即隐含去噪，而本文所有实验统一在采样末端执行一次基于 Tweedie 公式的去噪）。
5. 推理用途与后续关联：在 Appendix E 中作者将借 $\beta_i \to 0$ 的泰勒展开证明 Eq. (4) 与逆向扩散离散化 Eq. (46) 在一阶近似下等价，从而将其纳入逆时间 VP SDE 的数值求解器家族。
6. 证据边界：直接由离散变分推导而来，难以轻易迁移到任意新型连续 SDE（这是 Section 4.1 提出通用 reverse diffusion 采样器的动机）。
最后，Section 2.2 末句给出联系 SMLD 与 DDPM 损失权重的统一比例关系（无编号公式第 2 项，`Eq2.2_unnum2`）：
$$
\sigma_i^2 \propto 1 / \mathbb{E}\left[\|\nabla_{\mathbf{x}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\|_2^2\right], \qquad (1-\alpha_i) \propto 1 / \mathbb{E}\left[\|\nabla_{\mathbf{x}}\log p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\|_2^2\right]
$$
1. 定位与目的：Section 2.2 末句，揭示 Eq. (1) 的权重 $\sigma_i^2$ 与 Eq. (3) 的权重 $(1-\alpha_i)$ 遵循同一函数律，为 Section 3.3 连续权重 $\lambda(t)$ 的选择提供直接依据。
2. 直觉与变量性质：噪声越小，条件分数幅值越大，取其期望平方范数的倒数作为权重可将不同尺度下的单步损失归一化到相同量级 $d$。
3. 精确验证与原文记号核对：对高斯扰动核的扰动变量 $\tilde{\mathbf{x}}$ 求梯度有 $\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) = -\mathbf{z}/\sigma_i$ 与 $\nabla_{\tilde{\mathbf{x}}}\log p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) = -\mathbf{z}/\sqrt{1-\alpha_i}$，因 $\mathbb{E}[\|\mathbf{z}\|_2^2] = d$，立得精确等式：
$$
\frac{1}{\mathbb{E}\left[\|\nabla_{\tilde{\mathbf{x}}}\log p_{\sigma_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\|_2^2\right]} = \frac{\sigma_i^2}{d} \propto \sigma_i^2, \qquad \frac{1}{\mathbb{E}\left[\|\nabla_{\tilde{\mathbf{x}}}\log p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x})\|_2^2\right]} = \frac{1-\alpha_i}{d} \propto 1-\alpha_i
$$
需严格核对原文排版细节：Section 2.2 末句把梯度下标印作 $\nabla_{\mathbf{x}}$ 而非 $\nabla_{\tilde{\mathbf{x}}}$；对 SMLD 核因 $\tilde{\mathbf{x}}-\mathbf{x}$ 反对称故二者范数相等，但对 DDPM 核 $\nabla_{\mathbf{x}}\log p_{\alpha_i}(\tilde{\mathbf{x}} \mid \mathbf{x}) = \sqrt{\alpha_i}(\tilde{\mathbf{x}}-\sqrt{\alpha_i}\mathbf{x})/(1-\alpha_i)$ 会多出因子 $\alpha_i$，而 Section 3.3 中对应的连续版已准确写为 $\nabla_{\mathbf{x}(t)}\log p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$，说明 Section 2.2 末句的 $\nabla_{\mathbf{x}}$ 属于轻微下标笔误，真实含义应为对扰动变量的分数。
4. 边界条件：仅适用于高斯或期望平方分数范数有限且非零的扰动核。
5. 用途：直接指导连续时间目标 Eq. (7) 的默认权重设定 $\lambda(t)$。
6. 证据边界：该权重属于经验上提升样本质量的有效启发式（对应 DDPM 的 $L_{\mathrm{simple}}$），并不等价于最大似然训练权重（如后文 Table 2 注释，本文即便不采用最大似然权重仍取得了 2.99 bits/dim，但不同权重在似然与 FID 间可能存在权衡）。
至此，SMLD 与 DDPM 在扰动核、训练目标、权重选择与采样形态上的数学共性已全部明晰，顺理成章进入 Section 3 的连续时间 SDE 统一框架。

## <font color="#ff0000">3.Score-Based Generative Modeling with SDEs</font>
原文 Section 3（`SCORE-BASED GENERATIVE MODELING WITH SDES`）是全篇理论核心，将离散多尺度加噪推广为连续时间扩散过程（Section 3.1）、引入逆时间 SDE 采样原理（Section 3.2）、构建连续时间分数匹配目标（Section 3.3），并给出 VE、VP 与新提出的 sub-VP 三大具体 SDE 家族（Section 3.4）。整体框架直觉汇总于 [Fig2 精读](#fig2)。
Section 3.1（`PERTURBING DATA WITH SDES`）将噪声尺度从有限集合扩展为连续时间区间 $t \in [0, T]$ 上的随机过程 $\{\mathbf{x}(t)\}_{t=0}^T$，其中 $\mathbf{x}(0) \sim p_0$（拥有独立同分布训练样本的数据分布）而 $\mathbf{x}(T) \sim p_T$（不含 $p_0$ 信息的易采样先验，如固定均值与方差的高斯分布）。该前向扩散过程定义为 Itô SDE Eq. (5)：
$$
\mathrm{d}\mathbf{x} = \mathbf{f}(\mathbf{x}, t)\mathrm{d}t + g(t)\mathrm{d}\mathbf{w}
$$
1. 定位与目的：Section 3.1 Eq. (5)，建立无数据依赖、无任何可训练参数的连续加噪动力学，用以在 $t \in [0, T]$ 上把复杂数据分布 $p_0$ 平滑推向先验 $p_T$。
2. 直觉与变量性质：$\mathbf{x} = \mathbf{x}(t) \in \mathbb{R}^d$ 为状态向量；$\mathbf{f}(\cdot, t) : \mathbb{R}^d \to \mathbb{R}^d$ 为确定性漂移系数（控制轨迹的宏观拉动或收缩趋势）；$g(\cdot) : \mathbb{R} \to \mathbb{R}$ 为标量扩散系数（控制各向同性高斯噪声注入速率）；$\mathbf{w}$ 为 $d$ 维标准维纳过程（布朗运动），增量 $\mathrm{d}\mathbf{w} \sim \mathcal{N}(\mathbf{0}, \mathrm{d}t\mathbf{I})$。正文为清晰起见令扩散系数为与 $\mathbf{x}$ 无关的标量 $g(t)$，Appendix A Eq. (15) 则推广至矩阵值状态相关 $\mathbf{G}(\mathbf{x}, t) \in \mathbb{R}^{d \times d}$。
3. 性质与唯一性依据：Eq. (5) 为前向模型定义式。依据 Øksendal (2003)，只要系数 $\mathbf{f}(\mathbf{x}, t)$ 与 $g(t)$ 在状态 $\mathbf{x}$ 与时间 $t$ 上满足全局 Lipschitz 条件（及线性增长条件），该 Itô SDE 即存在唯一强解，并唯一诱导出边缘密度 $p_t(\mathbf{x})$ 及转移核 $p_{st}(\mathbf{x}(t) \mid \mathbf{x}(s))$（$0 \le s < t \le T$）。
4. 维度与边界核对：$\mathbf{f}(\mathbf{x}, t)\mathrm{d}t \in \mathbb{R}^d$，$g(t)\mathrm{d}\mathbf{w} \in \mathbb{R}^d$；要求严格遵循 Itô 积分解释（而非 Stratonovich 解释），对于与 $\mathbf{x}$ 无关的 $g(t)$ 两者一致，但推广至 Appendix A 状态相关 $\mathbf{G}(\mathbf{x}, t)$ 时 Itô 解释会决定逆向漂移中出现散度修正项。
5. 用途：作为整个生成框架的固定“数据破坏器”，定义所有中间时刻的扰动核 $p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$，本身无需任何优化，从而天然保证后续概率流编码的唯一可识别性。
6. 证据边界：能否在有限终点 $T$ 令 $p_T$ 足够接近简单先验，取决于 $\mathbf{f}$ 与 $g$ 的具体设计（如 Section 3.4 的 VE、VP、sub-VP）。
Section 3.2（`GENERATING SAMPLES BY REVERSING THE SDE`）给出反向生成的理论核心——引用 Anderson (1982) 提出的逆时间 SDE Eq. (6)：
$$
\mathrm{d}\mathbf{x} = \left[\mathbf{f}(\mathbf{x}, t) - g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right]\mathrm{d}t + g(t)\mathrm{d}\bar{\mathbf{w}}
$$
1. 定位与目的：Section 3.2 Eq. (6)，证明前向扩散的时间反演仍是扩散过程，且其精确漂移只需在前向漂移上扣除 $g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$，从而把“从噪声生成数据”归约为“估计时间相关分数场”。
2. 直觉与变量性质：时间从 $T$ 倒流至 $0$，故 $\mathrm{d}t < 0$ 为无穷小负时间步长；$\bar{\mathbf{w}}$ 为时间倒流方向上的标准维纳过程；$\nabla_{\mathbf{x}}\log p_t(\mathbf{x}) \in \mathbb{R}^d$ 为前向过程在时刻 $t$ 边缘密度的分数函数。注意因 $\mathrm{d}t < 0$，漂移项中 $-g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\mathrm{d}t = +g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})(-\mathrm{d}t)$ 实际推动状态沿分数正方向移向高概率密度区，抵消前向扩散导致的熵增。
3. 推导依据（引用 Anderson, 1982 并用 Fokker-Planck 方程核验边缘一致性）：前向 SDE Eq. (5) 的边缘密度满足 Fokker-Planck 方程：
$$
\frac{\partial p_t(\mathbf{x})}{\partial t} = -\nabla_{\mathbf{x}}\cdot\left[\mathbf{f}(\mathbf{x}, t)p_t(\mathbf{x})\right] + \frac{1}{2}g(t)^2\Delta_{\mathbf{x}}p_t(\mathbf{x})
$$
利用 $\Delta_{\mathbf{x}}p_t(\mathbf{x}) = \nabla_{\mathbf{x}}\cdot(\nabla_{\mathbf{x}}p_t(\mathbf{x})) = \nabla_{\mathbf{x}}\cdot(p_t(\mathbf{x})\nabla_{\mathbf{x}}\log p_t(\mathbf{x}))$，把 $+\frac{1}{2}g(t)^2\Delta_{\mathbf{x}}p_t(\mathbf{x})$ 改写为 $+\nabla_{\mathbf{x}}\cdot[g(t)^2 p_t(\mathbf{x})\nabla_{\mathbf{x}}\log p_t(\mathbf{x})] - \frac{1}{2}g(t)^2\Delta_{\mathbf{x}}p_t(\mathbf{x})$，即得精确等式：
$$
\frac{\partial p_t(\mathbf{x})}{\partial t} = -\nabla_{\mathbf{x}}\cdot\left\{\left[\mathbf{f}(\mathbf{x}, t) - g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right]p_t(\mathbf{x})\right\} - \frac{1}{2}g(t)^2\Delta_{\mathbf{x}}p_t(\mathbf{x})
$$
由于时间反向流逝（令时间反向推进量对应 $-\mathrm{d}t > 0$），将上式两端乘以 $-1$，可见扩散项系数重新变为正值 $+\frac{1}{2}g(t)^2\Delta_{\mathbf{x}}p_t(\mathbf{x})$，而反向推进的漂移变为 $-\left[\mathbf{f}(\mathbf{x}, t) - g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right]$，与 Eq. (6) 在负步长 $\mathrm{d}t$ 下的正向时间演化完全吻合（完整路径测度反演证明见 Anderson, 1982）。
4. 正则条件与边界：需满足 Anderson (1982) 所要求的光滑性、密度正性及分数场局部有界性；特别地在 $t \to 0$ 时若 $p_0$ 支集在低维流形上，分数范数可能发散，这正是 Appendix C 引入截断下界 $\epsilon > 0$ 的数学根源。
5. 用途：作为全部随机采样器（通用数值 SDE 求解器、reverse diffusion 采样器与 PC 采样器）的直接积分对象；推理时将未知真实分数 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$ 替换为训练好的 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}, t)$。
6. 证据边界：若初始先验 $p_T$ 与前向真实末端分布存在偏差，或 $\mathbf{s}_{\boldsymbol{\theta}^*}$ 存在估计误差，或数值离散步长过大，则逆向采样分布会偏离 $p_0$；但该式在精确分数与精确初值条件下是严格无近似的理论恒等式。
Section 3.3（`ESTIMATING SCORES FOR THE SDE`）将离散去噪分数匹配 Eqs. (1)、(3) 推广到连续时间区间 $[0, T]$，给出核心训练目标 Eq. (7)：
$$
\boldsymbol{\theta}^* = \arg\min_{\boldsymbol{\theta}} \mathbb{E}_t\left\{\lambda(t)\mathbb{E}_{\mathbf{x}(0)}\mathbb{E}_{\mathbf{x}(t) \mid \mathbf{x}(0)}\left[\left\|\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t) - \nabla_{\mathbf{x}(t)}\log p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))\right\|_2^2\right]\right\}
$$
1. 定位与目的：Section 3.3 Eq. (7)，以连续时间加权去噪分数匹配训练单个时间条件神经网络 $\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, t)$，使之对几乎所有 $(\mathbf{x}, t)$ 逼近 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$。
2. 直觉与变量性质：$t$ 在 $[0, T]$ 上均匀采样（实践中按 Appendix C 在 $[\epsilon, T]$ 上采样以避开 $t=0$ 数值发散）；$\lambda : [0, T] \to \mathbb{R}_{>0}$ 为正标量权重函数；$\mathbf{x}(0) \sim p_0(\mathbf{x})$，$\mathbf{x}(t) \sim p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$。仿照 Section 2.2 的规律，作者推荐选取权重：
$$
\lambda(t) \propto 1 / \mathbb{E}\left[\left\|\nabla_{\mathbf{x}(t)}\log p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))\right\|_2^2\right]
$$
3. 推导依据：固定任意时刻 $t \in (0, T]$，对内层双重期望 $\mathbb{E}_{\mathbf{x}(0)}\mathbb{E}_{\mathbf{x}(t) \mid \mathbf{x}(0)}[\|\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t) - \nabla_{\mathbf{x}(t)}\log p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))\|_2^2]$ 应用与 Eq. (1) 相同的 Vincent (2011) 恒等变换：因 $p_t(\mathbf{x}(t)) = \int p_0(\mathbf{x}(0))p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))\mathrm{d}\mathbf{x}(0)$，交叉项中对 $\mathbf{x}(0)$ 的条件期望精确等于 $\nabla_{\mathbf{x}(t)}\log p_t(\mathbf{x}(t))$，从而内层期望与显式分数匹配损失 $\mathbb{E}_{p_t(\mathbf{x}(t))}[\|\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t) - \nabla_{\mathbf{x}(t)}\log p_t(\mathbf{x}(t))\|_2^2]$ 仅差一个与 $\boldsymbol{\theta}$ 无关的常数。再因 $\lambda(t) > 0$ 且外层在 $[0, T]$ 上取均匀期望，整体最优解 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}, t)$ 对几乎所有 $(\mathbf{x}, t)$ 精确等于 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$。
4. 可行性条件与非仿射扩展：直接高效计算 Eq. (7) 要求已知扰动核 $p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$ 的解析形式。当 $\mathbf{f}(\cdot, t)$ 关于 $\mathbf{x}$ 为仿射函数（且扩散系数与 $\mathbf{x}$ 无关）时，$p_{0t}$ 恒为高斯分布，其均值与方差可用 Särkkä & Solin (2019) 第 5.5 节的线性 SDE 矩微分方程闭式求得（详见 Appendix B Eq. (29)）。对于更一般的非线性 SDE，可求解 Kolmogorov 前向方程，或直接模拟前向 SDE 采样 $\mathbf{x}(t)$ 并改用切片分数匹配（Song et al., 2019a，见 Appendix A Eq. (19)）或有限差分分数匹配（Pang et al., 2020），以绕过 $\nabla_{\mathbf{x}(t)}\log p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$ 的解析计算。
5. 训练用途与实证作用：相比离散目标 Eqs. (1)、(3)，使用 Eq. (7) 连续训练对应 Table 2 与 Table 3 中全部带 `cont.` 标记的模型，配合随机傅里叶特征时间编码（Appendix H.2），在所有 VE、VP、sub-VP 设置下均进一步改善了 FID 与测试 NLL。
6. 证据边界：文中采用的 $\lambda(t) \propto 1/\mathbb{E}[\|\nabla_{\mathbf{x}(t)}\log p_{0t}\|_2^2]$ 并非严格最大似然加权（后者需取 $\lambda(t) = g(t)^2$ 对应后续研究中的似然加权），但即便如此 sub-VP 连续模型已在 Table 2 刷新均匀去量化 CIFAR-10 似然。
Section 3.4（`EXAMPLES: VE, VP SDES AND BEYOND`）具体展示如何把 SMLD 与 DDPM 还原为两类经典 SDE，并在此启发下构造出新成员 sub-VP SDE（完整证明详见 Appendix B）。
首先考察 SMLD 的离散马尔可夫链 Eq. (8)：
$$
\mathbf{x}_i = \mathbf{x}_{i-1} + \sqrt{\sigma_i^2 - \sigma_{i-1}^2}\mathbf{z}_{i-1}, \qquad i = 1, \dots, N
$$
1. 定位与目的：Section 3.4 Eq. (8)，将 SMLD 原本相互独立的 $N$ 个边缘高斯扰动核 $p_{\sigma_i}(\mathbf{x} \mid \mathbf{x}_0) = \mathcal{N}(\mathbf{x}; \mathbf{x}_0, \sigma_i^2\mathbf{I})$ 改写为等价的逐步增量马尔可夫链，以便取 $N \to \infty$ 的连续极限。
2. 直觉与变量性质：$\mathbf{z}_{i-1} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 独立同分布；约定 $\sigma_0 = 0$ 且 $\sigma_1 < \dots < \sigma_N$ 以保证 $\sigma_i^2 - \sigma_{i-1}^2 > 0$。每一步只叠加增量方差 $\sigma_i^2 - \sigma_{i-1}^2$ 而不对状态做任何收缩。
3. 边缘一致性推导：从 $\mathbf{x}_0$ 出发累加 Eq. (8) 至第 $i$ 步，得精确展开 $\mathbf{x}_i = \mathbf{x}_0 + \sum_{j=1}^i \sqrt{\sigma_j^2 - \sigma_{j-1}^2}\mathbf{z}_{j-1}$。由于各 $\mathbf{z}_{j-1}$ 相互独立且服从 $\mathcal{N}(\mathbf{0}, \mathbf{I})$，条件均值 $\mathbb{E}[\mathbf{x}_i \mid \mathbf{x}_0] = \mathbf{x}_0$，条件协方差为裂项和 $\sum_{j=1}^i (\sigma_j^2 - \sigma_{j-1}^2)\mathbf{I} = (\sigma_i^2 - \sigma_0^2)\mathbf{I} = \sigma_i^2\mathbf{I}$，故 $\mathbf{x}_i \mid \mathbf{x}_0$ 精确服从 SMLD 的扰动核 $p_{\sigma_i}(\mathbf{x} \mid \mathbf{x}_0)$。
4. 边界条件：依赖严格单调递增序列 $0 = \sigma_0 < \sigma_1 < \dots < \sigma_N$；注意 $\sigma_0 = 0$ 与 $\sigma_1 = \sigma_{\min} > 0$ 在连续化时会在 $t=0$ 处造成跳变间断（Appendix C 专门讨论并用 $t \in [\epsilon, 1]$ 规避）。
5. 用途：充当从离散 SMLD 过渡到连续 VE SDE Eq. (9) 以及在 Appendix F 中推导 SMLD 祖先采样 Eq. (47) 的桥梁。
6. 证据边界：边缘等价性为严格数学恒等式，但在 $N$ 有限时离散步长仍受噪声尺度网格分辨率制约。
对 Eq. (8) 取 $N \to \infty$ 连续极限，即得方差爆炸随机微分方程（Variance Exploding SDE，VE SDE）Eq. (9)：
$$
\mathrm{d}\mathbf{x} = \sqrt{\frac{\mathrm{d}[\sigma^2(t)]}{\mathrm{d}t}}\mathrm{d}\mathbf{w}
$$
1. 定位与目的：Section 3.4 Eq. (9)，给出 SMLD 在无穷多噪声尺度下的连续时间 SDE 形式，并揭示其无漂移（$\mathbf{f}(\mathbf{x}, t) = \mathbf{0}$）、纯扩散本质。
2. 直觉与变量性质：$t \in [0, 1]$ 为连续时间索引；$\sigma(t)$ 为噪声序列 $\{\sigma_i\}_{i=1}^N$ 的连续极限函数，扩散系数 $g(t) = \sqrt{\frac{\mathrm{d}[\sigma^2(t)]}{\mathrm{d}t}}$。随着 $t$ 增大，状态方差单调累积至 $\sigma^2(t) - \sigma^2(0)$，当 $t \to \infty$（若 $\sigma(t)$ 持续增长）方差无界爆炸，故名 VE SDE。
3. 连续极限推导（完整衔接 Appendix B Eq. (20)–(21)）：令步长 $\Delta t = \frac{1}{N}$，记 $\mathbf{x}(\frac{i}{N}) = \mathbf{x}_i$、$\sigma(\frac{i}{N}) = \sigma_i$、$\mathbf{z}(\frac{i}{N}) = \mathbf{z}_i$，将 Eq. (8) 改写为 $t \in \{0, \frac{1}{N}, \dots, \frac{N-1}{N}\}$ 上的递推：
$$
\mathbf{x}(t + \Delta t) = \mathbf{x}(t) + \sqrt{\sigma^2(t + \Delta t) - \sigma^2(t)}\mathbf{z}(t)
$$
假设 $\sigma^2(t)$ 在 $t \in (0, 1]$ 上可微且递增，当 $\Delta t \ll 1$ 时由一阶泰勒展开 $\sigma^2(t + \Delta t) - \sigma^2(t) = \frac{\mathrm{d}[\sigma^2(t)]}{\mathrm{d}t}\Delta t + o(\Delta t)$，代入得：
$$
\mathbf{x}(t + \Delta t) \approx \mathbf{x}(t) + \sqrt{\frac{\mathrm{d}[\sigma^2(t)]}{\mathrm{d}t}}\sqrt{\Delta t}\mathbf{z}(t)
$$
因 $\sqrt{\Delta t}\mathbf{z}(t) \sim \mathcal{N}(\mathbf{0}, \Delta t\mathbf{I})$ 具有标准维纳增量的分布与独立增量性质，令 $\Delta t \to 0$ 即收敛为 Itô SDE Eq. (9)。
4. 边界与正则性：需要 $\sigma^2(t)$ 连续可微且 $\frac{\mathrm{d}[\sigma^2(t)]}{\mathrm{d}t} \ge 0$；对等比噪声调度 $\sigma(t) = \sigma_{\min}(\sigma_{\max}/\sigma_{\min})^t$（$t \in (0, 1]$），$t=0$ 处存在 $\sigma(0)=0 \ne \sigma(0^+)=\sigma_{\min}$ 的不可微跳跃（Appendix C）。
5. 用途：作为 NCSN++ 系列模型的底层动力学，在 Table 3 中产出全篇最佳无条件 CIFAR-10 FID（2.20）与 IS（9.89），并支撑 $1024 \times 1024$ CelebA-HQ 高清样本生成。
6. 证据边界：原文明确指出 VE SDE 的样本质量通常优于 VP/sub-VP，但概率流 ODE 下的对数似然通常更差且高维 ODE 采样质量退化更明显（Section 4.4 与 Appendix D.4）。
紧接着，作者重写 DDPM 的离散前向马尔可夫链 Eq. (10)：
$$
\mathbf{x}_i = \sqrt{1-\beta_i}\mathbf{x}_{i-1} + \sqrt{\beta_i}\mathbf{z}_{i-1}, \qquad i = 1, \dots, N
$$
1. 定位与目的：Section 3.4 Eq. (10)，给出与 Section 2.2 转移核 $p(\mathbf{x}_i \mid \mathbf{x}_{i-1}) = \mathcal{N}(\mathbf{x}_i; \sqrt{1-\beta_i}\mathbf{x}_{i-1}, \beta_i\mathbf{I})$ 对应的显式随机递推式，为推导 VP SDE 准备离散起点。
2. 直觉与变量性质：$\mathbf{z}_{i-1} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$ 独立同分布；每步先以 $\sqrt{1-\beta_i}$ 衰减当前状态幅值，再以 $\sqrt{\beta_i}$ 补充标准高斯噪声，两者平方和恒为 $1$，从而维持单位方差尺度。
3. 性质说明：此式是 $p(\mathbf{x}_i \mid \mathbf{x}_{i-1})$ 的直接重参数化（精确等式），与 Eq. (8) 的关键差异在于出现了状态收缩因子 $\sqrt{1-\beta_i}$，这在连续极限中将直接催生非零负线性漂移项。
4. 边界条件：需要 $0 < \beta_i < 1$ 且当 $N \to \infty$ 时 $\beta_i = O(1/N)$，否则极限退化。
5. 用途：作为 Appendix B Eqs. (22)–(25) 推导 VP SDE 与 Appendix E 构造 DDPM 逆向扩散采样器的直接出发点。
6. 证据边界：严格对应 Ho et al. (2020) 的离散前向扩散过程。
对 Eq. (10) 施加连续时间极限，导出方差保持随机微分方程（Variance Preserving SDE，VP SDE）Eq. (11)：
$$
\mathrm{d}\mathbf{x} = -\frac{1}{2}\beta(t)\mathbf{x}\mathrm{d}t + \sqrt{\beta(t)}\mathrm{d}\mathbf{w}
$$
1. 定位与目的：Section 3.4 Eq. (11)，给出 DDPM 在 $N \to \infty$ 下的连续时间 SDE 形式，明确其属于时间非齐次的 Ornstein-Uhlenbeck 类扩散过程，且具有方差有界与单位方差不变性。
2. 直觉与变量性质：漂移系数为线性收缩项 $\mathbf{f}(\mathbf{x}, t) = -\frac{1}{2}\beta(t)\mathbf{x}$，扩散系数为 $g(t) = \sqrt{\beta(t)}$，其中 $\beta(t) \ge 0$ 为缩放噪声序列 $\bar{\beta}_i = N\beta_i$ 的连续极限函数（$t \in [0, 1]$）。
3. 连续极限与方差保持推导（严格对应 Appendix B Eqs. (22)–(26)）：引入辅助序列 $\bar{\beta}_i = N\beta_i$，记 $\Delta t = \frac{1}{N}$ 与 $\beta(\frac{i}{N}) = \bar{\beta}_i$、$\mathbf{x}(\frac{i}{N}) = \mathbf{x}_i$、$\mathbf{z}(\frac{i}{N}) = \mathbf{z}_i$，则 Eq. (10) 改写为：
$$
\mathbf{x}(t + \Delta t) = \sqrt{1 - \beta(t + \Delta t)\Delta t}\mathbf{x}(t) + \sqrt{\beta(t + \Delta t)\Delta t}\mathbf{z}(t)
$$
当 $\Delta t \ll 1$ 时利用泰勒展开 $\sqrt{1 - \beta(t + \Delta t)\Delta t} = 1 - \frac{1}{2}\beta(t + \Delta t)\Delta t + o(\Delta t)$ 及连续性 $\beta(t + \Delta t) = \beta(t) + o(1)$，得到：
$$
\mathbf{x}(t + \Delta t) \approx \mathbf{x}(t) - \frac{1}{2}\beta(t)\mathbf{x}(t)\Delta t + \sqrt{\beta(t)}\sqrt{\Delta t}\mathbf{z}(t)
$$
令 $\Delta t \to 0$ 即收敛为 Itô SDE Eq. (11)。对其协方差矩阵 $\boldsymbol{\Sigma}_{\mathrm{VP}}(t) := \mathrm{Cov}[\mathbf{x}(t)]$ 应用线性 SDE 协方差 ODE $\frac{\mathrm{d}\boldsymbol{\Sigma}_{\mathrm{VP}}(t)}{\mathrm{d}t} = -\beta(t)\boldsymbol{\Sigma}_{\mathrm{VP}}(t) + \beta(t)\mathbf{I} = \beta(t)(\mathbf{I} - \boldsymbol{\Sigma}_{\mathrm{VP}}(t))$（Appendix B），积分得 $\boldsymbol{\Sigma}_{\mathrm{VP}}(t) = \mathbf{I} + e^{-\int_0^t \beta(s)\mathrm{d}s}(\boldsymbol{\Sigma}_{\mathrm{VP}}(0) - \mathbf{I})$。由此立见：任意有限初始协方差下 $\boldsymbol{\Sigma}_{\mathrm{VP}}(t)$ 恒有界，且若 $\boldsymbol{\Sigma}_{\mathrm{VP}}(0) = \mathbf{I}$ 则对一切 $t \ge 0$ 恒有 $\boldsymbol{\Sigma}_{\mathrm{VP}}(t) \equiv \mathbf{I}$，“Variance Preserving”由此得名。
4. 边界条件：要求 $\beta(t)$ 连续非负；终端收敛至 $\mathcal{N}(\mathbf{0}, \mathbf{I})$ 需要 $\int_0^T \beta(s)\mathrm{d}s$ 足够大（在 Appendix C 的线性调度 $\bar{\beta}_{\min}=0.1, \bar{\beta}_{\max}=20, T=1$ 下积分值为 $10.05$，衰减因子 $e^{-10.05} \approx 4.3 \times 10^{-5}$）。
5. 用途：作为 DDPM 与 DDPM++ (VP) 模型的连续动力学，在 Table 2 与 Table 3 中同时展现稳健的采样质量与良好概率流 ODE 兼容性。
6. 证据边界：在 $t \to 0$ 时 $\mathbf{x}(t)$ 方差趋零，训练与采样仍需截断至 $[\epsilon, 1]$（Appendix C 采样取 $\epsilon = 10^{-3}$，训练与似然取 $\epsilon = 10^{-5}$）。
受 VP SDE 启发，作者提出本文原创的新型 SDE——sub-VP SDE Eq. (12)：
$$
\mathrm{d}\mathbf{x} = -\frac{1}{2}\beta(t)\mathbf{x}\mathrm{d}t + \sqrt{\beta(t)\left(1 - e^{-2\int_0^t \beta(s)\mathrm{d}s}\right)}\mathrm{d}\mathbf{w}
$$
1. 定位与目的：Section 3.4 Eq. (12)，在保留与 VP SDE 完全相同线性漂移与标准高斯渐近先验的前提下，压低一切中间时刻的扩散注入强度，以获得更平滑的密度演化与更优的对数似然表现。
2. 直觉与变量性质：漂移系数仍为 $-\frac{1}{2}\beta(t)\mathbf{x}$；扩散系数相较 VP SDE 多乘一个严格落在 $[0, 1)$ 内的单调递增衰减因子 $\sqrt{1 - e^{-2\int_0^t \beta(s)\mathrm{d}s}}$，在 $t \to 0$ 附近扩散幅度更小，随 $t$ 增大趋近于 $\sqrt{\beta(t)}$。
3. 协方差上界与转移核推导（完整对应 Appendix B Eqs. (27)–(29)）：因漂移与 VP SDE 相同，条件均值 $\mathbb{E}[\mathbf{x}(t) \mid \mathbf{x}(0)] = \mathbf{x}(0)e^{-\frac{1}{2}\int_0^t \beta(s)\mathrm{d}s}$ 与无条件均值均与 VP SDE 完全一致。对协方差矩阵 $\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t) := \mathrm{Cov}[\mathbf{x}(t)]$ 列出线性 SDE 协方差 ODE：
$$
\frac{\mathrm{d}\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t)}{\mathrm{d}t} = -\beta(t)\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t) + \beta(t)\left(1 - e^{-2\int_0^t \beta(s)\mathrm{d}s}\right)\mathbf{I}
$$
乘以积分因子 $e^{\int_0^t \beta(s)\mathrm{d}s}$ 后得 $\frac{\mathrm{d}}{\mathrm{d}t}\left(e^{\int_0^t \beta(s)\mathrm{d}s}\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t)\right) = \beta(t)\left(e^{\int_0^t \beta(s)\mathrm{d}s} - e^{-\int_0^t \beta(s)\mathrm{d}s}\right)\mathbf{I}$。从 $0$ 到 $t$ 精确积分右侧得 $\left(e^{\int_0^t \beta(s)\mathrm{d}s} + e^{-\int_0^t \beta(s)\mathrm{d}s} - 2\right)\mathbf{I}$，两端同乘 $e^{-\int_0^t \beta(s)\mathrm{d}s}$ 即证得 Appendix B Eq. (28)：
$$
\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t) = \mathbf{I} + e^{-2\int_0^t \beta(s)\mathrm{d}s}\mathbf{I} + e^{-\int_0^t \beta(s)\mathrm{d}s}\left(\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(0) - 2\mathbf{I}\right)
$$
将上式与同初值、同 $\beta(s)$ 下的 $\boldsymbol{\Sigma}_{\mathrm{VP}}(t) = \mathbf{I} + e^{-\int_0^t \beta(s)\mathrm{d}s}(\boldsymbol{\Sigma}_{\mathrm{VP}}(0) - \mathbf{I})$ 作差，得：
$$
\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t) - \boldsymbol{\Sigma}_{\mathrm{VP}}(t) = -e^{-\int_0^t \beta(s)\mathrm{d}s}\left(1 - e^{-\int_0^t \beta(s)\mathrm{d}s}\right)\mathbf{I} \le \mathbf{0}
$$
故对所有 $t \ge 0$ 恒有 $\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t) \le \boldsymbol{\Sigma}_{\mathrm{VP}}(t)$（“sub-VP”由此得名）；且当 $\int_0^t \beta(s)\mathrm{d}s \to \infty$ 时极限协方差仍为 $\mathbf{I}$。特别地，令初始状态确定为 $\mathbf{x}(0)$（协方差为零矩阵），立得其闭式条件高斯扰动核方差为 $\left(1 - e^{-\int_0^t \beta(s)\mathrm{d}s}\right)^2\mathbf{I}$（即 Appendix B Eq. (29) 第三分支）。
4. 边界条件：与 VP SDE 一致，因 $t \to 0$ 时条件方差以 $O(t^2)$ 更快趋零，需采用相同的截断区间 $[\epsilon, 1]$。
5. 用途：直接驱动 Table 2 中所有 `sub-VP` 模型，在同架构同目标下全面超越 VP SDE 的测试 NLL（最终达 2.99 bits/dim）与 ODE FID（最终达 2.92）。
6. 证据边界：原文并未给出理论定理证明为何更小方差必然提升似然，其似然优势属于实证观察（Table 2）；而在 Table 3 的 PC 随机采样 FID 上，sub-VP 与 VP 持平（2.41 vs 2.41）且略逊于 VE（2.20）。
至此，Section 3 完成了前向 SDE、逆向 SDE、连续训练目标与三大 SDE 实例的理论构建；既然三者均为仿射漂移，其高斯扰动核均闭式可算，接下来 Section 4 集中解决“训练好分数网络之后如何高质量、高效率求解逆时间 SDE，以及如何改进网络架构”。

## <font color="#ff0000">4.Solving the Reverse SDE & Architecture Improvements</font>
原文 Section 4（`SOLVING THE REVERSE SDE`）将方法设计与实证评测交织展开（全篇无独立“Experiments”章，按结构适配原则完整精读本节全部四个子节并贯通全部正文图表与公式）：Section 4.1 讨论通用数值 SDE 求解器与新提出的 reverse diffusion 采样器；Section 4.2 提出 Predictor-Corrector（PC）混合采样框架；Section 4.3 导出概率流 ODE 并系统阐述其四大能力；Section 4.4 汇报面向 VE/VP/sub-VP SDE 的架构探索（NCSN++、DDPM++ 及加深连续版）与 CIFAR-10 / CelebA-HQ 关键结果。需要明确说明：<font color="#ff0000">原文正文（Sections 1–6）不包含任何独立 Algorithm 算法框</font>，全部 5 个算法框（Algorithm 1–5）均置于 Appendix G 中，因此本笔记按规范不在正文阶段另设独立 `Algorithms` 节，而是在后文 `## 9.Appendix E-G` 中对 [Algorithm1 精读](#algorithm1) 至 [Algorithm5 精读](#algorithm5) 执行完整五步逐行详解，并在此处按原引用建立直接跳转。
Section 4.1（`GENERAL-PURPOSE NUMERICAL SDE SOLVERS`）指出，逆时间 SDE Eq. (6) 可直接接入任意通用数值 SDE 求解器（如 Euler-Maruyama 与随机 Runge-Kutta 方法，Kloeden & Platen, 2013）。作者进一步揭示：DDPM 原生的祖先采样 Eq. (4) 实质上是逆时间 VP SDE Eq. (11) 的一种特定离散化（Appendix E 给出 $\beta_i \to 0$ 泰勒等价证明）。但为任意新型 SDE 推导变分祖先采样规则往往繁琐，因此作者提出<font color="#ff0000">逆向扩散采样器（reverse diffusion samplers）</font>（详见 Appendix E Eq. (46)）：直接沿用前向 SDE 的离散形式构造对称的逆向离散步进规则。在 CIFAR-10 上对比（[Table1 精读](#table1)），reverse diffusion 采样器在 SMLD（VE）与 DDPM（VP）两类模型上均轻微优于祖先采样（同时作者也在 Appendix F 补推了适用于 SMLD 的 DDPM 型祖先采样规则 Eq. (47)，使两组采样器可跨模型公平对比）。
Section 4.2（`PREDICTOR-CORRECTOR SAMPLERS`）抓住分数生成模型相对普通 SDE 的独有优势：由于模型直接提供近似分数 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}, t) \approx \nabla_{\mathbf{x}}\log p_t(\mathbf{x})$，除了推进时间的数值 SDE 求解器外，还可在任意固定时刻调用基于分数的 MCMC（如朗之万 MCMC 或 HMC）直接从边缘分布 $p_t$ 采样，用以纠正数值求解器的局部离散误差。具体而言，每个时间步内：先由数值 SDE 求解器给出下一时刻状态估计，担任“预测器（predictor）”；再执行 $M$ 步分数 MCMC 对该状态做边缘分布校正，担任“校正器（corrector）”，整体构成 Predictor-Corrector（PC）采样框架（伪代码与步长自适应机制详见 [Algorithm1 精读](#algorithm1) 至 [Algorithm5 精读](#algorithm5)）。该框架严格统一了旧方法：SMLD 的退火朗之万采样等价于“恒等预测器 + 退火朗之万校正器”，DDPM 的祖先采样等价于“祖先采样预测器 + 恒等校正器”。作者在离散训练的 SMLD 与 DDPM 模型上系统评测了 PC 采样器的兼容性与计算效率（[Table1 精读](#table1)）：在相同函数评估次数（2000 NFE）下，纯校正器（C2000）远逊于 P2000 与 PC1000；为每个预测步增加 1 个校正步（PC1000）虽使计算量翻倍（相对 P1000），但在全部预测器与两类 SDE 上均稳定改善 FID，且在线性时间步插值设定下通常优于单纯把预测步数翻倍（P2000，需对离散模型做 ad-hoc 时间步插值，详见 Appendix G，且 Appendix G [Table4 精读](#table4) 亦披露了舍入插值下 VP 的 P2000 可反超 PC1000 这一重要例外）。此外，作者在 $256 \times 256$ LSUN 卧室与教堂连续 VE 模型上展示了定性预算权衡（[Fig9 精读](#fig9)），验证在可比计算量下合理分配预测器与校正器步数能明显改善视觉质量。
Section 4.3（`PROBABILITY FLOW AND CONNECTION TO NEURAL ODES`）提出全篇最具理论延展性的发现：对任意扩散过程，存在一个与之共享完全相同边缘概率密度序列 $\{p_t(\mathbf{x})\}_{t=0}^T$ 的确定性常微分方程——<font color="#ff0000">概率流 ODE（probability flow ODE）</font> Eq. (13)：
$$
\mathrm{d}\mathbf{x} = \left[\mathbf{f}(\mathbf{x}, t) - \frac{1}{2}g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right]\mathrm{d}t
$$
1. 定位与目的：Section 4.3 Eq. (13)，将带布朗噪声的随机扩散转化为边缘等价的确定性连续流（用分数网络 $\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, t)$ 替代真实分数后即成为神经 ODE，Chen et al., 2018），从而在无需重新训练的情况下直接解锁精确似然计算、确定性可逆编码与自适应高效采样。
2. 直觉与变量性质：与逆时间 SDE Eq. (6) 相比，Eq. (13) 去掉了随机扩散项 $g(t)\mathrm{d}\bar{\mathbf{w}}$，同时将分数修正系数从 $-g(t)^2$ 减半为 $-\frac{1}{2}g(t)^2$。直觉上，Eq. (6) 中随机注入的噪声会增加熵，需要双倍强度的分数拉力才能抵消前向扩散与反向加噪；去掉反向随机噪声后，只需一半的分数拉力即可精确维持每一时刻的边缘密度 $p_t(\mathbf{x})$。此式既可沿 $0 \to T$ 正向积分实现“数据到隐码编码”，也可沿 $T \to 0$ 反向积分实现“先验到数据解码采样”。
3. 严格推导（对应正文标量情形，一般矩阵情形见 Appendix D.1 Eqs. (35)–(37)）：起点为前向 Itô SDE Eq. (5) 的 Kolmogorov 前向（Fokker-Planck）方程：
$$
\frac{\partial p_t(\mathbf{x})}{\partial t} = -\nabla_{\mathbf{x}}\cdot\left[\mathbf{f}(\mathbf{x}, t)p_t(\mathbf{x})\right] + \frac{1}{2}\sum_{i=1}^d\frac{\partial^2}{\partial x_i^2}\left[g(t)^2 p_t(\mathbf{x})\right]
$$
由于标量 $g(t)$ 与 $\mathbf{x}$ 无关，应用恒等式 $\nabla_{\mathbf{x}}p_t(\mathbf{x}) = p_t(\mathbf{x})\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$（要求 $p_t(\mathbf{x}) > 0$ 且可微），将二阶扩散项改写为一阶散度形式（精确等式）：
$$
\begin{aligned}
\frac{\partial p_t(\mathbf{x})}{\partial t} &= -\nabla_{\mathbf{x}}\cdot\left[\mathbf{f}(\mathbf{x}, t)p_t(\mathbf{x})\right] + \frac{1}{2}\nabla_{\mathbf{x}}\cdot\left[g(t)^2 \nabla_{\mathbf{x}}p_t(\mathbf{x})\right] \\
&= -\nabla_{\mathbf{x}}\cdot\left[\mathbf{f}(\mathbf{x}, t)p_t(\mathbf{x})\right] + \frac{1}{2}\nabla_{\mathbf{x}}\cdot\left[g(t)^2 p_t(\mathbf{x})\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right] \\
&= -\nabla_{\mathbf{x}}\cdot\left\{\left[\mathbf{f}(\mathbf{x}, t) - \frac{1}{2}g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right]p_t(\mathbf{x})\right\}
\end{aligned}
$$
最后一行恰是确定性动力学 Eq. (13) 所对应的 Liouville 方程（扩散系数为零的 Fokker-Planck 方程）。因此，若两端初值分布同为 $p_0(\mathbf{x})$，且满足解的唯一性条件，则 Eq. (13) 诱导的边缘密度对一切 $t \in [0, T]$ 精确等于前向 SDE Eq. (5) 的边缘密度 $p_t(\mathbf{x})$。
4. 正则条件与边界：需要 $p_t(\mathbf{x}) > 0$ 且关于 $\mathbf{x}$ 二阶连续可微，以及确定性向量场满足 Lipschitz 连续性以保证 Liouville 方程弱/经典解唯一。需特别区分：概率流 ODE 与 SDE 仅共享<font color="#ff0000">单时刻边缘分布</font> $p_t(\mathbf{x})$，其<font color="#ff0000">联合路径分布</font>（跨时刻轨迹相关性）完全不同；且用近似网络 $\mathbf{s}_{\boldsymbol{\theta}}$ 替代真实分数后，ODE 边缘分布不再与对应逆 SDE 的边缘分布严格相同（实证上无校正器时 ODE FID 通常略劣于 SDE，见 Appendix D.4）。
5. 四大核心用途与正文证据：
   - 精确似然计算（Exact likelihood computation）：借助神经 ODE 的瞬时变量替换公式（Chen et al., 2018）与 Skilling-Hutchinson 迹估计器（Appendix D.2 Eqs. (38)–(40)），可在任意输入数据上无偏估计精确对数似然。作者在均匀去量化 CIFAR-10 上汇报测试 NLL（bits/dim）与 ODE 采样 FID（[Table2 精读](#table2)），得出四项结论：（i）对同一 Ho et al. (2020) DDPM 权重，精确 ODE 似然（3.28）大幅优于变分 ELBO 上界（$\le 3.75^*$）；（ii）同架构改用连续目标 Eq. (7) 进一步降至 3.21；（iii）sub-VP SDE 在所有配对比较中一致优于 VP SDE；（iv）结合 DDPM++ 加深架构与 sub-VP，在无需最大似然训练下取得 2.99 bits/dim 新纪录。
   - 隐表示操纵（Manipulating latent representations）：正向积分 Eq. (13) 将 $\mathbf{x}(0)$ 编码为隐码 $\mathbf{x}(T)$，逆向积分实现解码；如同 RealNVP 与 Glow，可在隐空间执行球面插值与温度缩放（降低隐码范数），对应 [Fig3 精读](#fig3) 右图与 Appendix D.4 Fig. 6。
   - 唯一可识别编码（Uniquely identifiable encoding）：多数传统可逆流网络的不同训练运行会学到彼此旋转/重排的不可比隐空间；而本文前向 SDE Eq. (5) 不含任何可训练参数，只要分数估计足够精确，Eq. (13) 的轨迹就仅由数据分布唯一决定（Roeder et al., 2020），不同架构、独立训练的模型会输出高度一致的隐编码（实证验证见 Appendix D.5 [Fig7 精读](#fig7) 与 [Fig8 精读](#fig8)）。
   - 高效自适应采样（Efficient sampling）：既可用固定离散步并搭配校正器（Table 1 中“probability flow”行，与 PC1000 结合后在 VE/VP 上分别达到 3.51 与 3.06 的最佳 FID，细节见 Appendix D.3），也可用黑盒自适应 RK45 ODE 求解器（Dormand & Prince, 1980）显式权衡精度与速度：放宽误差容限（`atol`/`rtol` 从 $10^{-5}$ 放宽至 $10^{-1}$）可将 NFE 减少 90% 以上而不明显损伤视觉质量（[Fig3 精读](#fig3) 左中图与 Appendix D.4）。
6. 证据边界：自适应 ODE 采样虽大幅减少 NFE，但 Table 2 的定量 FID 仍是在高精度容限（`1e-5`）下测得；且 Appendix D.4 明确说明无校正器时概率流 ODE 的 FID 普遍差于随机 SDE 求解器，尤其在 VE SDE 高维数据上退化显著。
Section 4.4（`ARCHITECTURE IMPROVEMENTS`）聚焦将现代 GAN 与深度残差设计引入时间条件 U-Net 分数网络（详细消融协议与箱线图见 Appendix H 及 [Fig10 精读](#fig10)）。作者基于 Ho et al. (2020) 的 U-Net 在离散 SMLD/DDPM 目标下探索了五项架构组件（FIR 抗锯齿上下采样、跳连 $1/\sqrt{2}$ 缩放、BigGAN 残差块、每分辨率残差块从 2 增至 4、StyleGAN-2 渐进式输入/输出架构），对 VE SDE 选出最优组合命名为 **NCSN++**（离散版 CIFAR-10 FID 2.45），对 VP SDE 选出最优组合命名为 **DDPM++**（离散版去掉了 FIR 与渐进结构，FID 2.78），并因相似性直接将 DDPM++ 架构迁移至 sub-VP SDE。进一步切换至连续训练目标 Eq. (7)（改用随机傅里叶特征时间编码）并加倍网络深度（每分辨率 8 个残差块），得到 `NCSN++ cont. (deep, VE)` 与 `DDPM++ cont. (deep, VP / sub-VP)`。作者在此特别交代了 [Table2 精读](#table2) 与 [Table3 精读](#table3) 的<font color="#ff0000">评测口径差异</font>：Table 3 汇报训练全程 FID 最低检查点并用 PC 采样器生成样本，而 Table 2 汇报训练最终检查点并用黑盒 ODE 求解器测算 NLL 与 FID。最终结果呈现清晰的 SDE 分工：VE SDE 的 `NCSN++ cont. (deep, VE)` 以无条件 FID 2.20、IS 9.89 刷新 CIFAR-10 无条件生成纪录，甚至在不使用类别标签的前提下超越当时最佳条件生成模型 StyleGAN2-ADA（FID 2.42），且修改版 NCSN++ 首次由分数模型生成 $1024 \times 1024$ CelebA-HQ 高保真图像（Appendix H.3 Fig. 12）；而 sub-VP SDE 的 `DDPM++ cont. (deep, sub-VP)` 以 2.99 bits/dim 创下均匀去量化 CIFAR-10 似然纪录。作者据此提醒实践者：VE 偏重采样保真度而 VP/sub-VP 偏重似然与 ODE 质量，需按任务领域与架构实验择优。

## 5.Controllable Generation
原文 Section 5（`CONTROLLABLE GENERATION`）证明连续 SDE 框架天然支持在推理期注入训练阶段未知的条件信息 $\mathbf{y}$，从而以单一无条件分数模型求解广义贝叶斯逆问题（完整推导与近似见 Appendix I）。
设目标是在给定条件观测 $\mathbf{y}$ 时从后验分布 $p_0(\mathbf{x}(0) \mid \mathbf{y})$ 采样。若已知各时刻的前向条件似然 $p_t(\mathbf{y} \mid \mathbf{x}(t))$，则从先验条件分布 $p_T(\mathbf{x}(T) \mid \mathbf{y})$ 出发求解条件逆时间 SDE Eq. (14) 即可：
$$
\mathrm{d}\mathbf{x} = \left\{\mathbf{f}(\mathbf{x}, t) - g(t)^2\left[\nabla_{\mathbf{x}}\log p_t(\mathbf{x}) + \nabla_{\mathbf{x}}\log p_t(\mathbf{y} \mid \mathbf{x})\right]\right\}\mathrm{d}t + g(t)\mathrm{d}\bar{\mathbf{w}}
$$
1. 定位与目的：Section 5 Eq. (14)，把条件采样拆解为“无条件先验分数 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$ + 时间相关条件似然梯度 $\nabla_{\mathbf{x}}\log p_t(\mathbf{y} \mid \mathbf{x})$”，实现无需重训生成主干的可控生成。
2. 直觉与变量性质：$\mathbf{y}$ 为条件观测（如类别标签、部分像素或灰度图）；$\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$ 直接由已训无条件分数网络 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}, t)$ 提供；$\nabla_{\mathbf{x}}\log p_t(\mathbf{y} \mid \mathbf{x})$ 提供“拉向符合观测 $\mathbf{y}$ 区域”的引导力；$\bar{\mathbf{w}}$ 与负步长 $\mathrm{d}t$ 同 Eq. (6)。
3. 严格推导（对应 Appendix I Eqs. (48)–(49) 标量特例）：令前向 SDE Eq. (5) 从条件数据分布 $p_0(\mathbf{x}(0) \mid \mathbf{y})$ 出发演化，时刻 $t$ 的边缘密度为 $p_t(\mathbf{x}(t) \mid \mathbf{y})$。直接对这一条件扩散过程应用 Anderson (1982) 逆时间公式 Eq. (6)，得精确逆向方程：
$$
\mathrm{d}\mathbf{x} = \left[\mathbf{f}(\mathbf{x}, t) - g(t)^2\nabla_{\mathbf{x}}\log p_t(\mathbf{x} \mid \mathbf{y})\right]\mathrm{d}t + g(t)\mathrm{d}\bar{\mathbf{w}}
$$
再对条件密度应用贝叶斯定理 $p_t(\mathbf{x} \mid \mathbf{y}) = \frac{p_t(\mathbf{x})p_t(\mathbf{y} \mid \mathbf{x})}{p(\mathbf{y})}$（其中给定 $\mathbf{x}(t)$ 下的条件观测概率在 Appendix I Eq. (49) 也记作 $p(\mathbf{y} \mid \mathbf{x}(t))$），取对数并对 $\mathbf{x}$ 求梯度，由于 $\nabla_{\mathbf{x}}\log p(\mathbf{y}) = \mathbf{0}$，得精确恒等式：
$$
\nabla_{\mathbf{x}}\log p_t(\mathbf{x} \mid \mathbf{y}) = \nabla_{\mathbf{x}}\log p_t(\mathbf{x}) + \nabla_{\mathbf{x}}\log p_t(\mathbf{y} \mid \mathbf{x})
$$
代回逆时间 SDE 即得 Eq. (14)。
4. 边界与近似依赖：Eq. (14) 本身在精确 $p_t(\mathbf{y} \mid \mathbf{x})$ 与精确初值 $p_T(\mathbf{x}(T) \mid \mathbf{y})$ 下是严格无近似的；但在实际任务中，由于 $p_T$ 为近乎无信息先验常近似取 $p_T(\mathbf{x}(T) \mid \mathbf{y}) \approx p_T(\mathbf{x}(T))$，而 $p_t(\mathbf{y} \mid \mathbf{x}(t)) = \int p(\mathbf{y} \mid \mathbf{x}(0))p_{0t}(\mathbf{x}(0) \mid \mathbf{x}(t))\mathrm{d}\mathbf{x}(0)$ 通常无解析式，必须依赖额外分类器或启发式近似（Appendix I.2 与 I.4）。
5. 三大应用场景与证据（详见 [Fig4 精读](#fig4) 与 Appendix I）：
   - 类别条件生成（Class-conditional generation）：当 $\mathbf{y}$ 为类别标签时，因前向扰动核 $p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$ 闭式可采样，可直接构造带噪训练对 $(\mathbf{x}(t), \mathbf{y})$ 并用多时刻混合交叉熵损失训练时间相关分类器 $p_t(\mathbf{y} \mid \mathbf{x}(t))$（Appendix I.1 使用 Wide-ResNet-28-10 与随机傅里叶特征对 $\log \sigma_i$ 条件化，配合无条件 NCSN++ 与 2000 步 PC 采样，在 CIFAR-10 上展示类别可控生成，见 [Fig4 精读](#fig4) 左图与 [Fig13 精读](#fig13)）。
   - 图像修复（Imputation / Inpainting）：给定不完整观测 $\mathbf{y}$ 仅保留已知维度集合 $\Omega(\mathbf{y})$，目标为从 $p(\mathbf{x}(0) \mid \Omega(\mathbf{y}))$ 采样。作者在 Appendix I.2 中通过在每步将已知维度替换为加噪观测样本 $\hat{\Omega}(\mathbf{x}(t))$ 并仅对未知维度 $\bar{\Omega}(\mathbf{x}(t))$ 演化的方式，完全无需训练任何辅助模型即可利用无条件分数模型完成多样化修复（[Fig4 精读](#fig4) 右图上两行与 Figs. 14–15）。
   - 图像上色（Colorization）：灰度图像是 RGB 三通道的线性耦合观测，作者在 Appendix I.3 中构造 $3 \times 3$ 正交矩阵将灰度分量解耦至单一变换通道；由于正交变换保持标准维纳过程 $\mathbf{w}(t)$ 分布不变，解耦后可直接套用同一无训练修复流程补全其余两个色度通道再反变换回 RGB 空间（[Fig4 精读](#fig4) 右图下两行与 Figs. 16–17）。
6. 证据边界：本节仅提供视觉定性示例（CIFAR-10 类别样本、LSUN $256 \times 256$ 修复与上色），未给出条件生成 FID、分类一致性准确率或修复 PSNR/LPIPS/FID 等定量基准；其核心价值在于展示统一逆时间 SDE 框架的通用接口潜力（亦即后文 Appendix I.4 广义逆问题近似 Eq. (50) 的直接动机，后来启发了 DPS、DDRM、HDPS 等整条扩散逆问题研究支线）。
原文 Section 6（`CONCLUSION`）已于 `# First Time` 的 `## 3.Conclusion` 完整精读；结合 Sections 1–5 全部技术与实证细节回看，结论对六项能力与两项局限（慢于 GAN、超参数多）的界定与正文证据高度一致，唯有“唯一可识别编码”与“高分辨率 $1024 \times 1024$ 瑕疵”的定量/视觉边界需继续在后文附录中核实。

## 6.Main Body Figures & Tables
原文正文（Sections 1–6）共包含 7 项独立图表（4 张图、3 张表），以下按原文版面出现顺序对全部 7 项逐一执行六步精读，并在其中遴选 `Fig2` 为全篇最核心正文图予以标红。
<a id="fig1"></a>
#### Fig1:
1. 位置与目的：原文 Figure 1（题意 *Solving a reverse-time SDE yields a score-based generative model*），位于 Section 1，用最直观的双向图像加噪—去噪示意图回答“如何仅凭时间相关分数场把前向加噪 SDE 反转为生成模型”。
2. 读法：图幅分为上、中、下三层结构。上层自左向右由圆圈节点 $\mathbf{x}(0)$ 指向 $\mathbf{x}(T)$，箭头上方标注 `Forward SDE (data → noise)` 与方程 $\mathrm{d}\mathbf{x} = \mathbf{f}(\mathbf{x}, t)\mathrm{d}t + g(t)\mathrm{d}\mathbf{w}$；中层并列 7 幅同一犬类图像从清晰到纯彩色随机噪声的渐变快照；下层自右向左由 $\mathbf{x}(T)$ 指向 $\mathbf{x}(0)$，箭头下方标注 `Reverse SDE (noise → data)`，方程为 $\mathrm{d}\mathbf{x} = [\mathbf{f}(\mathbf{x}, t) - g^2(t)\nabla_{\mathbf{x}}\log p_t(\mathbf{x})]\mathrm{d}t + g(t)\mathrm{d}\bar{\mathbf{w}}$，其中 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$ 被蓝色方框高亮并注明 `score function`。
3. 逐项展开：前向路径展示无参数扩散过程如何把复杂自然图像抹平为各向同性噪声；逆向路径与前向路径形成精确镜像，唯一新增且需要数据驱动学习的组件即蓝色方框内的分数函数 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$；该图强调训练与推理分离——神经网络只需拟合蓝框内分数，其余漂移 $\mathbf{f}(\mathbf{x}, t)$ 与扩散 $g(t)$ 均预先给定。
4. 趋势与异常：图中方程把标量扩散平方简写为 $g^2(t)$（正文 Eq. (6) 写为 $g(t)^2$），两者含义完全一致；另外示意图仅展示单条图像演变快照，未区分随机 SDE 路径与确定性 ODE 路径。
5. 正文对应：直接呼应 Section 1 的总论与 Section 3.1–3.2 的 Eqs. (5)–(6)，说明整套框架不依赖对抗判别器或可逆雅可比结构。
6. 结论与边界：作为概念引子清晰建立“前向无参破坏 + 估计分数反转”的心智模型，但尚未展示概率流 ODE、多尺度密度演化与采样器离散误差校正机制，完整理论图景由下一张核心图 `Fig2` 接续展开。
<a id="fig2"></a>
#### <font color="#ff0000">Fig2:</font>
<font color="#ff0000">最核心图遴选理由与回看重点</font>：本文选定 `Fig2` 为全篇最核心正文图，原因是它用同一张一维密度热图同时串起了全篇三大理论支柱——前向 SDE（Section 3.1）、逆时间 SDE（Section 3.2）与概率流 ODE（Section 4.3），直观刻画了“随机锯齿轨迹与确定性平滑流线共享完全相同边缘密度演化 $p_0(x) \leftrightarrow p_t(x) \leftrightarrow p_T(x)$”这一全篇灵魂洞见。回看时应紧盯两点：（1）左、右两半区底部边缘密度热图呈镜像对称，说明逆向 SDE 与概率流 ODE 在理想分数下精确复原同一族边缘分布；（2）白色光滑 ODE 轨迹互不交叉且一一映射至先验 $p_T(x)$，这正是精确似然计算、隐码操纵与唯一可识别编码的几何根源。
1. 位置与目的：原文 Figure 2（题意 *Overview of score-based generative modeling through SDEs*），位于 Section 3 开篇，旨在在一维双峰数据分布上可视化前向扩散、逆时间随机采样与确定性概率流 ODE 的几何关系。
2. 读法：整图由上方的动力学框图与下方的一维状态—时间演化图构成。纵轴为标量状态 $x$，横轴左半区由左至右从 Data $x(0)$ 经 Forward SDE 到达中轴的 Prior $x(T)$，右半区继续由中轴 $x(T)$ 经 Reverse SDE 到达右侧 Data $x(0)$；最左、中轴、最右三道白底曲线分别绘制一维双峰数据密度 $p_0(x)$、单峰高斯先验密度 $p_T(x)$ 与重建的双峰数据密度 $p_0(x)$；中间两块彩色背景热图（深蓝至浅黄表示概率密度由低到高）呈现随时间连续演化的边缘密度 $p_t(x)$。叠加在热图上的曲线分两类（见左上角图例）：多条深红/红棕锯齿曲线为 `SDE` 采样轨迹，多条白色光滑单调分叉曲线为 `Probability Flow ODE` 轨迹。
3. 逐项展开：左半区（Forward SDE 面板）展示双峰分布 $p_0(x)$ 在前向漂移与布朗运动驱动下逐渐融合为单峰近似高斯 $p_T(x)$：红色 SDE 轨迹剧烈抖动并频繁跨峰游走，而白色 ODE 轨迹沿着确定的向量场平滑汇聚向先验；右半区（Reverse SDE 面板）展示从单峰先验 $p_T(x)$ 反向生成双峰 $p_0(x)$ 的过程：借助估计分数 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$，红色逆向 SDE 轨迹带随机涨落地分流至上下两个高密度模态，白色概率流 ODE 轨迹则沿光滑流线无抖动地将先验空间双射回双峰数据分布。
4. 趋势与异常：对比红、白两类轨迹可见，单条 SDE 轨迹路径高度不可逆且具有显著扩散方差，而白色 ODE 轨迹互不相交、构成同胚流，但在视觉上也能直观看到 ODE 轨迹在双峰分界脊线（低密度鞍区）处对微小分数误差更为敏感——这与 Appendix D.4 中“无校正器时 ODE 采样 FID 往往差于随机 SDE”的实证现象相互印证。
5. 正文对应：上方公式条直接对应一维标量形式的 Eq. (5) 与 Eq. (6)，图注准确索引 Section 3.1、Section 3.2、Section 3.3 与 Section 4.3（Eq. (13)）。
6. 结论与边界：该图为一维双峰理想示意，精确展示了“边缘分布相同但路径分布迥异”的核心机理；进入高维图像空间后，密度高度集中在低维流形附近，真实神经分数估计存在误差，因此仍需 Table 1–3 与 Appendix D–H 的定量评测来检验数值求解器与架构的实际表现。
<a id="table1"></a>
#### Table1:
1. 位置与目的：原文 Table 1（题意 *Comparing different reverse-time SDE solvers on CIFAR-10*），位于 Section 4.1–4.2，用于在相同预训练分数网络上系统回答三个问题：（i）reverse diffusion 预测器是否优于 ancestral sampling；（ii）等计算预算下纯校正器（C2000）、翻倍预测器（P2000）与预测-校正器（PC1000）孰优孰劣；（iii）在固定离散化下为概率流 ODE 预测器添加朗之万校正器是否有效。
2. 读法：横向分为 `Variance Exploding SDE (SMLD)` 与 `Variance Preserving SDE (DDPM)` 两大块，各自包含 4 列采样预算：`P1000`（纯预测器 1000 步，1000 NFE，无底纹）、`P2000`（纯预测器 2000 步，2000 NFE，灰底）、`C2000`（纯校正器 2000 步，2000 NFE，灰底）与 `PC1000`（1000 预测步 + 1000 校正步，2000 NFE，灰底）；其中灰底区域对应完全相同的分数网络评估次数（2000 NFE）。纵向为 3 类预测器：`ancestral sampling`、`reverse diffusion` 与 `probability flow`。指标为 CIFAR-10 50k 样本的 `FID↓`（越低越好），报告 5 次独立采样的均值与标准差；每行在等算力灰底三列中的最佳结果以粗体标出。关键结构核对：`C2000` 在 VE 与 VP 两大块中均为<font color="#ff0000">跨全部三行纵向合并的单一单元格</font>（VE 为 20.43 ± 0.07，VP 为 19.06 ± 0.06），因为纯校正器不依赖任何预测器选择。
3. 逐项展开：
   - VE SDE（SMLD 离散 1000 尺度模型）：纯预测器 `P1000` 下 ancestral 为 4.98 ± 0.06、reverse diffusion 降至 4.79 ± 0.07，而无校正器的离散 probability flow 高达 15.41 ± 0.15；将预测步线性插值翻倍至 `P2000` 仅带来微弱改善（4.88 ± 0.06、4.74 ± 0.08、10.54 ± 0.08）；纯校正器 `C2000` 严重退化至 20.43 ± 0.07；而采用 `PC1000`（每预测步配 1 校正步）后三类预测器全面暴跌至粗体最优：ancestral 3.62 ± 0.03、reverse diffusion 3.60 ± 0.02、probability flow 甚至达到 VE 组全场最低的 3.51 ± 0.04。
   - VP SDE（DDPM 离散 1000 尺度模型）：`P1000` 下 ancestral 为 3.24 ± 0.02、reverse diffusion 为 3.21 ± 0.02、probability flow 为 3.59 ± 0.04；`P2000` 分别变为 3.24 ± 0.02、3.19 ± 0.02、3.23 ± 0.03；`C2000` 仍高达 19.06 ± 0.06；`PC1000` 全部取得粗体最佳：ancestral 3.21 ± 0.02、reverse diffusion 3.18 ± 0.01、probability flow 取得全表最佳 3.06 ± 0.03。
4. 趋势与异常：第一，固定步离散化的 `probability flow` 单独使用时在 VE 上表现极差（15.41 / 10.54），但一旦配上朗之万校正器（PC1000），竟反超随机预测器在 VE（3.51）与 VP（3.06）上双双夺冠，说明确定性预测器的局部漂移误差可被极少量 MCMC 校正高效消除。第二，VP SDE 上 `PC1000` 相对 `P2000` 的增益远小于 VE SDE（如 reverse diffusion 从 3.19 降至 3.18，幅度仅 0.01），且 Appendix G [Table4 精读](#table4) 揭示：当 `P2000` 改用舍入插值而非本表的线性插值时，VP 的 `P2000`（3.11 / 3.10）反而超过 `PC1000`（3.21 / 3.18），可见 VE SDE 对校正器的依赖度远高于 VP SDE。
5. 正文对应：本表支撑 Section 4.1（reverse diffusion 一致略优于 ancestral sampling）、Section 4.2（PC 采样器普遍优于等算力纯预测/纯校正）与 Section 4.3（离散 probability flow 结合校正器表现优异）；所用模型统一采用 Ho et al. (2020) 架构、1000 离散尺度训练、末端 Tweedie 去噪与网格最优信噪比 $r$（见 Appendix G [Table5 精读](#table5)）。
6. 结论与边界：表内所有数字均来自 1000 尺度离散训练模型与单一架构（CIFAR-10），`P2000` 的表现受限于 ad-hoc 时间步插值方式；连续时间模型下的 PC 预算权衡由 Appendix G [Fig9 精读](#fig9) 在 $256 \times 256$ LSUN 上补充定性检验。
<a id="table2"></a>
#### Table2:
1. 位置与目的：原文 Table 2（题意 *NLLs and FIDs (ODE) on CIFAR-10*），位于 Section 4.3，用于验证概率流 ODE 在精确负对数似然计算（NLL Test，单位 bits/dim）与黑盒自适应 ODE 采样质量（FID）两方面的竞争力，并对比连续目标 Eq. (7)、sub-VP SDE、DDPM++ 架构及加深网络带来的逐项收益。
2. 读法：共 3 列：`Model`、`NLL Test ↓`（越低越好，均匀去量化 CIFAR-10 测试集 5 次运行均值，RK45 容限 `atol=1e-5, rtol=1e-5`，截断 $\epsilon = 10^{-5}$）与 `FID ↓`（越低越好，同 RK45 求解器，VP/sub-VP 采样截断 $\epsilon = 10^{-3}$）。表中横线将模型分为上半部外部基线（7 个均匀去量化可逆流/神经 ODE 基线 + 2 个带星号 `*` 标注的 DDPM 离散数据 ELBO 上界）与下半部本文 7 个 ODE 评测模型（统一取训练最后一个检查点）；两列全场最佳值以粗体标注，`-` 表示原论文未报告或未提供该设置下的 FID。
3. 逐项展开：
   - 外部流模型与 ELBO 基线：RealNVP（3.49）、iResNet（3.45）、FFJORD（3.40）、Glow（3.35）、MintNet（3.32）、Flow++（3.29，仅计均匀去量化版本）、Residual Flow（3.28，FID 46.37）。Ho et al. (2020) 在离散数据上报告的变分上界为 `DDPM (L)` $\le 3.70^*$（FID 13.51）与 `DDPM (L_simple)` $\le 3.75^*$（FID 3.17，随机祖先采样）。
   - 本文逐步消融递进（全为概率流 ODE 评测）：（a）对同一离散 `DDPM` 模型用概率流 ODE 算精确似然，NLL 立即从 ELBO 上界 $\le 3.75^*$ 降至 3.28（追平当时最佳 Residual Flow，且 ODE FID 为 3.37 远胜 Residual Flow 的 46.37）；（b）保持架构不变切换连续训练 `DDPM cont. (VP)`，NLL 进一步降至 3.21（FID 3.69）；（c）换用 `sub-VP` 得到 `DDPM cont. (sub-VP)`，NLL 骤降至 3.05（FID 3.56）；（d）升级架构至 `DDPM++ cont.`，VP 版 NLL 降至 3.16（FID 3.93），sub-VP 版 NLL 降至 3.02 且 FID 改善至 3.16；（e）加倍深度至每分辨率 8 残差块，`DDPM++ cont. (deep, VP)` 达 3.13 / 3.08，`DDPM++ cont. (deep, sub-VP)` 以粗体 **2.99** bits/dim 与 **2.92** FID 在两列同时夺冠。
4. 趋势与异常：第一，在全部三组同架构同训练配对中（DDPM cont.、DDPM++ cont.、DDPM++ cont. deep），`sub-VP` 在 NLL（3.05 vs 3.21、3.02 vs 3.16、2.99 vs 3.13）与 ODE FID（3.56 vs 3.69、3.16 vs 3.93、2.92 vs 3.08）上均全面压倒 `VP`。第二，存在不容忽视的反向波动：标准深度下 `DDPM cont. (VP)`（3.69）与 `DDPM++ cont. (VP)`（3.93）的 ODE FID 反而劣于原始离散 `DDPM`（3.37），表明在不加深网络时连续 VP 的 ODE 轨迹可能更容易受评分误差放大影响；直到网络加深（deep）或改用 sub-VP 才完全扭转。第三，表内刻意未列 VE SDE 模型，因为 Section 4.4 与 Appendix D.4 指出 VE 的似然与无校正 ODE FID 均明显劣于 VP/sub-VP。
5. 正文对应：精准印证 Section 4.3 四条主要结论与 Appendix D.2/D.4 的 RK45 配置；注意星号 `*` 明确区分了 DDPM 原文离散数据 ELBO 口径与其余所有均匀去量化精确似然口径（且排除了采用变分去量化如 Flow++ 变分版的数字，保证横向可比）。
6. 结论与边界：本表强力支持“非最大似然训练的 sub-VP 概率流 ODE 可在均匀去量化 CIFAR-10 上实现 2.99 bits/dim 新纪录并同时维持 2.92 的低 FID”；但该成绩仅限 CIFAR-10 均匀去量化基准与高精度 RK45（`1e-5`，需较高 NFE），未测试低 NFE 容限下的 FID 退化曲线或更高分辨率数据集的 bits/dim。
<a id="table3"></a>
#### Table3:
1. 位置与目的：原文 Table 3（题意 *CIFAR-10 sample quality*），位于 Section 4.4 旁，汇总不同架构（DDPM++、NCSN++）、离散 vs 连续目标、标准深度 vs 加深（deep）及三种 SDE（VP、sub-VP、VE）在 CIFAR-10 上的最佳采样质量，并与当时最强条件与无条件 GAN 及既有分数/扩散模型对标。
2. 读法：共 3 列：`Model`、`FID↓`（越低越好，50k 生成样本，TensorFlow GAN 计算口径见 Appendix H.1）与 `IS↑`（Inception Score，越高越好）。表内分为 `Conditional`（2 个条件生成基线）与 `Unconditional`（4 个外部无条件基线 + 8 个本文模型）两区；本文所有模型均取<font color="#ff0000">训练过程中 FID 最低的检查点</font>并使用 PC 采样器生成（VP/sub-VP 在架构探索中省去校正步但最终评测配置见 Appendix H.1–H.2；连续 VP/sub-VP 预测器换用 Euler-Maruyama）。各区最佳值以粗体标注。
3. 逐项展开：
   - 条件基线区：BigGAN（FID 14.73，IS 9.22）、StyleGAN2-ADA 条件版（粗体 **2.42**，**10.14**）。
   - 无条件基线区：StyleGAN2-ADA 无条件版（FID 2.92，IS 9.83）、NCSN（25.32，8.87 ± 0.12）、NCSNv2（10.87，8.40 ± 0.07）、DDPM（3.17，9.46 ± 0.11）。
   - 本文 VP/sub-VP 族：基础离散 `DDPM++`（2.78，9.64）已显著超越 DDPM（3.17）与无条件 StyleGAN2-ADA（2.92）；改用连续训练 `DDPM++ cont.` 后 VP 降至 2.55（IS 9.58）、sub-VP 降至 2.61（IS 9.56）；加倍深度 `DDPM++ cont. (deep)` 后 VP 与 sub-VP 双双达到 FID 2.41（IS 分别为 9.68 与 9.57），已在无条件 FID 上超越条件版 StyleGAN2-ADA（2.42）。
   - 本文 VE 族：基础离散 `NCSN++` 即达 2.45（IS 9.73），相对前代 NCSNv2（10.87）实现跨越式跃升；连续训练 `NCSN++ cont. (VE)` 进一步降至 2.38（IS 9.83）；加倍深度 `NCSN++ cont. (deep, VE)` 创下无条件区双料粗体纪录：**FID 2.20**、**IS 9.89**。
4. 趋势与异常：第一，横向对比 SDE 家族可见 VE（NCSN++ 线）在 FID 与 IS 上系统性领先同级 VP/sub-VP（如 deep 版 2.20 / 9.89 对比 2.41 / 9.68 与 2.41 / 9.57），与 Table 2 中 sub-VP 领跑似然形成鲜明互补。第二，存在细微指标错位：`DDPM++` 升级为 `DDPM++ cont. (VP/sub-VP)` 时 FID 从 2.78 明显改善至 2.55/2.61，但 IS 反而从 9.64 小幅回落至 9.58/9.56；另外无条件 `NCSN++ cont. (deep, VE)` 虽在 FID 上战胜条件 StyleGAN2-ADA（2.20 vs 2.42），但在 IS 上仍略低于条件 StyleGAN2-ADA（9.89 vs 10.14）。第三，评测协议需谨慎解读：外部 NCSN/NCSNv2/DDPM 汇报了 IS 标准差，而本文 8 行仅报单次最低 FID 检查点结果（遵循 Karras et al. 2018 与 Ho et al. 2020 惯例），未给多次采样方差；且 Table 3 与 Table 2 选用不同检查点（最低 FID 检查点 vs 末检查点）与不同采样器（PC/SDE vs ODE），两者不可直接混比。
5. 正文对应：直接支撑 Section 1、Section 4.4 与 Appendix H.2 的核心实证主张，说明借助新架构与连续 SDE 采样，曾落后于 DDPM 的 SMLD/VE 路线完全反超并刷新 CIFAR-10 无条件 SOTA。
6. 结论与边界：数据充分证明在 CIFAR-10 32×32 上分数模型样本保真度已超越同期无条件 GAN；但该表未涵盖采样墙钟耗时（仍远慢于 GAN）与更高分辨率数据集的定量 FID（CelebA-HQ $1024 \times 1024$ 在 Appendix H.3 仅作定性展示）。
<a id="fig3"></a>
#### Fig3:
1. 位置与目的：原文 Figure 3（题意 *Probability flow ODE enables fast sampling with adaptive stepsizes...*），位于 Section 4.3，以左、中、右三联面板实证展示概率流 ODE 的两项核心工程优势：自适应步长大幅削减 NFE 而不损视觉质量，以及可逆隐空间支持平滑语义插值。
2. 读法：所用模型据 Appendix D.4 为遵循 Ho et al. (2020) 配置训练于 $256 \times 256$ CelebA-HQ 的 DDPM（VP SDE）模型，由 RK45 黑盒 ODE 求解器积分。
   - 左面板（`ODE Evaluation Points`）：横轴为对数刻度的 `Evaluation number`（$10^0$ 至 $10^3$），纵轴为线性刻度的 `Evaluation timepoint`（$t$ 从 $1.0$ 降至 $0.0$）；三条折线分别对应三种数值容限 `Precision`（即 `atol` 与 `rtol`）：蓝色 `1e-1`、橙色 `1e-3`、绿色 `1e-5`。
   - 中面板：2 行 × 3 列共 6 张人脸生成图，三列分别对应左图三种容限的实际评估次数，上方彩色标注与左图图例一致：蓝色 `NFE=14`、橙色 `NFE=86`、绿色 `NFE=548`；同一行共用相同初始噪声隐码，方便纵向观察随精度提升的画面变化。
   - 右面板（`Interpolation`）：2 行 × 4 列共 8 张人脸图，每行展示两个随机采样人脸隐码之间在隐空间插值并经概率流 ODE 解码后的渐进过渡。
3. 逐项展开：左图显示，随误差容限从 `1e-5` 放宽至 `1e-3` 与 `1e-1`，RK45 求解器从 $t=1.0$ 积分至 $t=0.0$ 所需函数评估次数依次为 548、86 与 14（相对 548 分别削减约 84.3% 与 97.4%，印证正文“减少 90% 以上 NFE”）；且绿色 `1e-5` 曲线在 $t \approx 1.0$ 附近出现明显小幅震荡与密集滞留（反映自适应步长试探与高刚性区域的步长收缩），随后才平滑下降至 $t=0.0$。中图对比三列可见，即便将 NFE 从 548 骤降至 14，两位人物（上行微笑女性与下行微笑男性）的身份、发型、表情、光影与背景仍几乎肉眼难辨差异。右图两行插值均保持自然面部几何、连贯姿态与逼真肤色过渡，未出现明显鬼影或崩坏。
4. 趋势与异常：尽管中图在 `NFE=14` 时视觉观感与 `NFE=548` 高度一致，作者并未在正文或附录汇报 `NFE=14` 对应的定量 FID——由 Appendix D.4 可知，视觉无差别并不自动等价于低 FID（如 Appendix C 也提到不同 $\epsilon$ 肉眼相同但 FID 差异显著）。
5. 正文对应：直接支撑 Section 4.3 的“Manipulating latent representations”与“Efficient sampling”两段论述，更多插值与温度缩放示例在 Appendix D.4 Fig. 6 展开。
6. 结论与边界：该图有力证明自适应黑盒 ODE 求解器在 VP SDE 图像生成上具备显著的速度—精度弹性调节能力与良好隐空间连续性；边界在于仅展示了 2 组人脸的定性样本，未给出不同 `Precision` 下的 FID-NFE 帕累托定量曲线，且 Appendix D.4 指出该优势在 VE SDE 高维数据上会大幅减弱。
<a id="fig4"></a>
#### Fig4:
1. 位置与目的：原文 Figure 4，位于 Section 5，以左右两幅视觉展示组验证 Eq. (14) 条件逆时间 SDE 在无需重新训练无条件分数主干前提下的三类可控生成能力：类别条件生成、图像修复（inpainting）与图像上色（colorization）。
2. 读法：
   - 左面板：8 行 × 8 列共 64 张 $32 \times 32$ CIFAR-10 类别条件生成样本；据图注，前 4 行（32 张）条件类别为汽车（automobiles），后 4 行（32 张）条件类别为马（horses）；所用生成主干为无条件 `NCSN++`（每分辨率 4 块），配独立训练的噪声条件 Wide-ResNet-28-10 分类器与 2000 步 PC 采样（Appendix I.1）。
   - 右面板：4 行 × 7 列共 28 张 $256 \times 256$ LSUN 图像，前 2 行为图像修复（第 1 行为卧室，第 2 行为教堂），后 2 行为图像上色（第 3 行为卧室，第 4 行为教堂）；每行第 1 列为原始真值图像，第 2 列为输入退化观测（修复为被手写数字掩码遮挡的图，上色为灰度图），第 3 至第 7 列为从同一无条件分数模型采样得到的 5 组不同补全或上色结果。经原图视觉核实，第 1 行第 2 列的极端修复掩码仅保留手写数字 `3` 笔画内的原始卧室像素、其余大面积区域均涂黑遮挡；第 2 行第 2 列则以手写数字 `2` 的黑色笔画遮挡教堂中央区域、保留其余背景像素（该正/反极性数字掩码设计在 Appendix I.2 Figs. 14–15 中全面延续）。
3. 逐项展开：左图中 32 张汽车与 32 张马均准确落在目标语义类别内，且涵盖多角度、多色系与不同背景，未发生模式坍缩；右图第 1 行在超过 85% 像素缺失的极端条件下，5 个补全样本在保留数字 `3` 轮廓内已知局部色调与纹理的同时，想象出结构合理且各不相同的卧室布局；第 2 行准确消除黑色数字 `2` 遮挡并无缝衔接教堂哥特式立面与窗棂；第 3、4 行将灰度卧室与灰度教堂分别渲染出自然协调且多样化的色彩方案（如不同暖/冷色调床品与天空光照），同时严格忠实于原图明暗结构。
4. 趋势与异常：在极端大面积遮挡（右图第 1 行）下，不同样本间多样性极高但个别局部细节略显拼接感；上色任务（第 3、4 行）中各列颜色变化幅度相对克制，整体偏保守写实色调，符合数据集先验分布。
5. 正文对应：左图对应 Section 5 类别条件生成与 Appendix I.1（全 10 类扩展图见 [Fig13 精读](#fig13)）；右图对应 Section 5 修复/上色与 Appendix I.2–I.3（无辅助训练模型的投影与正交解耦方法）。
6. 结论与边界：该图定性验证了单一无条件分数模型通过条件逆时间 SDE 处理多类逆问题的通用性与样本多样性；主要局限在于正文与附录均未提供条件 FID、分类准确率评测或修复/上色定量指标（如 LPIPS、PSNR、FID），亦未与专用有监督修复/上色或条件生成模型做同口径定量对比。
## 7.Appendix A-C: General SDEs, Derivations and Instantiations
原文 Appendices A–C 构成正文 Section 3 的完整数学基座与工程落地方案：Appendix A 将标量扩散系数 $g(t)$ 推广到依赖状态的矩阵扩散系数 $\mathbf{G}(\mathbf{x}, t)$，并给出无闭式扰动核时的切片分数匹配替代目标；Appendix B 完整证明 VE/VP SDE 的连续极限、VP/sub-VP 协方差演化上界及三类仿射 SDE 的闭式高斯扰动核；Appendix C 给出实验所用的具体噪声调度、$t=0$ 间断与方差坍缩的数值截断策略，并通过 [Fig5 精读](#fig5) 核验连续核与离散链的吻合度。以下依原序覆盖全部三节与公式组 Eqs. (15)–(34)。
【Appendix A：一般状态相关矩阵扩散 SDE 框架（Eqs. (15)–(19)）】
当扩散系数随状态 $\mathbf{x}(t)$ 变化且各向异性时，前向 Itô SDE 由 Eq. (5) 推广为 Eq. (15)：
$$
\mathrm{d}\mathbf{x} = \mathbf{f}(\mathbf{x}, t)\mathrm{d}t + \mathbf{G}(\mathbf{x}, t)\mathrm{d}\mathbf{w}
$$
其中 $\mathbf{f}(\cdot, t) : \mathbb{R}^d \to \mathbb{R}^d$，$\mathbf{G}(\cdot, t) : \mathbb{R}^d \to \mathbb{R}^{d \times d}$，全文坚持 Itô 积分解释。依据 Anderson (1982)，其精确逆时间 SDE 为 Eq. (16)：
$$
\mathrm{d}\mathbf{x} = \left\{\mathbf{f}(\mathbf{x}, t) - \nabla\cdot\left[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\right] - \mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top \nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right\}\mathrm{d}t + \mathbf{G}(\mathbf{x}, t)\mathrm{d}\bar{\mathbf{w}}
$$
原文在此明确定义矩阵散度算子：对矩阵值函数 $\mathbf{F}(\mathbf{x}) := (\mathbf{f}^1(\mathbf{x}), \mathbf{f}^2(\mathbf{x}), \cdots, \mathbf{f}^d(\mathbf{x}))^\top$，规定 $\nabla\cdot\mathbf{F}(\mathbf{x}) := (\nabla\cdot\mathbf{f}^1(\mathbf{x}), \nabla\cdot\mathbf{f}^2(\mathbf{x}), \cdots, \nabla\cdot\mathbf{f}^d(\mathbf{x}))^\top$（即按行逐行取散度组成列向量）。推导机制上，与标量特例 Eq. (6) 相比多出的散度修正项 $-\nabla\cdot[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top]$ 源于 Itô 解释下 Fokker-Planck 方程二阶导数对乘积 $\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top p_t(\mathbf{x})$ 展开时产生的乘积法则交叉项（详见 Appendix D.1 Eqs. (35)–(37)）；一旦 $\mathbf{G}(\mathbf{x}, t) = g(t)\mathbf{I}$ 与 $\mathbf{x}$ 无关，该散度项恒为零且 $\mathbf{G}\mathbf{G}^\top = g(t)^2\mathbf{I}$，Eq. (16) 精确退化回 Eq. (6)。对应地，Eq. (15) 的一般概率流 ODE 由 Eq. (17) 给出：
$$
\mathrm{d}\mathbf{x} = \left\{\mathbf{f}(\mathbf{x}, t) - \frac{1}{2}\nabla\cdot\left[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\right] - \frac{1}{2}\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top \nabla_{\mathbf{x}}\log p_t(\mathbf{x})\right\}\mathrm{d}t
$$
可见矩阵散度项与分数项相对 Eq. (16) 均同步乘以系数 $\frac{1}{2}$；严格等价性证明在 Appendix D.1 给出。进一步对条件初值 $p_0(\mathbf{x}(0) \mid \mathbf{y})$ 应用 Eq. (16) 与贝叶斯分数分解，得一般条件逆时间 SDE Eq. (18)：
$$
\mathrm{d}\mathbf{x} = \left\{\mathbf{f}(\mathbf{x}, t) - \nabla\cdot\left[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\right] - \mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top \nabla_{\mathbf{x}}\log p_t(\mathbf{x}) - \mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top \nabla_{\mathbf{x}}\log p_t(\mathbf{y} \mid \mathbf{x})\right\}\mathrm{d}t + \mathbf{G}(\mathbf{x}, t)\mathrm{d}\bar{\mathbf{w}}
$$
当漂移或扩散系数非仿射、导致扰动核 $p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$ 无解析式时，无法直接评估 Eq. (7) 中的 $\nabla_{\mathbf{x}(t)}\log p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0))$。作者提出改用只需模拟前向轨迹采样 $\mathbf{x}(t)$ 的切片分数匹配（Song et al., 2019a），原文 Eq. (19) 排印形式为：
$$
\boldsymbol{\theta}^* = \arg\min_{\boldsymbol{\theta}} \mathbb{E}_t\left\{\lambda(t)\mathbb{E}_{\mathbf{x}(0)}\mathbb{E}_{\mathbf{x}(t)}\mathbb{E}_{\mathbf{v}\sim p_{\mathbf{v}}}\left[\frac{1}{2}\|\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)\|_2^2 + \mathbf{v}^\top \mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)\mathbf{v}\right]\right\}
$$
其中 $\lambda : [0, T] \to \mathbb{R}^+$，$t \sim \mathcal{U}(0, T)$，$\mathbb{E}[\mathbf{v}] = \mathbf{0}$，$\mathrm{Cov}[\mathbf{v}] = \mathbf{I}$。经核对原文排印与 Song et al. (2019a) 一手定义，Eq. (19) 第二项存在一处排印漏印：$\mathbf{v}^\top \mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)\mathbf{v}$ 漏掉了雅可比梯度算子 $\nabla_{\mathbf{x}}$，正确数学含义应为二次型 $\mathbf{v}^\top \nabla_{\mathbf{x}}\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)\mathbf{v}$（否则 $\mathbf{v} \in \mathbb{R}^d$ 与 $\mathbf{s}_{\boldsymbol{\theta}} \in \mathbb{R}^d$ 维数不匹配）。利用 $\mathbb{E}_{\mathbf{v}}[\mathbf{v}\mathbf{v}^\top] = \mathbf{I}$ 可证 $\mathbb{E}_{\mathbf{v}}[\mathbf{v}^\top \nabla_{\mathbf{x}}\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)\mathbf{v}] = \mathrm{tr}(\nabla_{\mathbf{x}}\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)) = \nabla_{\mathbf{x}}\cdot\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)$，从而借助分部积分等价于 Hyvärinen 隐式分数匹配，完全绕开解析扰动核依赖。需明确证据边界：Appendix A 提供的矩阵状态相关扩散与切片分数匹配目标均属于理论一般化，本文全部实验仍仅在仿射标量扩散 VE/VP/sub-VP SDE 与 Eq. (7) 上验证。
【Appendix B：VE、VP 与 sub-VP SDE 完整推导与扰动核（Eqs. (20)–(29)）】
本节给出 Section 3.4 的严格极限推导与闭式扰动核。对于 SMLD（Eqs. (20)–(21)），令 $\Delta t = \frac{1}{N}$ 并映射 $\mathbf{x}(\frac{i}{N}) = \mathbf{x}_i$、$\sigma(\frac{i}{N}) = \sigma_i$、$\mathbf{z}(\frac{i}{N}) = \mathbf{z}_i$（约定 $\sigma_0 = 0$），离散链 $\mathbf{x}_i = \mathbf{x}_{i-1} + \sqrt{\sigma_i^2 - \sigma_{i-1}^2}\mathbf{z}_{i-1}$ 经一阶展开 $\sigma^2(t+\Delta t)-\sigma^2(t) \approx \frac{\mathrm{d}[\sigma^2(t)]}{\mathrm{d}t}\Delta t$ 令 $\Delta t \to 0$ 收敛至 VE SDE Eq. (21)（与正文 Eqs. (8)–(9) 一致）。对于 DDPM（Eqs. (22)–(25)），在离散链 Eq. (22) $\mathbf{x}_i = \sqrt{1-\beta_i}\mathbf{x}_{i-1} + \sqrt{\beta_i}\mathbf{z}_{i-1}$ 中引入缩放序列 $\{\bar{\beta}_i = N\beta_i\}_{i=1}^N$，重写为 Eq. (23)：
$$
\mathbf{x}_i = \sqrt{1 - \frac{\bar{\beta}_i}{N}}\mathbf{x}_{i-1} + \sqrt{\frac{\bar{\beta}_i}{N}}\mathbf{z}_{i-1}, \qquad i = 1, \cdots, N
$$
令 $\Delta t = \frac{1}{N}$、$\beta(\frac{i}{N}) = \bar{\beta}_i$（原文 Eq. (24) 前一句把网格简印为 $t \in \{0, 1, \cdots, \frac{N-1}{N}\}$ 实指 $\{0, \frac{1}{N}, \cdots, \frac{N-1}{N}\}$），利用 $\Delta t \ll 1$ 下的两步近似 $\sqrt{1-\beta(t+\Delta t)\Delta t} \approx 1 - \frac{1}{2}\beta(t+\Delta t)\Delta t$ 与 $\beta(t+\Delta t) \approx \beta(t)$ 得到 Eq. (24)，令 $\Delta t \to 0$ 即得 VP SDE Eq. (25)（与正文 Eq. (11) 一致）。
随后作者依据 Särkkä & Solin (2019) Eq. (5.51) 的线性 SDE 协方差演化方程，推导 VP 与 sub-VP 的方差性质（Eqs. (26)–(28)）：对仿射 SDE $\mathrm{d}\mathbf{x} = -\frac{1}{2}\beta(t)\mathbf{x}\mathrm{d}t + g(t)\mathrm{d}\mathbf{w}$，均值 $\mathbb{E}[\mathbf{x}(t)]$ 满足 $\frac{\mathrm{d}\mathbb{E}[\mathbf{x}(t)]}{\mathrm{d}t} = -\frac{1}{2}\beta(t)\mathbb{E}[\mathbf{x}(t)]$，协方差 $\mathrm{Cov}[\mathbf{x}(t)]$ 满足 $\frac{\mathrm{d}\mathrm{Cov}[\mathbf{x}(t)]}{\mathrm{d}t} = -\beta(t)\mathrm{Cov}[\mathbf{x}(t)] + g(t)^2\mathbf{I}$。代入 VP SDE 的 $g(t)^2 = \beta(t)$ 得 $\frac{\mathrm{d}\boldsymbol{\Sigma}_{\mathrm{VP}}(t)}{\mathrm{d}t} = \beta(t)(\mathbf{I} - \boldsymbol{\Sigma}_{\mathrm{VP}}(t))$，积分即得 Eq. (26) $\boldsymbol{\Sigma}_{\mathrm{VP}}(t) = \mathbf{I} + e^{\int_0^t -\beta(s)\mathrm{d}s}(\boldsymbol{\Sigma}_{\mathrm{VP}}(0) - \mathbf{I})$，直接证得有界性与 $\boldsymbol{\Sigma}_{\mathrm{VP}}(0)=\mathbf{I} \implies \boldsymbol{\Sigma}_{\mathrm{VP}}(t) \equiv \mathbf{I}$。代入 sub-VP SDE Eq. (27) 的 $g(t)^2 = \beta(t)(1 - e^{-2\int_0^t \beta(s)\mathrm{d}s})$ 并积分得 Eq. (28) $\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t) = \mathbf{I} + e^{-2\int_0^t \beta(s)\mathrm{d}s}\mathbf{I} + e^{-\int_0^t \beta(s)\mathrm{d}s}(\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(0) - 2\mathbf{I})$（推导细节已于 Section 3.4 完整展开），从而在相同初值与 $\beta(s)$ 下满足两条关键性质：（i）一切 $t \ge 0$ 有 Loewner 矩阵不等式 $\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(t) \le \boldsymbol{\Sigma}_{\mathrm{VP}}(t)$；（ii）只要 $\lim_{t\to\infty}\int_0^t \beta(s)\mathrm{d}s = \infty$，两者共享相同的标准高斯极限协方差 $\mathbf{I}$。
最后，因 VE、VP、sub-VP 均具仿射漂移与状态无关扩散，令初始条件退化为确定样本 $\mathbf{x}(0)$（即初值均值 $\mathbf{x}(0)$、初值协方差 $\mathbf{0}$），由 Särkkä & Solin (2019) Eqs. (5.50)–(5.51) 统一导出三者的闭式高斯扰动核 Eq. (29)：
$$
p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0)) = \begin{cases} \mathcal{N}\left(\mathbf{x}(t); \mathbf{x}(0), \left[\sigma^2(t) - \sigma^2(0)\right]\mathbf{I}\right), & \text{(VE SDE)} \\ \mathcal{N}\left(\mathbf{x}(t); \mathbf{x}(0)e^{-\frac{1}{2}\int_0^t \beta(s)\mathrm{d}s}, \mathbf{I} - \mathbf{I}e^{-\int_0^t \beta(s)\mathrm{d}s}\right), & \text{(VP SDE)} \\ \mathcal{N}\left(\mathbf{x}(t); \mathbf{x}(0)e^{-\frac{1}{2}\int_0^t \beta(s)\mathrm{d}s}, \left[1 - e^{-\int_0^t \beta(s)\mathrm{d}s}\right]^2\mathbf{I}\right). & \text{(sub-VP SDE)} \end{cases}
$$
核对三项结果：VE 漂移为零故均值恒为 $\mathbf{x}(0)$、方差为 $\int_0^t \frac{\mathrm{d}[\sigma^2(s)]}{\mathrm{d}s}\mathrm{d}s\,\mathbf{I} = [\sigma^2(t) - \sigma^2(0)]\mathbf{I}$；分别将 $\boldsymbol{\Sigma}_{\mathrm{VP}}(0) = \mathbf{0}$ 代入 Eq. (26)、将 $\boldsymbol{\Sigma}_{\mathrm{sub\text{-}VP}}(0) = \mathbf{0}$ 代入 Eq. (28) 立得 VP 核方差 $(1 - e^{-\int_0^t \beta(s)\mathrm{d}s})\mathbf{I}$ 与 sub-VP 核方差 $(1 - 2e^{-\int_0^t \beta(s)\mathrm{d}s} + e^{-2\int_0^t \beta(s)\mathrm{d}s})\mathbf{I} = (1 - e^{-\int_0^t \beta(s)\mathrm{d}s})^2\mathbf{I}$。这确保了三类 SDE 均可直接套用 Eq. (7) 高效单步采样训练。
【Appendix C：实验用具体 SDE 实例化与截断策略（Eqs. (30)–(34)）】
本节把抽象调度落到具体函数形式并交代实践中的数值陷阱：
- VE SDE 具体化（Eqs. (30)–(31)）：SMLD 将像素归一化至 $[0, 1]$，采用等比噪声序列 $\sigma(\frac{i}{N}) = \sigma_i = \sigma_{\min}(\frac{\sigma_{\max}}{\sigma_{\min}})^{\frac{i-1}{N-1}}$（$\sigma_{\min} = 0.01$，$\sigma_{\max}$ 按 Song & Ermon (2020) Technique 1 选取，如 CIFAR-10 取 50）。令 $N \to \infty$ 得 $\sigma(t) = \sigma_{\min}(\frac{\sigma_{\max}}{\sigma_{\min}})^t$（$t \in (0, 1]$），对 $\sigma^2(t)$ 求导得 $\frac{\mathrm{d}[\sigma^2(t)]}{\mathrm{d}t} = 2\sigma_{\min}^2(\frac{\sigma_{\max}}{\sigma_{\min}})^{2t}\log\frac{\sigma_{\max}}{\sigma_{\min}}$，代入 Eq. (21) 与 Eq. (29)（取 $\sigma(0)=\sigma_0=0$）即得 Eq. (30) 与 Eq. (31)：
$$
\mathrm{d}\mathbf{x} = \sigma_{\min}\left(\frac{\sigma_{\max}}{\sigma_{\min}}\right)^t\sqrt{2\log\frac{\sigma_{\max}}{\sigma_{\min}}}\mathrm{d}\mathbf{w}, \qquad p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0)) = \mathcal{N}\left(\mathbf{x}(t); \mathbf{x}(0), \sigma_{\min}^2\left(\frac{\sigma_{\max}}{\sigma_{\min}}\right)^{2t}\mathbf{I}\right), \qquad t \in (0, 1]
$$
需警惕 $t = 0$ 处的间断性：按约定 $\sigma(0) = \sigma_0 = 0$，而右极限 $\sigma(0^+) := \lim_{t\to 0^+}\sigma(t) = \sigma_{\min} \ne 0$，导致 $\sigma(t)$ 在 $t = 0$ 不可微、Eq. (21) 无定义；工程上将 SDE 与概率流 ODE 统一限制在 $t \in [\epsilon, 1]$ 上求解，VE 实验固定 $\epsilon = 10^{-5}$。
- VP SDE 具体化（Eqs. (32)–(33)）：DDPM 采用等差调度 $\beta_i = \frac{\bar{\beta}_{\min}}{N} + \frac{i-1}{N(N-1)}(\bar{\beta}_{\max} - \bar{\beta}_{\min})$，极限为线性函数 $\beta(t) = \bar{\beta}_{\min} + t(\bar{\beta}_{\max} - \bar{\beta}_{\min})$（$t \in [0, 1]$），实验取 $\bar{\beta}_{\min} = 0.1$、$\bar{\beta}_{\max} = 20$ 对齐 Ho et al. (2020)。因 $\int_0^t \beta(s)\mathrm{d}s = \frac{1}{2}t^2(\bar{\beta}_{\max} - \bar{\beta}_{\min}) + t\bar{\beta}_{\min}$，代入 Eq. (25) 与 Eq. (29) 得 Eq. (32) 与 Eq. (33)：
$$
\mathrm{d}\mathbf{x} = -\frac{1}{2}\left(\bar{\beta}_{\min} + t(\bar{\beta}_{\max} - \bar{\beta}_{\min})\right)\mathbf{x}\mathrm{d}t + \sqrt{\bar{\beta}_{\min} + t(\bar{\beta}_{\max} - \bar{\beta}_{\min})}\mathrm{d}\mathbf{w}, \qquad t \in [0, 1]
$$
$$
p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0)) = \mathcal{N}\left(\mathbf{x}(t); e^{-\frac{1}{4}t^2(\bar{\beta}_{\max}-\bar{\beta}_{\min})-\frac{1}{2}t\bar{\beta}_{\min}}\mathbf{x}(0), \mathbf{I} - \mathbf{I}e^{-\frac{1}{2}t^2(\bar{\beta}_{\max}-\bar{\beta}_{\min})-t\bar{\beta}_{\min}}\right), \qquad t \in [0, 1]
$$
VP SDE 在 $t = 0$ 并无间断，但 $t \to 0$ 时状态噪声方差趋零会引发训练与采样数值不稳定（分数幅值爆增）。因此同样截断至 $[\epsilon, 1]$：<font color="#ff0000">采样取</font> $\epsilon = 10^{-3}$（使 $\mathbf{x}(\epsilon)$ 方差与离散 DDPM 第一步 $\mathbf{x}_1$ 匹配），<font color="#ff0000">训练与似然计算取</font> $\epsilon = 10^{-5}$。
- sub-VP SDE 具体化（Eq. (34)）：沿用完全相同的线性 $\beta(t)$（$\bar{\beta}_{\min} = 0.1, \bar{\beta}_{\max} = 20$）与 $[\epsilon, 1]$ 截断，扰动核为 Eq. (34)：
$$
p_{0t}(\mathbf{x}(t) \mid \mathbf{x}(0)) = \mathcal{N}\left(\mathbf{x}(t); e^{-\frac{1}{4}t^2(\bar{\beta}_{\max}-\bar{\beta}_{\min})-\frac{1}{2}t\bar{\beta}_{\min}}\mathbf{x}(0), \left[1 - e^{-\frac{1}{2}t^2(\bar{\beta}_{\max}-\bar{\beta}_{\min})-t\bar{\beta}_{\min}}\right]^2\mathbf{I}\right), \qquad t \in [0, 1]
$$
作者在末段给出重要实践经验：对全部 SDE，更小的 $\epsilon$ 一致带来更好的测试似然；但对采样 FID 与 IS，必须精心挑选合适 $\epsilon$，尽管不同 $\epsilon$ 生成的图像在人眼观感上几乎毫无差别。作者还通过 [Fig5 精读](#fig5) 检验了连续核 Eqs. (31)、(33) 与 $N=1000$ 离散链的数值吻合度。
<a id="fig5"></a>
#### Fig5:
1. 位置与目的：原文 Figure 5（题意 *Discrete-time perturbation kernels and our continuous generalizations match each other almost exactly*），位于 Appendix C，作为连续推广的合理性核验（sanity check），检验 $N=1000$ 离散 SMLD/DDPM 马尔可夫链的扰动核参数是否与 VE/VP SDE 连续公式精确重合。
2. 读法：横向并列三个子图，横轴均为连续时间 $t \in [0.0, 1.0]$（离散链按 $t = i/1000$ 映射）；每个子图均对比红色虚线（原始离散链 `SMLD original` / `DDPM original`）与浅蓝实线（本文连续 `VE SDE` / `VP SDE`）。
3. 逐项展开：
   - `(a) SMLD`（`Variance of Perturbation Kernels`）：因 SMLD 与 VE SDE 扰动均值恒等于 $\mathbf{x}(0)$ 无需比较均值，仅比较方差（纵轴 0 至 2500，对应 $\sigma_{\max}=50, \sigma_{\max}^2=2500$）。两条曲线在 $[0, 0.7]$ 紧贴零轴，在 $[0.8, 1.0]$ 沿指数曲线陡峭攀升至 2500，肉眼完全重叠。
   - `(b) DDPM (mean)`（`Mean of Perturbation Kernels`）：纵轴为均值缩放因子 `Scaling Factor of Means`（0.0 至 1.0），即离散 $\sqrt{\alpha_i}$ 对比连续 $e^{-\frac{1}{4}t^2(\bar{\beta}_{\max}-\bar{\beta}_{\min})-\frac{1}{2}t\bar{\beta}_{\min}}$；两条曲线从 $t=0$ 的 1.0 平滑呈 S 型衰减，至 $t=1.0$ 趋近 0.0，几乎完全重合。
   - `(c) DDPM (variance)`（`Variance of Perturbation Kernels`）：纵轴为扰动核方差（0.0 至 1.0），即离散 $1-\alpha_i$ 对比连续 $1 - e^{-\frac{1}{2}t^2(\bar{\beta}_{\max}-\bar{\beta}_{\min})-t\bar{\beta}_{\min}}$；两条曲线从 0.0 平滑单调上升并在 $t \ge 0.7$ 饱和逼近 1.0，几乎完全重合。
4. 趋势与异常：肉眼尺度下三图几乎无偏差，但图幅采用线性纵轴且范围较大（尤其图 (a) 纵轴高达 2500），因此无法直接分辨 $t \to 0$ 极小噪声区间的相对误差——而 Appendix H.2 恰恰披露，连续 VP 模型在 $t \to 0$ 时与原始离散 DDPM 步进的微小方差失配足以显著恶化 FID（迫使连续 VP 改用 Euler-Maruyama 预测器）。
5. 正文对应：直接检验 Appendix B–C Eqs. (30)–(33) 的连续极限近似精度，并解释为何离散训练的 $N=1000$ 模型可直接套用连续 SDE 求解器与概率流 ODE（Table 1、Table 2）。
6. 结论与边界：验证了宏观时间区间内离散与连续扰动核的高度一致，但不涵盖 $t \approx 0$ 对数尺度的相对误差检验，也未纳入 sub-VP（因 sub-VP 无既有离散原型）。
## 8.Appendix D: Probability Flow ODE
原文 Appendix D 分为五个小节（D.1–D.5），系统补完 Section 4.3 概率流 ODE 的一般化证明、精确对数似然计算、固定离散与黑盒自适应采样实现，以及隐编码唯一可识别性的实证检验（覆盖公式组 Eqs. (35)–(44)、Fig. 6 及 [Fig7 精读](#fig7)、[Fig8 精读](#fig8)）。
【Appendix D.1：一般矩阵扩散概率流 ODE 推导（Eqs. (35)–(37)）】
受 Maoutsa et al. (2020) 启发，本节对含状态相关矩阵扩散 $\mathbf{G}(\mathbf{x}, t)$ 的一般 SDE Eq. (15) 严格推导其等价概率流 ODE Eq. (17)。起点为 Eq. (15) 的 Kolmogorov 前向（Fokker-Planck）方程 Eq. (35)（Øksendal, 2003）：
$$
\frac{\partial p_t(\mathbf{x})}{\partial t} = -\sum_{i=1}^d \frac{\partial}{\partial x_i}\left[f_i(\mathbf{x}, t)p_t(\mathbf{x})\right] + \frac{1}{2}\sum_{i=1}^d\sum_{j=1}^d\frac{\partial^2}{\partial x_i \partial x_j}\left[\sum_{k=1}^d G_{ik}(\mathbf{x}, t)G_{jk}(\mathbf{x}, t)p_t(\mathbf{x})\right]
$$
将外层对 $x_i$ 的偏导提到最外层得 Eq. (36)：
$$
\frac{\partial p_t(\mathbf{x})}{\partial t} = -\sum_{i=1}^d \frac{\partial}{\partial x_i}\left[f_i(\mathbf{x}, t)p_t(\mathbf{x})\right] + \frac{1}{2}\sum_{i=1}^d\frac{\partial}{\partial x_i}\left[\sum_{j=1}^d\frac{\partial}{\partial x_j}\left[\sum_{k=1}^d G_{ik}(\mathbf{x}, t)G_{jk}(\mathbf{x}, t)p_t(\mathbf{x})\right]\right]
$$
对内层方括号按乘积法则求偏导，并利用 $\frac{\partial p_t(\mathbf{x})}{\partial x_j} = p_t(\mathbf{x})\frac{\partial}{\partial x_j}\log p_t(\mathbf{x})$（要求 $p_t(\mathbf{x}) > 0$ 且可微）：
$$
\sum_{j=1}^d\frac{\partial}{\partial x_j}\left[\sum_{k=1}^d G_{ik}(\mathbf{x}, t)G_{jk}(\mathbf{x}, t)p_t(\mathbf{x})\right] = \sum_{j=1}^d\frac{\partial}{\partial x_j}\left[\sum_{k=1}^d G_{ik}(\mathbf{x}, t)G_{jk}(\mathbf{x}, t)\right]p_t(\mathbf{x}) + \sum_{j=1}^d\sum_{k=1}^d G_{ik}(\mathbf{x}, t)G_{jk}(\mathbf{x}, t)p_t(\mathbf{x})\frac{\partial}{\partial x_j}\log p_t(\mathbf{x})
$$
上式右侧两项恰分别为向量 $p_t(\mathbf{x})\nabla\cdot[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top]$ 与 $p_t(\mathbf{x})\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\nabla_{\mathbf{x}}\log p_t(\mathbf{x})$ 的第 $i$ 个分量（注：原文在证明中间行直接省去分量下标 $i$ 写成整体向量记号，实际指第 $i$ 分量）。将其代回 Eq. (36) 合并至同一个 $-\sum_{i=1}^d\frac{\partial}{\partial x_i}$ 下，即得 Eq. (37)：
$$
\frac{\partial p_t(\mathbf{x})}{\partial t} = -\sum_{i=1}^d\frac{\partial}{\partial x_i}\left[\tilde{f}_i(\mathbf{x}, t)p_t(\mathbf{x})\right], \qquad \tilde{\mathbf{f}}(\mathbf{x}, t) := \mathbf{f}(\mathbf{x}, t) - \frac{1}{2}\nabla\cdot\left[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\right] - \frac{1}{2}\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\nabla_{\mathbf{x}}\log p_t(\mathbf{x})
$$
Eq. (37) 正是扩散系数 $\tilde{\mathbf{G}}(\mathbf{x}, t) := \mathbf{0}$ 的退化 SDE $\mathrm{d}\mathbf{x} = \tilde{\mathbf{f}}(\mathbf{x}, t)\mathrm{d}t$（即 Liouville 方程）的前向密度方程，从而严格证明 Eq. (17) 在与 Eq. (15) 同初值分布及解唯一性条件下具有完全相同的单时刻边缘密度 $p_t(\mathbf{x})$。
【Appendix D.2：精确对数似然计算（Eqs. (38)–(40)）】
将 Eq. (17) 中的真实分数替换为训练好的分数网络 $\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, t)$，得到神经 ODE Eq. (38)：
$$
\mathrm{d}\mathbf{x} = \underbrace{\left\{\mathbf{f}(\mathbf{x}, t) - \frac{1}{2}\nabla\cdot\left[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\right] - \frac{1}{2}\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top \mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, t)\right\}}_{=: \tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}, t)}\mathrm{d}t
$$
依据神经 ODE 的瞬时变量替换公式（Chen et al., 2018），数据样本 $\mathbf{x}(0)$ 的精确对数似然由 Eq. (39) 给出：
$$
\log p_0(\mathbf{x}(0)) = \log p_T(\mathbf{x}(T)) + \int_0^T \nabla\cdot\tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)\mathrm{d}t
$$
其推导链清晰可核验：沿轨迹 $\frac{\mathrm{d}\mathbf{x}(t)}{\mathrm{d}t} = \tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)$ 对 $\log p_t(\mathbf{x}(t))$ 取全导数并代入 Liouville 方程 $\frac{\partial p_t}{\partial t} = -\nabla\cdot(\tilde{\mathbf{f}}_{\boldsymbol{\theta}} p_t) = -p_t(\nabla\cdot\tilde{\mathbf{f}}_{\boldsymbol{\theta}}) - \nabla p_t \cdot \tilde{\mathbf{f}}_{\boldsymbol{\theta}}$，消去梯度项立得 $\frac{\mathrm{d}}{\mathrm{d}t}\log p_t(\mathbf{x}(t)) = -\nabla\cdot\tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)$；从 $0$ 到 $T$ 积分得 $\log p_T(\mathbf{x}(T)) - \log p_0(\mathbf{x}(0)) = -\int_0^T \nabla\cdot\tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}(t), t)\mathrm{d}t$，移项即精确导出 Eq. (39)。高维图像中直接求散度 $\nabla\cdot\tilde{\mathbf{f}}_{\boldsymbol{\theta}} = \mathrm{tr}(\nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}})$ 需 $O(d)$ 次反向传播，代价过高；作者沿用 FFJORD（Grathwohl et al., 2018）引入 Skilling-Hutchinson 迹估计器（Skilling, 1989; Hutchinson, 1990）Eq. (40)：
$$
\nabla\cdot\tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}, t) = \mathbb{E}_{p(\boldsymbol{\epsilon})}\left[\boldsymbol{\epsilon}^\top \nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}, t)\boldsymbol{\epsilon}\right]
$$
其中 $\nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}}$ 为 $\tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\cdot, t)$ 的雅可比矩阵，$\boldsymbol{\epsilon}$ 满足 $\mathbb{E}_{p(\boldsymbol{\epsilon})}[\boldsymbol{\epsilon}] = \mathbf{0}$ 且 $\mathrm{Cov}_{p(\boldsymbol{\epsilon})}[\boldsymbol{\epsilon}] = \mathbf{I}$。验证无偏性：$\mathbb{E}[\boldsymbol{\epsilon}^\top \nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}}\boldsymbol{\epsilon}] = \mathbb{E}[\mathrm{tr}(\nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}}\boldsymbol{\epsilon}\boldsymbol{\epsilon}^\top)] = \mathrm{tr}(\nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}}\mathbb{E}[\boldsymbol{\epsilon}\boldsymbol{\epsilon}^\top]) = \mathrm{tr}(\nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}}) = \nabla\cdot\tilde{\mathbf{f}}_{\boldsymbol{\theta}}$。向量-雅可比积 $\boldsymbol{\epsilon}^\top\nabla\tilde{\mathbf{f}}_{\boldsymbol{\theta}}(\mathbf{x}, t)$ 可由一次反向模式自动微分以约等同单次前向评估的开销算出，通过多次蒙特卡洛重复平均即可把估计方差压至任意小。实验协议：所有 Table 2 似然均由 `scipy.integrate.solve_ivp` 的 RK45 求解器（Dormand & Prince, 1980）在 `atol=1e-5, rtol=1e-5` 与截断 $\epsilon = 10^{-5}$ 下于 CIFAR-10 均匀去量化测试集取 5 次独立运行均值。
【Appendix D.3：固定时间步离散化的概率流采样器（Eqs. (41)–(44)）】
当需要在固定步数离散框架下（例如搭配 PC 采样器中的校正器）执行概率流预测步时，假设状态无关扩散前向 SDE $\mathrm{d}\mathbf{x} = \mathbf{f}(\mathbf{x}, t)\mathrm{d}t + \mathbf{G}(t)\mathrm{d}\mathbf{w}$ 已有离散格式 Eq. (41)（时间步长 $\Delta t$ 已吸收进 $\mathbf{f}_i$ 与 $\mathbf{G}_i$）：
$$
\mathbf{x}_{i+1} = \mathbf{x}_i + \mathbf{f}_i(\mathbf{x}_i) + \mathbf{G}_i\mathbf{z}_i, \qquad i = 0, 1, \cdots, N-1
$$
其概率流 ODE 为 Eq. (42) $\mathrm{d}\mathbf{x} = \{\mathbf{f}(\mathbf{x}, t) - \frac{1}{2}\mathbf{G}(t)\mathbf{G}(t)^\top\nabla_{\mathbf{x}}\log p_t(\mathbf{x})\}\mathrm{d}t$。仿照 Eq. (41) 的对称形式，作者构造确定性逆向步进规则 $\mathbf{x}_i = \mathbf{x}_{i+1} - \mathbf{f}_{i+1}(\mathbf{x}_{i+1}) + \frac{1}{2}\mathbf{G}_{i+1}\mathbf{G}_{i+1}^\top\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1)$（一旦采得 $\mathbf{x}_N$ 后全程无额外随机性）。分别代入 SMLD（$\mathbf{f}_{i+1}=\mathbf{0}, \mathbf{G}_{i+1}=\sqrt{\sigma_{i+1}^2 - \sigma_i^2}\mathbf{I}$）与 DDPM（$\mathbf{f}_{i+1}(\mathbf{x}_{i+1}) = (\sqrt{1-\beta_{i+1}}-1)\mathbf{x}_{i+1}, \mathbf{G}_{i+1} = \sqrt{\beta_{i+1}}\mathbf{I}$，从而 $\mathbf{x}_{i+1} - \mathbf{f}_{i+1}(\mathbf{x}_{i+1}) = (2 - \sqrt{1-\beta_{i+1}})\mathbf{x}_{i+1}$），即得 SMLD 与 DDPM 的离散概率流采样器 Eq. (43) 与 Eq. (44)：
$$
\mathbf{x}_i = \mathbf{x}_{i+1} + \frac{1}{2}(\sigma_{i+1}^2 - \sigma_i^2)\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, \sigma_{i+1}), \qquad i = 0, 1, \cdots, N-1
$$
$$
\mathbf{x}_i = \left(2 - \sqrt{1 - \beta_{i+1}}\right)\mathbf{x}_{i+1} + \frac{1}{2}\beta_{i+1}\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1), \qquad i = 0, 1, \cdots, N-1
$$
这两个规则正是 Table 1 与 Table 4 中 `probability flow` 预测器行的精确计算式；单独使用时（P1000/P2000）离散误差显著，但只要每步配合 1 步朗之万校正（PC1000），便同时在 VE 与 VP 上取得全表最佳 FID。
【Appendix D.4：黑盒 ODE 求解器采样、隐空间操控（Fig. 6）与关键实证局限】
本节交代 Table 2 全部 ODE FID 与 Fig. 3、Fig. 6 的实现设置：统一使用 `scipy.integrate.solve_ivp` 的 RK45 求解器（`atol=1e-5, rtol=1e-5`），采样截断对 VE 取 $\epsilon = 10^{-5}$、对 VP 取 $\epsilon = 10^{-3}$；Fig. 3 与 Fig. 6 均基于遵循 Ho et al. (2020) 设置训练的 $256 \times 256$ CelebA-HQ DDPM（VP SDE）模型。其中 **Fig. 6** 以两块视觉网格进一步演示了 VP 概率流 ODE 的隐空间操作能力：上方 5 行 × 8 列展示随机采样人脸隐码之间的球面插值（spherical interpolation），每行从左至右在身份、发型、肤色、姿态与背景之间过渡平滑且人脸结构完整；下方 6 行 × 8 列展示温度缩放（temperature rescaling，自下而上逐步缩小隐码范数），可见随范数减小，每列人物在保持核心身份的同时面部皮肤更光滑、背景纹理更简洁并向分布高密度典型样本收敛（类似 Glow 的低温采样行为）。作者在末段坦率披露两项重要实证边界：（1）在不搭配校正器时，无论固定离散化（D.3）还是黑盒自适应 ODE 求解器，其采样 FID 通常都差于随机 SDE 求解器；（2）概率流 ODE 采样质量强依赖所选 SDE，在 VE SDE 上尤其高维图像数据上的退化远重于 VP SDE。
【Appendix D.5：唯一可识别编码实验核验（[Fig7 精读](#fig7)、[Fig8 精读](#fig8)）】
为检验 Section 4.3“不同架构独立训练的模型应学到高度一致隐编码”的主张，作者在 CIFAR-10 上用连续目标 Eq. (7) 与 VE SDE 独立训练了两个不同深度的模型：`Model A` 为每分辨率 4 个残差块的 `NCSN++`，`Model B` 为每分辨率 8 个残差块的加深版 `NCSN++`，并通过概率流 ODE 将相同图像编码至先验空间 $\mathbf{x}(T)$ 对比其隐码，完整实证见 [Fig7 精读](#fig7) 与 [Fig8 精读](#fig8)。
<a id="fig7"></a>
#### Fig7:
1. 位置与目的：原文 Figure 7（题意 *Comparing the first 100 dimensions of the latent code obtained for a random CIFAR-10 image*），位于 Appendix D.5，用于以单图维度级轨迹直观展示两个不同架构、独立训练的 VE SDE 模型（`Model A` 与 `Model B`）通过概率流 ODE 得到的隐编码是否逐维对齐。
2. 读法：横轴为隐编码前 100 个维度索引 `Dimension`（0 至 100，占 $32 \times 32 \times 3 = 3072$ 维中的前 100 维），纵轴为隐码坐标数值 `Latent value`（约 $-100$ 至 $+100$，匹配 VE SDE 末端先验标准差 $\sigma_{\max}=50$ 的量级）；红色 `+` 折线代表 4 块/分辨率的 `Model A`，蓝色 `*` 折线代表 8 块/分辨率的 `Model B`。
3. 逐项展开：在全部 100 个维度上，红、蓝两条折线的波峰、波谷、符号正负与幅值高低紧密贴合，绝大多数维度上两点几乎重合；仅在少数极值尖峰维度（如第 33、46、85 维附近）可见约 10–25 个单位的小幅偏差。
4. 趋势与异常：两条曲线并未出现传统可逆流网络常见的维度置换、符号翻转或正交旋转错位，说明无参数前向 SDE 确实将隐空间坐标系钉死在同一全局规范下；但极少数高幅值维度的偏差也反映出有限容量网络的分数近似误差会在 ODE 积分路径上小幅累积。
5. 正文对应：直接支撑 Section 4.3 的“Uniquely identifiable encoding”主张与 Appendix D.5 首段说明。
6. 结论与边界：单张随机图像的前 100 维虽极具视觉说服力，但样本量仅为 1 且未覆盖其余 2972 维；统计显著性需结合下一张覆盖全部维度与 16 张图像的 [Fig8 精读](#fig8) 共同判断。
<a id="fig8"></a>
#### Fig8:
1. 位置与目的：原文 Figure 8，位于 Appendix D.5，以跨图像统计分布定量检验 `Model A` 与 `Model B` 在 16 张 CIFAR-10 图像、全部 3072 个隐编码维度上的数值接近度与线性相关性。
2. 读法：左右双面板布局。左面板为横向箱线图，横轴为维度级编码差值 `Difference in encodings`（0 至 300+），纵轴对比两组：上方红色箱体为对齐配对的 `Model A vs. Model B`，下方蓝色箱体为打乱维度或样本对应关系的随机基线 `Model A (shuffled) vs. Model B (shuffled)`。右面板为全部 3072 个维度上两模型隐码相关系数的直方图（横轴 `Correlation Coefficient` 0.00 至 1.00，纵轴维度计数 `Count` 0 至 600+）；左上角嵌套一幅散点子图，以 `Model A` 为横轴、`Model B` 为纵轴绘制第 1 维 $x_1(T)$ 在 16 张图像上的配对取值及线性拟合直线，并标注皮尔逊相关系数 $r = 0.96$。
3. 逐项展开：
   - 左面板：对齐组 `Model A vs. Model B` 的箱体极窄且紧贴零点（中位数约 10 左右，四分位距约 5–20，须端止于约 40，离群点止于约 175）；而打乱基线 `shuffled` 的箱体显著右移且分散（中位数约 50，须端延伸至约 170，离群点超过 350），表明对齐误差远低于同分布独立样本的随机距离。
   - 右面板：直方图高度左偏并剧烈聚集在 $0.90$–$1.00$ 区间（峰值单柱超过 650 个维度，绝大部分维度相关系数高于 $0.75$，低于 $0.50$ 的维度微乎其微）；内嵌的第 1 维散点图 $x_1(T)$ 中 16 个红点紧密排布在直线附近，相关系数高达 $r = 0.96$。
4. 趋势与异常：尽管绝大多数维度高度相关，左面板仍存在超过 100 的离群维度差值，右面板直方图尾部亦存在少量相关系数落在 $0.60$–$0.80$ 甚至更低的维度，说明两模型的编码并非逐维零误差恒等，而是受限于各自训练收敛精度与网络容量差异。
5. 正文对应：共同构成 Section 4.3 与 Section 6“唯一可识别编码”主张的唯一实证基础。
6. 结论与边界：该图证实不同深度的 NCSN++ 模型在 CIFAR-10 上确实能产出高度对齐的隐表示；但检验边界同样明显——仅评估了 16 张图像、同一数据集（CIFAR-10）、同一 SDE（VE）与同族 U-Net 架构（仅改残差块深度 4 vs 8），尚未验证跨异构架构（如 Transformer vs U-Net）或跨不同随机数据集划分时的可识别性强度。
## 9.Appendix E-G: Reverse Diffusion, Ancestral Sampling and PC Algorithms
原文 Appendices E–G 完整构建了 Section 4.1–4.2 的三类核心随机采样机制及全篇全部 5 个算法框：Appendix E 提出通用的逆向扩散采样器（Eqs. (45)–(46)）并证明 DDPM 祖先采样 Eq. (4) 是逆时间 VP SDE 的一阶等价离散化；Appendix F 仿照 Ho et al. (2020) 为 SMLD 补推 DDPM 型变分祖先采样（Eq. (47)）；Appendix G 给出全部 Predictor-Corrector 与朗之万校正算法伪代码（[Algorithm1 精读](#algorithm1) 至 [Algorithm5 精读](#algorithm5)）、Tweedie 终末去噪原理、离散时间步测试期插值策略（对比 Table 1 与 [Table4 精读](#table4)）、网格最优信噪比汇总（[Table5 精读](#table5)）以及 $256 \times 256$ LSUN 上的 PC 算力分配实验（[Fig9 精读](#fig9)）。
【Appendix E：逆向扩散采样器与 DDPM 祖先采样等价性证明（Eqs. (45)–(46)）】
设状态无关扩散前向 SDE $\mathrm{d}\mathbf{x} = \mathbf{f}(\mathbf{x}, t)\mathrm{d}t + \mathbf{G}(t)\mathrm{d}\mathbf{w}$ 已按预设时间网格离散化为 Eq. (45)（时间步长 $\Delta t$ 已吸收进 $\mathbf{f}_i$ 与 $\mathbf{G}_i$）：
$$
\mathbf{x}_{i+1} = \mathbf{x}_i + \mathbf{f}_i(\mathbf{x}_i) + \mathbf{G}_i\mathbf{z}_i, \qquad i = 0, 1, \cdots, N-1
$$
其中 $\mathbf{z}_i \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$。针对对应的逆时间 SDE $\mathrm{d}\mathbf{x} = [\mathbf{f}(\mathbf{x}, t) - \mathbf{G}(t)\mathbf{G}(t)^\top\nabla_{\mathbf{x}}\log p_t(\mathbf{x})]\mathrm{d}t + \mathbf{G}(t)\mathrm{d}\bar{\mathbf{w}}$，作者沿用与 Eq. (45) 完全对称的函数形态构造<font color="#ff0000">逆向扩散采样器（reverse diffusion sampler）</font> Eq. (46)：
$$
\mathbf{x}_i = \mathbf{x}_{i+1} - \mathbf{f}_{i+1}(\mathbf{x}_{i+1}) + \mathbf{G}_{i+1}\mathbf{G}_{i+1}^\top\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1) + \mathbf{G}_{i+1}\mathbf{z}_{i+1}, \qquad i \in \{0, 1, \cdots, N-1\}
$$
将 Eq. (46) 分别应用于 SMLD 离散链 Eq. (20)（$\mathbf{f}_{i+1}=\mathbf{0}, \mathbf{G}_{i+1}=\sqrt{\sigma_{i+1}^2 - \sigma_i^2}\mathbf{I}$）与 DDPM 离散链 Eq. (10)（$\mathbf{f}_{i+1}(\mathbf{x}_{i+1}) = (\sqrt{1-\beta_{i+1}} - 1)\mathbf{x}_{i+1}, \mathbf{G}_{i+1}=\sqrt{\beta_{i+1}}\mathbf{I}$），即精确得到 [Algorithm2 精读](#algorithm2) 与 [Algorithm3 精读](#algorithm3) 中的 Predictor 更新规则。进一步，作者证明当所有 $\beta_i \to 0$（对应 $\Delta t \to 0$，因 $\beta_i = \bar{\beta}_i\Delta t$）时，DDPM 原始祖先采样 Eq. (4) 与 VP 逆向扩散步进 Eq. (46) 仅相差高阶无穷小 $o(\beta_{i+1})$：
$$
\begin{aligned}
\mathbf{x}_i &= \frac{1}{\sqrt{1-\beta_{i+1}}}\left(\mathbf{x}_{i+1} + \beta_{i+1}\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1)\right) + \sqrt{\beta_{i+1}}\mathbf{z}_{i+1} \\
&= \left(1 + \frac{1}{2}\beta_{i+1} + o(\beta_{i+1})\right)\left(\mathbf{x}_{i+1} + \beta_{i+1}\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1)\right) + \sqrt{\beta_{i+1}}\mathbf{z}_{i+1} \\
&\approx \left(1 + \frac{1}{2}\beta_{i+1}\right)\mathbf{x}_{i+1} + \beta_{i+1}\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1) + \frac{1}{2}\beta_{i+1}^2\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1) + \sqrt{\beta_{i+1}}\mathbf{z}_{i+1} \\
&\approx \left[2 - \left(1 - \frac{1}{2}\beta_{i+1}\right)\right]\mathbf{x}_{i+1} + \beta_{i+1}\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1) + \sqrt{\beta_{i+1}}\mathbf{z}_{i+1} \\
&\approx \left(2 - \sqrt{1 - \beta_{i+1}}\right)\mathbf{x}_{i+1} + \beta_{i+1}\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1) + \sqrt{\beta_{i+1}}\mathbf{z}_{i+1}
\end{aligned}
$$
上述推导第一步使用 $(1-\beta_{i+1})^{-1/2} = 1 + \frac{1}{2}\beta_{i+1} + o(\beta_{i+1})$，第三步舍去二阶小项 $\frac{1}{2}\beta_{i+1}^2\mathbf{s}_{\boldsymbol{\theta}^*}$，最后一步使用 $1 - \frac{1}{2}\beta_{i+1} = \sqrt{1-\beta_{i+1}} + o(\beta_{i+1})$；由此把 Ho et al. (2020) 的变分祖先采样完全统一为逆时间 VP SDE 的数值离散求解器。
【Appendix F：SMLD 的 DDPM 型变分祖先采样推导（Eq. (47)）】
为使 Table 1 中 VE（SMLD）与 VP（DDPM）可横向对比相同三类预测器，作者将 DDPM 的后验匹配祖先采样迁移到 SMLD 马尔可夫链 $p(\mathbf{x}_i \mid \mathbf{x}_{i-1}) = \mathcal{N}(\mathbf{x}_i; \mathbf{x}_{i-1}, (\sigma_i^2 - \sigma_{i-1}^2)\mathbf{I})$（约定 $\sigma_0 = 0$）。由贝叶斯高斯共轭公式 $q(\mathbf{x}_{i-1} \mid \mathbf{x}_i, \mathbf{x}_0) \propto p(\mathbf{x}_i \mid \mathbf{x}_{i-1})p_{\sigma_{i-1}}(\mathbf{x}_{i-1} \mid \mathbf{x}_0)$，精度相加得后验方差的倒数为 $\frac{1}{\sigma_i^2 - \sigma_{i-1}^2} + \frac{1}{\sigma_{i-1}^2} = \frac{\sigma_i^2}{\sigma_{i-1}^2(\sigma_i^2 - \sigma_{i-1}^2)}$，精确导出闭式条件后验：
$$
q(\mathbf{x}_{i-1} \mid \mathbf{x}_i, \mathbf{x}_0) = \mathcal{N}\left(\mathbf{x}_{i-1}; \frac{\sigma_{i-1}^2}{\sigma_i^2}\mathbf{x}_i + \left(1 - \frac{\sigma_{i-1}^2}{\sigma_i^2}\right)\mathbf{x}_0, \frac{\sigma_{i-1}^2(\sigma_i^2 - \sigma_{i-1}^2)}{\sigma_i^2}\mathbf{I}\right)
$$
设逆向变分核为 $p_{\boldsymbol{\theta}}(\mathbf{x}_{i-1} \mid \mathbf{x}_i) = \mathcal{N}(\mathbf{x}_{i-1}; \boldsymbol{\mu}_{\boldsymbol{\theta}}(\mathbf{x}_i, i), \tau_i^2\mathbf{I})$，代入 ELBO 代表项（注：原文此处下标沿袭 Ho et al. 2020 印作 $L_{t-1}$，实际对应第 $i$ 步）并利用重参数化 $\mathbf{x}_i(\mathbf{x}_0, \mathbf{z}) = \mathbf{x}_0 + \sigma_i\mathbf{z}$（$\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$，从而 $\mathbf{x}_0 = \mathbf{x}_i - \sigma_i\mathbf{z}$）：
$$
\begin{aligned}
L_{t-1} &= \mathbb{E}_q\left[D_{\mathrm{KL}}\left(q(\mathbf{x}_{i-1} \mid \mathbf{x}_i, \mathbf{x}_0) \,\|\, p_{\boldsymbol{\theta}}(\mathbf{x}_{i-1} \mid \mathbf{x}_i)\right)\right] \\
&= \mathbb{E}_q\left[\frac{1}{2\tau_i^2}\left\|\frac{\sigma_{i-1}^2}{\sigma_i^2}\mathbf{x}_i + \left(1 - \frac{\sigma_{i-1}^2}{\sigma_i^2}\right)\mathbf{x}_0 - \boldsymbol{\mu}_{\boldsymbol{\theta}}(\mathbf{x}_i, i)\right\|_2^2\right] + C \\
&= \mathbb{E}_{\mathbf{x}_0, \mathbf{z}}\left[\frac{1}{2\tau_i^2}\left\|\mathbf{x}_i(\mathbf{x}_0, \mathbf{z}) - \frac{\sigma_i^2 - \sigma_{i-1}^2}{\sigma_i}\mathbf{z} - \boldsymbol{\mu}_{\boldsymbol{\theta}}(\mathbf{x}_i(\mathbf{x}_0, \mathbf{z}), i)\right\|_2^2\right] + C
\end{aligned}
$$
其中 $C$ 为与 $\boldsymbol{\theta}$ 无关的常数。由此自然参数化 $\boldsymbol{\mu}_{\boldsymbol{\theta}}(\mathbf{x}_i, i) = \mathbf{x}_i + (\sigma_i^2 - \sigma_{i-1}^2)\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}_i, i)$，并取 $\tau_i = \sqrt{\frac{\sigma_{i-1}^2(\sigma_i^2 - \sigma_{i-1}^2)}{\sigma_i^2}}$，即得 SMLD 祖先采样迭代式 Eq. (47)：
$$
\mathbf{x}_{i-1} = \mathbf{x}_i + (\sigma_i^2 - \sigma_{i-1}^2)\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i, i) + \sqrt{\frac{\sigma_{i-1}^2(\sigma_i^2 - \sigma_{i-1}^2)}{\sigma_i^2}}\mathbf{z}_i, \qquad i = 1, 2, \cdots, N
$$
其中初值 $\mathbf{x}_N \sim \mathcal{N}(\mathbf{0}, \sigma_N^2\mathbf{I})$、$\mathbf{z}_i \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$。经严格核对原文符号，需指出 Appendix F 正文解释中的一处轻微符号笔误：原文紧接 $\boldsymbol{\mu}_{\boldsymbol{\theta}}$ 定义写“where $\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}_i, i)$ is to estimate $\mathbf{z}/\sigma_i$”，但比对上式括号内 $-\frac{\sigma_i^2 - \sigma_{i-1}^2}{\sigma_i}\mathbf{z}$ 与 $\nabla_{\mathbf{x}_i}\log p_{\sigma_i}(\mathbf{x}_i \mid \mathbf{x}_0) = -\mathbf{z}/\sigma_i$ 可知，带正号的 $\boldsymbol{\mu}_{\boldsymbol{\theta}} = \mathbf{x}_i + (\sigma_i^2 - \sigma_{i-1}^2)\mathbf{s}_{\boldsymbol{\theta}}$ 实际要求 $\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}_i, i)$ 估计的是负号分数 $-\mathbf{z}/\sigma_i$（Eq. (47) 本身的公式符号是完全正确的）。对比 Eq. (47) 与 VE 逆向扩散步进（Algorithm 2 第 5 行）可见，两者漂移更新完全一致，唯一差异在于噪声标准差：Eq. (47) 比逆向扩散步进多乘了一个略小于 1 的收缩因子 $\frac{\sigma_{i-1}}{\sigma_i}$。
【Appendix G：PC 采样工程细节、Tweedie 去噪与测试期插值】
除以下逐行精读的 5 个算法外，Appendix G 交代了四项直接决定复现与实验成败的工程设置：
- <font color="#ff0000">自适应步长与批量范数稳定化</font>：不同于 Song & Ermon (2019) 手工预设二次方缩放步长 $\epsilon_i \propto \sigma_i^2/\sigma_N^2$，Algorithms 4–5 引入直观的“信噪比（signal-to-noise ratio）”超参数 $r$，按随机噪声范数 $\|\mathbf{z}\|_2$ 与当前分数范数 $\|\mathbf{g}\|_2$ 动态定步长。大批量采样时将 $\|\cdot\|_2$ 替换为小批量平均范数以降低单样本抖动；小批量采样时建议把 $\|\mathbf{z}\|_2$ 替换为理论期望近似 $\sqrt{d}$（$d$ 为 $\mathbf{z}$ 的维度）。
- <font color="#ff0000">终末 Tweedie 去噪步（Denoising）</font>：呼应 Jolicoeur-Martineau et al. (2020)，SMLD 与 DDPM 生成样本末端常残留人眼难察觉的极微弱噪声，但 FID 对该噪声极度敏感。作者明确指出，<font color="#ff0000">此前 SMLD/NCSN 的 FID 落后于 DDPM 的部分历史原因正是 SMLD 末端未执行去噪步而 DDPM 执行了</font>（即最后一步不加随机噪声）。因此本文全部实验统一在采样终点执行一次基于 Tweedie 公式（Efron, 2011）的单步去噪（对高斯加噪观测 $\tilde{\mathbf{x}} \sim \mathcal{N}(\mathbf{x}, \sigma^2\mathbf{I})$，后验期望 $\mathbb{E}[\mathbf{x} \mid \tilde{\mathbf{x}}] = \tilde{\mathbf{x}} + \sigma^2\nabla_{\tilde{\mathbf{x}}}\log p_\sigma(\tilde{\mathbf{x}})$）。
- <font color="#ff0000">训练与测试期时间步插值（Ad-hoc interpolation）</font>：Table 1、Table 4 与 Table 5 所用模型均采用 Ho et al. (2020) 架构与 $N=1000$ 离散尺度（VE 用 Eq. (1)，VP 用 Eq. (3)，CIFAR-10 训练批大小 128、采样批大小 1024；Fig. 9 的 $256 \times 256$ LSUN 卧室/教堂则用连续 Eq. (7) 训练 `NCSN++`，训练批大小 64、采样批大小 8、固定 $r=0.075$）。为在 1000 尺度离散模型上评测 2000 步纯预测器 `P2000`，作者利用 Ho et al. (2020) 正弦时间嵌入可接受非整数输入的特性构造两种测试期插值：SMLD 保持 $\sigma_{\min}, \sigma_{\max}$ 不变而将步数翻倍；DDPM 先将 $\beta_{\min}, \beta_{\max}$ 减半再将步数翻倍。记原 $N$ 步模型为 $\{\mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, i)\}_{i=0}^{N-1}$，插值后的 $2N$ 步模型 $\{\mathbf{s}'_{\boldsymbol{\theta}}(\mathbf{x}, i)\}_{i=0}^{2N-1}$ 分别采用<font color="#ff0000">线性插值</font> $\mathbf{s}'_{\boldsymbol{\theta}}(\mathbf{x}, i) = \mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, i/2)$（汇报于 Table 1）与<font color="#ff0000">舍入插值</font> $\mathbf{s}'_{\boldsymbol{\theta}}(\mathbf{x}, i) = \mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, \lfloor i/2 \rfloor)$（汇报于 [Table4 精读](#table4)）。
- <font color="#ff0000">采样超参数搜索</font>：CIFAR-10 上以步长 $0.01$ 网格搜索最优信噪比 $r$（汇总于 [Table5 精读](#table5)）；除非另有说明，PC 采样器每噪声尺度用 1 个校正步（$M=1$），纯校正器（C2000）每噪声尺度用 2 个校正步（$M=2$）。
以下对 Appendix G 的 5 个算法框逐一执行五步详解，并对 [Fig9 精读](#fig9)、[Table4 精读](#table4) 与 [Table5 精读](#table5) 执行六步精读。
<a id="algorithm1"></a>
#### Algorithm1:
1. 编号、题名、章节与目的：原文 Algorithm 1（*Predictor-Corrector (PC) sampling*），位于 Appendix G（正文 Section 4.2 引用），给出整个预测-校正采样范式的抽象主循环框架，用于在推理期结合任意固定网格逆向 SDE 数值求解器（预测器）与任意基于分数的 MCMC 采样器（校正器），实时抑制离散演化累积误差。
2. 输入、输出与状态：输入（`Require`）为逆时间 SDE 离散化总步数 $N$ 与每时间步的校正步数 $M$；隐含依赖已冻结训练好的分数网络 $\mathbf{s}_{\boldsymbol{\theta}^*}$、先验分布 $p_T(\mathbf{x})$ 以及具体的 `Predictor` 与 `Corrector` 子程序；维护状态向量 $\mathbf{x}_i \in \mathbb{R}^d$（$i = N, N-1, \dots, 0$）；输出为终末生成样本 $\mathbf{x}_0 \in \mathbb{R}^d$。
3. 逐行步骤解析：
   - Line 1（`Initialize` $\mathbf{x}_N \sim p_T(\mathbf{x})$）：从易采样的末端先验分布抽取初始纯噪声状态 $\mathbf{x}_N$。
   - Line 2（`for` $i = N-1$ `to` $0$ `do`）：按时间倒流顺序开启共 $N$ 次外层离散步进，将状态从时刻 $T$ 逐步推进回时刻 $0$。
   - Line 3（$\mathbf{x}_i \leftarrow \mathrm{Predictor}(\mathbf{x}_{i+1})$）：调用数值 SDE 预测器（如 Euler-Maruyama、reverse diffusion、ancestral sampling 或离散 probability flow），依据上一时刻状态 $\mathbf{x}_{i+1}$ 推演下一时刻初估状态 $\mathbf{x}_i$。
   - Line 4–5（`for` $j = 1$ `to` $M$ `do`: $\mathbf{x}_i \leftarrow \mathrm{Corrector}(\mathbf{x}_i)$）：固定当前目标时刻 $i$，连续执行 $M$ 步分数 MCMC 校正（如朗之万动力学或 HMC），将带有数值离散误差的 $\mathbf{x}_i$ 拉回当前时刻的真实边缘分布 $p_{i/N}(\mathbf{x})$；该顺序确保校正器始终作用于预测器刚产生的当前尺度误差上。
   - Line 6（`return` $\mathbf{x}_0$）：外层循环结束后返回 $\mathbf{x}_0$（实际所有实验中紧随其后执行单步 Tweedie 去噪）。
4. 边界条件与特例退化：当 `Predictor` 为恒等映射且 `Corrector` 为退火朗之万动力学时退化为 SMLD 的 Eq. (2)；当 $M=0$（或 `Corrector` 为恒等映射）且 `Predictor` 为 Eq. (4) 时退化为 DDPM 祖先采样。总分数函数评估次数（NFE）为 $N(1 + M)$（若 Predictor 与 Corrector 每次各评估 1 次分数网络，不含末端去噪步）。
5. 后续用途与适用边界：构成 Algorithms 2–3 的骨架，并可直接套用于 Section 5 与 Appendix I 的条件逆时间 SDE（只需将无条件分数替换为条件分数）。需注意离散网格固定不变，无法像黑盒 RK45 ODE 那样自适应变步长。
<a id="algorithm2"></a>
#### Algorithm2:
1. 编号、题名、章节与目的：原文 Algorithm 2（*PC sampling (VE SDE)*），位于 Appendix G（由 Appendix E 推导、Section 4.2 引用），是 Algorithm 1 在 VE SDE（SMLD）上的具体实例化，组合“逆向扩散预测器 Eq. (46) + 退火朗之万校正器”。
2. 输入、输出与状态：隐含输入为已训练 VE 分数网络 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}, \sigma)$、离散递增噪声尺度 $\{\sigma_i\}_{i=0}^N$（$\sigma_0 = 0, \sigma_N = \sigma_{\max}$）、外层步数 $N$、校正步数 $M$ 及校正步长序列 $\{\epsilon_i\}_{i=0}^{N-1}$（具体由 Algorithm 4 的信噪比规则动态给出）；状态包含当前步样本 $\mathbf{x}_i \in \mathbb{R}^d$、预测器中间确定性状态 $\mathbf{x}'_i \in \mathbb{R}^d$ 及临时高斯噪声 $\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$；输出为 $\mathbf{x}_0$。
3. 逐行步骤解析（原文以蓝色底纹标示 Lines 3–5 为 `Predictor`，橙色底纹标示 Lines 6–8 为 `Corrector`）：
   - Line 1（$\mathbf{x}_N \sim \mathcal{N}(\mathbf{0}, \sigma_{\max}^2\mathbf{I})$）：按 VE 先验分布初始化大方差纯噪声状态。
   - Line 2（`for` $i = N-1$ `to` $0$ `do`）：倒序遍历全部 $N$ 个时间区间。
   - Line 3（$\mathbf{x}'_i \leftarrow \mathbf{x}_{i+1} + (\sigma_{i+1}^2 - \sigma_i^2)\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, \sigma_{i+1})$）：执行逆向扩散预测器的确定性分数漂移更新，步进权重为方差增量 $\sigma_{i+1}^2 - \sigma_i^2$（精确对应 Eq. (46) 中 $\mathbf{f}_{i+1}=\mathbf{0}$ 且 $\mathbf{G}_{i+1}\mathbf{G}_{i+1}^\top = (\sigma_{i+1}^2 - \sigma_i^2)\mathbf{I}$）。
   - Line 4–5（$\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$；$\mathbf{x}_i \leftarrow \mathbf{x}'_i + \sqrt{\sigma_{i+1}^2 - \sigma_i^2}\mathbf{z}$）：注入逆向布朗运动随机扩散项 $\mathbf{G}_{i+1}\mathbf{z}$，完成预测步。
   - Line 6–8（`for` $j = 1$ `to` $M$ `do`: $\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$；$\mathbf{x}_i \leftarrow \mathbf{x}_i + \epsilon_i \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i, \sigma_i) + \sqrt{2\epsilon_i}\mathbf{z}$）：在目标尺度 $\sigma_i$ 上执行 $M$ 步无调整朗之万 MCMC（ULA），修正预测步留下的边缘密度偏移。
   - Line 9（`return` $\mathbf{x}_0$）：返回终末生成图像（实验中在返回前/末步执行 Tweedie 去噪）。
4. 边界核对与细节说明：当外层循环走到末步 $i = 0$ 时，按约定 $\sigma_0 = 0$，此时 Line 8 中 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_0, \sigma_0)$ 在实际连续实现中受 Appendix C 截断保护（对应最小尺度 $\sigma_{\min}$ 或 $t = \epsilon = 10^{-5}$，且末端执行去噪而非继续加噪）；单次循环 NFE 为 $1 + M$，当 $N=1000, M=1$ 时总计 2000 NFE（对应 Table 1 与 Table 4 的 `PC1000`）。
5. 实证作用与边界：该算法驱动了本文全部 VE 最优生成结果，包括 Table 1 `PC1000 reverse diffusion`（3.60）、Table 3 `NCSN++ cont. (deep, VE)`（FID 2.20、IS 9.89）以及 Appendix H.3 的 $1024 \times 1024$ CelebA-HQ（$N=2000, M=1, r=0.15$）；边界在于超参数 $r$ 与 $M$ 需结合总算力预算调优（见 [Fig9 精读](#fig9)）。
<a id="algorithm3"></a>
#### Algorithm3:
1. 编号、题名、章节与目的：原文 Algorithm 3（*PC sampling (VP SDE)*），位于 Appendix G（由 Appendix E 推导、Section 4.2 引用），是 Algorithm 1 在 VP SDE（DDPM）上的具体实例化，组合“VP 逆向扩散预测器 Eq. (46) + 退火朗之万校正器”。
2. 输入、输出与状态：隐含输入为已训练 VP 分数网络 $\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}, i)$、噪声调度 $\{\beta_i\}_{i=1}^N$、步数 $N$、校正步数 $M$ 及步长序列 $\{\epsilon_i\}_{i=0}^{N-1}$（由 Algorithm 5 带因子 $\alpha_i$ 的信噪比规则动态计算）；状态变量与 Algorithm 2 同构；输出为 $\mathbf{x}_0$。
3. 逐行步骤解析（蓝底 Lines 3–5 为 `Predictor`，橙底 Lines 6–8 为 `Corrector`）：
   - Line 1（$\mathbf{x}_N \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$）：从标准高斯先验初始化状态。
   - Line 2（`for` $i = N-1$ `to` $0$ `do`）：按时间倒流迭代 $N$ 步。
   - Line 3（$\mathbf{x}'_i \leftarrow (2 - \sqrt{1 - \beta_{i+1}})\mathbf{x}_{i+1} + \beta_{i+1}\mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_{i+1}, i+1)$）：执行 VP 逆向扩散预测器的确定性更新；系数 $2 - \sqrt{1 - \beta_{i+1}} = 1 - (\sqrt{1 - \beta_{i+1}} - 1)$ 精准抵消前向离散漂移 $\mathbf{f}_{i+1}(\mathbf{x}_{i+1}) = (\sqrt{1 - \beta_{i+1}} - 1)\mathbf{x}_{i+1}$，而 $\beta_{i+1} = \mathbf{G}_{i+1}\mathbf{G}_{i+1}^\top$ 对应分数项。
   - Line 4–5（$\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$；$\mathbf{x}_i \leftarrow \mathbf{x}'_i + \sqrt{\beta_{i+1}}\mathbf{z}$）：叠加标准差为 $\sqrt{\beta_{i+1}}$ 的逆向扩散噪声。
   - Line 6–8（`for` $j = 1$ `to` $M$ `do`: $\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$；$\mathbf{x}_i \leftarrow \mathbf{x}_i + \epsilon_i \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i, i) + \sqrt{2\epsilon_i}\mathbf{z}$）：在时间步 $i$ 上执行 $M$ 步朗之万校正。
   - Line 9（`return` $\mathbf{x}_0$）：返回样本 $\mathbf{x}_0$（末端加 Tweedie 去噪）。
4. 边界核对与重要工程例外：与 Algorithm 2 相比，VP 的预测器对 $t \to 0$ 处方差匹配更敏感——Appendix H.2 明确披露，对于<font color="#ff0000">连续训练的 VP 与 sub-VP 模型</font>（`DDPM++ cont.`），原始 DDPM 离散形式（Algorithm 3 第 3–5 行）在 $t \to 0$ 时与连续过程方差不匹配会显著恶化 FID，因此作者在连续 VP/sub-VP 模型上将 Predictor 替换为了直接离散化连续 SDE 的 Euler-Maruyama 求解器。
5. 实证作用与边界：在离散 DDPM 上（Table 1 `PC1000 reverse diffusion`）将 FID 从 3.24 改善至 3.18；但因校正器在 VP 上的收益极微（见 [Table4 精读](#table4) 与 [Table5 精读](#table5) 中极小的 $r=0.01$）却使算力翻倍，Appendix H.1 的 VP 架构搜索中作者直接省去了校正步。
<a id="algorithm4"></a>
#### Algorithm4:
1. 编号、题名、章节与目的：原文 Algorithm 4（*Corrector algorithm (VE SDE).*），位于 Appendix G，将 Song & Ermon (2019) 的退火朗之万动力学重构为以信噪比 $r$ 驱动的自适应步长校正算法，既可独立充当纯校正采样器（C2000），其内层循环（Lines 3–7）也直接作为 Algorithm 2 中 `Corrector` 的步长计算与更新内核。
2. 输入、输出与状态：输入（`Require`）为噪声尺度序列 $\{\sigma_i\}_{i=1}^N$、目标信噪比标量 $r > 0$、尺度总数 $N$ 及每尺度步数 $M$；状态以双索引 $\mathbf{x}_i^j \in \mathbb{R}^d$ 记录第 $i$ 噪声尺度第 $j$ 步样本；局部变量 $\mathbf{g} \in \mathbb{R}^d$ 存储当前步分数向量估计（注意此局部记号 $\mathbf{g}$ 不同于前向 SDE 标量扩散系数 $g(t)$）；局部标量 $\epsilon > 0$ 为自适应朗之万步长；输出为终末状态 $\mathbf{x}_0^0$。
3. 逐行步骤解析：
   - Line 1（$\mathbf{x}_N^0 \sim \mathcal{N}(\mathbf{0}, \sigma_{\max}^2\mathbf{I})$）：初始化最大噪声尺度起始样本。
   - Line 2（`for` $i \leftarrow N$ `to` $1$ `do`）：从最大尺度 $\sigma_N$ 退火遍历至最小尺度 $\sigma_1$（注意 1-based 索引与 Algorithm 2 的 0-based 外层索引相差 1）。
   - Line 3（`for` $j \leftarrow 1$ `to` $M$ `do`）：在固定尺度 $\sigma_i$ 下执行 $M$ 步朗之万 MCMC。
   - Line 4（$\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$）：先采样本步要注入的标准高斯噪声向量 $\mathbf{z}$。
   - Line 5（$\mathbf{g} \leftarrow \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i^{j-1}, \sigma_i)$）：评估当前状态与尺度下的分数向量 $\mathbf{g}$。
   - Line 6（$\epsilon \leftarrow 2(r \|\mathbf{z}\|_2 / \|\mathbf{g}\|_2)^2$）：按信噪比 $r$ 自适应计算步长 $\epsilon$。推导该公式的物理直觉极为清晰：下一步更新式（Line 7）中确定性分数信号步幅的 $L_2$ 范数为 $\|\epsilon \mathbf{g}\|_2 = \epsilon \|\mathbf{g}\|_2$，随机噪声步幅的 $L_2$ 范数为 $\|\sqrt{2\epsilon}\mathbf{z}\|_2 = \sqrt{2\epsilon}\|\mathbf{z}\|_2$，二者之比（即“信号与噪声之比”）恰为 $\frac{\epsilon\|\mathbf{g}\|_2}{\sqrt{2\epsilon}\|\mathbf{z}\|_2} = \sqrt{\frac{\epsilon}{2}}\frac{\|\mathbf{g}\|_2}{\|\mathbf{z}\|_2}$；令该比值等于预设常数 $r$ 并解出 $\epsilon$，立即精确得到 $\epsilon = 2(r \|\mathbf{z}\|_2 / \|\mathbf{g}\|_2)^2$！
   - Line 7（$\mathbf{x}_i^j \leftarrow \mathbf{x}_i^{j-1} + \epsilon \mathbf{g} + \sqrt{2\epsilon}\mathbf{z}$）：执行一步朗之万更新。
   - Line 8（$\mathbf{x}_{i-1}^0 \leftarrow \mathbf{x}_i^M$）：将第 $i$ 尺度末态无缝衔接为第 $i-1$ 尺度初态。
   - 末行（`return` $\mathbf{x}_0^0$，原文末行未编行号）：退火完毕返回 $\mathbf{x}_0^0$。
4. 边界与数值稳健性：若 $\|\mathbf{g}\|_2$ 接近零则 $\epsilon$ 存在数值发散风险，且单样本 $\|\mathbf{z}\|_2$ 存在随机波动；对此 Appendix G 明确规定大批量下用小批量平均范数代替单样本 $\|\cdot\|_2$、小批量下用 $\sqrt{d}$ 替代 $\|\mathbf{z}\|_2$。同时需注意：当仅将其内层嵌入 Algorithm 2 充当校正器时，并不执行 Line 1 的重新初始化与 Line 8 的纯退火衔接。
5. 实证作用与边界：使 VE 校正器彻底摆脱了对特定数据集噪声尺度的脆弱手工步长调优，在 CIFAR-10 上只需将 $r$ 设在 $0.16$–$0.17$（LSUN 为 $0.075$、CelebA-HQ $1024 \times 1024$ 为 $0.15$）即可稳定发挥大幅降 FID 作用；然而作为独立采样器（C2000，$r=0.22$）时 FID 仍高达 20.43，印证无预测器时有限步朗之万难以跨尺度快速混合。
<a id="algorithm5"></a>
#### Algorithm5:
1. 编号、题名、章节与目的：原文 Algorithm 5（*Corrector algorithm (VP SDE).*），位于 Appendix G，为 VP SDE（DDPM）提供带信号保留缩放因子 $\alpha_i$ 的信噪比自适应朗之万校正算法，作为纯校正器（VP C2000）及 Algorithm 3 的校正步内核。
2. 输入、输出与状态：输入（`Require`）为噪声率 $\{\beta_i\}_{i=1}^N$、累积信号保留系数 $\{\alpha_i\}_{i=1}^N$（$\alpha_i = \prod_{j=1}^i(1-\beta_j)$，注：伪代码体仅直接用到 $\alpha_i$ 而未显式引用 $\beta_i$，因 $\alpha_i$ 由 $\beta_i$ 定义）、信噪比 $r$、步数 $N$ 与 $M$；其余状态与输出同 Algorithm 4。
3. 逐行步骤解析：
   - Line 1（$\mathbf{x}_N^0 \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$）：按 VP 末端先验采样标准高斯初值。
   - Line 2–4（`for` $i \leftarrow N$ `to` $1$ `do`；`for` $j \leftarrow 1$ `to` $M$ `do`；$\mathbf{z} \sim \mathcal{N}(\mathbf{0}, \mathbf{I})$）：开启双重退火与校正循环并采样标准高斯噪声。
   - Line 5（$\mathbf{g} \leftarrow \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}_i^{j-1}, i)$）：以离散时间索引 $i$ 为条件计算当前 VP 分数向量 $\mathbf{g}$。
   - Line 6（$\epsilon \leftarrow 2\alpha_i (r \|\mathbf{z}\|_2 / \|\mathbf{g}\|_2)^2$）：<font color="#ff0000">与 Algorithm 4 的核心差异在于额外乘以因子</font> $\alpha_i \in (0, 1)$。原因在于 VP 过程在较大时间步 $i$ 处将信号幅值衰减了 $\sqrt{\alpha_i}$ 且噪声方差有界趋近 1（而 VE 的状态幅值不衰减），乘以 $\alpha_i$ 等价于把有效信噪比随高噪声步平滑缩放为 $\sqrt{\alpha_i}\,r$，从而在高噪声步（$\alpha_i \ll 1$）自动收紧步长防止过度扰动，在低噪声步（$\alpha_i \to 1$）自然恢复至完整信噪比 $r$。
   - Line 7–8 与末行（$\mathbf{x}_i^j \leftarrow \mathbf{x}_i^{j-1} + \epsilon \mathbf{g} + \sqrt{2\epsilon}\mathbf{z}$；$\mathbf{x}_{i-1}^0 \leftarrow \mathbf{x}_i^M$；`return` $\mathbf{x}_0^0$）：执行朗之万更新、跨尺度衔接并返回 $\mathbf{x}_0^0$。
4. 边界核对：小批量与大批量范数替代策略同 Algorithm 4；若应用于连续时间 VP 或 sub-VP 模型，对应地可将 $\alpha_i$ 替换为连续均值平方衰减因子 $e^{-\int_0^t \beta(s)\mathrm{d}s}$。
5. 实证作用与边界：结合 [Table5 精读](#table5) 可见，VP 在 `PC1000` 下的最优 $r$ 仅为 $0.01$（ancestral / reverse diffusion）或 $0.04$（probability flow），比 VE（$0.16$–$0.17$）小一个数量级，说明 VP 预测器本身的离散化已较精确，校正器仅需极微幅修正即可（甚至在舍入插值 [Table4 精读](#table4) 中不敌翻倍预测器 P2000），因此实际工程中对 VP/sub-VP 常优先评估是否需要付出双倍 NFE 启用该校正器。
<a id="fig9"></a>
#### Fig9:
1. 位置与目的：原文 Figure 9（题意 *PC sampling for LSUN bedroom and church*），位于 Appendix G（正文 Section 4.2 引用），用于在更高分辨率（$256 \times 256$）的连续训练 VE 模型（`NCSN++`）上定性检验总 NFE 预算固定时，将算力如何在“预测步”与“校正步”之间切分才能获得最佳图像质量。
2. 读法：左右两幅 3 行 × 4 列图像矩阵，左面板为 `LSUN bedroom`，右面板为 `LSUN church`（实际训练集为 `church_outdoor`，使用 $r=0.075$、采样批大小 8）。两面板共享相同坐标语义：纵轴为总分数函数评估次数 `Total score function evaluations`（自下而上依次为 `1000`、`2000`、`3000`），横轴为每个噪声尺度分配的朗之万校正步数 `Langevin steps per noise level`（自左向右依次为 `0`、`1`、`2`、`3`）。当总分数函数评估次数固定且每步校正次数为 $M$ 时，外层预测步数约为总评估次数除以 $(1 + M)$（例如总算力 1000 且 $M=3$ 时仅剩 250 个预测步）。
3. 逐项展开：
   - 底部行（`1000` NFE）：$M=0$（纯 1000 步预测）已生成结构完整的卧室与教堂；$M=1$（500 P + 500 C）卧室尚存轮廓但局部出现噪点与色彩漂移，教堂亦出现颗粒感；$M=2$（约 333 P + 667 C）与 $M=3$（250 P + 750 C）则因预测时间网格过于稀疏彻底崩溃为大面积橙黄/杂色伪影，完全丧失自然图像结构。
   - 中间行（`2000` NFE）：$M=0$ 图像清晰但细节略显粗糙；$M=1$（1000 P + 1000 C）在卧室与教堂两类场景均呈现最锐利、连贯的纹理与光照，明显优于纯预测 $M=0$；$M=2$ 开始出现轻微噪声纹理，至 $M=3$（500 P + 1500 C）再次退化为明显的色彩伪影。
   - 顶部行（`3000` NFE）：$M=1$（1500 P + 1500 C）与 $M=2$（1000 P + 2000 C）画质最为精致自然，即便 $M=3$（750 P + 2250 C）也已能维持清晰建筑与室内结构，说明只有当预测步数本身达到足够门槛（约 $\ge 750$–$1000$ 步）后，增加校正步才能稳定产生正收益。
4. 趋势与异常：该图暴露了一个正文未细讲的关键失效模式——<font color="#ff0000">当总算力预算紧张（如 1000 NFE）时，强行把预算拆给校正器</font>（$M \ge 1$）<font color="#ff0000">反而会因削减预测器步数而导致画面彻底崩溃</font>（1000 NFE 行最优反而是纯预测 $M=0$）。“预测与校正折中分配最佳”的结论严格以足够高的总预算（如 2000–3000 NFE）为前提。
5. 正文对应：呼应 Section 4.2 末句与 Appendix G `Training` / `Hyper-parameters` 说明，补充了 Table 1 未涵盖的连续训练模型与高分辨率场景。
6. 结论与边界：直观说明在高分辨率连续 VE SDE 上维持充足预测步数并搭配 1–2 步朗之万校正可显著提升保真度；局限在于全程仅展示单一随机种子生成的视觉样例，未提供对应的定量 FID 矩阵，且固定 $r=0.075$ 未针对不同 $(N, M)$ 组合重新调优。
<a id="table4"></a>
#### Table4:
1. 位置与目的：原文 Table 4（题意 *Comparing different samplers on CIFAR-10, where "P2000" uses the rounding interpolation between noise scales*），位于 Appendix G，作为正文 Table 1 的关键对照敏感性实验，回答“把离散模型扩展到 `P2000` 时的插值方式由线性插值换成舍入插值 $\mathbf{s}'_{\boldsymbol{\theta}}(\mathbf{x}, i) = \mathbf{s}_{\boldsymbol{\theta}}(\mathbf{x}, \lfloor i/2 \rfloor)$ 后，PC1000 相对 P2000 的优势是否仍然成立”。
2. 读法：行列架构、阴影区域（2000 NFE 等算力区）、指标口径（CIFAR-10 50k 样本 `FID↓`，5 次运行均值 ± 标准差）、跨三行纵向合并的 `C2000` 单元格及粗体最优规则均与正文 Table 1 完全一致；唯一变更项是 VE 与 VP 两大块的 `P2000` 列。
3. 逐项展开：
   - VE SDE（SMLD）：`P2000` 舍入插值结果分别为 ancestral `4.92 ± .02`（对比 Table 1 线性插值 `4.88`）、reverse diffusion `4.72 ± .07`（对比 `4.74`）、probability flow `12.87 ± .09`（对比 `10.54`，明显变差）；而 `PC1000`（`3.62 ± .03`、`3.60 ± .02`、`3.51 ± .04`）仍以超过 1.1 至 9.3 个 FID 点的巨大优势横扫全部三行粗体最优。
   - VP SDE（DDPM）：<font color="#ff0000">舍入插值带来戏剧性反转</font>——`P2000` 在 ancestral sampling 降至粗体 **3.11 ± .03**（反超 `PC1000` 的 `3.21 ± .02` 与 Table 1 线性插值的 `3.24`），在 reverse diffusion 降至粗体 **3.10 ± .03**（反超 `PC1000` 的 `3.18 ± .01` 与 Table 1 线性插值的 `3.19`）；仅在 probability flow 行，`PC1000` 仍以粗体 **3.06 ± .03** 保持全场最低并胜过 `P2000` 的 `3.25 ± .04`。
4. 趋势与异常：Table 4 与 Table 1 并置揭示了两项极易被只读正文读者忽略的硬事实：（1）正弦时间嵌入对非整数输入 $i/2$ 的外推在不同 SDE 上表现迥异，对离散 DDPM 而言舍入插值（保持在训练见过的整数时间嵌入上）显著优于线性插值；（2）一旦使用舍入插值，在 VP SDE 的两类随机预测器上，单纯把预测步数翻倍（P2000）就能战胜 PC1000，这从实证上进一步印证了 Appendix H.1“对 VP 模型省去校正器”的合理性。
5. 正文对应：直接检验 Appendix G `Ad-hoc interpolation methods for noise scales` 的论述，并对正文 Section 4.2“PC1000 始终优于 P2000”的总体印象提供关键限定。
6. 结论与边界：说明 PC 采样器对 VE SDE 与确定性 probability flow 预测器具有压倒性、稳健的提升，但在 VP 随机预测器上其相对加倍预测步数的优势取决于离散插值协议；且该对比仍局限于离散训练的 1000 步模型。
<a id="table5"></a>
#### Table5:
1. 位置与目的：原文 Table 5（题意 *Optimal signal-to-noise ratios of different samplers*），位于 Appendix G，记录 Table 1 与 Table 4 全部带校正器实验在 CIFAR-10 上按 $0.01$ 步长网格搜索得到的最优信噪比超参数 $r$，回答“不同 SDE 与不同预测器各需要多强的校正器步长”。
2. 读法：布局与 Table 1/4 相同（`VE SDE (SMLD)` 与 `VP SDE (DDPM)` 两大块 × `P1000`/`P2000`/`C2000`/`PC1000` 四列 × 3 类预测器行），单元格数值为标量信噪比 $r$（无单位）；`-` 表示纯预测器不含校正步故不适用；`C2000` 同样为跨三行纵向合并单元格。
3. 逐项展开：
   - VE SDE（SMLD）：纯校正器 `C2000` 最优 $r = 0.22$；`PC1000` 下三类预测器的最优 $r$ 高度稳定且集中，ancestral 为 `0.17`、reverse diffusion 为 `0.16`、probability flow 为 `0.17`。
   - VP SDE（DDPM）：纯校正器 `C2000` 最优 $r = 0.27$；然而进入 `PC1000` 后，最优 $r$ 骤降一个数量级：ancestral 为 `0.01`、reverse diffusion 为 `0.01`（触及 $0.01$ 网格搜索下界！），probability flow 为 `0.04`。
4. 趋势与异常：VP SDE 在 `PC1000` 的 ancestral 与 reverse diffusion 上最优 $r$ 恰落在网格搜索最小非零值 `0.01`（而 `probability flow` 需要稍大的 `0.04` 以弥补确定性无噪预测器的局部漂移误差）；这一量级悬殊（`0.01` vs VE 的 `0.16–0.17`）与 Table 1/4 的 FID 差距完全互洽：VE 预测步离散误差大故需要较强 MCMC 校正，而 VP 预测步本身逼近精度高，过大的校正步长反而破坏轨迹精度。
5. 正文对应：支撑 Appendix G `Hyper-parameters of the samplers`、Algorithms 4–5 的步长公式，并解释为何 Appendix H.1 架构搜索对 VE 固定采用 $r = 0.16$ 而对 VP 直接省略校正器。
6. 结论与边界：该表提供了极具复现价值的参数基准，同时也暴露出 Section 6 坦承的“采样超参数强依赖 SDE 与预测器、缺乏自动选择规则”这一现实短板（且未报告 $r$ 的敏感度曲线及 $0 < r < 0.01$ 区间表现）。
## 10.Appendix H-I: Architecture Improvements and Controllable Generation
原文 Appendices H–I 详述 Section 4.4 的现代网络架构消融与 $1024 \times 1024$ 高清生成实验（Appendix H.1–H.3，含 [Fig10 精读](#fig10) 与 Figs. 11–12），以及 Section 5 可控生成与广义贝叶斯逆问题的完整数学推导、正交解耦技巧与扩展定性图集（Appendix I.1–I.4，覆盖 Eqs. (48)–(50)、[Fig13 精读](#fig13) 与 Figs. 14–17）。
【Appendix H.1：架构探索实验协议与五项候选组件】
本节披露了筛选 `NCSN++` 与 `DDPM++` 的完整受控实验设置：除特殊说明外，所有模型按离散目标 Eqs. (1)、(3) 以批大小 128 训练 1.3M 迭代，每 50k 迭代保存一个检查点；优化器学习率、梯度裁剪与学习率预热沿用 Ho et al. (2020)。所有 FID 均在 50k 生成样本上由 `tensorflow_gan` 计算，使用 1000 步 PC 采样器配 reverse diffusion 预测器。VE 与 VP 的评测口径存在三处刻意差异：（1）数据集与平均窗口：VE 在 $32 \times 32$ CIFAR-10 与 $64 \times 64$ CelebA（按 Song & Ermon, 2020 预处理）上取 0.5M 迭代之后全部检查点的平均 FID；VP 为节省算力仅测 CIFAR-10，且取 0.25M 至 0.5M 迭代间的平均 FID，因为作者观察到 <font color="#ff0000">VP 模型在 0.5M 迭代后 FID 开始回升（过拟合）</font>；（2）校正器开销：VE 每步配 1 步朗之万校正（$r = 0.16$），而 VP 直接省略校正步（因校正收益极小却令采样算力翻倍）；（3）指数移动平均（EMA）衰减率：实验表明 VE 使用 `0.999` 优于 `0.9999`，而 VP 恰恰相反（`0.9999` 优于 `0.999`），两者分别按最优值固定。
在 Ho et al. (2020) U-Net 基础上，作者系统测试了五项来自现代 GAN 的组件（VE 消融箱线图见 [Fig10 精读](#fig10)）：（1）基于有限冲激响应（FIR）的抗锯齿上下采样（Zhang, 2019；超参沿用 StyleGAN-2）；（2）全部跳连（skip connections）乘以 $1/\sqrt{2}$ 缩放（ProgressiveGAN / StyleGAN / StyleGAN-2）；（3）用 BigGAN 残差块（Brock et al., 2018）替换 DDPM 原残差块；（4）每分辨率残差块数由 2 增至 4；（5）引入 StyleGAN-2 渐进式增长架构（输入侧测试 `input skip` 与 `residual`，输出侧测试 `output skip` 与 `residual`）。此外，作者还试验了 ProgressiveGAN/StyleGAN 常用的均衡学习率（equalized learning rates），但在早期实验中发现该技巧对分数模型有害，故果断放弃。
【Appendix H.2：CIFAR-10 架构胜出配置、连续目标迁移与 Fig. 11】
全部 144 种候选组合的消融结果表明，五项组件在 VE SDE 上均在均值意义下稳定改善 CIFAR-10 与 CelebA 的 FID（[Fig10 精读](#fig10)）：VE 最优模型命名为 **NCSN++**，采用 FIR 上下采样、$1/\sqrt{2}$ 跳连缩放、BigGAN 残差块、每分辨率 4 残差块，以及输入 `residual` + 输出无渐进架构（离散最低检查点 FID 2.45）；VP 最优模型命名为 **DDPM++**，相比 NCSN++ 去掉了 FIR 与渐进式结构（注：NCSN++ 自身在 VP 全部 144 组配置中也高居第 4 名；DDPM++ 离散最低 FID 2.78），并因动力学相似直接迁移至 sub-VP SDE。
随后，作者将两类最优架构由离散目标迁移至连续目标 Eq. (7) 并加深网络：用随机傅里叶特征嵌入（random Fourier feature embeddings，Tancik et al., 2020，尺度参数固定为 `16`）替换离散正弦位置编码以条件化连续时间，并将训练迭代缩短至 0.95M 以抑制过拟合。由此，`NCSN++ cont. (VE)` 将 CIFAR-10 FID 从 2.45 降至 2.38；进一步将每分辨率残差块加倍至 8 块得到 `NCSN++ cont. (deep, VE)`，创下无条件 FID 2.20、IS 9.89（**Fig. 11** 展示了该模型生成的密集 $32 \times 32$ 无条件 CIFAR-10 随机样本网格，涵盖汽车、马、船、飞机、鸟、青蛙、狗、卡车等全部类别，纹理锐利且色彩与姿态多样性高）。对 `DDPM++ cont.`，VP 与 sub-VP 的 FID 分别改善至 2.55 与 2.61；作者在此披露了一项关键采样修正——<font color="#ff0000">连续训练的 VP/sub-VP 模型必须将预测器从祖先采样/逆向扩散换回 Euler-Maruyama 求解器</font>，因为原 DDPM 离散格式在 $t \to 0$ 时与连续过程方差不匹配，会严重恶化 FID。网络加深后（0.95M 迭代），`DDPM++ cont. (deep)` 的 VP 与 sub-VP 双双达到 FID 2.41，sub-VP 末检查点测试似然创下 2.99 bits/dim。经逐字核对原文还需指出一处正文表格对照笔误：Appendix H.2 在叙述 `DDPM++ cont.` 段落中写道“As shown in Table 2, the likelihood values are 3.21 and 3.05 bits/dim for VP and sub-VP SDEs respectively”，而对照正文 Table 2 可确证 `3.21` 与 `3.05` 实际属于上一行的 `DDPM cont.`，真正的 `DDPM++ cont.` 似然为 `3.16` 与 `3.02` bits/dim。
【Appendix H.3：$1024 \times 1024$ CelebA-HQ 高清生成与 Fig. 12】
为验证高分辨率可扩展性，作者在 $1024 \times 1024$ CelebA-HQ 上使用连续 VE 目标 Eq. (7) 训练修改版 NCSN++（此前仅 GAN 与 VQ-VAE-2 可胜任该分辨率）：批大小 8、EMA 衰减率提高至 `0.9999`、训练约 2.4M 迭代、随机傅里叶特征尺度 `16`，渐进架构调整为输入 `input skip` + 输出 `output skip`（完整网络细节存于开源代码 `https://github.com/yang-song/score_sde`）；推理采用 2000 步 PC 采样（reverse diffusion 预测器 + 每步 1 步朗之万校正，$r = 0.15$）。**Fig. 12** 展示了 2 幅大图与下方 $4 \times 4$ 共 18 张 $1024 \times 1024$ 生成人脸：发丝细节、肤质高光与自然光照极具真实感，但正如作者坦率承认，细看部分人脸仍存在肉眼可见的面部对称性瑕疵（如双眼/眉形微弱不对称与局部背景伪影），且原文未汇报该分辨率下的定量 FID。
【Appendix I：一般条件逆时间 SDE 与四类可控生成（Eqs. (48)–(50)）】
对一般矩阵扩散前向 SDE $\mathrm{d}\mathbf{x} = \mathbf{f}(\mathbf{x}, t)\mathrm{d}t + \mathbf{G}(\mathbf{x}, t)\mathrm{d}\mathbf{w}$ 与条件初始分布 $p_0(\mathbf{x}(0) \mid \mathbf{y})$，应用 Anderson (1982) 即得一般条件逆时间 SDE Eq. (48) 与贝叶斯条件分数分解 Eq. (49)：
$$
\mathrm{d}\mathbf{x} = \left\{\mathbf{f}(\mathbf{x}, t) - \nabla\cdot\left[\mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top\right] - \mathbf{G}(\mathbf{x}, t)\mathbf{G}(\mathbf{x}, t)^\top \nabla_{\mathbf{x}}\log p_t(\mathbf{x} \mid \mathbf{y})\right\}\mathrm{d}t + \mathbf{G}(\mathbf{x}, t)\mathrm{d}\bar{\mathbf{w}}
$$
$$
\nabla_{\mathbf{x}}\log p_t(\mathbf{x}(t) \mid \mathbf{y}) = \nabla_{\mathbf{x}}\log p_t(\mathbf{x}(t)) + \nabla_{\mathbf{x}}\log p(\mathbf{y} \mid \mathbf{x}(t))
$$
由此将正文 Eq. (14) 作为特例纳入，且前文全部采样器（PC、ODE、通用 SDE 求解器）均可直接复用。以下逐一展开四类应用的实现细节与近似边界：
- <font color="#ff0000">Appendix I.1（类别条件采样）</font>：在 VE 扰动 CIFAR-10 上训练 `Wide-ResNet-28-10` 噪声条件分类器（以随机傅里叶特征对 $\log \sigma_i$ 编码，优化多尺度交叉熵之和），搭配无条件 `NCSN++`（每分辨率 4 残差块）执行 2000 步 PC 采样，全 10 类扩展样本与噪声鲁棒性曲线见 [Fig13 精读](#fig13)。
- <font color="#ff0000">Appendix I.2（图像修复 Imputation）</font>：记 $\Omega(\mathbf{x})$ 与 $\bar{\Omega}(\mathbf{x})$ 分别为已知与未知像素维度；利用 VE/VP 的漂移按元素作用、扩散矩阵对角的性质，记限制在未知维度的算子为 $\mathbf{f}_{\bar{\Omega}}(\cdot, t)$ 与 $\mathbf{G}_{\bar{\Omega}}(\cdot, t)$，定义未知维度子过程 $\mathbf{z}(t) = \bar{\Omega}(\mathbf{x}(t))$（注意此局部记号 $\mathbf{z}(t)$ 不同于标准高斯噪声），其前向 SDE 为 $\mathrm{d}\mathbf{z} = \mathbf{f}_{\bar{\Omega}}(\mathbf{z}, t)\mathrm{d}t + \mathbf{G}_{\bar{\Omega}}(\mathbf{z}, t)\mathrm{d}\mathbf{w}$，给定已知观测事件 $A := \{\Omega(\mathbf{x}(0)) = \mathbf{y}\}$ 的逆时间 SDE 需评估 $\nabla_{\mathbf{z}}\log p_t(\mathbf{z}(t) \mid \Omega(\mathbf{x}(0)) = \mathbf{y})$（注：原文该行逆 SDE 公式内将条件误印作 $\Omega(\mathbf{z}(0)) = \mathbf{y}$，上下各行均为 $\Omega(\mathbf{x}(0)) = \mathbf{y}$）。由于精确后验不可解，作者通过边缘化加噪观测 $\Omega(\mathbf{x}(t))$ 并作两步近似——丢弃给定 $\Omega(\mathbf{x}(t))$ 后对 $A$ 的条件依赖、并以单样本 $\hat{\Omega}(\mathbf{x}(t)) \sim p_t(\Omega(\mathbf{x}(t)) \mid A)$ 替代期望：
$$
p_t(\mathbf{z}(t) \mid \Omega(\mathbf{x}(0)) = \mathbf{y}) = \mathbb{E}_{p_t(\Omega(\mathbf{x}(t)) \mid A)}\left[p_t(\mathbf{z}(t) \mid \Omega(\mathbf{x}(t)), A)\right] \approx \mathbb{E}_{p_t(\Omega(\mathbf{x}(t)) \mid A)}\left[p_t(\mathbf{z}(t) \mid \Omega(\mathbf{x}(t)))\right] \approx p_t(\mathbf{z}(t) \mid \hat{\Omega}(\mathbf{x}(t)))
$$
再构造拼接向量 $\mathbf{u}(t) = [\mathbf{z}(t); \hat{\Omega}(\mathbf{x}(t))]$（满足 $\Omega(\mathbf{u}(t)) = \hat{\Omega}(\mathbf{x}(t))$ 且 $\bar{\Omega}(\mathbf{u}(t)) = \mathbf{z}(t)$），利用 $\nabla_{\mathbf{z}}\log p(\hat{\Omega}(\mathbf{x}(t))) = \mathbf{0}$ 的精确恒等式即得：
$$
\nabla_{\mathbf{z}}\log p_t(\mathbf{z}(t) \mid \Omega(\mathbf{x}(0)) = \mathbf{y}) \approx \nabla_{\mathbf{z}}\log p_t(\mathbf{z}(t) \mid \hat{\Omega}(\mathbf{x}(t))) = \nabla_{\mathbf{z}}\log p_t\left([\mathbf{z}(t); \hat{\Omega}(\mathbf{x}(t))]\right)
$$
由此只需在每步将已知像素替换为当前时刻的前向加噪观测 $\hat{\Omega}(\mathbf{x}(t))$、送入原无条件分数网络并仅取未知维度输出，完全无需训练任何辅助模型。**Figs. 14–15** 展示了 $256 \times 256$ LSUN 卧室与教堂的扩展修复图集（各 10 行 × 8 列，5 幅原图分别施加数字 `5, 0, 4, 1, 9` 的正反极性掩码，每行给出 6 组独立补全）：细笔画遮挡（偶数行）可近乎无痕复原原场景；仅保留数字笔画内像素的极端遮挡（奇数行）虽能产出结构丰富多样的合理场景，但在部分样本的掩码轮廓附近仍偶见轻微拼接边界。
- <font color="#ff0000">Appendix I.3（图像上色 Colorization）</font>：灰度图对应 RGB 三通道的线性耦合投影，作者利用如下 $3 \times 3$ 正交矩阵（三列分别为归一化的等权灰度亮度向量 $(\frac{1}{\sqrt{3}}, \frac{1}{\sqrt{3}}, \frac{1}{\sqrt{3}})^\top$ 与两个正交色度向量 $(-\frac{2}{\sqrt{6}}, \frac{1}{\sqrt{6}}, \frac{1}{\sqrt{6}})^\top$、$(0, \frac{1}{\sqrt{2}}, -\frac{1}{\sqrt{2}})^\top$）将灰度观测解耦至独立通道：
$$
\begin{pmatrix}
0.577 & -0.816 & 0 \\
0.577 & 0.408 & 0.707 \\
0.577 & 0.408 & -0.707
\end{pmatrix}
$$
核心数学依据在于<font color="#ff0000">正交线性变换保持标准维纳过程</font> $\mathbf{w}(t)$ <font color="#ff0000">的分布不变性</font>：在变换后的解耦空间中前向 SDE 依然是同分布扩散过程，因此可直接套用 Appendix I.2 的无训练修复法补全两个未知色度通道，再经逆正交变换映射回 RGB 像素空间。**Figs. 16–17** 展示了 $256 \times 256$ LSUN 卧室与教堂的扩展上色图集（各 10 行 × 8 列，第 1 列真值、第 2 列灰度输入、第 3–8 列 6 组上色结果）：多数样本色彩自然协调且呈现多模态方案（如不同色调床品与窗帘），同时保留原图亮度结构乃至图库水印文字；细察 Fig. 17 教堂外墙（如第 2、10 行）可见少量蓝灰天空色调向邻近石墙轻微渗色的边界现象。
- <font color="#ff0000">Appendix I.4（求解一般逆问题 Eq. (50)）</font>：推广到已知任意前向观测模型 $p(\mathbf{y} \mid \mathbf{x})$ 的一般贝叶斯逆问题 $p(\mathbf{x} \mid \mathbf{y})$。通过 $\mathbf{x}(t)$ 与前向模型 $p(\mathbf{y}(t) \mid \mathbf{x}(t))$ 引入带噪观测变量 $\mathbf{y}(t)$，由精确边缘积分 $\nabla_{\mathbf{x}}\log p_t(\mathbf{x}(t) \mid \mathbf{y}) = \nabla_{\mathbf{x}}\log \int p_t(\mathbf{x}(t) \mid \mathbf{y}(t), \mathbf{y})p(\mathbf{y}(t) \mid \mathbf{y})\mathrm{d}\mathbf{y}(t)$ 出发，引入两条关键假设：（1）$p(\mathbf{y}(t) \mid \mathbf{y})$ 解析可采样（可由前向观测与 SDE 交互导出）；（2）近似 $p_t(\mathbf{x}(t) \mid \mathbf{y}(t), \mathbf{y}) \approx p_t(\mathbf{x}(t) \mid \mathbf{y}(t))$（作者给出两段启发式理由：小 $t$ 时 $\mathbf{y}(t) \approx \mathbf{y}$ 近似精确；大 $t$ 时 $\mathbf{y}$ 在马尔可夫链中距 $\mathbf{x}(t)$ 较远且早期采样误差对终末样本影响较小）。进一步抽取单样本 $\hat{\mathbf{y}}(t) \sim p(\mathbf{y}(t) \mid \mathbf{y})$ 替代积分并代入最优无条件分数模型，导出通用逆问题条件分数近似 Eq. (50)：
$$
\begin{aligned}
\nabla_{\mathbf{x}}\log p_t(\mathbf{x}(t) \mid \mathbf{y}) &\approx \nabla_{\mathbf{x}}\log \int p_t(\mathbf{x}(t) \mid \mathbf{y}(t))p(\mathbf{y}(t) \mid \mathbf{y})\mathrm{d}\mathbf{y}(t) \\
&\approx \nabla_{\mathbf{x}}\log p_t(\mathbf{x}(t) \mid \hat{\mathbf{y}}(t)) \\
&= \nabla_{\mathbf{x}}\log p_t(\mathbf{x}(t)) + \nabla_{\mathbf{x}}\log p_t(\hat{\mathbf{y}}(t) \mid \mathbf{x}(t)) \\
&\approx \mathbf{s}_{\boldsymbol{\theta}^*}(\mathbf{x}(t), t) + \nabla_{\mathbf{x}}\log p_t(\hat{\mathbf{y}}(t) \mid \mathbf{x}(t))
\end{aligned}
$$
（注：原文 Eq. (50) 第一行积分微元省略了 `(t)` 印作 $\mathrm{d}\mathbf{y}$，数学上仍是对 $\mathbf{y}(t)$ 积分。）需强调证据与理论边界：Eq. (50) 仅给出框架级推导而未在文中针对非正交模糊、超分或非线性测量做实证评测；两条近似（舍弃 $\mathbf{y}$ 依赖与对数内单样本蒙特卡洛替代）均未附误差上界，在中等噪声时刻与强病态逆问题中误差可能显著累积——这一缺口后来直接催生了 DPS、DDRM、ΠGDM、HDPS 等整条扩散逆问题研究支线。
以下对 Appendix H 的核心消融图 [Fig10 精读](#fig10) 与 Appendix I 的类别条件汇总图 [Fig13 精读](#fig13) 执行六步精读。
<a id="fig10"></a>
#### Fig10:
1. 位置与目的：原文 Figure 10（题意 *The effects of different architecture components for score-based models trained with VE perturbations*），位于 Appendix H.1–H.2，通过 5 组边缘箱线图量化检验五项源自 GAN 的网络组件各自在 VE SDE 模型（CIFAR-10 与 $64 \times 64$ CelebA）上对平均 FID 的边际收益，为确定 `NCSN++` 最优架构提供统计依据。
2. 读法：共 5 幅子图（上排 3 幅、下排 2 幅），纵轴统一为 `FID`（2.5 至 4.5，越低越好，计算口径为 0.5M 迭代之后全部检查点 50k 样本的平均 FID），横轴均为两个数据集 `CIFAR-10` 与 `CelebA`；每幅子图固定考察单一架构开关、让其余四项组件在全部组合中自由变化，并以箱线图呈现该组配置分布的中位数、四分位距、须端与离群菱形点。
3. 逐项展开：
   - `FIR`（上左，蓝 `False` vs 橙 `True`）：启用抗锯齿 FIR 上下采样在两个数据集上均整体下移箱体，CIFAR-10 中位数由约 3.45 降至约 3.20，CelebA 由约 3.60 降至约 3.45 且下须逼近 2.75。
   - `skip_rescale`（上中，蓝 `False` vs 橙 `True`）：对跳连乘以 $1/\sqrt{2}$ 在 CelebA 上降幅极为突出（中位数由约 3.75 骤降至约 3.25，上须显著收紧），在 CIFAR-10 上亦稳定降低中位数并削平高 FID 离群上尾。
   - `resblock_type`（上右，蓝 `ddpm` vs 橙 `biggan`）：改用 BigGAN 残差块在 CIFAR-10 上产生全图最剧烈的分布下移（中位数由约 3.45 降至约 3.10，低端离群点已接近 2.60），在 CelebA 上亦将中位数由约 3.60 降至约 3.35。
   - `num_res_blocks`（下左，蓝 `2` vs 橙 `4`）：将每分辨率残差块加倍在 $64 \times 64$ CelebA 上带来全场最大单一增益（中位数由约 3.85 暴跌至约 3.25，几乎整箱不重叠），在 CIFAR-10 上亦稳步降低中位数至约 3.15。
   - `Progressive Arch. (input, output)`（下右，9 种输入/输出渐进组合并列，依次为 `none, none`、`input_skip, none`、`residual, none`、`none, output_skip`、`input_skip, output_skip`、`residual, output_skip`、`none, residual`、`input_skip, residual`、`residual, residual`）：无渐进基线 `none, none`（最左深蓝箱）在两数据集上的中位数与上尾均处于偏高位置（CIFAR-10 约 3.35，CelebA 约 3.65）；而带渐进连接的大多数配置均显著下移，其中绿色第 3 组 `residual, none` 在 CIFAR-10 与 CelebA 上均保持极低中位数与紧致箱体（恰为最终 `NCSN++` 选定方案）。
4. 趋势与异常：虽然 5 项组件在均值上全部有效，但交互复杂度同样可见——例如 `Progressive Arch.` 的 9 个变体在两个数据集上的最优排序并不完全一致（作者坦言难以断言哪一组渐进变体在所有场景一致最优），且 CIFAR-10 上 `num_res_blocks=4` 与部分渐进组合仍出现少量高于 4.0 的离群点，说明单一组件无法保证单次配置不退化，仍需组合协同。
5. 正文对应：直接支撑 Section 4.4 与 Appendix H.1–H.2 的架构定型逻辑，清晰解释 `NCSN++` 五大组件选择的定量来源。
6. 结论与边界：该图在 144 组大范围组合搜索上为 VE SDE 架构改进提供了扎实的边际分布证据；边界在于仅展示 VE 消融图（VP 消融因算力限制未测 CelebA 且未绘对应箱线图），也未按参数量或 FLOPs 归一化对比 `num_res_blocks=4` 与 BigGAN 残差块增加的计算成本。
<a id="fig13"></a>
#### Fig13:
1. 位置与目的：原文 Figure 13（题意 *Class-conditional image generation by solving the conditional reverse-time SDE with PC*），位于 Appendix I.1，作为正文 Fig. 4 左面板（仅含汽车与马 2 类）的全量扩展，完整展示 CIFAR-10 全部 10 个类别的类别条件生成效果，并用分类准确率随噪声尺度变化曲线解释噪声条件分类器在不同扩散阶段的引导有效区间。
2. 读法：图幅包含两大组成部分：
   - 类别样本网格（共 10 块独立 $6 \times 8$ 缩略图块，排为前 3 行每行 3 块加第 4 行左侧 1 块）：依次标注 `class: airplane`、`automobile`、`bird`、`cat`、`deer`、`dog`、`frog`、`horse`、`ship`、`truck`，每类 48 张共 480 张 $32 \times 32$ 样本，由无条件 `NCSN++`（4 块/分辨率）配噪声条件 `Wide-ResNet-28-10` 分类器经 2000 步 PC 采样生成。
   - 右下角折线图（`Accuracy vs. noise scale`）：横轴为对数刻度的噪声标准差 $\sigma$（$10^{-2}$ 至超过 $10^1$，覆盖 VE 训练尺度范围），纵轴为线性刻度的分类准确率 `Accuracy`（0.2 至约 0.95）。
3. 逐项展开：
   - 10 类条件网格：全部 10 个语义类别均能稳定产出对应类别特征鲜明、背景与姿态各异的图像（如蓝天与机场上的飞机、多样角度与色系的汽车/卡车、水域舰船、草地鹿/马、绿棕色调青蛙与猫狗），表明单一无条件分数主干叠加分类器梯度后可在所有 10 类上实现有效语义引导而无明显模式坍缩。
   - 准确率曲线：当 $\sigma \in [10^{-2}, 10^{-1}]$（低噪声区间）时，噪声条件 Wide-ResNet-28-10 保持高于 90% 的高准确率平台；当 $\sigma$ 从 $10^{-1}$ 增至 $10^0$ 时准确率呈陡峭 S 型滑坡，在 $\sigma \approx 10^0$ 附近跌至约 50%；当 $\sigma \ge 10^1$（高噪声区间）时，准确率迅速衰减逼近 10 分类随机猜测基线（约 0.10）。
4. 趋势与异常：将准确率曲线与生成机制结合可见一条深层机理——在逆向采样早期的极高噪声阶段（$\sigma > 10^1$），图像几乎退化为纯噪声、分类器接近随机输出，因此条件引导力 $\nabla_{\mathbf{x}}\log p_t(\mathbf{y} \mid \mathbf{x})$ 真正起决定性语义分流作用的窗口集中在中等噪声过渡带（$\sigma \in [10^{-1}, 10^1]$）；另外网格中偶见少量语义模糊或边界不清的样本（如 `bird`、`cat`、`deer` 局部块）。
5. 正文对应：直接补全 Section 5 与 Appendix I.1 的类别条件生成证据，展示 Eq. (14) 与 Eq. (49) 结合无条件分数模型与噪声分类器的实际表现。
6. 结论与边界：验证了全 10 类无重训条件生成的可行性与噪声分类器的跨尺度响应规律；但依然缺乏条件 FID、IS 或外部预训练分类器测算的生成类别一致率，也未探讨调节分类器梯度引导强度（后续 Dhariwal & Nichol 2021 的 classifier guidance scale）对保真度与多样性的权衡。
# Overall Review

- <font color="#ff0000">主要贡献</font>：本文提出了一套以连续时间随机微分方程（SDE）为核心的分数生成建模统一框架，核心新增体现在两方面：（1）在理论层面将此前割裂的离散多尺度分数模型（SMLD，Section 2.1）与去噪扩散概率模型（DDPM，Section 2.2）统一归约为两类前向 Itô SDE（VE SDE Eq. (9) 与 VP SDE Eq. (11)）的离散化，借 Anderson (1982) 逆时间 SDE Eq. (6) 把生成建模完全归约为连续时间加权去噪分数匹配 Eq. (7)，并由此原创提出方差严格受限于 VP 的 sub-VP SDE Eq. (12) 及与随机 SDE 共享相同单时刻边缘分布的确定性概率流 ODE Eq. (13)；（2）在算法与工程层面，构建了融合数值 SDE 预测器（含新提出的对称逆向扩散采样器 Eq. (46)）与信噪比自适应分数 MCMC 校正器（Algorithms 1–5）的 Predictor-Corrector 采样框架，打通了无需重训生成主干的条件逆时间 SDE 逆问题求解接口（Eq. (14) 与 Appendix I），并结合源自现代 GAN 的网络改进（NCSN++/DDPM++，Section 4.4 & Appendix H）在 CIFAR-10 无条件生成刷新纪录（FID 2.20、IS 9.89）、在均匀去量化 CIFAR-10 创下精确似然纪录（2.99 bits/dim），且首次以分数模型产出 $1024 \times 1024$ 高分辨率人脸样本（Fig. 12）。需要明确区分其中继承的既有组件：逆时间扩散公式源自 Anderson (1982)，去噪与切片分数匹配源自 Vincent (2011) 与 Song et al. (2019a)，神经 ODE 瞬时变量替换与迹估计沿用 Chen et al. (2018) 与 Grathwohl et al. (2018)，底层 U-Net 与架构组件借鉴 Ho et al. (2020)、BigGAN 与 StyleGAN-2，本文的本质突破在于以连续 SDE 将这些分散组件严密缝合为统一、可扩展的理论与采样体系。
- <font color="#ff0000">技术优点</font>：首先，框架抽象层次恰当且数学推导严密——无参数前向 SDE 不仅保证闭式高斯扰动核（仿射漂移情形 Eq. (29)）带来的高效单步训练，还直接赋予概率流 ODE 隐编码的唯一可识别性（Section 4.3 & Figs. 7–8）；其次，同一训练完毕的分数网络在推理期可按需求无缝切换多种求解路径——追求极致样本质量用 PC 随机采样（Table 3），追求精确对数似然、隐空间插值/温度缩放或自适应少步快速采样用概率流 ODE（Table 2 & Figs. 3、6），面向逆问题用条件逆时间 SDE（Fig. 4 & Figs. 13–17），无需针对不同任务重新训练主干；再次，实证诊断深入务实——作者通过 Tweedie 终末去噪揭示了 SMLD 历史上 FID 落后于 DDPM 的关键隐因（Appendix G），通过 144 组架构组合箱线图（Fig. 10）、离散插值敏感性对照（Table 1 vs Table 4）与正交解耦上色（Appendix I.3）提供了高复现价值的工程洞见。
- <font color="#ff0000">潜在不足</font>：按证据来源可清晰分为四类局限。（1）作者在 Section 6 与附录中明确承认的限制：采样速度仍远慢于 GAN（即便概率流 ODE 削减 90% 以上 NFE 仍需数十至数百次前向评估）；采样器超参数空间庞大（预测器/校正器种类、步数 $N$、校正次数 $M$、信噪比 $r$、截断下界 $\epsilon$ 高度依赖 SDE 与数据集，见 Table 5 与 Appendix C/G）；无校正器时概率流 ODE 的 FID 普遍差于随机 SDE，尤其在 VE 高维图像上退化严重（Appendix D.4）；$1024 \times 1024$ CelebA-HQ 生成样本仍存在可见面部对称性瑕疵（Appendix H.3）。（2）实验证据直接暴露的边界：Table 4 证明在舍入插值下离散 VP 的 `P2000` 可反超 `PC1000`，Fig. 9 证明总预算紧张（1000 NFE）时把预算拆给校正器反而导致崩坏，说明 PC 采样器并非在所有 SDE 与算力预算下无条件占优；Table 2 与 Table 3 的分工也表明单一 SDE 难以同时在样本 FID（VE 最优）与精确似然（sub-VP 最优）两项指标上登顶。（3）论文缺少定量验证的主张：Section 5 与 Appendix I 的类别条件生成、图像修复与上色仅提供定性视觉网格而无条件 FID、PSNR、LPIPS 或分类一致率指标；$1024 \times 1024$ CelebA-HQ 未报 FID；Fig. 3 中 `NFE=14` 未报定量 FID；Appendix A 的非线性/状态相关矩阵扩散与切片分数匹配 Eq. (19)、Appendix I.4 的广义逆问题近似 Eq. (50) 均未在实验中定量测试；唯一可识别编码（Figs. 7–8）仅在 16 张 CIFAR-10 图像与同族不同深度 NCSN++ 之间检验。（4）文本细节与理论缺口：sub-VP 为何一致提升似然与 ODE FID 缺乏理论机制证明；Eq. (7) 的经验权重 $\lambda(t)$ 并非最大似然权重；此外本文核查发现原文存在若干轻微排印或索引笔误（如 Section 2.2 末句 $\nabla_{\mathbf{x}}$、Appendix A Eq. (19) 漏印 $\nabla_{\mathbf{x}}$、Appendix F 正文符号描述 $\mathbf{z}/\sigma_i$ 漏负号、Appendix H.2 正文误引 `DDPM cont.` 似然数值 `3.21/3.05`、Appendix I.2 逆 SDE 内误印 $\Omega(\mathbf{z}(0))=\mathbf{y}$）。
- <font color="#ff0000">相关工作定位</font>：在深度生成模型谱系中，本文位于“分数匹配 / 扩散概率模型 / 连续归一化流（神经 ODE）”三大路线的交汇枢纽。纵向继承上，它直接统合了 SMLD/NCSN 系列（Song & Ermon, 2019; 2020）与扩散概率模型系列（Sohl-Dickstein et al., 2015; Ho et al., 2020），并吸收了 Maoutsa et al. (2020) 的确定性 Fokker-Planck 粒子流思想与 FFJORD（Grathwohl et al., 2018）的神经 ODE 似然估计技术；横向竞争上，它在图像保真度端正面突破了同期最强无条件与条件 GAN（StyleGAN2-ADA、BigGAN，Table 3），在密度估计端于均匀去量化 CIFAR-10 基准正面超越 RealNVP、Glow、MintNet、Flow++、FFJORD 与 Residual Flow 等主流可逆流模型（Table 2），成为现代扩散模型（Diffusion Models）迈向统一理论表述与通用生成基座的奠基性里程碑论文。
- <font color="#ff0000">启发与延伸</font>：基于本文揭示的机制与瓶颈，至少有五条高价值延伸方向值得追踪（其中多条在论文发表后已发展为独立子领域，此处按本文证据出发列出动机与待验证问题）：（1）面向极少步采样的数值求解器与蒸馏——针对本文概率流 ODE 虽光滑但仍需数十至数百步的瓶颈，设计高阶专用指数积分器（如 DPM-Solver）、改进噪声调度与预处理（EDM），或将多步 ODE 轨迹蒸馏为单步/少步模型（一致性模型、渐进蒸馏）以逼近 GAN 推理速度；（2）严格最大似然训练权重——针对本文 Eq. (7) 仅用经验权重却已刷新似然的观察，探索理论似然加权 $\lambda(t) = g(t)^2$ 与变分下界直接优化，厘清似然与 FID 权衡机制；（3）更严格的贝叶斯逆问题后验采样——针对 Appendix I.4 Eq. (50) 存在未量化近似偏差的问题，发展结合 Tweedie 后验均值梯度、流形约束、序贯蒙特卡洛或解耦退火采样的新一代无训练逆问题求解器（如 DPS、DDRM、HDPS）；（4）流匹配与直线传输——将本文弯曲的前向扩散—逆向 ODE 路径一般化为更笔直的概率传输路径（Flow Matching / Rectified Flow），以降低高维 ODE 数值刚性与离散误差；（5）非欧氏与离散状态空间扩展——探索将连续时间扩散与逆时间过程推广至离散序列、图结构或黎曼流形数据。
- <font color="#ff0000">适合谁读</font>：最适合具备概率论、常微分方程、随机过程直觉（Itô 积分与 Fokker-Planck 方程基础）及深度生成模型背景的研究生、算法研究员与博士生系统精读。对主攻扩散模型、流匹配或生成式逆问题求解的读者，建议精读 Sections 2–5 与 Appendices A–G、I（尤其是概率流 ODE 推导 Eq. (35)–(40)、PC 算法族 Algorithms 1–5 与逆问题近似 Eq. (50)），并结合官方开源实现对照截断 $\epsilon$、Tweedie 去噪与连续 VP 的 Euler-Maruyama 切换细节；仅需在应用侧调用扩散模型或复现高保真图像训练的工程实践者，可重点研读 Sections 1、3、4.4 与 Appendices C、G、H 的超参数、EMA、架构消融与采样预算权衡规律。
