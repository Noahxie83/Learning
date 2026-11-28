---
title: "Solving Inverse Problems with FLAIR"
short_name: "FLAIR"
year: 2025
venue: "arXiv"
arxiv: "2506.02680"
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
repro_status: 未复现
tags:
  - 类型/论文精读
  - 论文/生成模型
  - 论文/逆问题求解
---

# Solving Inverse Problems with FLAIR

# First Time

## 1.Title & Authors
<font color="#ff0000">论文题名：</font> *Solving Inverse Problems with FLAIR*，自然中译为“用 FLAIR 求解逆问题”。其中缩写 FLAIR 在 Section 1 展开为 **f**low-based **l**atent **a**daptive **i**nference with deterministic **r**e-noising（基于流的带确定性重加噪潜空间自适应推理）。题名直接表明本文是一篇**方法提出型**论文：研究对象是图像逆问题求解（恢复受退化算子与加性噪声破坏的目标图像），核心工具是面向流匹配潜空间生成先验的训练无关（training-free）变分推理框架 FLAIR。尽管缩写包含“latent”，正文 Section 5.2 与 Appendix A.9 也验证了该框架可直接实例化到像素空间流模型。
<font color="#ff0000">作者与机构：</font> Julius Erbach（ETH Zürich；Max Planck Institute for Informatics, Saarland Informatics Campus）、Dominik Narnhofer（ETH Zürich）、Andreas Dombos（ETH Zürich）、Bernt Schiele（Max Planck Institute for Informatics, Saarland Informatics Campus）、Jan Eric Lenssen（Max Planck Institute for Informatics, Saarland Informatics Campus）、Konrad Schindler（ETH Zürich）。原文未标注共同第一作者、同等贡献或按姓氏字母排序脚注，署名呈标准贡献主次排列，第一作者为 Julius Erbach，后三位为团队资深合作者。结合本文直接引用的一手工作，Dominik Narnhofer 长期研究深度变分先验、逆 GAN 与贝叶斯不确定性估计在磁共振成像（MRI）重建中的应用（参考文献 `[35]`、`[36]`），Konrad Schindler 团队则涉及任意尺度超分辨率等视觉计算成像任务（参考文献 `[4]`）；两所机构分别提供计算成像/反问题优化背景与大规模视觉生成建模背景。论文致谢指出该研究部分由 Huawei Technologies Oy (Finland) Co. Ltd. 资助。
<font color="#ff0000">项目与版本说明：</font> 摘要给出的代码与项目主页为 `https://inverseflair.github.io/`。本次精读以本地完整预印本及其完全一致的同版 TeX 源码（`arXiv:2506.02680v2`，2025 年 10 月 10 日 Preprint）为唯一事实来源，正文共 6 节并附带完整 Supplementary Material（Appendix A.1–A.14）。

## 2.Abstract
<font color="#ff0000">摘要逐句精读：</font>
- <font color="#ff0000">句 1（研究背景）：</font> “Flow-based latent generative models such as Stable Diffusion 3 are able to generate images with remarkable quality, even enabling photorealistic text-to-image generation.” 以 Stable Diffusion 3（SD3）为代表的基于流的潜空间生成模型已经能够合成极高质量乃至照片级真实感的文生图结果。这里点明了本文依托的先验家族：**在自编码器潜空间中运行、基于流匹配（Flow Matching）训练的大规模预训练生成模型**。
- <font color="#ff0000">句 2（问题引出与反差）：</font> “Their impressive performance suggests that these models should also constitute powerful priors for inverse imaging problems, but that approach has not yet led to comparable fidelity.” 强大的无条件或文本条件生成能力本应使这类模型成为图像逆问题的理想先验，但现有将其用于逆问题的方法尚未达到相称的重建保真度。本句与句 1 构成转折，立起核心矛盾：先验能力很强，但现有后验推理算法未能充分释放其潜力。
- <font color="#ff0000">句 3（三大技术缺口）：</font> “There are several key obstacles: (i) the data likelihood term is usually intractable; (ii) learned generative models cannot be directly conditioned on the distorted observations, leading to conflicting objectives between data likelihood and prior; and (iii) the reconstructions can deviate from the observed data.” 作者将性能瓶颈拆解为三点：（i）含噪中间状态的数据似然项通常难以解析计算（intractable）；（ii）预训练生成模型未针对退化观测训练、无法直接以退化图像为条件，导致数据似然梯度与先验梯度方向冲突；（iii）最终重建结果容易偏离真实观测数据。这三条缺口分别对应后文变分近似、确定性轨迹调整与硬数据一致性三个模块。
- <font color="#ff0000">句 4（方法总览）：</font> “We present FLAIR, a novel, training-free variational framework that leverages flow-based generative models as prior for inverse problems.” 本文提出训练无关的变分框架 FLAIR，直接复用预训练流匹配模型作为逆问题先验，无需针对特定退化算子重新训练或微调网络。
- <font color="#ff0000">句 5（核心机制一：流匹配变分目标 + 确定性轨迹调整）：</font> “To that end, we introduce a variational objective for flow matching that is agnostic to the type of degradation, and combine it with deterministic trajectory adjustments to guide the prior towards regions which are more likely under the posterior.” 为克服缺口（i）和（ii），FLAIR 提出与退化类型无关的流匹配变分目标，并结合确定性轨迹调整（deterministic trajectory adjustments），将加噪潜变量引导至后验概率更高的区域，缓解随机加噪落入先验低密度区引发的劣质梯度与模式坍缩。
- <font color="#ff0000">句 6（核心机制二：解耦优化与硬数据一致性）：</font> “To enforce exact consistency with the observed data, we decouple the optimization of the data fidelity and regularization terms.” 针对缺口（iii），作者将数据保真项与先验正则项的优化显式解耦，通过交替执行的硬数据一致性步骤把估计投影回观测流形（注：正文 Appendix A.4 显示实际为带早停阈值的 SGD 近似投影以避免过拟合观测噪声，摘要中“exact consistency”属于理想化表述）。
- <font color="#ff0000">句 7（核心机制三：离线精度校准的时变权重）：</font> “Moreover, we introduce a time-dependent calibration scheme in which the strength of the regularization is modulated according to off-line accuracy estimates.” 流模型在不同时间步的预测可靠度并不均匀，作者离线统计预训练流模型在各时间步的误差，构造随时间变化的正则化权重，在模型精度下降的时间区间抑制先验干扰。
- <font color="#ff0000">句 8（实验结论与开源）：</font> “Results on standard imaging benchmarks demonstrate that FLAIR consistently outperforms existing diffusion- and flow-based methods in terms of reconstruction quality and sample diversity. Source code is available at https://inverseflair.github.io/.” 在标准图像基准上，FLAIR 在重建质量与样本多样性上均稳定优于现有基于扩散与基于流的逆问题求解方法，并公开源代码。摘要未在此列出具体数据集、任务、指标数值与计算耗时，需结合 Section 5 与 Appendix 核实比较边界。
<font color="#ff0000">摘要四要素提炼：</font>

| 要素 | 核心内容与原文定位 |
|---|---|
| 问题 | 如何将强大的预训练潜空间流匹配模型（如 SD3）以训练无关方式用作图像逆问题先验，同时克服含噪中间态似然难解、先验与退化观测目标冲突、重建偏离观测三大障碍（摘要句 1–3） |
| 方法 | 基于已有变分分数蒸馏与硬数据一致性思路，提出四个核心组件的组合：（1）退化无关的流匹配变分正则目标；（2）确定性轨迹调整以引导先验进入高后验密度区；（3）解耦数据项与正则项实现硬数据一致性；（4）基于离线模型误差估计的时变正则权重校准（摘要句 4–7） |
| 结果 | 在标准图像逆问题基准上，相比既有扩散与流模型后验采样基线，在重建质量与样本多样性方面均稳定占优；具体数据集（FFHQ、DIV2K、CelebA-HQ）、任务（超分、去模糊、补全）与指标口径（LPIPS、pFID、SSIM、PSNR、后验方差）在摘要中未展开，见 Section 5 与 Appendix（摘要句 8） |
| 意义 | 作者主张该统一框架首次将潜空间生成建模、流匹配与变分推理结合到逆问题求解中（见 Section 1），在保持零训练成本的前提下兼顾高感知保真、强观测一致性与后验多样性；其实际适用边界受限于基座模型先验偏差、额外超参数及迭代数据项带来的计算开销 |

## 3.Conclusion and Limitations
<font color="#ff0000">定位与结构说明：</font> 原文拥有独立结论节 **Section 6 Conclusion and Limitations**，由两段组成：第 1 段总结框架贡献与实验结论，第 2 段集中交代局限性与潜在滥用风险。
<font color="#ff0000">第 1 段精读（方法总结与实证主张）：</font>
- <font color="#ff0000">核心定位：</font> 作者将 FLAIR 概括为以流匹配生成模型为图像先验的训练无关变分逆问题求解框架，并刻意用括号写作“(latent) flow-based models”，呼应正文 Section 5.2 及 Appendix A.9 中像素空间 Rectified Flow 实验，表明框架不仅限于潜空间。
- <font color="#ff0000">两大机制总结：</font> （一）用确定性噪声向量辅助退化无关的流匹配损失，使生成轨迹定向指向与观测一致的图像；（二）将数据一致性约束与先验正则解耦，并按离线校准的模型预期精度自适应重加权正则项，从而在不牺牲样本多样性的前提下实现硬数据一致性。
- <font color="#ff0000">实证结论主张：</font> 作者声称多数据集与多任务实验证实 FLAIR 稳定优于现有流匹配及去噪扩散基线，且**同时**实现优异感知质量、紧密观测贴合与高样本多样性。按 Section 5 实验证据核对：在感知指标（LPIPS、pFID）与后验样本方差上确实呈现全面优势；但在失真指标（PSNR、SSIM）上并非所有设定都单次采样第一（例如 FFHQ 与 DIV2K 超分任务的 PSNR 略低于 RSD，SSIM 略低于 ReSample，见 Table 1），需借助 8 次采样集成（Appendix A.11）才全面反超 PSNR，因此“全面更高的重建质量”需严格限定在后验采样与感知质量口径下理解。
<font color="#ff0000">第 2 段精读（明确局限与伦理风险）：</font>
- <font color="#ff0000">继承自基座生成模型的三类局限：</font> （1）训练数据选择引入的分布偏差；（2）输出分辨率受预训练模型制约（正文潜空间实验固定在 $768 \times 768$，像素空间固定在 $256 \times 256$）；（3）恢复分布外（out-of-distribution）模态的能力有限（Appendix A.14 进一步展示了 DIV2K 复杂高频纹理出现颗粒伪影与人脸局部语义失调两类失败案例）。
- <font color="#ff0000">算法自身开销与调参局限：</font> 作者明确承认确定性轨迹调整引入了需要调控的额外超参数（正文未在此展开运行速度问题，但在 Appendix A.10 可见标准大 VAE 硬数据一致性单图需 172.34 s，远慢于 FlowChef 的 15.23 s，需借助 tinyVAE 与步数上限才降至 22.46 s）。
- <font color="#ff0000">社会伦理风险：</font> 高保真图像恢复与编辑能力可能被滥用于不道德的图像篡改（例如正文 Figure 4 展示的文本引导局部编辑）。
<font color="#ff0000">摘要与结论一致性核对：</font> 相比摘要，结论节新增了三方面信息：（1）通过“(latent)”将适用范围从潜空间扩展至像素空间流模型；（2）更明确强调“感知质量、观测贴合、样本多样性三者兼得”的综合主张；（3）补充了基座模型偏差、分辨率限制、分布外恢复受限、额外超参数与伦理滥用五项约束，但未在结论段提及硬数据一致性带来的推理耗时瓶颈及文本提示词（DAPE）对 DIV2K 性能的影响（后两者仅出现在 Appendix A.7 与 A.10）。
<font color="#ff0000">直觉类比与适用边界：</font> 可以把用预训练流模型做逆问题恢复类比为**请一位只看过大量高清名画的修复大师，参照一张破损底稿复原画作**。如果每修一笔都让助手随机泼洒颜料干扰画面再让大师凭记忆补全（类似标准分数蒸馏的纯随机重加噪），画作很容易偏离破损底稿的真实结构，或因为反复平均而变得糊成一团（模式坍缩）。FLAIR 的三板斧分别对应：（1）**确定性轨迹调整**——每次让大师先看清自己刚才那一笔预判的草图趋势，只混入少量受控随机性，避免把画面拉离观测支持的区域；（2）**解耦硬数据一致性**——大师每润色一次细节，都把画布压回原始未破损底稿的边界上强制对齐，防止越画越偏；（3）**离线精度校准权重**——事先摸清大师在“构图阶段”最稳、而在“收尾微调极细笔触阶段”反而容易画蛇添足（对应 $t \lt 0.2$ 时 SD3 的流匹配误差急剧升高），于是只在大师最可靠的阶段采纳其建议，临近收尾时干脆收手。该类比的适用边界在于：大师的“画风记忆”代表固定的预训练流模型 $v_\theta$，无法修补其从未见过的分布外结构；而实际“压回底稿”在潜空间中必须经过非线性 VAE 解码器 $D$ 做迭代梯度下降，并非一次瞬时几何投影，因此会带来显著额外算力开销并依赖噪声早停阈值。

# Second Time

## 1.Introduction
<font color="#ff0000">本节定位与任务目的：</font> Section 1 回答的核心问题是：既然以 Stable Diffusion 3（SD3）和 FLUX 为代表的潜空间流匹配生成模型已经能够从互联网规模数据中学到极强的自然图像分布表示，为何不能直接把它们无缝接入图像逆问题求解，以及 FLAIR 通过哪四项设计打通这一瓶颈。本节为全文方法与实验提供问题边界与贡献清单。
<font color="#ff0000">核心困难与论证链还原：</font> 作者从预训练流匹配模型的优势切入（互联网级视觉世界表征、无需针对特定任务重训、可替代稀疏性等手工先验），随即指出将其用作逆问题先验（regularizer）的三重根本障碍：
1. <font color="#ff0000">VAE 潜空间引入非线性前向算子：</font> 现代流模型运行在变分自编码器（VAE）的低维潜空间中，原本在像素空间线性的观测算子（如双三次下采样、模糊卷积、矩形掩码）在经过非线性解码器 $D$ 后不再线性，使依赖线性/谱分解假设的像素空间求解器失效。
2. <font color="#ff0000">迭代加噪导致中间态数据似然不可解析计算：</font> 生成过程是逐时间步去噪的，中间状态 $x_t$ 混有随时间变化的随机噪声，无法像干净图像 $x_0$ 那样直接评估 $p(y \mid x_t)$，导致精确贝叶斯后验引导不可直接计算。
3. <font color="#ff0000">先验高密度偏置损害观测保真度：</font> 生成模型天然偏向训练分布的高密度区域；当待恢复的真实测试样本落在先验低密度区域时，先验梯度会过强地把估计拉向“先验上更常见但与观测 $y$ 不符”的图像，引发目标冲突与观测偏离。
<font color="#ff0000">总体框架与四项贡献：</font> 基于上述矛盾，作者提出训练无关的变分推理框架 FLAIR，并通过 [Fig1 精读](#fig1) 直观展示“伴随初始化 $\rightarrow$ 交替执行流匹配正则更新与硬数据一致性投影”的迭代机制。作者宣称这是首个将潜空间生成建模、流匹配与变分推理统一到逆问题求解中的框架，并将贡献归纳为四点：（1）面向流匹配先验的新变分目标；（2）引导先验进入与观测更一致区域的确定性轨迹调整；（3）解耦数据项与正则项以实现硬数据一致性；（4）基于离线模型精度估计的时变正则权重校准方案。
<font color="#ff0000">证据归属与边界说明：</font> “首个统一三者”属于作者基于现有文献的定位主张；潜空间非线性和似然难解是领域共识（见 Section 2 文献梳理）；而“确定性轨迹调整、硬数据一致性、离线权重校准各自不可或缺”的主张则在 Section 5.3 消融实验（[Table3 精读](#table3)、[Fig6 精读](#fig6)）与 Appendix A.6（[FigA1 精读](#figa1)）中接受直接实证检验。本节末尾自然引出 Section 2，对深度学习先验与后验采样各技术路线展开定位对比。

## 2.Related Work
<font color="#ff0000">本节定位与脉络结构：</font> Section 2 将逆问题求解文献按“先验类型”与“后验采样范式”两条轴线梳理，旨在精确标定 FLAIR 在既有技术谱系中的继承来源与核心差异。
<font color="#ff0000">路线一：深度学习先验（Deep learning based priors）：</font> 现有深度方法分为两支：（1）直接端到端学习逆映射（如特定退化任务的监督网络与神经场超分 `[27, 18, 29, 4, 59]`），缺点是绑定单一退化算子、缺乏零样本泛化能力；（2）学习数据先验，既包含展开优化网络（unrolled optimization networks `[15, 28, 1, 35]`）等非生成式先验，也包含 GAN（`[36, 7, 45]`）、扩散模型（DDPM `[17]`、DDIM `[48]`、Score-SDE `[51]`）与流匹配模型（Flow Matching `[30]`、Rectified Flow `[32]`）等生成式先验。本文立足于零样本、退化无关的生成式流匹配先验。
<font color="#ff0000">路线二：扩散与流模型的后验采样（Posterior sampling）：</font> 作者将已有后验采样方法细分为三个谱系并指出各自局限：
- <font color="#ff0000">像素空间扩散后验采样：</font> 为绕开含噪态似然 $p(y \mid x_t)$ 难解问题，代表方案包括强制轨迹停留在噪声流形上（DPS `[11]`、MCG `[12]`、DDFM `[60]`）、利用 SVD 在谱域运行扩散或进行值域-零空间分解（SNIPS `[24]`；注：正文此处两次引用均标注 `[24]`，像素空间实验对比的零空间方法 DDNM 则为 `[52]`）、以及利用前向算子伪逆引导（$\Pi$GDM `[49]`），此外还提及混合引导、分治与中点引导等最新工作（`[57, 19, 34, 20]`）。这些方法在像素空间有效，但因 VAE 非线性或显存占用过高而难以直接迁移至大规模潜空间扩散模型。
- <font color="#ff0000">潜空间与流模型推理引导方法：</font> 为适应潜空间或流模型，ReSample（`[47]`）在逆扩散过程中通过潜变量优化强制硬数据一致性并重采样；PSLD（`[41]`）增加额外目标项使潜空间梯度指向同一最优解；面向流模型的 FlowChef（`[38]`）在推理期直接向流轨迹注入引导，FlowDPS（`[25]`）将更新拆分为干净图像估计与噪声估计两部分。这四者正是正文 Section 5.1 与 Appendix A.5 选定的核心对比基线（其中 PSLD 在 SD3.5-Medium 上尝试适配 500 NFE 后未得到有效结果，见 Appendix A.5）。
- <font color="#ff0000">变分优化与分数蒸馏范式（FLAIR 的直接血缘）：</font> RED-Diff（`[33]`）直接优化变分目标近似后验，将扩散先验转化为类似分数蒸馏采样（SDS `[39]`）的正则化项；RSD（`[61]`）将其扩展至潜空间扩散模型并引入粒子间排斥项（repulsion mechanism）以提升多样性。作者指出该路线存在已知瓶颈——<font color="#ff0000">模式坍缩（mode collapse）</font>（源自反向 KL 优化与 SDS 特性 `[39]`），导致重建图像趋于模糊、缺乏高频细节；FLAIR 直接继承变分优化框架，但将其从扩散分数重塑为流匹配速度场，并用确定性轨迹调整正面解决模式坍缩与低密度区梯度恶化问题。
<font color="#ff0000">作者评价与核实区分：</font> 正文将 RSD 无排斥项、ReSample、FlowDPS、FlowChef 归入公平对比对象，但对“模式坍缩导致模糊”的批判既有 SDS 原文献支撑（`[39]`），也在后文 Section 5.2 [Fig3 精读](#fig3) 与 Appendix A.12 的 3 次重复采样方差表中得到直接数据佐证（RSD 样本间标准差近乎为零）。本节为 Section 3 建立数学预备知识做好铺垫。

## 3.Background
<font color="#ff0000">本节定位与知识脉络：</font> Section 3 分为三个递进子节：3.1 建立逆问题与变分能量泛函定义，3.2 给出流匹配 ODE 与潜空间自编码器设定，3.3 完整铺陈基于 KL 散度、单粒子近似与 Wasserstein 梯度流的变分采样理论，作为 Section 4 提出 FLAIR 流匹配变分公式的直接数学起点。本节按原文顺序逐一完成全部 9 项数学关系的六步严谨推导。
- <font color="#ff0000">公式 1（Section 3.1 Eq. (1)：加性高斯噪声逆问题前向模型）：</font>
  - <font color="#ff0000">定位与目的：</font> 定义成像逆问题（如补全、超分辨率、层析重建）的观测生成模型，界定已知量与待恢复目标。
  - <font color="#ff0000">原式与直觉：</font>
$$
y = \mathcal{A}x + \nu
$$
    直觉上，真实干净图像 $x \in \mathbb{R}^n$ 先经过退化测量过程 $\mathcal{A}: \mathbb{R}^n \mapsto \mathbb{R}^m$ 损失信息，再叠加随机测量噪声 $\nu \in \mathbb{R}^m$，最终得到退化观测 $y \in \mathbb{R}^m$。其中 $x$ 为未知目标信号，$y$ 为已知输入，$\mathcal{A}$ 为已知前向算子，$\nu$ 为标准差为 $\sigma_\nu$ 的加性高斯随机噪声。
  - <font color="#ff0000">数学性质与推导检验：</font> 本式为问题定义式。当 $m \lt n$（如 $8\times$/$12\times$ 超分、遮挡 1/3 的补全）或 $\mathcal{A}$ 存在大量接近零的奇异值（如 61 像素运动模糊核）时，$\mathcal{A}$ 不可逆或严重病态（ill-conditioned），直接求逆会将噪声 $\nu$ 剧烈放大，导致逆问题不适定（ill-posed）。
  - <font color="#ff0000">维度、条件与原文边界：</font> 维度满足 $\mathcal{A}x \in \mathbb{R}^m$ 与 $\nu \in \mathbb{R}^m$ 逐元素相加；正文隐含 $\nu \sim \mathcal{N}(0, \sigma_\nu^2 \mathrm{Id})$ 各向同性零均值假设（见 Eq. (4)）。需注意 Eq. (1) 仅定义像素空间线性观测模型，进入潜空间后 $\mathcal{A}$ 需与非线性解码器 $D$ 复合。
  - <font color="#ff0000">后续作用与证据边界：</font> 决定观测似然 $p(y \mid x)$ 的高斯二次型形式，直接生成后续硬数据一致性子问题 $\lVert y - \mathcal{A}(\mu_x) \rVert^2$。本文全部实验均假定 $\mathcal{A}$ 已知且噪声为已知低水平高斯白噪声（$\sigma_\nu = 0.5\%$），未验证盲退化（未知模糊核）或强噪声/泊松噪声情形。
- <font color="#ff0000">公式 2（Section 3.1 Eq. (2)：变分能量泛函）：</font>
  - <font color="#ff0000">定位与目的：</font> 将不适定逆问题转化为可优化的正则化能量最小化形式，建立数据项与先验项的标准拆解框架。
  - <font color="#ff0000">原式与直觉：</font>
$$
\mathcal{E}(x,y) = \mathcal{D}(x,y) + \mathcal{R}(x)
$$
    能量泛函 $\mathcal{E}(x,y)$ 衡量候选解 $x$ 的总体代价：$\mathcal{D}(x,y)$ 惩罚 $x$ 偏离观测 $y$ 的程度，$\mathcal{R}(x)$ 惩罚 $x$ 偏离自然图像先验规律的程度。
  - <font color="#ff0000">数学性质与边界：</font> 本式为定义式，默认两项之间的相对权重已被吸收进 $\mathcal{D}(x,y)$ 或 $\mathcal{R}(x)$ 内部（在贝叶斯形式中由噪声方差 $\sigma_\nu^2$ 隐式调控，在 FLAIR 中则由 $\lambda_{\mathcal{R}}(t)$ 与交替解耦优化显式调控）。
  - <font color="#ff0000">后续作用：</font> 全文方法设计均围绕如何用预训练流模型构造 $\mathcal{R}(x)$，以及如何独立精准地最小化 $\mathcal{D}(x,y)$ 展开。
- <font color="#ff0000">公式 3（Section 3.1 无编号行内公式：贝叶斯后验与负对数域对应关系）：</font>
  - <font color="#ff0000">定位与目的：</font> 在变分优化（Eq. (2)）与概率统计建模之间建立一一映射，为引入生成模型先验 $p(x)$ 提供理论桥梁。
  - <font color="#ff0000">原式与逐步推导：</font> 由贝叶斯定理 $p(x \mid y) = \frac{p(y \mid x)p(x)}{p(y)}$，因边际证据 $p(y)$ 与待求变量 $x$ 无关，得比例关系 $p(x \mid y) \propto p(y \mid x)p(x)$。两边取负对数得精确等式：
$$
-\log p(x \mid y) = -\log p(y \mid x) - \log p(x) + \log p(y)
$$
    忽略常数项 $\log p(y)$，即可对应定义 $\mathcal{D}(x,y) = -\log p(y \mid x)$ 与 $\mathcal{R}(x) = -\log p(x)$。
  - <font color="#ff0000">条件检查与用途：</font> 要求 $p(y \mid x) \gt 0$、$p(x) \gt 0$ 且 $p(y) \gt 0$；最小化 $\mathcal{E}(x,y)$ 等价于求解最大后验估计（MAP）。后文 Section 3.3 指出仅求单点 MAP 或后验均值易导致模糊，因此转向在贝叶斯框架下进行变分后验采样。
- <font color="#ff0000">公式 4（Section 3.2 Eq. (3)：流匹配常微分方程 ODE）：</font>
  - <font color="#ff0000">定位与目的：</font> 给出流匹配生成先验的连续时间动力学定义，说明预训练网络 $v_\theta$ 如何把简单高斯噪声输运到复杂图像分布。
  - <font color="#ff0000">原式与直觉：</font>
$$
\frac{\mathrm{d}}{\mathrm{d}t}\psi_t(x) = v_{\theta,t}(\psi_t(x)), \quad t \in [0,1]
$$
    直觉上，$\psi_t(x)$ 是一条随时间 $t \in [0,1]$ 光滑演化的样本流轨迹，$v_{\theta,t}(\cdot)$（文中同时记作 $v_\theta(x_t, t)$）给出轨迹在每一点处的瞬时速度向量。注意本文采用从噪声 $t=1$ 指向数据 $t=0$ 的时间约定（与 SD3/Rectified Flow 的常见反向积分约定一致）：采样时从 $t=1$ 处的初始简单分布 $p_1(x)$（标准高斯）出发，沿时间递减方向积分 ODE 至 $t=0$ 到达复杂目标数据分布 $p_0(x)$。
  - <font color="#ff0000">维度、条件与潜空间过渡：</font> 若运行在潜空间，状态 $\psi_t(x) \in \mathbb{R}^d$ 且 $v_{\theta,t}: \mathbb{R}^d \mapsto \mathbb{R}^d$；要求速度场关于空间变量满足局部 Lipschitz 连续以保证 ODE 解存在唯一。Section 3.2 紧接着引入预训练自编码器 $E: \mathbb{R}^n \mapsto \mathbb{R}^d$ 与 $D: \mathbb{R}^d \mapsto \mathbb{R}^n$（$d \ll n$），指出 $D$ 的非线性把原本线性的 $\mathcal{A}$ 变为非线性前向算子，解释了像素空间线性方法难以迁移的根源。
  - <font color="#ff0000">用途与边界：</font> 本式在推理时并不直接作为无条件采样器求解，而是说明冻结参数 $\theta$ 的速度场 $v_\theta$ 已编码了数据流形结构，可供 Section 4 提取近似分数与构造流匹配正则项。
- <font color="#ff0000">公式 5（Section 3.3 Eq. (4)：高斯观测似然下的贝叶斯后验）：</font>
  - <font color="#ff0000">定位与目的：</font> 将 Section 3.1 的贝叶斯框架具体化到时间 $t=0$ 的干净目标 $x_0$，明确噪声似然的参数形式。
  - <font color="#ff0000">原式与细节核对：</font>
$$
p(x_0 \mid y) \propto p(y \mid x_0)p(x_0)
$$
    文中写明似然分布为 $p(y \mid x_0) = \mathcal{N}(\mathcal{A}x_0, \sigma^2 \mathrm{Id})$，其中 $p(x_0)$ 由流匹配模型刻画。需注意一处原文符号微差：Section 3.1 定义噪声标准差为 $\sigma_\nu$ 且 $y \in \mathbb{R}^m$，此处简记为 $\sigma^2 \mathrm{Id}$ 而省去了下标 $\nu$ 与维度下标 $m$；潜空间下 $\mathcal{A}x_0$ 实际应理解为 $\mathcal{A}(D(x_0))$（后文 Eq. (7) 改记为 $f(\mu_x)$）。
  - <font color="#ff0000">后续作用：</font> 作为变分推理的目标分布 $p(x_0 \mid y)$，直接输入 Eq. (5) 的 KL 散度最小化。
- <font color="#ff0000">公式 6（Section 3.3 Eq. (5)：反向 KL 变分近似目标）：</font>
  - <font color="#ff0000">定位与目的：</font> 因真实后验 $p(x_0 \mid y)$ 难以直接采样，引入可解析处理的变分分布族 $q(x_0 \mid y) = \mathcal{N}(\mu_x, \sigma_x^2)$ 通过最小化反向 KL 散度来逼近后验（继承自 RED-Diff `[33]` 与 RSD `[61]`）。
  - <font color="#ff0000">原式与性质：</font>
$$
q(x_0 \mid y) \in \arg\min_{q(x_0 \mid y)} \text{KL}(q(x_0 \mid y) \parallel p(x_0 \mid y))
$$
    本式为变分推理定义式，采用反向 KL（mode-seeking）而非前向 KL（mass-covering）。反向 KL 只需要对 $q(x_0 \mid y)$ 采样求期望，避免直接对难采样的真实后验 $p(x_0 \mid y)$ 求期望，但当变分族为单峰高斯时天然偏向锁定单个模式，这也是后文引入随机初始化与确定性轨迹调整以避免坍缩至单一模糊均值的理论诱因。
- <font color="#ff0000">公式 7（Section 3.3 Eq. (6)：KL 散度的变分下界分解）：</font>
  - <font color="#ff0000">定位与目的：</font> 把包含未知归一化常数 $p(y)$ 的后验 KL 散度拆解为可优化的数据保真项、先验正则项与常数项。
  - <font color="#ff0000">原式与完整逐步推导：</font>
$$
\text{KL}(q(x_0 \mid y) \parallel p(x_0 \mid y)) = -\underbrace{\mathbb{E}_{q(x_0 \mid y)}[\log p(y \mid x_0)]}_{\mathcal{D}(x,y)} + \underbrace{\text{KL}(q(x_0 \mid y) \parallel p(x_0))}_{\mathcal{R}(x)} + \underbrace{\log p(y)}_{\text{const}}
$$
    推导起点为 KL 散度定义与贝叶斯公式 $p(x_0 \mid y) = \frac{p(y \mid x_0)p(x_0)}{p(y)}$：
$$
\text{KL}(q(x_0 \mid y) \parallel p(x_0 \mid y)) = \mathbb{E}_{q(x_0 \mid y)}\left[\log \frac{q(x_0 \mid y)}{p(x_0 \mid y)}\right] = \mathbb{E}_{q(x_0 \mid y)}\left[\log \frac{q(x_0 \mid y)p(y)}{p(y \mid x_0)p(x_0)}\right]
$$
    利用对数可加性与期望线性性拆成三项：
$$
= -\mathbb{E}_{q(x_0 \mid y)}[\log p(y \mid x_0)] + \mathbb{E}_{q(x_0 \mid y)}\left[\log \frac{q(x_0 \mid y)}{p(x_0)}\right] + \mathbb{E}_{q(x_0 \mid y)}[\log p(y)]
$$
    第二项恰为 $\text{KL}(q(x_0 \mid y) \parallel p(x_0))$，第三项中 $\log p(y)$ 与 $x_0$ 无关故移出期望即为常数。全程为**精确恒等式**。
  - <font color="#ff0000">条件与作用：</font> 要求 $q(x_0 \mid y)$ 关于 $p(x_0 \mid y)$ 绝对连续（支撑集包含于后验支撑集内）。优化时可安全丢弃常数 $\log p(y)$，使目标精准对应 Eq. (2) 的 $\mathcal{D}(x,y) + \mathcal{R}(x)$ 结构，但此时第二项仍需评估未知密度 $p(x_0)$，因此需要 Eq. (7) 借助加噪轨迹分数匹配将其转化为可计算形式。
- <font color="#ff0000">公式 8（Section 3.3 Eq. (7)：单粒子确定性近似下的加权分数匹配变分目标）：</font>
  - <font color="#ff0000">定位与目的：</font> 将不可直接计算的干净域先验 KL 项转化为整条加噪轨迹上的加权分数匹配积分，使预训练扩散/流模型的分数得以接入优化。
  - <font color="#ff0000">原式与来源推导链：</font>
$$
\arg\min_{q(x_0 \mid y)} \underbrace{\mathbb{E}_{q(x_0 \mid y)} \left[ \frac{\lVert y - f(\mu_x) \rVert^2}{2\sigma_\nu^2} \right]}_{\mathcal{D}(x,y)} + \underbrace{\int_0^T \omega(t)\, \mathbb{E}_{q(x_t \mid y)} \left[ \lVert \nabla_x \log q(x_t \mid y) - \nabla_x \log p(x_t) \rVert^2 \right] \mathrm{d}t}_{\mathcal{R}(x)}
$$
    本式引用自最大似然扩散训练结果（Song et al. `[50]`）与 Stein 单粒子近似（`[31]`）：
    1. <font color="#ff0000">数据项变形：</font> 先将高斯变分分布方差设为 $\sigma_x^2 = 0$（退化为集中在 $\mu_x$ 处的 Dirac 分布，即单粒子近似），把高斯似然 $p(y \mid x_0) = \mathcal{N}(f(x_0), \sigma_\nu^2 \mathrm{Id})$ 代入 $-\log p(y \mid x_0)$，忽略与 $\mu_x$ 无关的对数归一化常数 $\frac{m}{2}\log(2\pi\sigma_\nu^2)$，即得二次残差项 $\frac{\lVert y - f(\mu_x) \rVert^2}{2\sigma_\nu^2}$。
    2. <font color="#ff0000">正则项变形：</font> 按 `[50]` 的定理，当两个分布沿同一前向扩散过程演化至各噪声时刻 $t \in [0, T]$ 时，其初末态 KL 散度之差可表为整条轨迹上的加权 Fisher 散度积分 $\int_0^T \omega(t)\,\mathbb{E}_{q(x_t \mid y)}[\lVert \nabla_x \log q(x_t \mid y) - \nabla_x \log p(x_t) \rVert^2]\,\mathrm{d}t$；特别地，在连续扩散 SDE 中取 $\omega(t) = \beta(t)/2$ 时可精确恢复 ELBO 梯度（忽略 $t=T$ 处边界 KL 残差，假设 $q(x_T \mid y) \approx p(x_T)$）。
  - <font color="#ff0000">条件核查与缺口说明：</font> （1）当 $\sigma_x^2 = 0$ 时，$q(x_0 \mid y)$ 为点质量，$\text{KL}(q(x_0 \mid y) \parallel p(x_0))$ 在严格测度论意义下为无穷大，但一旦加噪至 $t \gt 0$，卷积核使 $q(x_t \mid y)$ 成为光滑高斯分布，分数 $\nabla_x \log q(x_t \mid y)$ 解析存在；（2）正文把 $f(\mu_x)$ 放入 $\mathbb{E}_{q(x_0 \mid y)}[\cdot]$ 中，因 $f(\mu_x)$ 已不含随机变量 $x_0$，该期望实为冗余记法（直接等于 $\frac{\lVert y - f(\mu_x) \rVert^2}{2\sigma_\nu^2}$）；（3）直接对 Eq. (7) 关于 $\mu_x$ 求梯度需要反向传播穿过预训练生成模型的雅可比矩阵，显存与算力开销极高，因此引出 Eq. (8)。
- <font color="#ff0000">公式 9（Section 3.3 Eq. (8)：正则项的 Wasserstein 梯度流近似梯度）：</font>
  - <font color="#ff0000">定位与目的：</font> 绕过对生成模型分数网络反向求导的昂贵雅可比计算，给出可直接用于梯度下降的正则项更新方向。
  - <font color="#ff0000">原式与推导依据：</font>
$$
\nabla_{\mu_x} \mathcal{R}(x) = \mathbb{E}_{t, q(x_t \mid y)} \left[ \omega(t) \left(\underbrace{\nabla_x \log q(x_t \mid y)}_{\text{score of noisy variational distribution}} - \underbrace{\nabla_x \log p(x_t)}_{\text{score of noisy prior distribution}}\right) \right]
$$
    本式引用自 ProlificDreamer（`[53]`，变分分数蒸馏 VSD 的 Wasserstein 梯度流视角）：对 $\text{KL}(q(x_t \mid y) \parallel p(x_t))$ 关于分布粒子位置 $\mu_x$ 计算一阶变分导数（或在 SDS `[39]` 中直接省略分数网络雅可比项 $\frac{\partial s_\theta}{\partial x_t}$），所得更新方向正比于“变分噪声分布分数减去先验噪声分布分数”按权重 $\omega(t)$ 在时间与采样上的期望。需指出，对 $\mu_x$ 严格求链式法则时还应出现重参数化系数 $\frac{\partial x_t}{\partial \mu_x}$（如线流中的 $1-t$），此处已并入时间权重 $\omega(t)$ 中；同时正如作者所言，若去掉数据项 $\mathcal{D}(x,y)$，仅优化该式在测试时等价于 Score Distillation Sampling（SDS `[39]`）。
  - <font color="#ff0000">小结与衔接：</font> 至此 Section 3 已把逆问题推理化简为“数据保真项 + 沿轨迹分数差期望梯度”；但现代大规模生成模型（如 SD3）预测的是流匹配速度场 $v_\theta(x_t, t)$ 而非分数 $\nabla_x \log p(x_t)$，且纯随机重加噪会诱发模式坍缩与低密度区失真。Section 4 随即针对这三大问题构建 FLAIR。

## <font color="#ff0000">4.Method</font>
<font color="#ff0000">本节定位与核心架构总览：</font> Section 4 是全文核心方法章，围绕四项关键机制构建 FLAIR 框架：（1）<font color="#ff0000">流匹配变分表述（Flow Formulation，Proposition 1）</font> 将 Eq. (7)–(8) 的分数差重写为速度场差，直接对接冻结流模型 $v_\theta$；（2）<font color="#ff0000">解耦硬数据一致性与伴随初始化（Hard Data Consistency）</font> 替代软惩罚，强制每步估计回归观测流形；（3）<font color="#ff0000">离线精度校准权重（Accuracy Calibration）</font> 按流模型各时间步误差倒数自适应调节正则强度并在 $t \lt 0.2$ 截断；（4）<font color="#ff0000">确定性轨迹调整（Deterministic Trajectory Adjustment，Proposition 2）</font> 将上一步预测的确定性噪声端 $\hat{x}_1$ 与新随机噪声 $\epsilon$ 混合，把加噪潜变量牵引至高后验密度区以克服 SDS 类方法的模式坍缩。随后 Section 4.1 给出完整迭代流程 [Algorithm1 精读](#algorithm1)，并与导言机制图 [Fig1 精读](#fig1) 一一对应。
<font color="#ff0000">实现边界与原文核对说明：</font> 潜空间主实验基于 SD3.5-Medium（含 FFHQ 固定文本 / DIV2K DAPE 描述提示词与 CFG scale = 2）；像素空间实现（Section 5.2 与 Appendix A.9）无需编码器 $E$ 与解码器 $D$，直接在像素域优化 $\mu_x$；Algorithm 1 伪代码循环头字面写为 $t \leftarrow 1$ 至 $0$，但 Section 4 与 Section 4.1 明确说明因 $t \lt 0.2$ 时置 $\lambda_{\mathcal{R}}(t) = 0$ 而实际于 $t = 0.2$ 终止。每轮循环仅调用一次 $v_\theta(x_t, t)$，其结果在正则更新（`REG`）与确定性噪声预测（`DTA`）两处复用。
下面按原文出现顺序，对 Section 4 与 Section 4.1 中的全部 11 项数学关系执行完整六步推导与严格一致性核查。
- <font color="#ff0000">公式 10（Section 4 Proposition 1 Eq. (9) 与公式 11 Eq. (10)：流匹配变分目标与正则梯度）：</font>
  - <font color="#ff0000">定位与目的：</font> Proposition 1 是 FLAIR 将分数基变分采样（Eq. (7)–(8)）改写为速度场基流匹配目标的核心命题，使冻结的速度场预测网络 $v_\theta(x_t, t)$ 无需转换回去噪或分数参数化即可直接充当正则器。
  - <font color="#ff0000">原式：</font>
$$
\arg\min_{q(x_0 \mid y)} \underbrace{\mathbb{E}_{q(x_0 \mid y)} \left[ \frac{\lVert y - f(\mu_x) \rVert^2}{2\sigma_\nu^2} \right]}_{\mathcal{D}(x,y)} + \underbrace{\int_0^T \lambda_{\mathcal{R}}(t)\, \mathbb{E}_{q(x_t \mid y)} \left[ \lVert v_\theta(x_t, t) - u_t(x_t \mid \epsilon) \rVert^2 \right] \mathrm{d}t}_{\mathcal{R}(x)}
$$
$$
\nabla_{\mu_x} \mathcal{R}(x) = \mathbb{E}_{t, q(x_t \mid y)} \left[ \lambda_{\mathcal{R}}(t) v_\theta(x_t, t) - u_t(x_t \mid \epsilon) \right]
$$
  - <font color="#ff0000">直觉与变量角色：</font> 正则项不再比对两个分数向量，而是要求当前变分估计 $\mu_x$ 经线性加噪产生的参考速度 $u_t(x_t \mid \epsilon)$ 与预训练流模型给出的自然图像流速度 $v_\theta(x_t, t)$ 一致。其中 $v_\theta(x_t, t)$ 参数冻结、$u_t(x_t \mid \epsilon)$ 由当前 $\mu_x$ 和随机量 $\epsilon$ 解析计算、$\lambda_{\mathcal{R}}(t)$ 为非负时变标量权重。
  - <font color="#ff0000">严谨推导链（衔接 Eq. (11)–(13) 与 Appendix A.1）：</font> 将 Eq. (11) 与 Eq. (13) 代入分数差，得：
$$
\nabla_x \log q(x_t \mid y) - \nabla_x \log p(x_t) \approx -\frac{(1-t)u_t(x_t \mid \epsilon) + x_t}{t} - \left(-\frac{(1-t)v_\theta(x_t, t) + x_t}{t}\right) = \frac{1-t}{t}\left(v_\theta(x_t, t) - u_t(x_t \mid \epsilon)\right)
$$
    可见 $x_t / t$ 项精确抵消！将其代入 Eq. (8) 的 Wasserstein 梯度流并选择权重 $\omega(t) = \frac{t}{1-t}\lambda_{\mathcal{R}}(t)$（Appendix A.1 先取 $\omega(t) = \frac{t}{1-t}$ 化为单位权重），立得梯度 $\mathbb{E}_{t, q(x_t \mid y)}[\lambda_{\mathcal{R}}(t)(v_\theta(x_t, t) - u_t(x_t \mid \epsilon))]$。
  - <font color="#ff0000">严格核对发现的两处原文细节瑕疵：</font>
    1. <font color="#ff0000">Eq. (10) 漏写括号的笔误：</font> 原文 Eq. (10) 字面写成 $\lambda_{\mathcal{R}}(t) v_\theta(x_t, t) - u_t(x_t \mid \epsilon)$，导致标量权重 $\lambda_{\mathcal{R}}(t)$ 仅乘在 $v_\theta$ 上而非整个差值上；对照 Eq. (8) 的 $\omega(t)(\nabla_x \log q - \nabla_x \log p)$、Appendix A.1 Eq. (26) 以及 Algorithm 1 的 $\nabla_{\mu_x} R \leftarrow v_\theta(x_t, t) - u_t(x_t \mid \hat{\epsilon})$ 与 $\mu_x \leftarrow \mu_x - \lambda_R \nabla_{\mu_x} R$，可确认数学本意应为 $\lambda_{\mathcal{R}}(t)\big(v_\theta(x_t, t) - u_t(x_t \mid \epsilon)\big)$，Eq. (10) 属于排版漏括号。
    2. <font color="#ff0000">目标函数与梯度的权重幂次差异：</font> 把分数差 $\frac{1-t}{t}(v_\theta - u_t)$ 代入 Eq. (7) 的**平方范数**会产生因子 $\frac{(1-t)^2}{t^2}$，因此由 Eq. (7) 严格得到单位权重的 Eq. (25) 需要 $\omega(t) = \frac{t^2}{(1-t)^2}$；而代入 Eq. (8) 的**线性分数差**仅产生一次因子 $\frac{1-t}{t}$，需要 $\omega(t) = \frac{t}{1-t}$。Appendix A.1 统一写“取 $\omega(t) = \frac{t}{1-t}$ 得到条件流匹配目标”，严格而言仅对线性梯度形式精确成立，对平方目标隐含额外吸收了一次因子 $\frac{t}{1-t}$ 或将其统一归入后续设计的 $\lambda_{\mathcal{R}}(t)$ 中。
  - <font color="#ff0000">推理用途与边界：</font> 推理时并不直接最小化 Eq. (9) 整体，而是按梯度方向（Eq. (10) 修正括号后，即 Algorithm 1）做随机梯度步，并把 $\mathcal{D}(x,y)$ 解耦为独立硬约束步。该目标对退化算子 $\mathcal{A}$ 完全无依赖（degradation-agnostic），因为 $\mathcal{R}(x)$ 中不出现 $y$ 或 $\mathcal{A}$。
- <font color="#ff0000">公式 12（Section 4 无编号行内公式：线性条件流与高斯变分重参数化）：</font>
  - <font color="#ff0000">定位与目的：</font> 规定变分分布 $q(x_0 \mid y)$ 沿最优传输（OT）线性流前向加噪至任意时刻 $t$ 时的解析分布与采样公式，为 Eq. (11) 提供起点。
  - <font color="#ff0000">原式与展开：</font>
$$
q(x_t \mid y) = \mathcal{N}((1 - t)\mu_x, t^2 I), \qquad \psi_t(x_0 \mid \epsilon) = (1 - t)x_0 + t\epsilon, \quad \epsilon \sim \mathcal{N}(0, I)
$$
    在单粒子近似 $\sigma_x^2 = 0$（即 $x_0 = \mu_x$）下，$x_t = (1-t)\mu_x + t\epsilon$ 的均值为 $(1-t)\mu_x$、协方差为 $t^2 I$，故两者完全等价。当 $t=0$ 时退化回 $\mu_x$，当 $t=1$ 时退化为纯标准高斯噪声 $\epsilon$。
  - <font color="#ff0000">边界条件：</font> $t \in (0, 1)$ 时 $t^2 I$ 正定且映射可逆；$t=0$ 处方差归零导致分数发散，$t=1$ 处 $(1-t)=0$ 导致反解 $x_0$ 奇异。
- <font color="#ff0000">公式 13（Section 4 Eq. (11)：以目标速度场表示变分分布分数）：</font>
  - <font color="#ff0000">定位与目的：</font> 建立可解析计算的变分噪声分数 $\nabla_x \log q(x_t \mid y)$ 与条件流参考速度 $u_t(x_t \mid \epsilon)$ 之间的精确代数恒等式。
  - <font color="#ff0000">原式与逐步推导（对照 Appendix A.1 Eqs. (17)–(22)）：</font>
$$
\nabla_x \log q(x_t \mid y) = -\frac{(1 - t)u_t(x_t \mid \epsilon) + x_t}{t}
$$
    1. <font color="#ff0000">第一步（高斯分布求对数梯度）：</font> 由 $q(x_t \mid y) = \mathcal{N}((1-t)\mu_x, t^2 I)$，对数密度为 $-\frac{1}{2t^2}\lVert x_t - (1-t)\mu_x \rVert^2 + \text{const}$，关于 $x_t$ 求梯度并代入 $x_t - (1-t)\mu_x = t\epsilon$，得：
$$
\nabla_{x_t} \log q(x_t \mid y) = -\frac{x_t - (1-t)\mu_x}{t^2} = -\frac{t\epsilon}{t^2} = -\frac{\epsilon}{t}
$$
    2. <font color="#ff0000">第二步（由线性流求参考速度场）：</font> 对 $\psi_t(x_0 \mid \epsilon) = (1-t)x_0 + t\epsilon$ 求时间导数得 $\frac{\mathrm{d}\psi_t}{\mathrm{d}t}(x_0 \mid \epsilon) = \epsilon - x_0$；反解流映射得 $x_0 = \psi_t^{-1}(x_t \mid \epsilon) = \frac{x_t - t\epsilon}{1-t}$（$t \neq 1$）。代入速度场定义 $u_t(x_t \mid \epsilon) = \frac{\mathrm{d}\psi_t}{\mathrm{d}t}(\psi_t^{-1}(x_t \mid \epsilon) \mid \epsilon)$：
$$
u_t(x_t \mid \epsilon) = \epsilon - \frac{x_t - t\epsilon}{1 - t} = \frac{(1 - t)\epsilon - x_t + t\epsilon}{1 - t} = \frac{\epsilon - x_t}{1 - t}
$$
    3. <font color="#ff0000">第三步（反解噪声项并代回分数式）：</font> 由上式解出 $\epsilon = (1 - t)u_t(x_t \mid \epsilon) + x_t$，代入 $-\frac{\epsilon}{t}$ 即得 Eq. (11)。
  - <font color="#ff0000">核查与边界：</font> 全程为**精确恒等式**，成立条件为 $t \in (0, 1)$ 且 $x_t = (1-t)\mu_x + t\epsilon$。正文记号写作 $\nabla_x$，Appendix A.1 记作 $\nabla_{x_t}$，二者指代同一对当前含噪状态的梯度。
- <font color="#ff0000">公式 14（Section 4 Eq. (12)）与公式 15（Section 4 Eq. (13)：流速度场与加噪先验分数的互换近似）：</font>
  - <font color="#ff0000">定位与目的：</font> 证明最优传输流匹配模型 $v_\theta(x_t, t)$ 与加噪数据先验分数 $\nabla_x \log p(x_t)$ 之间存在闭合线性变换，从而允许用冻结速度网络替代难以直接获得的分数函数。
  - <font color="#ff0000">原式：</font>
$$
v_\theta(x_t, t) \approx \frac{-t \nabla_x \log p(x_t) - x_t}{1 - t}
$$
$$
\nabla_x \log p(x_t) \approx -\frac{(1 - t)v_\theta(x_t, t) + x_t}{t}
$$
  - <font color="#ff0000">逐步推导（依据 Appendix A.3 Eqs. (35)–(43)）：</font>
    1. <font color="#ff0000">起点（Tweedie / 条件期望分数恒等式）：</font> 对任意高斯转移核 $p_t(x_t \mid x_0) = \mathcal{N}(\mu_t(x_0), \sigma_t^2 I)$（且均值 $\mu_t(x_0)$ 对 $x_0$ 线性），得分匹配最优解满足 $\nabla_{x_t}\log p_t(x_t) = \mathbb{E}_{p_t(x_0 \mid x_t)}[\nabla_{x_t}\log p_t(x_t \mid x_0)] = -\frac{x_t - \mu(\mathbb{E}[x_0 \mid x_t], t)}{\sigma(t)^2}$。在 OT 线性流 $x_t = (1-t)x_0 + t x_1$（$x_1 \sim \mathcal{N}(0, \mathrm{Id})$）下，$\mu_t(x_0) = (1-t)x_0$，$\sigma(t)^2 = t^2$，因此：
$$
\nabla_{x_t} \log p_t(x_t) = -\frac{x_t - (1 - t)\mathbb{E}[x_0 \mid x_t]}{t^2}
$$
    2. <font color="#ff0000">引入流匹配最优速度场：</font> 条件流匹配均方误差损失的贝叶斯最优解为条件期望 $v^*(x_t, t) = \mathbb{E}[x_1 - x_0 \mid x_t]$。由 $x_t = (1-t)x_0 + t x_1$ 消去 $x_1 = \frac{x_t - (1-t)x_0}{t}$，算得：
$$
x_1 - x_0 = \frac{x_t - (1 - t)x_0 - t x_0}{t} = \frac{x_t - x_0}{t} \implies x_0 = x_t - t(x_1 - x_0)
$$
       两边取关于 $x_t$ 的条件期望即得 $\mathbb{E}[x_0 \mid x_t] = x_t - t\mathbb{E}[x_1 - x_0 \mid x_t] = x_t - t v^*(x_t, t)$。
    3. <font color="#ff0000">代回得分式并化简：</font>
$$
\nabla_{x_t} \log p_t(x_t) = -\frac{x_t - (1 - t)\big(x_t - t v^*(x_t, t)\big)}{t^2} = -\frac{t x_t + t(1 - t)v^*(x_t, t)}{t^2} = -\frac{(1 - t)v^*(x_t, t) + x_t}{t}
$$
    4. <font color="#ff0000">网络近似与反解：</font> 用预训练模型 $v_\theta(x_t, t)$ 近似最优速度 $v^*(x_t, t)$ 即得 Eq. (13)；把 Eq. (13) 两边同乘 $-t$、减 $x_t$ 再除以 $1-t$ 即得等价形式 Eq. (12)。
  - <font color="#ff0000">近似来源与核查：</font> 对理论最优 $v^*(x_t, t)$ 上式为精确等式，近似号 $\approx$ 仅来自有限容量网络 $v_\theta$ 的逼近误差（以及推理时开启 CFG scale = 2 后 $v_\theta$ 偏离严格无条件边际速度场的事实——原文未讨论 CFG 对该精确对应关系的扰动）。此外，正文 Section 4 两处引用附录证明时均显示 `subsection A.3`，其中 Eq. (12)–(13) 的确对应 Appendix A.3，但后文 Proposition 2 的推导实际位于 Appendix A.2（因 TeX 源码中 A.2 与 A.3 误用了相同的 `\label`）。
- <font color="#ff0000">公式 16（Section 4 无编号行内公式：解耦硬数据一致性与伴随初始化）：</font>
  - <font color="#ff0000">定位与目的：</font> 解决既有变分方法（RED-Diff、RSD）采用软惩罚容易偏离观测的缺陷，借鉴 ReSample `[47]` 的硬数据一致性思路，同时利用变分框架自由初始化的优势从观测域直接起步。
  - <font color="#ff0000">原式与机制解析：</font>
$$
\min \mathbb{E}_{q(x_0 \mid y)}[-\log p(y \mid x_0)], \qquad \mu_x = E(A^\top y)
$$
    在单粒子近似 $\sigma_x^2 = 0$ 与高斯似然下，数据项最小化化简为 Algorithm 1 中的 $\mu_x \leftarrow \arg\min_{\mu_x} \lVert y - \mathcal{A}(\mu_x) \rVert^2$（潜空间中隐含先经解码器 $D(\mu_x)$ 再施加像素退化算子 $\mathcal{A}$）。伴随初始化先用像素空间线性前向算子的伴随 $A^\top$ 将观测 $y$ 映射回图像维空间 $\mathbb{R}^n$，再经冻结编码器 $E$ 压入潜空间得到初值 $\mu_x$。
  - <font color="#ff0000">实现细节与符号核对：</font> （1）正如 Appendix A.4 披露，实际实现中并非求解精确无噪等式 $\mathcal{A}(D(\mu_x)) = y$，而是采用求和平方误差的 SGD，并在损失降至早停阈值 $1 \times 10^{-4} \cdot \text{len}(y)$ 时提前终止，以防把观测噪声 $\nu$ 过拟合进潜变量；（2）Section 4 正文写作伴随 $A^\top$（$\mu_x = E(A^\top y)$），而 [Fig1 精读](#fig1) 图中标注为伪逆形式 $\mu_0 = A^\dagger y$，两者对掩码补全算子一致，但对一般下采样或模糊算子存在尺度与频谱差异，正文强调“其他初始化策略也同样可行”。
- <font color="#ff0000">公式 17（Section 4 Eq. (14)：离线精度校准的时变正则权重）：</font>
  - <font color="#ff0000">定位与目的：</font> 不同噪声水平 $t$ 下流模型速度预测难度显著不均（参见 Karras et al. `[21]` 及 [FigA1 精读](#figa1)），需要按模型在各时刻的实际可靠度自动调节正则化步长，并在精度崩塌的低噪声区切断正则项。
  - <font color="#ff0000">原式与截断规则：</font>
$$
\lambda_{\mathcal{R}}(t) = \frac{1}{N} \left( \sum_{i=1}^N \left\lVert v_\theta(x_t^{(i)}, t) - u_t(x_t^{(i)} \mid \epsilon) \right\rVert^2 \right)^{-1}, \qquad \lambda_{\mathcal{R}}(t) = 0 \quad \text{for } t \lt 0.2
$$
  - <font color="#ff0000">直觉与离线构造流程：</font> 正则项 $\mathcal{R}(x)$ 在形式上与预训练流模型的条件流匹配训练损失 $\mathcal{L}_{CFM}$ 一致，因此可离线抽取 $N$ 张校准图像（Appendix A.6 使用 $N=100$），在 $t \in [0, 1]$ 上取 100 个线性等距时间步，计算流模型预测速度 $v_\theta(x_t^{(i)}, t)$ 与真实条件速度 $u_t(x_t^{(i)} \mid \epsilon)$ 的均方误差并求逆。误差越大的时间步获得越小的正则权重，反之亦然；在 $t \lt 0.2$ 区间由于 SD3 难以从微弱残余噪声中分离高频细节且小预测误差会被放大，误差急剧攀升至超过 $t=1$ 处初值（见 [FigA1 精读](#figa1)），故直接置 $\lambda_{\mathcal{R}}(t) = 0$。
  - <font color="#ff0000">公式与文字表述的严谨核对：</font> 本式为经验设计式（empirical）。核对文字“average the error over all images to obtain the expected model error... take the reciprocal of the model error $\lambda_{\mathcal{R}}(t) = \mathcal{L}_{CFM,t}^{-1}$”与 Eq. (14) 数学写法可见一处因子位置差异：若先对 $N$ 张图求平均再取倒数，结果应为 $\left(\frac{1}{N}\sum_{i=1}^N \lVert v_\theta(x_t^{(i)}, t) - u_t(x_t^{(i)} \mid \epsilon) \rVert^2\right)^{-1} = N \left(\sum_{i=1}^N \lVert \cdot \rVert^2\right)^{-1}$，而 Eq. (14) 将 $\frac{1}{N}$ 写在了逆括号之外（相差常数倍 $N^2$）。由于正则项优化采用 SGD（学习率为 1，见 Appendix A.4），标量常数缩放会直接影响有效步长，实现时以 Appendix A.6 定义的 $\mathcal{L}_{CFM,t}^{-1}$ 口径为准更符合其文字本意。
  - <font color="#ff0000">作用与证据边界：</font> 消融实验（[Table3 精读](#table3)、[Fig6 精读](#fig6)）表明将其退化为简单线性权重 $\lambda_{\mathcal{R}}(t) = t$ 会使 FFHQ LPIPS 从 0.259 恶化至 0.363、图像显著变糊；Appendix A.6 与 [TableA1 精读](#tablea1) 进一步对比了平移变体 $\lambda_{\text{shift}}$。需注意该权重依赖离线校准集分布与具体预训练模型误差曲线，更换基座模型或强领域迁移时需重新离线校准。
- <font color="#ff0000">公式 18（Section 4 Proposition 2 Eq. (15)）与公式 19（Eq. (16)：确定性轨迹调整的变分分布与参考速度场）：</font>
  - <font color="#ff0000">定位与目的：</font> 解决分数蒸馏类方法最致命的痛点——直接用纯随机噪声构造 $x_t = (1-t)\mu_x + t\epsilon$ 在缺少强文本条件约束时容易落入预训练先验 $p(x_t)$ 的低密度区，产生失真梯度与模式坍缩。Proposition 2 通过把上一步模型预测的确定性噪声端 $\hat{x}_1$ 融入加噪过程，将 $x_t$ 牵引回高密度先验流形。
  - <font color="#ff0000">原式：</font>
$$
q(x_t \mid y) = \mathcal{N}\left((1 - t)\mu_x + t\alpha \hat{x}_1,\; t^2(1 - \alpha^2) I\right)
$$
    其中单步速度预测器为：
$$
\hat{x}_1 = x_{t + \delta t} + (1 - t - \delta t)v_\theta(x_{t + \delta t}, t + \delta t), \qquad \alpha \in [0, 1]
$$
    由此诱导的参考速度场为：
$$
u_t(x_t \mid \epsilon) = \frac{\alpha \hat{x}_1 + \sqrt{1 - \alpha^2}\epsilon - x_t}{1 - t}
$$
  - <font color="#ff0000">直觉与几何意义：</font> 在线性流中，已知时刻 $t + \delta t$ 的状态 $x_{t+\delta t}$ 与速度预测 $v_\theta(x_{t+\delta t}, t + \delta t)$，沿该速度方向直线外推至噪声端点 $t=1$（剩余时间间隔为 $1 - (t + \delta t) = 1 - t - \delta t$），即得流模型认为“应当生成当前状态的噪声端估计” $\hat{x}_1$。随后并非完全用 $\hat{x}_1$ 替代随机噪声（否则轨迹可能坍缩至伴随初值的单一路径而丧失多样性），而是以系数 $\alpha \in [0,1]$ 按方差保范组合 $\alpha \hat{x}_1 + \sqrt{1-\alpha^2}\epsilon$ 构造新加噪方向：当 $\alpha = 0$ 时退回标准随机加噪，当 $\alpha = 1$ 时退化为纯确定性重加噪。
  - <font color="#ff0000">逐步推导（对照 Appendix A.2 Eqs. (27)–(34)）：</font>
    1. <font color="#ff0000">修正条件流与变分分布：</font> 将标准线性流中的纯噪声 $\epsilon$ 替换为混合噪声 $\hat{\epsilon} = \alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon$（$\epsilon \sim \mathcal{N}(0, I)$，且视上一步算出的 $\hat{x}_1$ 为条件常数），得条件流 $\psi_t(x_0 \mid \epsilon) = (1-t)x_0 + t(\alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon)$。在 $x_0 = \mu_x$ 下，均值为 $(1-t)\mu_x + t\alpha\hat{x}_1$，协方差为 $(t\sqrt{1-\alpha^2})^2 I = t^2(1-\alpha^2)I$，即得 Eq. (15)。
    2. <font color="#ff0000">流导数与逆映射：</font> 对 $t$ 求导（将 $\hat{x}_1$ 与 $\alpha$ 视作当前时间步局部常数）得 $\frac{\mathrm{d}}{\mathrm{d}t}\psi_t(x_0 \mid \epsilon) = \alpha\hat{x}_1 - x_0 + \sqrt{1-\alpha^2}\epsilon$；由 $x_t = \psi_t(x_0 \mid \epsilon)$ 反解 $x_0$（要求 $t \neq 1$）：
$$
x_0 = \psi_t^{-1}(x_t \mid \epsilon) = \frac{x_t - t\alpha\hat{x}_1 - t\sqrt{1-\alpha^2}\epsilon}{1 - t}
$$
    3. <font color="#ff0000">代入速度定义：</font> 将 $x_0$ 代入时间导数式并通分：
$$
u_t(x_t \mid \epsilon) = \alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon - \frac{x_t - t\alpha\hat{x}_1 - t\sqrt{1-\alpha^2}\epsilon}{1 - t} = \frac{(1-t)(\alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon) - x_t + t(\alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon)}{1 - t} = \frac{\alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon - x_t}{1 - t}
$$
       精确得到 Eq. (16)。
  - <font color="#ff0000">理论假设核查与深层发现：</font> （1）推导过程隐含把 $\alpha$ 和 $\hat{x}_1$ 视为与时间求导无关的局部固定量，而 Algorithm 1 实际取时变调度 $\alpha = 1 - t$，故 Eq. (16) 是在每一步冻结当前 $(\alpha, \hat{x}_1)$ 后的局部条件线流速度；（2）核查 Appendix A.2 Eq. (30) 可见，调整后高斯分布的真实分数为 $\nabla_{x_t}\log q(x_t \mid y) = -\frac{\epsilon}{t\sqrt{1-\alpha^2}}$；当 $\alpha \gt 0$ 时，该分数与 $-\frac{(1-t)u_t(x_t \mid \epsilon) + x_t}{t} = -\frac{\alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon}{t}$ 并**不**代数相等！换言之，Proposition 2 并非继续从分数差严格推导出速度差，而是先在 Proposition 1 确立速度匹配形式后，在 Proposition 2 中直接将修改条件流导出的参考速度 $u_t(x_t \mid \epsilon)$ 替换进 $v_\theta - u_t$ 中，原文 Appendix A.2 推导到 Eq. (34) 即止，未展开 $\alpha \gt 0$ 时与原 KL 分数差的偏差分析；（3）正文 Section 4 末尾写“conditioning $x_t$ on the estimated 'end-point' $\mu$”，此处 $\mu$ 实指模型预测的端点引导（即后文紧接定义的 $\hat{x}_1$），属于行文符号略写。
  - <font color="#ff0000">实证支撑：</font> 消融实验（[Table3 精读](#table3)、[Fig6 精读](#fig6)）表明去除确定性轨迹调整（DTA）会造成三大组件中**最大幅度**的感知退化（FFHQ LPIPS 从 0.259 飙升至 0.432，DIV2K 从 0.427 飙升至 0.622），直接证明该机制对高频纹理恢复的决定性作用。
- <font color="#ff0000">公式 20（Section 4.1 调度公式与 Algorithm 1 迭代更新方程组）：</font>
  - <font color="#ff0000">定位与目的：</font> 将前述四个模块组装为离散时间线性递减的实用求解器，明确参数调度 $\alpha = 1 - t$ 与每步更新的代数形式（逐行细节见 [Algorithm1 精读](#algorithm1)）。
  - <font color="#ff0000">核心更新关系与边界核查：</font> 在每个时间步 $t$（从 $1$ 按 $-\Delta t$ 递减并在 $t = 0.2$ 停止），设定 $\alpha = 1 - t$，核心更新为：
$$
x_t \leftarrow (1 - t)\mu_x + t\hat{\epsilon}, \qquad u_t(x_t \mid \hat{\epsilon}) \leftarrow \frac{\hat{\epsilon} - x_t}{1 - t}
$$
$$
\nabla_{\mu_x} R \leftarrow v_\theta(x_t, t) - u_t(x_t \mid \hat{\epsilon}), \qquad \mu_x \leftarrow \mu_x - \lambda_R \nabla_{\mu_x} R, \qquad \mu_x \leftarrow \arg\min_{\mu_x} \lVert y - \mathcal{A}(\mu_x) \rVert^2
$$
$$
\hat{x}_1 \leftarrow x_t + (1 - t)v_\theta(x_t, t), \qquad \hat{\epsilon} \leftarrow \alpha\hat{x}_1 + \sqrt{1 - \alpha^2}\epsilon
$$
    1. <font color="#ff0000">首步分母奇异性的代数消解：</font> 若按字面把 $x_t = (1-t)\mu_x + t\hat{\epsilon}$ 直接代入 $u_t(x_t \mid \hat{\epsilon}) = \frac{\hat{\epsilon} - x_t}{1 - t}$，在 $t = 1$ 处会出现 $0/0$ 不定型；但代数化简得 $\frac{\hat{\epsilon} - (1-t)\mu_x - t\hat{\epsilon}}{1-t} = \frac{(1-t)(\hat{\epsilon} - \mu_x)}{1-t} = \hat{\epsilon} - \mu_x$，分子分母的 $(1-t)$ 精确约去，在 $t \to 1$ 时连续无奇点（且 $t=1$ 处 $\hat{x}_1 = x_1 + 0 = \hat{\epsilon}$、$\alpha = 0$，第二步自动混入纯随机噪声 $\epsilon$）。
    2. <font color="#ff0000">时变混合调度的演化含义：</font> 早期高噪声阶段（$t$ 接近 $1$）$\alpha$ 接近 $0$，以随机噪声 $\epsilon$ 为主，鼓励全局结构探索、防止锁死在低质量伴随初值上；中后期（$t$ 逐渐趋近 $0.2$）$\alpha$ 递增至 $0.8$，越来越依赖模型自洽的确定性噪声端 $\hat{x}_1$，稳定锁定高密度流形以雕刻锐利细节，同时仍保留 $\sqrt{1 - 0.8^2} = 0.6$ 倍随机分量维持后验多样性。
    3. <font color="#ff0000">正则更新与梯度方向核对：</font> 将 $u_t = \hat{\epsilon} - \mu_x$ 代入 $\mu_x \leftarrow \mu_x - \lambda_R(v_\theta(x_t, t) - (\hat{\epsilon} - \mu_x))$ 可改写为 $\mu_x \leftarrow (1 - \lambda_R)\mu_x + \lambda_R(\hat{\epsilon} - v_\theta(x_t, t))$。注意在 OT 线性流中 $v_\theta \approx x_1 - x_0$，故 $\hat{\epsilon} - v_\theta(x_t, t)$ 正对应流模型在当前噪声端估计下反推的“干净潜变量估计”；因此当 $\lambda_R \in (0, 1]$ 时，该步本质上是把当前 $\mu_x$ 向流模型预测的干净目标拉近的凸组合更新，极具数值直观性（而当离线误差 $\mathcal{L}_{CFM,t} \lt 1$ 使 $\lambda_R = \mathcal{L}_{CFM,t}^{-1} \gt 1$ 时则构成外推步，具体数值范围由 [FigA1 精读](#figa1) 曲线决定）。

## 5.Experiments
<font color="#ff0000">本节定位与评测总览：</font> Section 5 在潜空间与像素空间两套流匹配先验上系统验证 FLAIR 的重建质量、后验多样性、文本引导编辑能力与组件贡献。潜空间实验直接采用冻结预训练 SD3 主干（Appendix A.4 明确为 `Stable Diffusion 3.5-Medium`），全程无需任何微调；所有实验运行于单张 NVIDIA RTX 4090 GPU（24 GB 显存）。评测指标同时覆盖感知质量与结构失真：LPIPS（$\downarrow$，越低越好）、基于 InceptionV3 在 $256 \times 256$ 图像块上计算的 patchwise FID（pFID，表中简记为 FID $\downarrow$）、SSIM（$\uparrow$）与 PSNR（$\uparrow$）。作者特别引用 Blau & Michaeli 的感知-失真权衡（`[6]`）指出：PSNR 偏向后验均值（MMSE）因而偏好过平滑模糊解，并不适合单独衡量后验采样质量；为此作者额外执行 8 次采样平均集成实验（详见 Appendix A.11 与 [TableA7 精读](#tablea7)），证实 FLAIR 样本确实围绕后验均值分布。
<font color="#ff0000">Section 5.1 实验设置（Setup）：</font>
- <font color="#ff0000">数据集：</font> 潜空间基准选用两套高分辨率数据集——FFHQ（70k 张 $1024 \times 1024$ 人脸图像，取评估集前 1000 张，涵盖年龄、姿态、光照与族裔变化）与 DIV2K（800 张 2K 分辨率自然场景图像，覆盖丰富纹理与复杂结构；Appendix A.4 说明具体取其 800 张训练样本）。所有图像按短边双三次缩放至 768 像素后中心裁剪为统一输出分辨率 $768 \times 768$。
- <font color="#ff0000">对比基线与预算口径：</font> 潜空间对比四类近期后验采样求解器：ReSample（`[47]`）、FlowDPS（`[25]`）、FlowChef（`[38]`）与 RSD（`[61]`，主表中关闭排斥项以换取更高保真度）。正文声称所有方法在相同函数评估次数（50 NFE）下公平比较，但核对 Appendix A.5 可知 <font color="#ff0000">FlowChef 在图像补全任务上实际使用了 200 NFE</font>（其余任务为 50 NFE），阅读 [Table1 精读](#table1) 时须将此差异纳入考量。
- <font color="#ff0000">退化算子与噪声配置：</font> 评测四项线性逆问题：（1）$\times 8$ 与（2）$\times 12$ 双三次下采样单图超分辨率；（3）核大小为 61 的运动模糊去模糊（Appendix A.4 说明逐样本独立生成模糊核，强度 0.5）；（4）大块连续矩形盒式补全（遮挡约 1/3 观测区域）。所有合成观测均叠加标准差为 $\sigma_\nu = 0.5\%$ 的加性高斯噪声（注：Appendix Tables 1–4 标题记作 $\sigma_\nu = 0.01$，若图像归一化至 $[-1, 1]$ 区间则宽度 $2$ 的 $0.5\%$ 恰为 $0.01$，但原文未显式交代像素值归一化区间）。
- <font color="#ff0000">文本提示词条件：</font> FFHQ 统一使用固定提示词 `"A high quality photo of a face"`；DIV2K 则采用 `"A high quality photo of "` 拼接由 DAPE（`[55]`）直接从退化观测 $y$ 中提取的图像级描述（该条件对 DIV2K 性能的影响见 Appendix A.7 与 [TableA2 精读](#tablea2)）。
<font color="#ff0000">Section 5.2 主要实验结果（Experimental Results）：</font>
- <font color="#ff0000">潜空间四任务定量与定性对比：</font> 定量结果见 [Table1 精读](#table1)，视觉对比见 [Fig2 精读](#fig2)。FLAIR 在 FFHQ 与 DIV2K 全部 8 个任务-数据集组合上均大幅刷新 LPIPS 与 FID（例如 FFHQ $\times 12$ 超分 FID 降至 16.2，远低于次优 FlowDPS 的 44.0；DIV2K 运动去模糊 FID 降至 21.1，远低于 FlowChef 的 49.6），并在运动去模糊与补全任务上同时拿下 PSNR 与 SSIM 第一（仅 FFHQ 去模糊 SSIM 0.772 略低于 ReSample 的 0.788）。在超分任务上，FLAIR 的 PSNR 略低于 RSD、SSIM 略低于 ReSample，恰好印证前文关于感知-失真权衡的讨论：基线输出趋于过平滑后验均值，而 FLAIR 采样出更锐利的高频纹理。定性上看，FlowDPS 常在补全区产生不自然纹理或在超分/去模糊中残余模糊，FlowChef 则频繁丧失语义连贯性。
- <font color="#ff0000">后验多样性验证（Posterior Variance）与公式 21（实验章定义）：</font> 为直接反驳变分优化易发生模式坍缩的疑虑，作者在 $\times 12$ 超分任务上对同一固定观测 $y$ 独立采样 32 次，计算像素级后验方差 $\operatorname{Var}[x \mid y]$（以及 [Fig3 精读](#fig3) 中展示的后验标准差 $\operatorname{Std}[x \mid y]$ 与后验均值 $\mathbb{E}[x \mid y]$），对比 FLAIR、开启排斥项的 RSD 与 FlowDPS。结果显示 FLAIR 具有最高的样本多样性，且像素级方差高度集中在睫毛、虹膜纹理与皮肤毛孔等高频区域；低频全局轮廓受观测似然项牢牢锁定，符合超分逆问题的真实后验结构。
- <font color="#ff0000">零样本图像编辑（Editing）：</font> 仅需在补全任务中把文本提示词替换为目标语义描述，FLAIR 即可在不做任何算法修改的情况下完成局部文本编辑（见 [Fig4 精读](#fig4)），在保留未遮挡人像身份与光照一致性的前提下自然融入飞行员墨镜、巫师帽、面部纹身与小丑妆容。
- <font color="#ff0000">像素空间泛化实验（Pixel Space Experiments）：</font> 为验证框架不依赖 VAE 潜空间，作者在 CelebA-HQ $256 \times 256$ 上基于预训练 Rectified Flow 模型（`[32]`）实现像素空间 FLAIR，与 DDNM（`[52]`）、DPS（`[11]`）、Moment Matching（MM，`[42]`）及 $\Pi$GDM（`[49]`）对比（各基线均按流模型改写并调优超参，见 Appendix A.9）。定量结果见 [Table2 精读](#table2)（注：原文此处交叉引用误排为 `Table 5.2`，实际对应正文 Table 2），视觉对比见 [Fig5 精读](#fig5)。FLAIR 在像素空间的补全与 $\times 8$ 超分两项任务全部 4 个指标上均全面领先所有基线。
<font color="#ff0000">Section 5.3 消融实验（Ablation Studies）：</font> 作者在 FFHQ 与 DIV2K 各 100 张子集的 $\times 12$ 超分任务上，系统拆解三大核心组件：硬数据一致性（HDC）、确定性轨迹调整（DTA）与校准正则权重（CRW，消融时将其替换为未校准线性权重 $\lambda_{\mathcal{R}}(t) = t$，与上述 $\operatorname{Var}[x \mid y]$ 同属实验章公式 21 定义项）。定量与定性结果分别见 [Table3 精读](#table3) 与 [Fig6 精读](#fig6)：
1. <font color="#ff0000">去除 HDC：</font> 两个数据集的 LPIPS 与 PSNR 同步下滑（FFHQ PSNR 从 27.45 降至 27.17，LPIPS 从 0.259 升至 0.297），视觉上生成细节虽合理但偏离观测身份特征。
2. <font color="#ff0000">去除 DTA（影响最大）：</font> LPIPS 暴涨（FFHQ 从 0.259 恶化至 0.432，DIV2K 从 0.427 恶化至 0.622），图像显著过平滑、高频纹理尽失，直接印证随机重加噪落入先验低密度区会破坏梯度质量。
3. <font color="#ff0000">去除 CRW：</font> 将校准权重替换为 $\lambda_{\mathcal{R}}(t) = t$ 后， LPIPS 明显变差（FFHQ 升至 0.363，DIV2K 升至 0.583），图像明显发糊，而 PSNR 反而升高（FFHQ 达 28.58，DIV2K 达 21.98），再次凸显忽略流模型近零时刻误差飙升会引发过平滑均值回归。

## 6.Supplementary Material
本节按原文附录顺序完整覆盖 Supplementary Material 的全部 14 个小节（Appendix A.1–A.14），逐一说明其证明链、工程设定、扩展实验、计算代价、统计显著性与失败模式边界。
- <font color="#ff0000">Appendix A.1（流匹配变分表述的逐行推导，Eqs. (17)–(26)）：</font> 本节补全 Section 4 Proposition 1 的完整代数过程。起点为线性条件流 $\psi_t(x_0 \mid \epsilon) = (1-t)x_0 + t\epsilon$（Eq. (17)）与条件速度定义 $u_t(x_t \mid \epsilon) = \frac{\mathrm{d}\psi_t}{\mathrm{d}t}(\psi_t^{-1}(x_t \mid \epsilon) \mid \epsilon)$（Eq. (18)）；由高斯加噪分布 $q(x_t \mid y) = \mathcal{N}((1-t)\mu_x, t^2 I)$（Eq. (19)）直接求对数梯度得 $\nabla_{x_t}\log q(x_t \mid y) = -\frac{\epsilon}{t}$（Eq. (20)）；再由 $\frac{\mathrm{d}\psi_t}{\mathrm{d}t} = -x_0 + \epsilon$ 与逆映射算出 $u_t(x_t \mid \epsilon) = \frac{\epsilon - x_t}{1-t}$（Eq. (21)），消去 $\epsilon$ 得 Eq. (22)（即正文 Eq. (11)）；结合先验速度-分数关系 Eq. (23)–(24)（即正文 Eq. (12)–(13)）并令 $\omega(t) = \frac{t}{1-t}$，化简得到无显式权重版目标 Eq. (25) 与梯度 Eq. (26)。核查发现两处细节：（1）Eq. (25) 数据项分母误印为 $2\nu^2$（正文 Eq. (7) 与 Eq. (9) 为 $2\sigma_\nu^2$）；（2）如 Method 节推导所述，$\omega(t) = \frac{t}{1-t}$ 精确抵消的是线性梯度 Eq. (26) 中的 $\frac{1-t}{t}$，而平方目标 Eq. (25) 严格抵消需要 $\left(\frac{t}{1-t}\right)^2$。
- <font color="#ff0000">Appendix A.2（轨迹调整流匹配变分表述推导，Eqs. (27)–(34)）：</font> 本节补全 Section 4 Proposition 2 的详细步骤（注：正文因标签重名误引为 A.3）。先定义上一步单步外推噪声估计 $\hat{x}_1 = x_{t+dt} + (1 - t - dt)v_\theta(x_{t+dt}, t + dt)$（Eq. (27)）与调整后前向加噪过程 $x_t = (1-t)\mu_x + t(\alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon)$（Eq. (28)，花括号标注混合项为 $\hat{\epsilon}$），诱导高斯变分分布 Eq. (29) 及其精确分数：
$$
\nabla_{x_t} \log q(x_t \mid y) = -\frac{1}{t^2(1 - \alpha^2)} \cdot t\sqrt{1 - \alpha^2}\epsilon = -\frac{\epsilon}{t\sqrt{1 - \alpha^2}}
$$
  随后基于修正线性流 $\psi_t(x_0 \mid \epsilon) = (1-t)x_0 + t(\alpha\hat{x}_1 + \sqrt{1-\alpha^2}\epsilon)$（Eq. (31)），求导得 Eq. (32)、求逆得 Eq. (33)，代入 Eq. (18) 严格推出参考速度场 Eq. (34)（即正文 Eq. (16)）。边界说明：A.2 推导在得到 Eq. (34) 后直接结束，未验证当 $\alpha \gt 0$ 时 Eq. (30) 的分数与速度表达式是否仍满足精确分数差抵消（实际当 $\alpha \gt 0$ 时二者不再精确相等）。
- <font color="#ff0000">Appendix A.3（由流速度场推导分数的完整证明，Eqs. (35)–(43)）：</font> 本节补全正文 Eq. (12)–(13) 的理论基础。起点为通用加权去噪得分匹配目标（Eq. (35)）：
$$
\nabla_{x_t} \ln p_t(x_t) = \arg\min_\theta \mathbb{E}_{t \sim \mathcal{U}[0,1],\, x_0 \sim p_0,\, \epsilon \sim \mathcal{N}(0, I)} \left[ w(t) \cdot \left\lVert s_\theta(x_t, t) + \frac{1}{\sigma(t)^2}(x_t - \mu(x_0, t)) \right\rVert^2 \right]
$$
  其中核条件分数为 $-\frac{1}{\sigma(t)^2}(x_t - \mu(x_0, t)) = \nabla_{x_t}\log p_t(x_t \mid x_0)$（Eq. (36)），假定 $\mu_t(x_0)$ 对 $x_0$ 线性。利用最小二乘最优解为条件期望 $\nabla_{x_t}\log p_t(x_t) = \mathbb{E}_{p_t(x_0 \mid x_t)}[\nabla_{x_t}\log p_t(x_t \mid x_0)]$（Eq. (37)）及线性性得 Eq. (38)。特化至 OT 流匹配 $x_t = (1-t)x_0 + t x_1$（Eq. (39)），结合流匹配最优速度 $v^*(x_t, t) = \mathbb{E}[x_1 - x_0 \mid x_t]$（Eq. (40)）与反解关系 $\mathbb{E}[x_0 \mid x_t] = x_t - t\mathbb{E}[x_1 - x_0 \mid x_t]$（Eq. (41)），代入 Eq. (38) 经 Eq. (42) 严格推出 $\nabla_{x_t}\log p(x_t) \approx -\frac{(1-t)v_\theta(x_t, t) + x_t}{t}$（Eq. (43)）。推导严密无误；唯一前提是网络 $v_\theta \approx v^*$ 且无额外 CFG 偏置。
- <font color="#ff0000">Appendix A.4（工程实现细节）：</font> 公开关键复现参数：（1）基座流模型为 `Stable Diffusion 3.5-Medium`（Stability Community License），所有实验 CFG scale = 2，正则项使用学习率为 1 的 SGD；（2）数据似然项同样采用 SGD 最小化，为数值稳定对所有观测维度**求和**平方误差而非求均值，并相应按观测维度调整学习率；为防止过拟合观测噪声，当似然误差降至 $1 \times 10^{-4} \cdot \text{len}(y)$ 时早停；（3）各任务数据项学习率：$\times 12$ 超分为 12、$\times 8$ 超分为 6（双三次算子复用 DDNM `[52]` 实现）、运动去模糊为 $10^{-1}$（使用 `MotionBlur` 包 `[8]` 逐样本生成核尺寸 61、强度 0.5 的模糊核），而补全任务的数据项学习率未在文中明示（记为原文复现细节缺口）；（4）补全掩码为固定位置——FFHQ 遮挡人脸右侧大矩形，DIV2K 为 6 个预生成的固定随机矩形；（5）数据许可与预处理：FFHQ（CC BY 2.0）取评估集前 1000 张，DIV2K（仅限研究许可）取 800 张训练图，均先双三次缩放到短边 768 再中心裁剪。
- <font color="#ff0000">Appendix A.5（基线适配细节）：</font> 所有基线统一换用 SD3.5-Medium 与相同退化算子。具体配置为：（1）FlowDPS（复用官方代码 `[26]`）：50 NFE，CFG 2，步长补全为 15、其余为 10；（2）FlowChef（同源于 `[26]`）：<font color="#ff0000">补全用 200 NFE、其余用 50 NFE</font>，CFG 2，步长均为 1；（3）RSD：按 Proposition 1 取 $\omega(t) = t$ 迁移至流模型，去掉与 SD3 VAE 组合会掉点的像素空间增强，仅在后验方差实验开启排斥项、其余主表置 0；（4）ReSample：迁移至流模型时定义等效累积噪声系数：
$$
\bar{\alpha}_t = \frac{(1 - t)^2}{t^2 + (1 - t)^2}
$$
  并在每一步都执行硬数据一致性（跳过步会掉点），数据项学习率统一为 15；（5）PSLD：按 `[26]` 尝试适配（500 NFE，CFG 2，步长分别取 1、0.5、0.1），未能得到有效重建结果，故未收入主表。
- <font color="#ff0000">Appendix A.6（正则权重曲线与平移变体对比）：</font> 通过 [FigA1 精读](#figa1) 展示在 $N=100$ 张样本上统计的 $\mathcal{L}_{CFM}(t)$ 均值与标准差曲线：损失在 $t=1$ 时偏高（约 0.50），随 $t$ 降至约 $0.6$–$0.8$ 跌至谷底（约 0.18–0.20），随后持续回升并在 $t \approx 0.2$ 处超过 $t=1$ 处初值、在 $t=0$ 处升至约 1.00。作者给出两条物理解释：（1）$t \to 0$ 时难以从微弱残余噪声中剥离高频细节；（2）近零时刻系统处于高度敏感区，微小速度预测误差会被放大为显著目标偏移。为满足 $\lambda_{\mathcal{R}}(t=0) = 0$，除默认截断倒数 $\lambda_{\mathcal{R}}(t) = \mathcal{L}_{CFM,t}^{-1}$（$t \ge 0.2$，否则置 0）外，还对比了平滑平移变体：
$$
\lambda_{\mathcal{R}}(t) = \mathcal{L}_{CFM,t}^{-1} - \mathcal{L}_{CFM,t=0}^{-1}
$$
  （记为 $\lambda_{\text{shift}}$）。定量对比见 [TableA1 精读](#tablea1)：默认截断方案在超分与去模糊任务上感知指标（LPIPS、FID）显著更优，而 $\lambda_{\text{shift}}$ 在 PSNR/SSIM 及补全任务的感知指标上略占优势，说明权重衰减速率控制着感知锐度与失真保真的权衡。
- <font color="#ff0000">Appendix A.7（文本提示词对重建的影响）：</font> 对比完整版 FLAIR 与仅使用通用提示词 `"A high quality photo."` 的无特定描述版本（`wo captions`），详见 [TableA2 精读](#tablea2)。结论清晰分化：在分布高度集中的 FFHQ 人脸数据上，去掉 `"of a face"` 仅造成极小波动（LPIPS 0.271 $\to$ 0.278，FID 16.2 $\to$ 17.0）；但在场景极度多样的 DIV2K 上，去掉 DAPE 自动描述会导致感知质量明显下滑（LPIPS 0.421 $\to$ 0.488，FID 32.1 $\to$ 51.5），不过 PSNR（21.39 $\to$ 21.82）与 SSIM（0.525 $\to$ 0.546）反而略有上升。这表明语义提示词本质上是在开放自然场景下帮助预训练先验缩小候选流形、提高目标后验密度；同时也说明 DIV2K 主表优势部分依赖于退化图上的 DAPE 语义先验（所有潜空间基线共享同一提示词，保证对比公平，但若退化过重导致 DAPE 误识别则会引入额外误差源）。
- <font color="#ff0000">Appendix A.8（带样本标准差的完整主实验结果）：</font> 附录 Table 3（SR $\times 8$、$\times 12$）与 Table 4（Motion Deblurring、Inpainting）完整复现了正文 [Table1 精读](#table1) 的全部均值，并为除 FID 外的 LPIPS、SSIM、PSNR 补充了跨图像样本的标准差（FFHQ 1000 张、DIV2K 800 张）。数据显示：DIV2K 的跨样本标准差普遍约为 FFHQ 的两倍（例如 FLAIR $\times 8$ 超分 LPIPS 在 FFHQ 为 $0.213 \pm 0.056$，在 DIV2K 为 $0.353 \pm 0.112$），反映自然场景复杂度远高于对齐人脸；且 FLAIR 在感知指标标准差上也通常小于 FlowDPS 等基线（如 FFHQ $\times 8$ LPIPS std 0.056 对 FlowDPS 0.107），说明稳定性更佳。另需指出附录 Table 3 存在一处排版错误：DIV2K $\times 12$ 超分中 RSD 最差的 LPIPS 值 `0.684 ± 0.137` 被误加粗。
- <font color="#ff0000">Appendix A.9（像素空间 FLAIR 设定与超参）：</font> 补充像素空间 CelebA-HQ $256 \times 256$ 实验（1000 张测试图，采用 `[32]` 的 Rectified Flow 模型，仍启用 DTA 与 $t \lt 0.2$ 截断的 $\mathcal{L}_{CFM,t}^{-1}$ 权重）的完整调优超参：补全 / $\times 8$ 超分两项任务的似然权重分别调为 DDNM（4 | 1）、DPS（64 | 512）、MM（4 | 8）、$\Pi$GDM（64 | 8）、像素空间 FLAIR（0.5 | 32，且正则权重系数 0.4）。需注意原稿中附录 Table 5 与附录 Figure 2 直接重复引入了正文 [Table2 精读](#table2) 与 [Fig5 精读](#fig5) 的同一组数据与配图，并无新增数值。
- <font color="#ff0000">Appendix A.10（运行时间与显存分析）：</font> 直面硬数据一致性可能拖慢推理的工程瓶颈，在 FFHQ $\times 12$ 超分 100 张子集上对比耗时、峰值显存、LPIPS 与 PSNR，详见 [TableA6 精读](#tablea6)。原始大 VAE 版 FLAIR 单图需 172.34 s、显存 12.39 GB（主要耗时花在硬数据一致性内循环反复穿透大 VAE 解码器反向传播）；替换为 SD3 `tinyVAE` 后，耗时骤降至 40.77 s（提速 4.2 倍）、显存减半至 5.96 GB，且 LPIPS（0.256）与 PSNR（27.59）均略优于大 VAE 版（0.259 / 27.42）；再将数据项内循环步数上限限制为 $\le 5$ 步后，耗时进一步压至 22.46 s（快于 FlowDPS 的 34.15 s 与 ReSample 的 88.02 s，接近 RSD 的 21.19 s），LPIPS 仅微增至 0.264，证明工程加速方案极具实用价值。
- <font color="#ff0000">Appendix A.11（8 次采样集成实验）：</font> 为直接回应“单次采样 PSNR 略低是否意味着偏离后验均值”的质疑，对 FlowDPS、FlowChef 与 FLAIR 各自独立运行 8 次后验采样并对结果像素平均，见 [TableA7 精读](#tablea7)。结果显示：所有方法集成后 PSNR 均上升，其中 FLAIR 涨幅最大（DIV2K $\times 8$ 从 22.83 升至 23.79 dB，+0.96 dB；$\times 12$ 从 21.05 升至 22.27 dB，+1.22 dB；FFHQ $\times 8$ 从 29.36 升至 30.94 dB，+1.58 dB；$\times 12$ 从 27.42 升至 29.00 dB，+1.58 dB），全面反超所有基线集成版；与此同时，FLAIR 集成后 LPIPS 数值上升（感知清晰度因像素平均模糊而下降，例如 FFHQ $\times 8$ 从 0.2028 升至 0.2457）。需纠正原文正文与 A.11 的一处用词失准：作者写道“reduces LPIPS”，字面意易误解为数值减小，结合 [TableA7 精读](#tablea7) 实指“降低感知质量（LPIPS 数值升高）”。
- <font color="#ff0000">Appendix A.12 与 A.12.1（统计显著性与配对 t 检验）：</font> 强调算法无需训练，不同次采样的方差是后验采样刻意追求的随机性而非数值不稳定；全量评测采用相同随机种子，pFID 在 FFHQ 上基于 9000 个、DIV2K 上基于 7200 个 $256 \times 256$ 图像块计算。作者进一步在 100 张 FFHQ 与 80 张 DIV2K 子集上对每张输入独立采样 3 次，汇总跨次均值与均值标准差（附录 Tables 8–15）：（1）FLAIR 在 8 项任务中的 7 项包揽全部 4 指标第一（仅 DIV2K $\times 12$ PSNR 为 $21.35 \pm 0.51$，与 FlowDPS 的 $21.37 \pm 0.02$ 持平）；（2）受样本量缩小导致的 FID 有限样本偏置影响，各方法在子集上的 FID 均整体高于全量表，但相对领先幅度保持不变；（3）RSD 跨 3 次运行的标准差低至 `0.0001`–`0.0003`（PSNR 标准差甚至为 `0.00`），成为其严重模式坍缩的铁证，而 FLAIR 保持适度的采样波动（如 PSNR std 约 0.41–0.96 dB）；（4）A.12.1 对 FLAIR 与 FlowDPS 的 LPIPS 执行配对 t 检验，全部 8 项设定均以 $p \lt 0.001$ 拒绝零假设，详见 [TableA16 精读](#tablea16)。
- <font color="#ff0000">Appendix A.13（扩展定性对比图）：</font> 附录 Figures 3–8 按 `Observation / RSD / ReSample / FlowDPS / FLAIR / Target` 六行五列网格展示 FFHQ 与 DIV2K 在补全、$\times 12$ 超分与运动去模糊三项任务上的大批量视觉样本。从原图可见：在 FFHQ 右半脸大遮挡补全（附录 Fig. 3）与 DIV2K 六矩形补全（附录 Fig. 6）中，ReSample 在遮挡区仅留下严重模糊色块，RSD 轮廓发虚且边界融合生硬，FlowDPS 偶尔出现明显的非自然伪影（如附录 Fig. 3 第 2 列儿童脸颊出现大片异常蓝色涂抹、第 3 列生成多余垂发）并在 DIV2K 未遮挡区域偏离观测，而 FLAIR 在补全区合成出高度自然的五官、建筑雕花与狮鬃纹理，同时未遮挡区域精确贴合观测。附录 Fig. 9 提供正文 [Fig3 精读](#fig3) 后验方差实验的完整全脸视图（FLAIR、FlowDPS、RSD 各 3 个独立样本加局部放大与标准差图），清晰展示 FLAIR 的标准差亮区精准贴合发丝、睫毛、耳饰与帽檐等高频结构，而 FlowDPS 标准差微弱且细节模糊、RSD 几乎完全坍缩且背景出现均匀网格状噪声。
- <font color="#ff0000">Appendix A.14（失败案例分析）：</font> 坦诚报告两类典型失效模式并通过 [FigA10 精读](#figa10) 直观呈现：（1）DIV2K 复杂高频纹理与复杂光传输区域超分偶尔出现系统性颗粒感或局灶模糊（作者推测源于预训练先验对这类图像赋予较低概率密度，且 FFHQ 未见此现象）；（2）强生成先验偶尔幻觉出全局语义不一致或错位结构（尤其人脸局部配饰或五官对称性失调，如只补出一侧墨镜镜片）。

## 7.Conclusion Verification
结合 Section 1–5 正文精读与 Appendix A.1–A.14 全量证据，对 Section 6 结论与局限进行闭环回查核验：
- <font color="#ff0000">证据充分支持的主张：</font> （1）FLAIR 确实以训练无关方式同时适用于潜空间（SD3.5-Medium）与像素空间（CelebA-HQ Rectified Flow）流匹配模型；（2）在全部 8 项潜空间基准与 2 项像素空间基准上，感知质量（LPIPS、FID）稳定且大幅领先所有对比基线，配对 t 检验 $p \lt 0.001$；（3）32 样本像素方差图（[Fig3 精读](#fig3)）、3 次重复采样标准差（Appendix A.12）与 8 次集成 PSNR 增幅（[TableA7 精读](#tablea7)）三重独立证据一致证实 FLAIR 有效避免了 RSD 类变分方法的模式坍缩，兼顾观测贴合与后验多样性。
- <font color="#ff0000">需附加限定条件的主张与原文遗漏：</font> （1）单次采样下超分任务的 PSNR/SSIM 未全面超越 RSD/ReSample，需在“后验采样感知-失真权衡”或“8 次集成 MMSE 估计”语境下解读“全面更高的重建质量”；（2）原结论未提及默认大 VAE 硬数据一致性的高耗时（172.34 s/图），实际部署需依赖 Appendix A.10 的 `tinyVAE` 与步数截断方案；（3）原结论未提及 DIV2K 性能对 DAPE 文本提示词的高度敏感性（Appendix A.7）以及理论推导中 Eq. (10) 漏括号、Eq. (14) 因子 $1/N$ 位置与 Proposition 2 在 $\alpha \gt 0$ 时偏离严格分数差恒等式的数学边界。

## 8.Algorithms
本节按五步法对正文唯一伪代码 **Algorithm 1** 进行完整逐行精读（原文附录无额外算法框）。
<a id="algorithm1"></a>
#### Algorithm1:
- <font color="#ff0000">定位、题名与目的：</font> 原题名为 *The FLAIR solver for inverse imaging problems*，位于 Section 4.1。该算法处于测试期**纯推理优化阶段**（不更新流模型参数 $\theta$ 与自编码器参数），负责把流匹配变分正则（Proposition 1）、解耦硬数据一致性（HDC）、离线精度校准权重（CRW）与确定性轨迹调整（DTA，Proposition 2）整合为单条线性递减时间的迭代后验采样主循环。
- <font color="#ff0000">输入、输出与内部状态：</font>
  - <font color="#ff0000">输入：</font> 初始潜变量/图像估计 $\mu_x = \mu_{\text{init}}$（默认伴随初始化 $E(A^\top y)$，潜空间维度 $\mathbb{R}^d$、像素空间维度 $\mathbb{R}^n$）；离线校准的时变正则权重 $\lambda_R$（即正文 Eq. (14) 的 $\lambda_{\mathcal{R}}(t)$，算法中省去花体与自变量 $t$）；确定性轨迹权衡系数 $\alpha$（Section 4.1 设为 $\alpha = 1 - t \in [0, 1]$）；退化观测 $y \in \mathbb{R}^m$；前向算子 $\mathcal{A}$（潜空间下隐含复合格定解码器 $D$）；冻结预训练流速度网络 $v_\theta$（含文本条件与 CFG scale = 2）。
  - <font color="#ff0000">输出：</font> 最终优化得到的估计 $\mu_x$（潜空间下随后送入解码器 $D(\mu_x)$ 输出最终重建图像）。
  - <font color="#ff0000">内部状态：</font> 混合噪声向量 $\hat{\epsilon}$、$t$ 时刻加噪状态 $x_t$、参考速度 $u_t(x_t \mid \hat{\epsilon})$、正则项梯度 $\nabla_{\mu_x} R$、新采样的独立高斯噪声 $\epsilon$ 及单步预测噪声端 $\hat{x}_1$（均与 $\mu_x$ 同维）。
- <font color="#ff0000">逐行步骤与逻辑解析：</font>
  1. <font color="#ff0000">第 1 行（初始噪声采样）：</font> $\hat{\epsilon} \sim \mathcal{N}(0, I)$。在进入时间循环前，先抽取一个标准正态随机向量作为第一步的噪声方向，保证不同随机种子可产生不同的后验样本。
  2. <font color="#ff0000">第 2 行（时间步主循环）：</font> `for t ← 1 to 0 by -Δt do`。沿流时间从纯噪声端 $t = 1$ 向干净数据端递减推进，步长为 $\Delta t$。结合 Section 4 与 Section 4.1 说明，因 $t \lt 0.2$ 时置 $\lambda_{\mathcal{R}}(t) = 0$，实际执行在 $t = 0.2$ 终止，总计默认 50 NFE。
  3. <font color="#ff0000">第 3 行（构造含噪潜变量）：</font> $x_t \leftarrow (1 - t)\mu_x + t\hat{\epsilon}$。将当前干净估计 $\mu_x$ 与上一步更新得到的混合噪声 $\hat{\epsilon}$ 做线性插值，对应 Proposition 2 的重参数化采样（首步因 $\hat{\epsilon} \sim \mathcal{N}(0, I)$ 退化为标准线流）。
  4. <font color="#ff0000">第 4 行（计算参考速度场）：</font> $u_t(x_t \mid \hat{\epsilon}) \leftarrow \frac{\hat{\epsilon} - x_t}{1 - t}$。对应 Eq. (16)（因 $\hat{\epsilon} = \alpha\hat{x}_1 + \sqrt{1 - \alpha^2}\epsilon$），算出使当前轨迹保持在线性流上的目标速度。注意首步 $t = 1$ 时按字面分母 $1 - t = 0$ 存在数值除零风险，但将第 3 行代入可解析约去 $(1 - t)$ 恒得 $u_t(x_t \mid \hat{\epsilon}) = \hat{\epsilon} - \mu_x$，代码实现中需直接用简化式或避开精确 $t = 1$ 端点。
  5. <font color="#ff0000">第 5 行（计算流匹配正则梯度）：</font> $\nabla_{\mu_x} R \leftarrow v_\theta(x_t, t) - u_t(x_t \mid \hat{\epsilon})$。执行本轮唯一一次预训练流模型前向推理 $v_\theta(x_t, t)$，与参考速度做差得到 Wasserstein 梯度流方向（对应 Proposition 1 Eq. (10) 修正括号后的核心差值，且无需对 $v_\theta$ 反向求导）。
  6. <font color="#ff0000">第 6 行（按校准权重更新正则项）：</font> $\mu_x \leftarrow \mu_x - \lambda_R \nabla_{\mu_x} R$。以离线校准权重 $\lambda_R$（学习率为 1 的 SGD，见 Appendix A.4）将当前估计 $\mu_x$ 拉向预训练先验支持的自然图像流形。
  7. <font color="#ff0000">第 7 行（解耦硬数据一致性投影）：</font> $\mu_x \leftarrow \arg\min_{\mu_x} \lVert y - \mathcal{A}(\mu_x) \rVert^2$。在第 6 行先验更新之后立即执行独立的数据保真子优化，把偏离观测的 $\mu_x$ 拉回测量流形。按 Appendix A.4，实际通过多步 SGD 最小化求和平方误差，并在损失低于早停阈值 $1 \times 10^{-4} \cdot \text{len}(y)$（或 Appendix A.10 加速版的最多 5 步）时终止。
  8. <font color="#ff0000">第 8 行（采样新随机探索分量）：</font> $\epsilon \sim \mathcal{N}(0, I)$。引入新的独立随机高斯噪声，防止轨迹在后续确定性重加噪中锁死在伴随初始化对应的单一路径上。
  9. <font color="#ff0000">第 9 行（单步预测确定性噪声端）：</font> $\hat{x}_1 \leftarrow x_t + (1 - t)v_\theta(x_t, t)$。直接复用第 5 行已算出的 $v_\theta(x_t, t)$ 与第 3 行的 $x_t$（**不触发额外 NFE**），沿预测速度场直线外推至 $t = 1$ 处得到确定性噪声端估计，对应 Proposition 2 中进入下一时间步 $t - \Delta t$ 时的 $\hat{x}_1$ 定义（此处时间差 $\delta t$ 对应步长 $\Delta t$）。
  10. <font color="#ff0000">第 10 行（混合更新噪声估计）：</font> $\hat{\epsilon} \leftarrow \alpha\hat{x}_1 + \sqrt{1 - \alpha^2}\epsilon$。按 $\alpha = 1 - t$ 对确定性预测 $\hat{x}_1$ 与随机噪声 $\epsilon$ 做方差保范线性组合，写入 $\hat{\epsilon}$ 供下一轮第 3 行重加噪使用。随着 $t$ 从 $1$ 降至 $0.2$，$\alpha$ 从 $0$ 增至 $0.8$，引导比重逐步增强。
- <font color="#ff0000">循环边界、公式对应与实现核查：</font>
  - 循环头写 `to 0` 与正文在 $t = 0.2$ 停止的陈述需统一理解：因 $t \lt 0.2$ 时 $\lambda_R = 0$，正则项完全不起作用，提前在 $t = 0.2$ 结束循环即可避免无效计算；但原文未明确 50 NFE 是均匀分布在 $[1, 0.2]$ 区间还是原 $[1, 0]$ 网格截断（若后者则实际 NFE 少于 50，属于原文未明示细节）。
  - 第 5 行与第 9 行共享同一次 $v_\theta(x_t, t)$ 前向输出，而第 9 行使用的是经过第 6–7 行更新**之前**的 $x_t$，这与 Proposition 2 中利用上一时间步 $t + \delta t$ 的状态 $x_{t+\delta t}$ 预测 $\hat{x}_1$ 完全一致。
  - 第 7 行写成 $\mathcal{A}(\mu_x)$ 省略了潜空间解码器 $D$，严格对应 Eq. (9) 中的 $f(\mu_x) = \mathcal{A}(D(\mu_x))$。
- <font color="#ff0000">输出用途、复杂度与适用边界：</font> 循环终止后，潜空间版本将 $\mu_x$ 输入冻结解码器 $D(\mu_x)$ 得重建图像，像素空间版本直接输出 $\mu_x$。时间与显存复杂度由两部分组成：每轮 1 次流模型前向传播（无需反传穿过 $v_\theta$，显存友好）+ 第 7 行硬数据一致性的多步 SGD（每步需穿透解码器 $D$ 与算子 $\mathcal{A}$ 求梯度，是主要耗时瓶颈；见 [TableA6 精读](#tablea6)，采用大 VAE 时单图需 172.34 s，换用 `tinyVAE` 并限 5 步可降至 22.46 s）。该算法要求前向算子 $\mathcal{A}$ 已知且可微（或可计算伴随梯度），且需预先针对目标流模型完成一次性的离线误差校准 $\lambda_R$。
## 9.Figures & Tables
本节按原文版面顺序完整覆盖正文全部 6 张图与 3 张表（共 9 项），随后接续覆盖附录中 7 项核心图表（FigA1、TableA1、TableA2、TableA6、TableA7、TableA16、FigA10；其余附录扩展表与定性网格图已在 Section 7 Supplementary Material 中逐节交代）。其中选定正文 **Fig1** 作为全篇最核心机制图以红色标出。
<a id="fig1"></a>
#### <font color="#ff0000">Fig1:</font>
- <font color="#ff0000">核心图选择理由与回看重点：</font> 在全篇所有正文中，Fig1 是唯一一张直接将“伴随初始化、流匹配变分正则更新、解耦硬数据一致性投影”三大设计串成闭环演化过程的机制示意图，能够一眼对应 [Algorithm1 精读](#algorithm1) 的核心交替循环；回看本图时应重点对比上排正则步（红箭头）逐步生成语义五官、下排数据一致性步（黄褐箭头）锁住未遮挡背景与边界，以及初始标注 $\mu_0 = A^\dagger y$ 与正文 Section 4 伴随写法 $\mu_x = E(A^\top y)$ 之间的记号差异。
- <font color="#ff0000">位置与目的：</font> 位于 Section 1（原题注：“Starting from the adjoint based initialization, we alternate between (i) regularizer updates via a flow-matching loss that aligns the velocity $u_t$ of the variational distribution with the learned velocity field $v_\theta$, and (ii) hard data consistency steps that project the current estimate onto the measurement manifold.”），用于直观呈现 FLAIR 的交替优化推理机制。
- <font color="#ff0000">读法与视觉元素：</font> 全图由四个圆角灰色模块与两条彩色交替路径组成：左下模块展示中央大块黑色方形遮挡的人脸初始估计 $\mu_0 = A^\dagger y$；上排大模块以红色标签标出 $-\lambda_R \nabla_{\mu_x} R \leftarrow v_\theta(x_t, t) - u_t(x_t \mid \hat{\epsilon})$，内含 4 幅从左到右逐渐清晰的中间状态图像；下排大模块以黄褐色标签标出 $\arg\min_{\mu_x} \lVert y - A(\mu_x) \rVert^2$，同样包含 4 幅投影后状态，最右一幅标为 `Result`；右上角独立模块标为 `Original` 作为真实原图对照。红色折线箭头自下排指向下一列上排（正则步），黄褐色竖直折线箭头自上排指向同列下排（硬数据一致性步）。
- <font color="#ff0000">逐项展开：</font> （1）<font color="#ff0000">初始化块：</font> 图中标注为 $\mu_0 = A^\dagger y$， 输入为面部中央完全缺失的遮挡观测，未遮挡区域的蓝绿挑染头发与耳部背景完整保留；（2）<font color="#ff0000">第 1 轮交替：</font> 经首次正则更新，黑色方块变为均匀灰块，再经数据一致性步保持外围背景不变；（3）<font color="#ff0000">第 2 轮交替：</font> 上排正则步迅速浮现出柔和模糊的鼻眼口轮廓，下排投影微调边缘过渡使遮挡边界与原人脸轮廓契合；（4）<font color="#ff0000">第 3–4 轮交替至 `Result`：</font> 正则步持续雕刻出锐利瞳孔、鼻梁高光、胡茬与皮肤毛孔，数据一致性步确保发际线与下颌外围像素忠实于观测；（5）<font color="#ff0000">`Result` 与 `Original` 对比：</font> 重建人物与 `Original` 在挑染发型、耳部与背景上高度一致，而被完全遮挡的五官身份特征（眼型、眉形、鼻唇比例）呈现合理但不同于原图的清晰人脸，直观体现“后验采样”而非“唯一点还原”。
- <font color="#ff0000">趋势与核查发现：</font> 图中存在两处需对照正文严格辨析的记号细节：（1）左下初值写为 $\mu_0 = A^\dagger y$（广义逆/伪逆记号且省去编码器 $E$），而 Section 4 正文写为伴随初始化 $\mu_x = E(A^\top y)$，对二值掩码算子两者等价，但对超分/去模糊存在差异；（2）上排公式写为 $-\lambda_R \nabla_{\mu_x} R \leftarrow v_\theta(x_t, t) - u_t(x_t \mid \hat{\epsilon})$，严格对照 Algorithm 1 第 5–6 行应为先算 $\nabla_{\mu_x} R \leftarrow v_\theta(x_t, t) - u_t(x_t \mid \hat{\epsilon})$，再执行 $\mu_x \leftarrow \mu_x - \lambda_R \nabla_{\mu_x} R$，图中属于紧凑示意写法。
- <font color="#ff0000">正文对应与边界：</font> 精准对应 Section 1 贡献总览、Section 4 交替框架与 [Algorithm1 精读](#algorithm1)；但该示意图省略了确定性轨迹调整（$\hat{x}_1$ 与 $\hat{\epsilon}$ 更新）、VAE 编解码过程及离线校准曲线 $\lambda_{\mathcal{R}}(t)$，且仅以单一补全样例示意，未展示超分或去模糊中的渐进演化。
<a id="table1"></a>
#### Table1:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.2（原表题：“Quantitative results with 50 NFE and $\sigma_\nu = 0.5\%$”），全面对比 FLAIR 与四类潜空间基线在两大高分辨率数据集、四类线性逆问题上的定量重建表现。
- <font color="#ff0000">读法与比较协议：</font> 表分上下两大分区——`FFHQ 768×768`（1000 张）与 `DIV2K 768×768`（800 张）；横向并列 4 组任务（`SR ×8`、`SR ×12`、`Motion Deblurring`、`Inpainting`），每组报告 4 项指标：LPIPS $\downarrow$、FID（即 $256 \times 256$ pFID）$\downarrow$、SSIM $\uparrow$、PSNR $\uparrow$。行方法依次为 ReSample、FlowDPS、RSD（无排斥项）、FlowChef 与灰色底纹高亮的 **Ours**（FLAIR）。表中**粗体**标示同列最优、<u>下划线</u>标示次优。所有方法均基于冻结 SD3.5-Medium；表题标注 `50 NFE`，但 Appendix A.5 披露 FlowChef 在 Inpainting 任务上实际使用了 **200 NFE**。
- <font color="#ff0000">逐组核心数据展开：</font>
  - <font color="#ff0000">FFHQ 768×768：</font>
    - `SR ×8`：FLAIR 取得 LPIPS **0.213**、FID **13.3**（次优 FlowChef 仅 0.341 / 30.5，FID 降幅超 56%）；SSIM <u>0.777</u>（次于 ReSample **0.815**），PSNR <u>29.54</u>（略次于 RSD **29.69**）。
    - `SR ×12`：FLAIR 取得 LPIPS **0.271**、FID **16.2**（远优于次优 FlowChef LPIPS <u>0.373</u> 与 FlowDPS FID <u>44.0</u>）；SSIM 0.740（次于 ReSample **0.786**、RSD <u>0.743</u>、FlowDPS 0.741），PSNR 27.71（次于 RSD **28.11** 与 FlowDPS <u>28.05</u>）。
    - `Motion Deblurring`：FLAIR 在 LPIPS **0.236**、FID **10.7**、PSNR **29.61** 三项夺冠（较次优 FlowChef FID 40.2 降低 73%），SSIM <u>0.772</u> 仅次于 ReSample **0.788**。
    - `Inpainting`：FLAIR 在全部四项指标均居第一——LPIPS **0.184**、FID **8.7**（次优 FlowDPS 为 42.5，降低近 80%）、SSIM **0.828**、PSNR **23.69**。
  - <font color="#ff0000">DIV2K 768×768：</font>
    - `SR ×8`：FLAIR 取得 LPIPS **0.353**、FID **26.5**（次优 FlowDPS LPIPS <u>0.476</u>，FlowChef FID <u>36.5</u>）；SSIM <u>0.607</u>（次于 ReSample **0.625**），PSNR <u>23.30</u>（略次于 RSD **23.45**）。
    - `SR ×12`：FLAIR 取得 LPIPS **0.421**、FID **32.1**（次优 FlowChef <u>0.525</u> / <u>43.8</u>）；SSIM 0.525（次于 ReSample **0.562**、FlowDPS <u>0.528</u>），PSNR 21.39（次于 RSD **21.96**、FlowDPS <u>21.79</u>）。
    - `Motion Deblurring`：FLAIR 全项第一——LPIPS **0.315**、FID **21.1**、SSIM **0.653**、PSNR **24.44**（比次优 RSD PSNR 高出 2.34 dB）。
    - `Inpainting`：FLAIR 全项第一——LPIPS **0.163**、FID **11.0**、SSIM **0.815**、PSNR **23.75**。
- <font color="#ff0000">趋势、异常与深层解读：</font> （1）FLAIR 在全部 8 个任务-数据集设定上的感知指标（LPIPS 与 FID）呈现压倒性优势，尤其在病态程度极高的 $\times 12$ 超分与大面积补全上 FID 降至基线的 1/3 甚至 1/5；（2）RSD 与 ReSample 在超分 PSNR/SSIM 上偏高却伴随着灾难性的 FID（如 DIV2K $\times 12$ RSD FID 高达 95.7、ReSample 达 88.1），典型印证了过平滑均值预测在失真指标上的虚假优势；（3）即便 FlowChef 在补全任务享有 4 倍于 FLAIR 的 200 NFE，其补全 FID 仍高达 69.8（FFHQ）与 58.3（DIV2K），反衬 FLAIR 的高效率。
- <font color="#ff0000">正文对应与边界：</font> 直接支撑 Section 5.2 主结论；跨样本标准差见 Appendix A.8（Tables 3–4），配对 t 检验见 [TableA16 精读](#tablea16)，超分集成后 PSNR 反超见 [TableA7 精读](#tablea7)。表 1 均在单一低噪水平 $\sigma_\nu = 0.5\%$ 与给定提示词（DIV2K 使用 DAPE）下测得，未涵盖高噪声或无提示词基线对照。
<a id="fig2"></a>
#### Fig2:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.2（原图注：*Qualitative comparison. FLAIR produces posterior samples of high perceptual quality while maintaining high data likelihood. Best viewed zoomed in.*），提供潜空间三项代表逆问题的直观视觉对照，验证定量指标背后的细节与语义差异。
- <font color="#ff0000">读法与子图布局：</font> 全图排布为 3 行（三类任务：`Box inpainting`、`×12 super-resolution`、`Motion deblurring`）$\times$ 5 列（从左至右依次为：`observation y`、`FlowDPS`、`FlowChef`、`FLAIR`、`ground truth`）。每幅图上方均配有 2.5 倍浅蓝色矩形局部放大框（spy zoom），精准对准最考验高频细节与边界融合的核心区域。未列入 ReSample 与 RSD（两者在 Appendix A.13 扩展图中展示）。
- <font color="#ff0000">逐行子图展开：</font>
  - <font color="#ff0000">第 1 行（Box inpainting，FFHQ 婴儿人脸）：</font> 观测图 $y$ 右半边人脸（右眼、鼻翼与脸颊）被大灰框遮挡；FlowDPS 在放大眼部区域出现严重糊化与局部伪影；FlowChef 直接把右眼与眼眶填成一团模糊肉色斑块、彻底丢失语义结构；FLAIR 生成了睫毛清晰、眼神方向与左眼协调且过渡无接缝的自然右眼，肤色光照与周围高度一致。
  - <font color="#ff0000">第 2 行（×12 super-resolution，DIV2K 草地箱龟）：</font> 观测图 $y$ 放大框呈现严重马赛克化，几乎看不清龟头花纹；FlowDPS 重建结果整体发虚、色彩溢出；FlowChef 虽然锐度较高，但把龟头扭曲生成了形态怪异的伪生物结构，丧失语义连贯性；FLAIR 清晰还原出龟头黄黑斑纹、眼眶轮廓与周围草叶纹理，与 ground truth 高度贴合。
  - <font color="#ff0000">第 3 行（Motion deblurring，DIV2K 帝王蝶）：</font> 观测图 $y$ 因 61 像素运动模糊核拖影严重；FlowDPS 残余明显重影与边缘模糊；FlowChef 放大框中蝶翅白斑与橙黑纹理严重错乱、发生语义漂移；FLAIR 彻底消除拖影，恢复出锐利的黑色翅脉、规则白斑与清晰叶脉边界。
- <font color="#ff0000">趋势、正文对应与边界：</font> 视觉证据与 Section 5.2 文字描述高度一致：FlowDPS 偏模糊且偶发伪纹理，FlowChef 易失语义连贯，FLAIR 兼顾锐度与观测贴合。该图仅展示每任务单张代表样例，更广样本覆盖需结合 Appendix A.13（Figures 3–8）与失败案例 [FigA10 精读](#figa10) 综合评估。
<a id="table2"></a>
#### Table2:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.2（原表题：“Quantitative results with 50 NFE and $\sigma_\nu = 0.5\%$ – In-painting and Super-resolution ($\times 8$)”；注：正文 5.2 节交叉引用误显示为 `Table 5.2`，且原稿 Appendix A.9 Table 5 完全重复了本表），验证 FLAIR 在脱离 VAE 的**像素空间**流模型上的泛化能力。
- <font color="#ff0000">读法与协议：</font> 在 CelebA-HQ $256 \times 256$（1000 张样本，基座为 `[32]` 的 Rectified Flow）上比较像素空间 4 类经典/前沿求解器（DDNM、DPS、Moment Matching 简记为 MM、$\Pi$GDM，均按 FlowDPS `[25]` 思路改写至流框架并调优超参，见 Appendix A.9）与 **FLAIR**。横向分为 `Inpainting` 与 `SR ×8` 两组，各列报告 LPIPS $\downarrow$、FID $\downarrow$、SSIM $\uparrow$、PSNR $\uparrow$ 的均值 $\pm$ 跨样本标准差（FID 仅报告单值）。粗体为最优、下划线为次优。
- <font color="#ff0000">逐任务数值展开：</font>
  - <font color="#ff0000">Inpainting：</font> FLAIR 四项全冠——LPIPS **0.097 ± 0.035**（次优 DDNM <u>0.158 ± 0.042</u>）、FID **14.2**（几乎为次优 DDNM <u>26.9</u> 的一半）、SSIM **0.831 ± 0.031**（次优 DDNM <u>0.732</u>）、PSNR **21.87 ± 2.66**（次优 MM <u>20.59 ± 3.37</u>）。
  - <font color="#ff0000">SR ×8：</font> FLAIR 同样四项全冠——LPIPS **0.143 ± 0.039**（次优 $\Pi$GDM <u>0.157 ± 0.052</u>）、FID **22.9**（次优 $\Pi$GDM <u>26.5</u>）、SSIM **0.712 ± 0.076**（次优 $\Pi$GDM <u>0.677</u>）、PSNR **25.93 ± 1.96**（次优 $\Pi$GDM <u>24.98 ± 2.07</u>）。
- <font color="#ff0000">异常观察与严格核查：</font> 逐单元格核查发现一处显著现象——在 `Inpainting` 分区中，`DPS` 与 `ΠGDM` 四个指标的均值与标准差**完全逐位相同**（`0.195 ± 0.064`、`30.2`、`0.689 ± 0.077`、`20.49 ± 2.81`），且 Appendix A.9 显示两者在补全任务上调出的似然权重同为 `64`（在 SR ×8 中权重不同，分别为 512 与 8，结果也随之分化）。原文未对该一致现象作解释：在二值遮挡掩码算子下伪逆 $A^\dagger$ 退化为 $A^\top$ 可能使两类引导公式在实现中高度退化甚至重合，但也存在表格录入重复的可能，读者复现时需核对官方实现。
- <font color="#ff0000">正文对应与边界：</font> 与 [Fig5 精读](#fig5) 共同证实 FLAIR 的三大核心机制不绑定 SD3 或潜空间 VAE，在像素空间下甚至克服了潜空间超分 PSNR 略逊的问题、实现感知与失真双全胜；但评测仅限单一人脸数据集 CelebA-HQ（$256 \times 256$）与两项任务，未覆盖像素空间自然场景或去模糊。
<a id="fig3"></a>
#### Fig3:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.2（原图注：*Zoomed-in reconstructions for x12 Super Resolution. We show posterior samples (col. 1–4) of FLAIR, FlowDPS, and RSD, posterior mean and standard deviation (over 32 samples, col. 5,6).*），专门回应“变分方法易模式坍缩”的质疑，可视化比较不同方法的后验样本多样性与空间不确定性分布。
- <font color="#ff0000">读法与子图布局：</font> 全图 3 行（自上而下依次为 `Ours`、`FlowDPS`、`RSD` 开启排斥项）$\times$ 6 列（左侧 4 列为从同一低分观测 $y$ 独立采样的 4 个眼部局部放大样本 $x_i \sim p(x \mid y)$；右侧独立隔开 2 列为基于 32 次采样计算的像素级后验均值 $\mathbb{E}[x \mid y]$ 与后验标准差热图 $\operatorname{Std}[x \mid y]$）。图注附有 viridis 色条（深紫 = $0$ 至亮黄 = $0.16$）。完整全脸对照见 Appendix Fig. 9。
- <font color="#ff0000">逐行展开：</font>
  - <font color="#ff0000">Ours（FLAIR）：</font> 第 1–4 列每个样本均锐利逼真且呈现丰富的自然差异（虹膜高光与色泽、睫毛根数与走向、眼睑褶皱及皮肤斑点均各具变化）；第 5 列后验均值合理模糊化；第 6 列标准差热图清晰勾勒出眼睫毛、瞳孔高光、眉毛边缘与头饰亮片上的高方差亮区（青绿色高亮），而额头平滑皮肤区域保持深紫低方差。
  - <font color="#ff0000">FlowDPS：</font> 第 1–4 列整体显著发糊、眼神呆板且样本间差异微弱；第 6 列标准差热图大面积呈暗紫色，仅眼眶边缘有极微弱的灰紫轮廓，表明后验方差严重不足。
  - <font color="#ff0000">RSD（含排斥项）：</font> 第 1–4 列出现严重模糊、眼部结构近乎复制粘贴（甚至第 4 列隐约可见轻微网格伪影）；第 6 列标准差热图并非聚焦在图像高频结构上，而是整幅画面呈均匀蓝绿雾状底噪，反映其排斥项未能诱导出语义合理的局部高频多样性。
- <font color="#ff0000">结论与边界：</font> 直接证明 FLAIR 在 $\times 12$ 极端超分下既不坍缩为单一点估计，又能把不确定性精确限制在观测似然无法确定的高频子空间内，印证了贝叶斯后验采样的物理合理性。边界在于该图仅展示单一 FFHQ 人脸的眼部局部样例，未对多图聚合的校准覆盖率（如置信区间覆盖率）做定量统计。
<a id="fig4"></a>
#### Fig4:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.2（原图注：*Edited images shown alongside original, with prompts: "A high resolution portrait of a..."*），展示 FLAIR 借助文本条件流先验开展零样本局部图像编辑的扩展能力。
- <font color="#ff0000">读法与 5 幅子图展开：</font> 从左到右共 5 列人像图，后 4 列左上角均嵌有白色矩形标记编辑掩码位置的缩略图，下方附接续在统一前缀 `"A high resolution portrait of a..."` 后的目标提示词：（1）`Original image`：微笑男性正面半身照；（2）`"man wearing aviator glasses."`：眼部掩码内自然合成深色反光飞行员墨镜，镜架与鼻梁阴影衔接自然；（3）`"man wearing a wizard hat"`：头顶上方掩码内生成灰色锥形巫师帽，帽檐与额发自然贴合；（4）`"man with a Mike Tyson facial tattoo"`：左侧眼周与颧骨掩码内生成贴合面部曲率与光影的部落风面部纹身；（5）`"clown with a red nose, red makeup and a ruff"`：鼻周与颈领两处掩码分别生成红色小丑鼻与白色褶皱领圈。
- <font color="#ff0000">趋势、正文对应与边界：</font> 4 组编辑在未遮挡区域均极好地保持了原人物身份、肤色、衬衫与灰墙背景（受益于硬数据一致性），同时在掩码区内精准响应语义提示词。但本图纯属定性展示（仅 1 位人物 4 个样例），未报告编辑保真度（如 CLIP Score、背景 L2 误差）或与其他扩散编辑方法的定量对比，同时如 Section 6 所警示，该能力也凸显高保真局部篡改的伦理滥用风险。
<a id="table3"></a>
#### Table3:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.3（原表题：“Ablation study for $\times 12$ super-resolution on DIV2K and FFHQ. Model components are individually switched on or off.”），定量剥离 FLAIR 三大核心模块（HDC、DTA、CRW）的各自贡献。
- <font color="#ff0000">读法与设置：</font> 在 FFHQ 与 DIV2K 各 100 张子集的 $\times 12$ 超分任务上评测 5 种配置组合。前 3 列分别以 ✓（启用）和 ✗（关闭）标记 `HDC`（Hard Data Consistency）、`DTA`（Deterministic Trajectory Adjustment）、`CRW`（Calibrated Regularizer Weight，关闭时替换为 $\lambda_{\mathcal{R}}(t) = t$）；后 4 列分组报告 FFHQ 与 DIV2K 的 LPIPS $\downarrow$ 与 PSNR $\uparrow$。
- <font color="#ff0000">逐行数值展开：</font>
  1. `HDC✓, DTA✓, CRW✓`（完整 FLAIR）：FFHQ LPIPS **0.259**、PSNR 27.45；DIV2K LPIPS **0.427**、PSNR 21.05。两数据集感知质量均达最佳。
  2. `HDC✗, DTA✓, CRW✓`（去硬数据一致性）：FFHQ LPIPS 恶化至 0.297（+0.038）、PSNR 降至 27.17（-0.28 dB）；DIV2K LPIPS 恶化至 0.467（+0.040）、PSNR 降至 20.82（-0.23 dB）。两项指标同步恶化，证实缺少硬投影会损害观测贴合度。
  3. `HDC✓, DTA✗, CRW✓`（去确定性轨迹调整）：FFHQ LPIPS 暴涨至 **0.432**（+0.173）、PSNR 27.20；DIV2K LPIPS 暴涨至 **0.622**（+0.195）、PSNR 21.69。感知退化幅度在所有单项消融中居首，是决定性核心模块。
  4. `HDC✓, DTA✓, CRW✗`（去校准权重，改用 $\lambda_{\mathcal{R}}(t) = t$）：FFHQ LPIPS 显著退化至 0.363（+0.104），PSNR 反升至 28.58；DIV2K LPIPS 退化至 0.583（+0.156），PSNR 反升至 21.98。
  5. `HDC✗, DTA✗, CRW✗`（三者全关，退化为朴素流匹配变分基线）：FFHQ LPIPS 0.392、PSNR 28.33；DIV2K LPIPS 0.605、PSNR 21.99。
- <font color="#ff0000">关键异常点分析：</font> 有两处值得深入思考的数值现象：（1）去除 DTA（第 3 行）在两数据集上的 LPIPS（0.432 / 0.622）甚至略差于三者全关（第 5 行 0.392 / 0.605），说明在缺少 DTA 将 $x_t$ 拉回高密度先验区时，强硬数据一致性加高增益校准权重可能产生更剧烈的目标对抗或伪影；（2）关闭 CRW 或全部关闭反而带来更高的 PSNR（+1.13 dB on FFHQ、+0.93 dB on DIV2K），因为未校准权重在 $t \to 0$ 时放任高误差正则或导致图像过度平滑，再次印证 PSNR 与感知锐度的经典反向权衡。
- <font color="#ff0000">正文对应与边界：</font> 与 [Fig6 精读](#fig6) 视觉结果一一对应；局限在于仅在 $\times 12$ 超分的 100 张子集上消融，未报告 FID 与 SSIM，也未检验补全或去模糊任务上的消融趋势及 $\alpha = 1 - t$ 其他函数形式的敏感性。
<a id="fig5"></a>
#### Fig5:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.2 末尾版面（原图注：*Qualitative comparison. FLAIR in pixel space produces posterior samples of high perceptual quality while maintaining high data likelihood as well. Best viewed zoomed in.*；注：Appendix A.9 Figure 2 完全复用同一张图），配合 [Table2 精读](#table2) 展示 CelebA-HQ $256 \times 256$ 像素空间流模型重建效果。
- <font color="#ff0000">读法与子图展开：</font> 2 行（`Box inpainting` 与 `×8 super-resolution`）$\times$ 5 列（`observation y`、`ΠGDM`、`MM`、`FLAIR`、`ground truth`），每幅图上方附 2.5 倍眼部区域浅蓝色放大框。
  - <font color="#ff0000">第 1 行（Box inpainting，女性人脸）：</font> 观测图右半脸被大块灰色矩形遮挡；$\Pi$GDM 与 MM 补全出的右眼明显模糊、缺乏眼线与瞳孔高光且眼眉边缘发虚；FLAIR 还原出清晰的眼睑褶皱、睫毛与自然肤质，与未遮挡左半脸高度协调。
  - <font color="#ff0000">第 2 行（×8 super-resolution，男性人脸）：</font> 观测图极度模糊；$\Pi$GDM 眼部偏平淡且细纹缺失，MM 皮肤与眼角略显蜡质平滑；FLAIR 恢复出锐利的眼球反光、下眼睑细纹与发丝纹理，整体质感最接近 ground truth。
- <font color="#ff0000">结论与边界：</font> 视觉层面证实像素空间 FLAIR 同样兼具锐利高频与观测一致性，但未在图中对比像素空间 DDNM 与 DPS（仅见 [Table2 精读](#table2) 定量数据）。
<a id="fig6"></a>
#### Fig6:
- <font color="#ff0000">位置与目的：</font> 位于 Section 5.3 末尾版面（原图注：“Qualitative samples from the ablation study on $\times 12$ Super Resolution.”），以视觉细节直观佐证 [Table3 精读](#table3) 中三大组件缺失时的典型退化表现。
- <font color="#ff0000">读法与 6 幅子图逐一展开：</font> 横向并列 6 列戴眼镜男性人脸图像，每幅上方配有 3 倍浅蓝色局部放大框聚焦右眼镜框与眼部纹理，从左到右依次为：（1）`Ground truth`：清晰镜框金属光泽、眼睑细纹、清晰眉毛与胡茬；（2）`HDC✓, DTA✓, CRW✓`（完整 FLAIR）：镜框边缘利落、瞳孔高光与睫毛锐利、五官轮廓紧密贴合真值；（3）`HDC✗, DTA✓, CRW✓`（去 HDC）：虽仍具较高纹理锐度，但镜框形状、眼型与鼻梁比例相对真值发生可见偏移，直观呈现“像人脸但不像输入观测”的偏离；（4）`HDC✓, DTA✗, CRW✓`（去 DTA）：整幅画面包括镜框和皮肤显著平滑、发灰、丧失毛孔与胡茬细节，对应 Table 3 中最惨重的 LPIPS 崩塌；（5）`HDC✓, DTA✓, CRW✗`（去 CRW）：眼部与胡须明显发糊、对比度偏弱，印证近零时间步高误差正则项会糊化细节；（6）`HDC✗, DTA✗, CRW✗`（全关）：同时呈现细节糊化与局部结构失真。
- <font color="#ff0000">结论与边界：</font> 单例清晰展示了三组件互补分工：HDC 管观测几何忠实度，DTA 管高频纹理锐度与流形停留，CRW 管轨迹末段防糊化。局限在于仅提供 1 张 FFHQ 人脸样例，未展示 DIV2K 自然场景的消融视觉对比。
<a id="figa1"></a>
#### FigA1:
- <font color="#ff0000">位置与目的：</font> 位于 Appendix A.6（原文标为 `Figure 1`，原图注：“The Flow-Matching loss over time $t$.”），为 Section 4 Eq. (14) 的离线精度校准权重与 $t \lt 0.2$ 截断阈值提供核心实证依据。
- <font color="#ff0000">读法与曲线形态：</font> 横轴为流时间 $t$，按推理行进方向**从左到右倒序排列**（$1.0 \to 0.8 \to 0.6 \to 0.4 \to 0.2 \to 0.0$）；纵轴为条件流匹配损失 `loss`（范围约 $0.15$ 至 $1.05$）。深蓝实线表示在 $N=100$ 张校准图像上统计的期望损失 $\mathcal{L}_{CFM}$，浅蓝阴影带表示 $\mathcal{L}_{CFM} \pm \text{standard deviation}$。
- <font color="#ff0000">趋势、转折与机理对应：</font> 曲线呈显著的非对称“U 型 / 对勾型”：（1）在 $t = 1.0$ 处损失起点较高（约 0.50）；（2）$t$ 从 $1.0$ 刚下降时损失迅速跌落，在 $t \in [0.6, 0.8]$ 区间达到全局低谷（约 0.18–0.20）且标准差带极窄，说明 SD3.5-Medium 在中高噪声段速度预测最准确可靠；（3）$t \lt 0.6$ 后损失单调爬升且方差带逐渐加宽；（4）在 $t \approx 0.2$ 处损失已回升至约 0.50（超过 $t = 1.0$ 初值），此后向 $t = 0.0$ 急剧攀升至约 1.00。这直接解释了为何作者取倒数 $\mathcal{L}_{CFM,t}^{-1}$ 在高可靠中段加大正则、在 $t \lt 0.2$ 彻底关闭正则以防模型末段噪声污染高频细节。
- <font color="#ff0000">边界说明：</font> 该曲线（由源码文件名 `reg_weight_v_div2k_reverse.pdf` 可见其标定样本来源）仅针对 SD3.5-Medium 统计；不同架构或像素空间模型需各自离线重测误差曲线，不能直接复用固定阈值 $0.2$。
<a id="tablea1"></a>
#### TableA1:
- <font color="#ff0000">位置与目的：</font> 位于 Appendix A.6（原文标为 `Table 1`，原表题：“Quantitative results with 50 NFE and $\sigma_\nu = 0.01$. We compare different weighting functions $\lambda_{\mathcal{R}(t)}$ based on the model error”），评估不同误差映射权重函数对重建质量的敏感性。
- <font color="#ff0000">读法与逐组数据展开：</font> 结构与正文 Table 1 相同（FFHQ 与 DIV2K 两大分区 $\times$ 4 项任务 $\times$ 4 指标），对比平滑平移变体 $\lambda_{\text{shift}} = \mathcal{L}_{CFM,t}^{-1} - \mathcal{L}_{CFM,t=0}^{-1}$ 与默认截断方案 **Ours**（$t \ge 0.2$ 取 $\mathcal{L}_{CFM,t}^{-1}$、$t \lt 0.2$ 置 0）。
  - <font color="#ff0000">超分与运动去模糊（6 组设定）：</font> 默认 `Ours` 在全部 6 组设定的 LPIPS 与 FID 上全面胜出（例如 FFHQ SR $\times 8$ FID 13.3 对 27.4，DIV2K Motion Deblurring FID 21.1 对 25.8），而 $\lambda_{\text{shift}}$ 则在几乎全部 6 组设定的 SSIM 与 PSNR 上略高（仅 DIV2K SR $\times 12$ SSIM 略低于 Ours：0.522 对 0.525）。
  - <font color="#ff0000">图像补全（2 组设定）：</font> 出现显著例外——$\lambda_{\text{shift}}$ 在 FFHQ 与 DIV2K 补全任务的 LPIPS（FFHQ **0.180** 对 0.184；DIV2K **0.151** 对 0.163）与 FID（FFHQ **8.2** 对 8.7；DIV2K **9.0** 对 11.0）上均反超默认 `Ours`！
- <font color="#ff0000">结论与边界：</font> 说明权重函数选择本身调节着感知锐度与失真保真的权衡：截断硬置零在全局退化任务（超分、去模糊）中更能保住高频纹理，而平滑衰减至零的 $\lambda_{\text{shift}}$ 在大块缺失补全上甚至表现更优，表明 $t \lt 0.2$ 一刀切截断并非所有逆问题的唯一最优方案。
<a id="tablea2"></a>
#### TableA2:
- <font color="#ff0000">位置与目的：</font> 位于 Appendix A.7（原文标为 `Table 2`，原表题：“Quantitative results with 50 NFE and $\sigma_\nu = 0.01$. We compare our version with data-specific captions and a version without captions.”），量化文本提示词条件对 FLAIR 重建质量的实际贡献。
- <font color="#ff0000">读法、任务定位与数据展开：</font> 表分 FFHQ 与 DIV2K 两组各报告 4 指标，对比仅用通用提示 `"A high quality photo."` 的 `wo captions` 与完整版 `Ours`。核对 `Ours` 数值（FFHQ：0.271 / 16.2 / 0.740 / 27.71；DIV2K：0.421 / 32.1 / 0.525 / 21.39）与正文 Table 1 完全一致，可确证本表评测任务为 $\times 12$ 超分辨率（原表题漏写任务名）。
  - <font color="#ff0000">FFHQ：</font> `wo captions`（LPIPS 0.278，FID 17.0，SSIM 0.734，PSNR 27.66）与 `Ours`（0.271，16.2，0.740，27.71）差距极小，即使不提示 `"of a face"`，FLAIR 仍大幅优于表 1 所有带提示基线（次优 FlowChef LPIPS 0.373、FlowDPS FID 44.0）。
  - <font color="#ff0000">DIV2K：</font> 去掉 DAPE 图像描述后，LPIPS 从 **0.421** 升至 0.488（+0.067），FID 从 **32.1** 飙升至 51.5（+19.4），但 SSIM（**0.546** 对 0.525）与 PSNR（**21.82** 对 21.39）反而小幅提升。
- <font color="#ff0000">结论与边界：</font> 文本提示在封闭域（FFHQ）作用有限，但在开放自然场景（DIV2K）能显著把先验概率质量集中到正确语义类别，使 FID 大降近 38%；即便关闭提示词，FLAIR 在 DIV2K 上的 LPIPS（0.488）仍优于带提示词的 FlowChef（0.525）与 FlowDPS（0.547），而 FID（51.5）则弱于带提示词的 FlowChef（43.8），明确划出了 DAPE 语义引导对自然场景 FID 的实际贡献边界。
<a id="tablea6"></a>
#### TableA6:
- <font color="#ff0000">位置与目的：</font> 位于 Appendix A.10（原文标为 `Table 6`，原表题：“Comparison of different methods in terms of runtime and memory usage. We validate the use of less data steps and a "tinyVAE" on $\times 12$ super resolution on 100 samples of the FFHQ dataset.”），直面硬数据一致性的计算成本，量化运行时间、峰值显存与轻量化加速策略的精度代价。
- <font color="#ff0000">读法与逐行数值展开：</font> 评测 4 个基线与 3 个 FLAIR 变体的 `Runtime (s)` $\downarrow$、`Memory (MB)` $\downarrow$、`LPIPS` $\downarrow$、`PSNR` $\uparrow$（100 张 FFHQ $\times 12$ 超分，单卡 RTX 4090）：
  - <font color="#ff0000">基线组：</font> `FlowChef` 最快（15.23 s，12227.72 MB，LPIPS 0.361，PSNR 26.56）；`RSD (no repulsion)` 次之（21.19 s，12400.0 MB，LPIPS 0.462，PSNR 28.11）；`FlowDPS`（34.15 s，12228.6 MB，LPIPS 0.404，PSNR 27.74）；`Resample` 显存最高且较慢（88.02 s，19009.2 MB，LPIPS 0.461，PSNR 25.31）。
  - <font color="#ff0000">FLAIR 三档配置：</font>
    1. `FLAIR (HDC, large VAE)`：耗时高达 **172.34 s**（为 FlowChef 的 11.3 倍、FlowDPS 的 5.0 倍），显存 12389.4 MB，LPIPS 0.259，PSNR 27.42。
    2. `FLAIR (HDC, tiny VAE)`：将大 VAE 替换为 SD3 `tinyVAE` 后，耗时骤降 76% 至 **40.77 s**，显存腰斩至 **5960.2 MB**，且精度不降反升（LPIPS **0.256**，PSNR 27.59）。
    3. `FLAIR (5 data term steps, tiny VAE)`：进一步将数据项每轮 SGD 步数限制在 $\le 5$ 步，耗时压至 **22.46 s**（已快于 FlowDPS 与 ReSample，接近 RSD），显存维持 **5960.2 MB**，LPIPS 仅微增至 0.264、PSNR 达 27.61。
- <font color="#ff0000">结论与边界：</font> 揭示了默认大 VAE 版 FLAIR 存在严重的推理耗时短板，同时也给出了行之有效的双管齐下优化路径（tinyVAE + 步数上限），在 6 GB 级低显存和约 22 s 级耗时下几乎完整保留了 FLAIR 的感知优势；但该加速表仅在 FFHQ $\times 12$ 超分 100 张子集上验证，尚未测试在高频复杂纹理更多的 DIV2K 或去模糊/补全上 tinyVAE 是否会引入解码画质折损。
<a id="tablea7"></a>
#### TableA7:
- <font color="#ff0000">位置与目的：</font> 位于 Appendix A.11（原文标为 `Table 7`，原表题：“Quantitative results – Super-resolution ($\times 8$ and $\times 12$). We report PSNR $\uparrow$ and LPIPS $\downarrow$.”），通过 8 次独立后验采样取像素平均（8x ensemble）逼近后验均值（MMSE），验证 FLAIR 样本确实围绕真实后验均值分布而非系统性偏离。
- <font color="#ff0000">读法与子集核对：</font> 分 `DIV2K` 与 `FFHQ` 两区，横向列 `SR ×8` 与 `SR ×12` 的 PSNR $\uparrow$ 和 LPIPS $\downarrow$，对比 FlowDPS、FlowChef、FLAIR 各自的单样本与 `8x ensemble` 版本。核对单样本数值（如 FFHQ $\times 12$ FLAIR LPIPS 0.2594、PSNR 27.42；DIV2K $\times 12$ LPIPS 0.4270、PSNR 21.05）与 Table 3 消融表完全吻合，说明本表同样是在 **100 张子集**上测得（原表题未显式说明样本数）。
- <font color="#ff0000">逐组数据与异常点分析：</font>
  - <font color="#ff0000">DIV2K：</font> 集成后 FLAIR PSNR 跃升幅度最大（$\times 8$：22.83 $\to$ **23.79**，+0.96 dB；$\times 12$：21.05 $\to$ **22.27**，+1.22 dB），全面反超 FlowDPS 集成（23.28 / 22.06）与 FlowChef 集成（22.60 / 21.60）；但三者集成后 LPIPS 数值均上升（感知质量因像素平均发糊而下降，FLAIR $\times 8$ 从 **0.3627** 升至 <u>0.4244</u>，$\times 12$ 从 **0.4270** 升至 <u>0.4930</u>）。
  - <font color="#ff0000">FFHQ：</font> FLAIR 集成 PSNR 均暴涨 +1.58 dB（$\times 8$：29.36 $\to$ **30.94**；$\times 12$：27.42 $\to$ **29.00**），明显高于 FlowDPS 集成（30.12 / 28.65）与 FlowChef 集成（29.54 / 28.15）。在 FFHQ 上 FlowDPS（0.3659 $\to$ 0.3267）与 FlowChef（0.3303 $\to$ 0.3267）集成后 LPIPS 数值反而微降（平均消除了部分伪影噪声），而 FLAIR 集成后 LPIPS 数值从 **0.2028** 升至 <u>0.2457</u>（$\times 12$ 从 **0.2594** 升至 <u>0.2999</u>），因为 FLAIR 单样本已足够锐利、平均会抹平合理的高频随机纹理。
- <font color="#ff0000">结论、文本勘误与边界：</font> FLAIR 拥有最大的集成 PSNR 增幅（最大方差距离均值消融效应）且集成后 PSNR 全面第一，强力证实其单样本的高方差分布确实居中于准确后验均值附近；但必须纠正正文 Section 5 与 A.11 中“reduces LPIPS”的词不达意（实为降低感知质量、LPIPS 数值上升）。此外，8 次集成需要 8 倍推理算力，仅用于理论验证与高失真需求场景。
<a id="tablea16"></a>
#### TableA16:
- <font color="#ff0000">位置与目的：</font> 位于 Appendix A.12.1（原文标为 `Table 16`，原表题：“Paired t-test $p$-values for LPIPS (FlowDPS vs. Ours). All comparisons are statistically significant.”），检验 FLAIR 相对主要流匹配基线 FlowDPS 的 LPIPS 改进是否具有统计显著性。
- <font color="#ff0000">读法与逐项展开：</font> 3 列结构（`Dataset`、`Task`、`p-value`），纵向按 `DIV2K` 与 `FFHQ` 各覆盖全部 4 项任务（共 8 组配对检验，零假设为两方法平均 LPIPS 相等）：
  - <font color="#ff0000">DIV2K：</font> SR $\times 8$ 为 $2.92 \times 10^{-4}$、SR $\times 12$ 为 $7.19 \times 10^{-4}$、Motion Deblur 为 $5.30 \times 10^{-4}$、Inpainting 为 $1.21 \times 10^{-4}$。
  - <font color="#ff0000">FFHQ：</font> SR $\times 8$ 为 $7.05 \times 10^{-5}$、SR $\times 12$ 为 $6.56 \times 10^{-5}$、Motion Deblur 为 $4.29 \times 10^{-5}$、Inpainting 为 $3.00 \times 10^{-5}$。
- <font color="#ff0000">趋势与统计边界：</font> 全部 8 组均满足 $p \lt 0.001$（FFHQ 全部低于 $10^{-4}$，显著性更强），拒绝零假设。边界在于：（1）检验对象仅限 FlowDPS，未列出与表 1 感知次优常客 FlowChef 之间的配对 t 检验 $p$ 值；（2）原文未显式交代该配对 t 检验的样本量究竟基于全量数据（1000/800）还是同节 A.12 的 3 次重复子集均值（100/80），以及是否做了多重比较校正（不过即使按 8 组 Bonferroni 校正，$\max p \times 8 \approx 5.75 \times 10^{-3} \lt 0.01$ 依然显著）。
<a id="figa10"></a>
#### FigA10:
- <font color="#ff0000">位置与目的：</font> 位于 Appendix A.14（原文标为 `Figure 10`，原图注：*Qualitative failure cases of FLAIR on DIV2k and FFHQ. Top row: grainy results from systematic error... Bottom row: Semantically inconsistent failures...*），坦诚剖析 FLAIR 面对弱先验场景与全局语义约束时的两类真实失败模式。
- <font color="#ff0000">读法与两大部分 8 组案例展开：</font> 全图分为上下两大块，每块含 `Target`（上）与 `FLAIR`（下）两行对比、每行 4 列案例：
  - <font color="#ff0000">上部（DIV2K 超分系统性颗粒/糊化失败，4 列）：</font> 依次为（1）繁复雕刻石质喷泉底座、（2）逆光炫光下的泳池与棕榈树、（3）碎石坡登山客与牦牛群、（4）金碧辉煌的巴洛克教堂内景。四例共同特征是画面充斥超高密度精细结构或复杂光传输；FLAIR 在这些区域未能生成锐利纹理，而是出现大片糊化与不自然颗粒噪点。作者推测这源于预训练先验对这类复杂自然构图赋予的概率密度偏低，且该现象未在分布集中的 FFHQ 人脸上出现。
  - <font color="#ff0000">下部（全局语义不一致/结构错位失败，4 列）：</font> 依次为（1）狒狒母子（母狒狒口鼻与眼部五官细节发生轻微异化扭曲）；（2）两只海豹（前景海豹胡须纹理被过度生成，后景探头海豹面部糊化变形）；（3）吃纸杯蛋糕的女性（视线方向与眼型相对原图明显偏移）；（4）佩戴飞行员墨镜的长发男性（最具代表性的全局语义割裂——左眼保留墨镜镜片，而右半脸补全区竟直接画出一只未戴墨镜的裸露右眼，未能将“成对佩戴墨镜”的全局语义传递至遮挡区）。
- <font color="#ff0000">正文对应与边界：</font> 直接为 Section 6 局限段“受限于预训练先验分布与分布外模式恢复能力”提供最强视觉佐证，并揭示单步流匹配速度场与局部硬数据一致性尚缺乏显式全局结构对称性约束。
# Overall Review

- <font color="#ff0000">主要贡献：</font> 本文提出训练无关的变分逆问题求解框架 FLAIR，首次将潜空间/像素空间预训练流匹配模型与变分后验优化系统整合，核心新增贡献有两方面：（1）将变分分数蒸馏目标等价改写为退化无关的流匹配速度场正则（Proposition 1），并提出<font color="#ff0000">确定性轨迹调整（DTA，Proposition 2）</font>，用单步预测噪声端 $\hat{x}_1$ 与随机噪声 $\epsilon$ 的动态混合替代纯随机重加噪，正面破解了 RED-Diff/RSD 类变分方法在低密度先验区梯度恶化与模式坍缩的顽疾；（2）将硬数据一致性与先验正则解耦交替执行，并基于预训练流模型离线统计的条件流匹配误差曲线构造时变校准权重 $\lambda_{\mathcal{R}}(t)$（含 $t \lt 0.2$ 截断），在 FFHQ、DIV2K 与 CelebA-HQ 多任务基准上将 LPIPS 与 pFID 推至大幅领先水平（如 FFHQ 补全 FID 降至 8.7、DIV2K 去模糊 FID 降至 21.1，配对 t 检验 $p \lt 0.001$）。其中变分 KL 框架与 Wasserstein 梯度流继承自 RED-Diff/VSD/RSD，硬数据一致性动机继承自 ReSample，流速度-分数变换基于 OT 线性流与 Tweedie 恒等式。
- <font color="#ff0000">技术优点：</font> （1）<font color="#ff0000">算法机制紧扣病灶且消融链条完备：</font> 三大核心组件分工极其清晰——HDC 锁住观测几何忠实度、DTA 决定性提升高频纹理锐度并消除模式坍缩（单消融使 FFHQ LPIPS 恶化 +0.173）、CRW 依据实测 U 型误差曲线（FigA1）避开 SD3 近零时刻误差飙升区，防止末段糊化；（2）<font color="#ff0000">无需反向传播穿透大型流模型：</font> 正则更新沿 Wasserstein 梯度流直接计算速度差，每步仅需 1 次 $v_\theta$ 前向推理并复用于 $\hat{x}_1$ 预测，既保持显存可控又天然独立于具体退化算子 $\mathcal{A}$；（3）<font color="#ff0000">兼顾多样性与跨空间泛化：</font> 32 样本像素方差图（Fig3）、3 次采样标准差（Appendix A.12）与 8 次集成最大 PSNR 增幅（+1.58 dB，TableA7）交叉印证其采样真实围绕后验均值展开，且在像素空间 CelebA-HQ（Table2）上同样全指标胜出；（4）<font color="#ff0000">工程加速路径切实可行：</font> 换用 SD3 `tinyVAE` 并将数据项步数限至 5 步后，单图耗时从 172.34 s 骤降至 22.46 s、显存减半至 5.96 GB 而 LPIPS 几乎无损（0.259 $\to$ 0.264，TableA6）。
- <font color="#ff0000">潜在不足：</font> （1）<font color="#ff0000">作者明确承认的局限：</font> 继承预训练基座的训练数据偏差、固定输出分辨率限制与分布外模态恢复乏力（FigA10 展示了 DIV2K 复杂高频颗粒化及人脸单侧墨镜等全局语义割裂案例）；DTA 引入额外调参负担；高保真编辑具备潜在滥用风险。（2）<font color="#ff0000">实证数据暴露的局限与评测边界：</font> 默认大 VAE 版本推理极慢（172.34 s/图）；DIV2K 的优异 FID 高度依赖退化观测上的 DAPE 文本描述（关闭后 FID 由 32.1 退化至 51.5，TableA2）；全篇仅检验单一极低加性高斯噪声（$\sigma_\nu = 0.5\%$）与已知线性前向算子，缺少高噪声鲁棒性、非线性/盲退化（如未知模糊核、相位恢复、医学成像实测数据）及对 $\alpha$ 调度形式与截断阈值 0.2 的跨模型敏感性验证；此外，实验协议中 FlowChef 在补全上使用 200 NFE 与正文“同 NFE”口径存在细微不一致，且像素空间表 2 中 DPS 与 $\Pi$GDM 补全行数值完全相同有待代码层面核实。（3）<font color="#ff0000">数学推导细节与排版缺口：</font> 正文 Eq. (10) 漏写乘号括号、Eq. (14) 因子 $1/N$ 位置与均值倒数文字定义差 $N^2$ 倍、Appendix A.1 权重 $\omega(t) = t/(1-t)$ 在平方目标与线性梯度间差一次幂，以及 Proposition 2 在 $\alpha \gt 0$ 时调整分布真实分数（Eq. (30)）不再严格满足 Proposition 1 的速度差恒等式，同时开启 CFG scale = 2 破坏了 Appendix A.3 无条件边际速度-分数精确等式；此外 Appendix A.4 漏报补全任务的数据项学习率，略微影响零代码完全复现。
- <font color="#ff0000">相关工作定位：</font> 在生成先验逆问题求解谱系中，FLAIR 处于“变分分数蒸馏路线（RED-Diff `[33]`、RSD `[61]`）”与“潜空间硬数据一致性路线（ReSample `[47]`）”的交叉升级点，并与同期流匹配后验引导求解器（FlowChef `[38]`、FlowDPS `[25]`）构成直接竞争关系。相比仅靠线性/零空间分解的像素方法（SNIPS、DDNM、$\Pi$GDM、DPS），FLAIR 借助解耦优化兼容非线性 VAE 解码器；相比 FlowDPS/FlowChef 的逆向轨迹微调，FLAIR 坚持变分优化并从伴随初值起步，结合 DTA 与离线误差校准避开了后者常见的语义失真与细节模糊；相比 RSD 通过多粒子排斥艰难换取多样性却仍陷于严重模式坍缩，FLAIR 以单粒子轨迹调整实现了更锐利且高频聚焦的后验采样。
- <font color="#ff0000">启发与延伸：</font> （1）<font color="#ff0000">离线误差校准机制可推广至更广生成先验：</font> 用预训练模型自身训练损失随噪声时间 $t$ 的实测曲线直接反推推理正则权重，思路简洁通用，值得在视频流模型、3D 资产蒸馏（SDS/VSD）及医学重建先验中验证其是否普遍优于手工启发式权重调度；（2）<font color="#ff0000">面向高噪声与盲逆问题的自适应早停与全局一致性增强：</font> 当前硬数据一致性依赖固定早停阈值 $1 \times 10^{-4}\cdot\text{len}(y)$，未来可结合已知噪声方差的 Morozov 偏差原理或盲算子交替估计，并引入跨区域语义注意力或低步数一致性蒸馏以缓解 FigA10 中的单侧墨镜类全局语义割裂；（3）<font color="#ff0000">补齐轨迹调整下的严格变分理论分析：</font> 当 $\alpha \gt 0$ 时， 从理论上厘清带确定性重加噪的轨迹调整在何时逼近真实后验分布及其与反向 KL / 粒子滤波的精确偏差界，是值得深挖的理论延伸方向。
- <font color="#ff0000">适合谁读：</font> 特别适合从事**扩散/流匹配模型逆问题求解（超分、去模糊、补全、医学成像重建）、潜空间后验采样、以及变分分数蒸馏（SDS/VSD/RED-Diff/RSD）**的研究生与算法工程师。阅读前建议具备基本的线性逆问题、贝叶斯变分推理（ELBO/KL 散度）、最优传输流匹配（Flow Matching / Rectified Flow）及扩散得分匹配（Tweedie 公式）基础；对希望将 SD3/FLUX 等现代大规模流模型快速落地到零样本图像恢复或局部编辑系统的实践者而言，本篇的算法主循环（Algorithm 1）与 Appendix A.4、A.10 的 `tinyVAE` 加速方案具备直接的工程参考价值。
