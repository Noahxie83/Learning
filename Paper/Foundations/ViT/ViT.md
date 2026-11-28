---
title: "An Image is Worth 16x16 Words: Transformers for Image Recognition at Scale"
short_name: "ViT"
year: 2021
venue: "ICLR 2021"
arxiv: "2010.11929"
category: "Foundations"
topics:
  - Transformer
  - 计算机视觉
  - 图像分类
note_type: 论文精读
note_status: 三遍精读已归档
read_status: 待确认
repro_status: 未复现
tags:
  - 类型/论文精读
  - 论文/经典基础
  - 论文/视觉
---

# An Image is Worth 16x16 Words: Transformers for Image Recognition at Scale

# First Time

## 1.Title & Authors
原题名为 *An Image is Worth 16x16 Words: Transformers for Image Recognition at Scale*，自然译法为《一张图像相当于 16×16 个词：面向大规模图像识别的 Transformer》。主标题化用英语谚语 “a picture is worth a thousand words”，直接点明核心建模思想：将 2D 图像切分为固定尺寸的图像块（patch，典型尺寸为 $16 \times 16$ 像素，文中亦测试 $32 \times 32$ 与 $14 \times 14$），把每个线性映射后的图像块当作自然语言处理中的词元（token / word）送入标准 Transformer 编码器；副标题明确限定了研究对象、任务与成立前提——<font color="#ff0000">研究对象</font>为近乎未经修改的标准 Transformer 架构（Vision Transformer，简称 ViT），<font color="#ff0000">目标任务</font>为有监督图像识别（图像分类及其下游迁移），<font color="#ff0000">关键条件</font>为 `at Scale`（大规模预训练数据与模型/算力规模）。该标题兼具“提出方法”与“主张实证发现”两重功能，其概括性口号在文中严格落脚于大规模预训练（14M–303M 图像）后的图像分类迁移任务，不直接涵盖密集预测（检测、分割）或小数据集从零训练场景。
论文由 Google Research, Brain Team 的 12 位作者共同完成（Acknowledgements 注明工作在柏林、苏黎世与阿姆斯特丹完成），按原文署名顺序及脚注如下：Alexey Dosovitskiy（`*`,`†`）、Lucas Beyer（`*`）、Alexander Kolesnikov（`*`）、Dirk Weissenborn（`*`）、Xiaohua Zhai（`*`）、Thomas Unterthiner、Mostafa Dehghani、Matthias Minderer、Georg Heigold、Sylvain Gelly、Jakob Uszkoreit、Neil Houlsby（`*`,`†`）。原文脚注标明：`*` 表示同等技术贡献（共 6 位，含末位作者 Neil Houlsby），`†` 表示同等指导（Alexey Dosovitskiy 与 Neil Houlsby，二者亦为通讯作者 `{adosovitskiy, neilhoulsby}@google.com`）；其余 6 位按论文署名序列在中间，原文未对中间作者排序规则作额外说明。结合论文所引公开一手工作，核心团队高度契合本研究的两条技术主线：一方面，Jakob Uszkoreit 是原始 Transformer（Vaswani et al., 2017）与 Image Transformer（Parmar et al., 2018）的共同作者，Dirk Weissenborn 曾主导可扩展自回归视频注意力模型（Weissenborn et al., 2019）；另一方面，Alexander Kolesnikov、Lucas Beyer、Xiaohua Zhai、Sylvain Gelly 与 Neil Houlsby 此前共同主导了大规模视觉迁移学习基准工作 Big Transfer（BiT，Kolesnikov et al., 2020）、VTAB（Zhai et al., 2019b）及 ImageNet ReaL（Beyer et al., 2020），这直接决定了本文能够在大规模 JFT-300M / ImageNet-21k 迁移评测框架下与强 ResNet 基线进行系统对照。

## 2.Abstract
摘要共 4 句，紧扣“NLP 与 CV 架构分化 → 视觉自注意力对 CNN 的依赖 → 纯图像块序列 Transformer 方案 → 大规模预训练下的精度与算力优势”的递进逻辑展开。
- **句 1（背景与领域差距）**：*While the Transformer architecture has become the de-facto standard for natural language processing tasks, its applications to computer vision remain limited.* 指出 Transformer 已成为自然语言处理（NLP）任务的事实标准，但在计算机视觉（CV）领域的应用仍十分有限。此句确立跨领域动机，为后续追问视觉受限的原因铺路。
- **句 2（现有做法与缺口）**：*In vision, attention is either applied in conjunction with convolutional networks, or used to replace certain components of convolutional networks while keeping their overall structure in place.* 概括既有视觉注意力研究的两类主流路径：一是将注意力与卷积神经网络（CNN）结合使用，二是用注意力替换 CNN 中的部分组件但仍保留卷积网络的整体层级结构。此句承接句 1，点出既有工作并未摆脱对 CNN 整体骨架的依赖。
- **句 3（核心主张与方法方案）**：*We show that this reliance on CNNs is not necessary and a pure transformer applied directly to sequences of image patches can perform very well on image classification tasks.* 直接否定对 CNN 的必然依赖，提出本文方案：将纯 Transformer 直接作用于图像块（image patches）构成的序列，即可在图像分类任务上取得优异表现。此处作者明确限定任务范围为图像分类，尚未展开切块尺寸、位置编码及训练细节（留待 Section 3 详解）。
- **句 4（实证结果、适用条件与代码附注）**：*When pre-trained on large amounts of data and transferred to multiple mid-sized or small image recognition benchmarks (ImageNet, CIFAR-100, VTAB, etc.), Vision Transformer (ViT) attains excellent results compared to state-of-the-art convolutional networks while requiring substantially fewer computational resources to train.* 给出成立条件与核心结论：当在大量数据上预训练并迁移至多个中小规模图像识别基准（ImageNet、CIFAR-100、VTAB 等）时，Vision Transformer（ViT）相比最先进卷积网络（正文对应 BiT-L ResNet152x4 与 Noisy Student EfficientNet-L2）取得了优异结果，同时训练所需计算资源显著更少。句末脚注 1 标明微调代码与预训练模型发布于 `https://github.com/google-research/vision_transformer`。需注意摘要未写明具体精度数值、具体预训练数据集（公有 ImageNet-21k 与私有 JFT-300M），也未提前交代在中等规模数据集（如仅用 ImageNet-1k）从零训练时 ViT 落后于同规模 ResNet 的关键边界。

| 要素 | 摘要提炼与依据边界 |
|---|---|
| 问题 | 在图像识别任务上，现有视觉注意力方法仍依赖与 CNN 结合或沿用 CNN 整体架构，纯 Transformer 在视觉中尚未建立与 NLP 同等的通用地位。 |
| 方法 | 摒弃对 CNN 整体结构的依赖，将图像切分为图像块序列并直接输入标准纯 Transformer（ViT）；关键组件（标准 Transformer 编码器）沿用 NLP 既有设计，本文的核心组合在于图像块序列化接入与大规模预训练后迁移的范式。 |
| 结果 | 在大规模数据预训练并迁移至 ImageNet、CIFAR-100、VTAB 等多个中小规模图像识别基准时，ViT 相对当时最先进 CNN 取得优异识别性能，且预训练计算资源消耗显著更低（具体数值与算力预算见正文 Table 2 与 Section 4.4）。 |
| 意义 | 作者主张对 CNN 的架构依赖并非视觉识别的必要条件；有依据的推断在于，若大规模数据与迁移范式成立，视觉与自然语言有望统一到高硬件效率的标准 Transformer 骨干上（摘要仅验证图像分类，未验证检测、分割或小数据从零训练）。 |

## 3.Conclusion
原文 Section 5（Conclusion）共 2 段，第一段收束方法定位与主要实证结果，第二段集中交代三项尚未解决的挑战与后续研究方向。
- **第 1 段（所完成工作、核心差异与成立条件）**：作者总结本文探索了将 Transformer 直接应用于图像识别的路径。与此前在计算机视觉中使用自注意力的工作不同，作者声明除初始图像切块提取步骤（initial patch extraction step）外，未在架构中引入图像专用归纳偏置，而是将图像解释为图像块序列并交由 NLP 中使用的标准 Transformer 编码器处理。作者指出这一简洁且可扩展的策略在<font color="#ff0000">结合大规模数据集预训练</font>时表现出色，使 ViT 在多项图像分类数据集上追平或超越当时最优水平，同时预训练算力开销相对更低。核对原文正文可知：作者在结论中把“唯一人工注入的 2D 图像偏置”简述为初始切块提取，而 Section 3.2 实际还明确提到高分辨率微调时需按原图空间位置对预训练位置编码执行 2D 插值，这属于第二处手工引入的 2D 结构偏置；此外，结论未重申“中等规模数据（ImageNet-1k）从零训练落后 ResNet”以及“最优 SOTA 高度依赖非公开的 JFT-300M 预训练”这两项已验证前提。
- **第 2 段（限制与三项未来挑战）**：作者明确承认现有结果仅是初步进展，并列出三项后续挑战。其一，将 ViT 扩展至目标检测、语义分割等其他计算机视觉任务（作者将本文结果与 Carion et al., 2020 的 DETR 并举，据此推断该方向有前景，属作者展望而非本文实证）。其二，持续探索自监督预训练方法——本文初步的掩码块预测（masked patch prediction）实验虽较从零训练有所提升（Section 4.6 给出 ViT-B/16 在 ImageNet 上提升 2 个百分点至 79.9%），但与大规模有监督预训练相比仍存在较大差距（落后 4 个百分点）。其三，进一步扩大 ViT 规模有望继续提升性能（依据 Section 4.4 缩放曲线在测试算力区间内尚未饱和，外推至更大规模仍属待验证假设）。
- **摘要与结论核对及归属区分**：相比摘要，结论新增了两类关键内容——一是明确界定“仅在初始切块引入图像偏置”的架构立场，二是首次系统点明检测/分割扩展、自监督预训练与有监督预训练之间的显著性能鸿沟、以及继续扩容三条开放挑战。已验证结论仅限于大规模有监督预训练（ImageNet-21k / JFT-300M）下的图像分类迁移及初步自监督探索；检测/分割适用性与更大规模无饱和外推属于作者计划与推断；对私有数据集 JFT-300M 的依赖以及中小数据集过拟合风险为结合正文证据补充的客观边界。
- **机制类比与适用边界**：可以把经典 CNN 看作佩戴固定尺寸“滑动放大镜”的画作鉴赏师——从第一眼起就被硬性限定先看相邻像素、再逐层拼接局部纹理，并天然假设画面左移右移不改变特征规律（局部性与平移等变性），因此在只看过少量画作时也能稳健判断；而 ViT 更像将整幅画作切成等大的拼图方块排成一列“图像词句”，直接交给通用文本阅读委员会（标准 Transformer 编码器）进行全员两两对话。起初委员会对“哪两块拼图在二维画布上挨着”毫无先验概念，样本少时容易死记硬背（过拟合）；但当阅片量扩大到千万乃至三亿级别后，委员会不仅能自行学出二维坐标与局部边缘感知，还能从最底层就跨整幅画面自由整合全局语义，摆脱固定窗口的束缚且更容易并行扩容。该类比的适用边界在于：它仅对应“硬编码局部归纳偏置 vs. 大规模数据驱动全局交互”的权衡，切块内部仍保留原始像素的二维裁剪结构，高分辨率微调仍需 2D 位置插值，且该比喻不涵盖 Pre-LN、GELU、Adam 高权重衰减及硬件矩阵乘效率等关键工程因素。

# Second Time

## 1.Introduction
原文 Section 1（Introduction）负责确立研究动机、诊断视觉自注意力难以大规模扩展的工程瓶颈，并提出全篇的核心实证命题：<font color="#ff0000">大规模训练可以压倒归纳偏置（large scale training trumps inductive bias）</font>。
- **NLP 缩放范式参照（第 1 段）**：以自注意力为核心的 Transformer（Vaswani et al., 2017）已成为 NLP 领域的主流模型，通用范式是先在大型文本语料上预训练，再在较小的特定任务数据集上微调（Devlin et al., 2019）。凭借高计算效率与良好可扩展性，NLP 已成功训练出参数量超过 100B 的超大模型（Brown et al., 2020; Lepikhin et al., 2020），且随模型与数据继续增长仍未出现性能饱和迹象。这一段落为全文提供了可迁移的目标蓝图：不仅追求精度，更看重现代硬件上的规模化扩展潜力。
- **CV 现状与既有视觉注意力的硬件瓶颈（第 2 段）**：在计算机视觉领域，卷积架构（LeCun et al., 1989; Krizhevsky et al., 2012; He et al., 2016）依然占据主导地位。受 NLP 启发，先前工作主要尝试两条路线：一是将 CNN 与自注意力结合（Wang et al., 2018; Carion et al., 2020），二是彻底用自注意力替代卷积（Ramachandran et al., 2019; Wang et al., 2020a）。作者指出后者的关键缺口：尽管这些专用注意力模式在理论上高效，却因注意力模式高度特化而尚未在现代硬件加速器上实现有效扩容。因此在大规模图像识别任务中，经典 ResNet 类架构仍是事实最优（Mahajan et al., 2018; Xie et al., 2020; Kolesnikov et al., 2020）。
- **最小改动切入方案（第 3 段）**：基于上述诊断，作者尝试以尽可能少的改动将标准 NLP Transformer 直接应用于图像：把图像切分为图像块（patches），将图像块的线性嵌入序列作为 Transformer 输入，像处理 NLP 词元（tokens / words）一样处理图像块，并以有监督方式训练图像分类模型。该设计直接瞄准“复用成熟高效 NLP 基础设施”的工程红利。
- **中等数据规模下的预期劣势与机制解释（第 4 段）**：作者坦承，在 ImageNet 等中等规模数据集上且不施加强正则化时，这类纯 Transformer 模型的精度比同等规模的 ResNet 低数个百分点（见 [Fig3 精读](#fig3)）。作者将这一现象归因于归纳偏置（inductive bias）的差异：Transformer 缺乏 CNN 与生俱来的平移等变性（translation equivariance）与局部性（locality），因此在训练数据不足时难以良好泛化。
- **大规模预训练触发反转与核心成果（第 5 段）**：当训练数据扩大至 14M–300M 图像（公开数据集 ImageNet-21k 或 Google 内部数据集 JFT-300M）后，格局发生逆转——大规模预训练压倒了人工设计的卷积归纳偏置，预训练后的 ViT 迁移到样本更少的下游任务时逼近或超越当时最优模型。具体指标上，最优模型达到 ImageNet 88.55%、ImageNet-ReaL 90.72%、CIFAR-100 94.55% 以及 VTAB 19 任务均值 77.63%（具体对照与算力成本见 [Table2 精读](#table2)）。需明确证据边界：上述最高指标均来自 JFT-300M 预训练的 ViT-H/14，且 ImageNet 指标额外采用了 518 高分辨率微调与 0.9999 系数 Polyak 平均（Section 4.1），并非无条件在公开数据集上即可直接复现。
- **本章要点与下节衔接**：Section 1 将问题从“如何设计更精巧的视觉局部注意力”重塑为“能否用标准全局 Transformer 配合大数据规模换取硬件友好性与缩放上限”，顺理成章引出 Section 2 对各类视觉注意力与大规模视觉预训练路线的系统梳理。

## 2.Related Work
原文 Section 2（Related Work）按六条技术脉络定位 ViT 的继承来源与实质差异，说明本文既非凭空造轮子，也并非对单一前作的简单微调。
- **NLP Transformer 与预训练-微调范式（第 1 段）**：回顾 Transformer 最初由 Vaswani et al. (2017) 提出用于机器翻译并主导 NLP，随后形成“大语料预训练 + 下游微调”范式，代表包括去噪自监督的 BERT（Devlin et al., 2019）与语言建模自回归的 GPT 系列（Radford et al., 2018; 2019; Brown et al., 2020）。ViT 直接沿用标准 Transformer 编码器与预训练-微调范式，但主力预训练目标转为大规模图像分类有监督学习（仅在 Section 4.6 初步探索类 BERT 的掩码块预测）。
- **面向图像像素的近似自注意力路线（第 2 段）**：若朴素地让图像中每个像素关注所有其他像素，计算量随像素总数呈二次方增长，无法扩展至真实图像尺寸。既有工作提出多类近似方案：仅在查询像素的局部邻域计算自注意力（Image Transformer，Parmar et al., 2018），进而用局部多头点积自注意力完全替换卷积（Hu et al., 2019; Ramachandran et al., 2019; Zhao et al., 2020）；采用可扩展全局稀疏近似（Sparse Transformers，Child et al., 2019）；按不同尺寸分块计算注意力（Weissenborn et al., 2019），极端情形下仅沿单一空间轴计算（Axial Attention，Ho et al., 2019; Wang et al., 2020a）。作者评价这些特化架构虽具潜力，但在硬件加速器上实现高效运行需要复杂工程优化。需区分作者评价与实验核实：Appendix D.6 在 TPUv3 上实测开源风格实现的 AxialResNet 确实非常缓慢，但作者在同一脚注中也承认，经过专门底层优化的实现或许能释放其速度，故该硬件劣势受具体实现与平台条件约束。
- **最接近前作：Cordonnier et al. (2020)（第 3 段）**：作者明确指出最相关的工作是 Cordonnier et al. (2020)，其同样从输入图像提取图像块并在其上施加完整全局自注意力。作者界定两项核心差异：其一，Cordonnier et al. 使用极小的 $2 \times 2$ 像素块，受序列长度平方代价限制只能处理低分辨率小图（如 CIFAR 级别），而 ViT 采用更大块尺寸（如 $16 \times 16$、$14 \times 14$、$32 \times 32$）从而直接处理中等分辨率图像（如 $224$ 至 $518$）；其二，本文进一步实证证明大规模预训练可让标准 Transformer 在主流视觉基准上追平甚至超越最先进 CNN。
- **CNN 与自注意力混合路线（第 4 段）**：梳理了将 CNN 与自注意力结合的广泛实践，包括用自注意力增强 CNN 特征图以服务分类（Bello et al., 2019），或在 CNN 输出之上叠加自注意力用于目标检测（Hu et al., 2018; Carion et al., 2020）、视频处理（Wang et al., 2018; Sun et al., 2019）、图像分类（Wu et al., 2020）、无监督物体发现（Locatello et al., 2020）以及图文多模态任务（Chen et al., 2020c; Lu et al., 2019; Li et al., 2019）。本文在 Section 3.1 也构造了 ResNet 特征图接 ViT 的混合基线用于控制变量缩放比较（见 [Fig5 精读](#fig5)）。
- **生成式像素 Transformer：iGPT（第 5 段）**：对比近期工作 image GPT（iGPT，Chen et al., 2020a），该模型先大幅降低图像分辨率与色彩空间，再在像素序列上以无监督生成目标训练 Transformer，随后通过微调或线性探测评估分类，在 ImageNet 上最高达到 72% 精度。与 iGPT 不同，ViT 直接在全色彩、常规分辨率的图像块上执行有监督预训练，避免了像素级分辨率与色深压缩损失；同时需注意二者预训练监督信号不同（无监督生成 vs. 大规模有监督），不能仅凭 72% 对 88.55% 归因于纯架构差异。
- **超越 ImageNet-1k 的大规模视觉预训练研究（第 6 段）**：将本文置于更大规模图像识别数据探索脉络之中，引用 Mahajan et al. (2018)、Touvron et al. (2019)、Xie et al. (2020) 等利用额外数据刷新 SOTA 的工作，以及 Sun et al. (2017) 对 CNN 随数据量缩放的研究，特别点出 Kolesnikov et al. (2020)（BiT）与 Djolonga et al. (2020) 在 ImageNet-21k 与 JFT-300M 上对 CNN 迁移学习的实证探索。本文聚焦完全相同的 ImageNet-21k 与 JFT-300M 数据集，但将底层骨干从 ResNet 替换为 Transformer，从而构成了可比性极强的跨架构对照。
- **本章要点与下节衔接**：Section 2 厘清了 ViT 的准确生态位——用中等尺寸切块规避像素级二次复杂度与特化注意力硬件难题，用千万至三亿级数据突破低归纳偏置局限；下文 Section 3 将展开完整的模型架构、公式定义与高分辨率微调机制。

## <font color="#ff0000">3.Method</font>
原文 Section 3（Method）总领模型设计原则，包含 Section 3.1（Vision Transformer，含归纳偏置剖析与混合架构变体）和 Section 3.2（Fine-tuning and Higher Resolution）。作者明确采取“尽可能紧贴原始 Transformer（Vaswani et al., 2017）”的极简策略，核心动机在于直接复用 NLP 社区高度成熟的可扩展架构与高效加速器实现。模型整体数据流见 [Fig1 精读](#fig1)。
- **Section 3.1 核心机制与全部正文公式六步推导**：标准 Transformer 接收一维词元嵌入序列，为处理二维图像，ViT 依次执行“规则切块展平 → 共享线性映射与分类词元拼接 → 叠加可学习 1D 位置嵌入 → 堆叠 $L$ 层 Pre-LN Transformer 编码器 → 取 `[class]` 词元输出做最终层归一化并接入分类头”。下面按出现顺序逐条对正文全部 5 条独立数学关系展开六步推导与核对。
- **正文无编号公式第 1 项（Section 3.1 行内，图像切块重排与序列长度定义）**：
$$
\mathbf{x} \in \mathbb{R}^{H \times W \times C} \mapsto \mathbf{x}_p \in \mathbb{R}^{N \times (P^2 \cdot C)}, \quad N = \frac{HW}{P^2}
$$
  1. **定位与目的**：出自 Section 3.1 第 1 段，对应 [Fig1 精读](#fig1) 最底层的图像切块操作，负责把三维张量形式的二维多通道图像转化为可供标准一维序列模型读取的矩阵输入，并决定整个编码器的有效序列长度 $N$。
  2. **直觉与变量定义**：将高 $H$、宽 $W$、通道数 $C$ 的输入图像 $\mathbf{x}$ 不重叠地切分为 $(P, P)$ 大小的网格块，每个块包含 $P \times P \times C$ 个原始像素值，将其拉平为长度为 $P^2 \cdot C$ 的一维行向量，按行优先（Appendix D.4 明确称为 raster order，即光栅顺序）排成 $N$ 行矩阵 $\mathbf{x}_p$。其中 $\mathbf{x}$ 为输入数据，$H, W, C$ 由数据分辨率与色彩通道决定，$P$ 为模型超参数（非可学习参数）。
  3. **性质与推导核验（定义式与元素守恒）**：假设 $H$ 和 $W$ 分别被 $P$ 整除，则纵向共有 $H/P$ 块、横向共有 $W/P$ 块，总块数为 $N = (H/P)\cdot(W/P) = HW/P^2$。重排前后标量总数严格守恒：$N \cdot (P^2 \cdot C) = (HW / P^2) \cdot P^2 \cdot C = HWC$，说明此步是无损坐标重排（reshape），不引入任何可训练权重，也不丢弃像素信息。
  4. **维度、边界条件与隐含假设**：公式隐含假设 $P$ 整除 $H$ 与 $W$（若不能整除，实际工程需裁剪或填充，正文未作规定）；由于 $N = HW / P^2$ 与块边长的平方成反比（Section 4.1 明确强调），例如在 $224 \times 224$ 预训练分辨率下，$P=32$ 对应 $N=49$，$P=16$ 对应 $N=196$，$P=14$ 对应 $N=256$；当高分辨率微调升至 $384 \times 384$ 时，$P=16$ 对应 $N=576$，而在 ImageNet 峰值微调 $518 \times 518$、$P=14$ 下，$N = (518/14)^2 = 37^2 = 1369$（以上为依据公式的示例数值）。
  5. **训练与推理中的作用**：切块粒度 $P$ 决定空间保留细节与自注意力计算量的核心权衡——缩小 $P$ 不明显增加骨干参数量，却使序列长度 $N$ 按 $1/P^2$ 激增、自注意力矩阵规模按 $1/P^4$ 增长，因此在 [Table1 精读](#table1) 同等参数骨架下，更小块尺寸往往带来更高精度与更高算力消耗。
  6. **结论关联与证据边界**：此步是正文明确声明的两处人工注入二维图像结构偏置之一（将二维空间邻近的 $P \times P$ 像素捆绑进同一词元），仅对规则网格图像成立；原文未在正文分析非正方形图像块或重叠切块的影响。
- **Eq. (1)（Section 3.1，块线性投影、`[class]` 词元拼接与 1D 位置嵌入叠加）**：
$$
\mathbf{z}_0 = [ \mathbf{x}_{\text{class}}; \, \mathbf{x}_p^1 \mathbf{E}; \, \mathbf{x}_p^2 \mathbf{E}; \cdots; \, \mathbf{x}_p^N \mathbf{E} ] + \mathbf{E}_{pos}, \quad \mathbf{E} \in \mathbb{R}^{(P^2 \cdot C) \times D}, \, \mathbf{E}_{pos} \in \mathbb{R}^{(N+1) \times D}
$$
  1. **定位与目的**：出自 Section 3.1 Eq. (1)，对应 [Fig1 精读](#fig1) 的 `Linear Projection of Flattened Patches` 与 `Patch + Position Embedding` 模块，负责将所有图像块统一投影到 Transformer 恒定隐维度 $D$，引入全局聚合锚点 `[class]` 词元，并注入位置信息以打破自注意力的置换不变性。
  2. **直觉与变量定义**：每个展平图像块 $\mathbf{x}_p^i \in \mathbb{R}^{1 \times (P^2 \cdot C)}$（$i = 1, \dots, N$）经共享可训练线性矩阵 $\mathbf{E} \in \mathbb{R}^{(P^2 \cdot C) \times D}$ 右乘后得到 $D$ 维块嵌入（patch embedding）；在其最前方纵向拼接一个独立可学习向量 $\mathbf{x}_{\text{class}} \in \mathbb{R}^{1 \times D}$（仿照 BERT 的 `[class]` 词元），构成 $(N+1) \times D$ 的序列矩阵；最后逐元素加上同样为可训练参数的 1D 位置嵌入矩阵 $\mathbf{E}_{pos} \in \mathbb{R}^{(N+1) \times D}$，得到编码器输入 $\mathbf{z}_0 \in \mathbb{R}^{(N+1) \times D}$。此处 $\mathbf{x}_p^i$ 为输入特征，$\mathbf{E}$、$\mathbf{x}_{\text{class}}$、$\mathbf{E}_{pos}$ 均为全阶段可训练参数。
  3. **逐步展开与等价性质（定义式与卷积等价性）**：Eq. (1) 中的分号 `;` 表示沿序列维（行方向）纵向堆叠，因此矩阵 $\mathbf{z}_0$ 的第 $0$ 行为 $\mathbf{x}_{\text{class}}$ 与 $\mathbf{E}_{pos}$ 第 $0$ 行之和，第 $i$ 行（$i = 1, \dots, N$）为 $\mathbf{x}_p^i \mathbf{E}$ 与 $\mathbf{E}_{pos}$ 第 $i$ 行之和。需要指出一处正文表述与公式的细微口径差异：Section 3.1 正文叙述“前置可学习嵌入（$\mathbf{z}_0^0 = \mathbf{x}_{\text{class}}$）”以说明第 $0$ 位来源，而 Eq. (1) 明确写出 $\mathbf{E}_{pos} \in \mathbb{R}^{(N+1) \times D}$ 覆盖全部 $N+1$ 行，与 [Fig1 精读](#fig1) 中为 `*` 词元同时标注位置编号 `0` 完全一致（可补推等价理解：在纯加法意义下，给独立自由参数 $\mathbf{x}_{\text{class}}$ 再加一个独立的第 $0$ 行自由参数 $\mathbf{E}_{pos}$ 并不会改变表达能力，只是在优化器权重衰减与初始化上多了一组参数叠加）。此外，对所有非重叠 $P \times P$ 块共享同一线性映射 $\mathbf{E} \in \mathbb{R}^{(P^2 \cdot C) \times D}$，在数学上严格等价于在输入图像 $\mathbf{x}$ 上施加卷积核尺寸为 $P \times P$、步长为 $P$、输入通道为 $C$、输出通道为 $D$ 的单层二维卷积，再将输出空间网格 $(H/P) \times (W/P)$ 按光栅序展平为 $N$ 个词元；这直接解释了 [Fig7 精读](#fig7) 左图为何能将 $\mathbf{E}$ 的主成分可视化为类 Gabor 与颜色拮抗滤波器。
  4. **维度、参数量与未明写细节核验**：矩阵乘维度 $(1 \times P^2 C) \cdot (P^2 C \times D) = 1 \times D$，堆叠 $1 + N$ 行得 $(N+1) \times D$，与 $\mathbf{E}_{pos}$ 形状严格匹配，全程光滑可微。该层参数量为 $P^2 C D + D + (N+1)D$（以 ViT-B/16、$224 \times 224$、$C=3$ 为例，仅约 $0.74\text{M}$，占总参数 $86\text{M}$ 不足 1%）。原文 Eq. (1) 未显式写出线性投影偏置项，也未写出小数据集训练时在“块嵌入加位置嵌入后直接施加 Dropout”的实现细节（后者补记于 Appendix B.1）。
  5. **训练与微调行为差异**：预训练时 $\mathbf{E}_{pos}$ 随机初始化，不带任何 2D 坐标先验，迫使模型完全从数据中学习块间空间关系；进入 Section 3.2 的高分辨率微调时，$N$ 增大导致预训练的 $\mathbf{E}_{pos}$ 行数不足，须把去除第 $0$ 位后的 $N$ 个位置向量还原为二维网格做 2D 插值后再与新序列相加。
  6. **结论关联与证据边界**：作者仅采用标准可学习 1D 位置嵌入，依据是 Appendix D.4 的 5-shot 消融实验显示 1D、2D 与相对位置编码性能几乎无差异，且 [Fig7 精读](#fig7) 中图显示 1D 位置嵌入能自发学出二维距离与行列拓扑；需注意该结论验证于粗粒度图像块网格（如 $14 \times 14$ 或 $7 \times 7$），不能直接外推至像素级序列或需要精确亚像素定位的密集预测任务。
- **Eq. (2)（Section 3.1，多头自注意力 Pre-LN 残差子块）**：
$$
\mathbf{z}'_\ell = \operatorname{MSA}(\operatorname{LN}(\mathbf{z}_{\ell-1})) + \mathbf{z}_{\ell-1}, \quad \ell = 1 \ldots L
$$
  1. **定位与目的**：出自 Section 3.1 Eq. (2)，对应 [Fig1 精读](#fig1) 右面板中重复 $L$ 次的编码器层前半部分，负责在不引入空间局部窗口限制的前提下完成全图 $N+1$ 个词元之间的全局信息交互。
  2. **直觉与变量定义**：输入为上一层输出 $\mathbf{z}_{\ell-1} \in \mathbb{R}^{(N+1) \times D}$（第 $1$ 层输入即为 Eq. (1) 的 $\mathbf{z}_0$）。先通过 $\operatorname{LN}(\cdot)$ 对每个词元自身的 $D$ 维特征分别做零均值、单位方差归一化（Pre-LN，遵循 Wang et al., 2019; Baevski & Auli, 2019），再送入多头自注意力模块 $\operatorname{MSA}(\cdot)$ 聚合全序列信息，最后与未经归一化的输入 $\mathbf{z}_{\ell-1}$ 相加形成残差输出 $\mathbf{z}'_\ell \in \mathbb{R}^{(N+1) \times D}$。每一层 $\ell \in \{1, \dots, L\}$ 拥有独立参数，不跨层共享。
  3. **逐步展开与复杂度推导（简引原文所指 Appendix A Eqs. (5)–(8)）**：Section 3.1 明确指示 $\operatorname{MSA}$ 的定义见 Appendix A。按 Appendix A 原文记号，对任意输入序列 $\mathbf{z} \in \mathbb{R}^{N \times D}$，单头自注意力 $\operatorname{SA}(\mathbf{z})$ 与 $k$ 头自注意力 $\operatorname{MSA}(\mathbf{z})$ 定义如下：
$$
[\mathbf{q}, \mathbf{k}, \mathbf{v}] = \mathbf{z}\mathbf{U}_{qkv}, \quad \mathbf{U}_{qkv} \in \mathbb{R}^{D \times 3D_h}
$$
$$
A = \operatorname{softmax}\left(\mathbf{q}\mathbf{k}^\top / \sqrt{D_h}\right), \quad A \in \mathbb{R}^{N \times N}
$$
$$
\operatorname{SA}(\mathbf{z}) = A\mathbf{v}
$$
$$
\operatorname{MSA}(\mathbf{z}) = [\operatorname{SA}_1(\mathbf{z}); \operatorname{SA}_2(\mathbf{z}); \cdots; \operatorname{SA}_k(\mathbf{z})]\,\mathbf{U}_{msa}, \quad \mathbf{U}_{msa} \in \mathbb{R}^{k \cdot D_h \times D}
$$
     将 Appendix A 代入 Eq. (2) 时需核清三处原文记号衔接：第一，Appendix A 以 $N$ 泛指通用序列长度，代入 Eq. (2) 时实际输入为 $\operatorname{LN}(\mathbf{z}_{\ell-1}) \in \mathbb{R}^{(N+1) \times D}$，故注意力矩阵实际形状为 $(N+1) \times (N+1)$；第二，Appendix A 原版 Eq. (8) 中右侧写作 $\operatorname{SA}_1(z)$（斜体 $z$）而左侧为粗体 $\mathbf{z}$，属原文排版细微不一致，语义上指向同一序列输入；第三，此处方括号内分号表示沿特征维度水平拼接为 $(N+1) \times (k \cdot D_h)$ 矩阵，不同于 Eq. (1) 中沿序列维度的纵向拼接。在单头内部，元素 $A_{ij}$ 由第 $i$ 个词元的查询 $\mathbf{q}^i$ 与第 $j$ 个词元的键 $\mathbf{k}^j$ 的缩放点积经行方向 $\operatorname{softmax}$ 得到，除以 $\sqrt{D_h}$ 用于避免高维点积方差随 $D_h$ 线性膨胀而导致 $\operatorname{softmax}$ 进入梯度饱和区；随后用行归一化的非负权重 $A$ 对所有值向量 $\mathbf{v}$ 加权求和。按 Appendix A 设定 $D_h = D/k$，则 $k$ 个头的参数总量恒为 $k \cdot (D \cdot 3 D_h) + (k D_h \cdot D) = 4 D^2$（不含偏置），与头数 $k$ 无关；单层矩阵乘运算量由两部分构成：线性投影部分为 $4(N+1)D^2$ 次乘加，注意力权重与加权聚合部分为 $2(N+1)^2 D$ 次乘加。将 $N = HW/P^2$ 代入可见，注意力核心项复杂度为 $O((HW/P^2)^2 D)$，相对图像边长呈双二次（bi-quadratic）增长，但因子 $1/P^4$（如 $16^4 = 65536$）使其在中等分辨率下大幅低于像素级自注意力。此外，Pre-LN 残差形式保证从深层到浅层始终存在未经归一化缩放阻断的恒等梯度通路，比原始 Vaswani et al. (2017) 的 Post-LN 更易稳定训练深层网络。
  4. **维度、归一化与未明写条件核验**：每行 $A_{i,\cdot}$ 满足非负且和为 $1$；Eq. (2) 不使用因果掩码，所有图像块与 `[class]` 词元双向全互联；原文公式未显式写出 $\operatorname{LN}$ 的可学习缩放/偏移参数、线性投影偏置项，以及小数据集训练时的输出 Dropout（Appendix B.1 特别说明 Dropout 不用于 qkv 投影之后，而用于其余稠密层之后）。
  5. **训练与推理中的作用**：$\operatorname{MSA}$ 是 ViT 编码器内唯一跨词元传递信息的模块，训练与推理执行相同双向全局注意力（推理关闭 Dropout）；由于不带局部卷积核限制，模型在最低层即具备全图长程依赖建模能力（实证见 [Fig7 精读](#fig7) 右图）。
  6. **结论关联与证据边界**：Eq. (2) 直接支撑作者“自注意力层全局化、不含卷积局部偏置”的架构判断；需注意理论上的 $(N+1)^2$ 复杂度并不直接等同于硬件实测耗时——Appendix D.5 在 TPUv3 上的计时表明，理论双二次增长仅在最大模型与最高分辨率处才刚刚显现。
- **Eq. (3)（Section 3.1，两层前馈 MLP Pre-LN 残差子块）**：
$$
\mathbf{z}_\ell = \operatorname{MLP}(\operatorname{LN}(\mathbf{z}'_\ell)) + \mathbf{z}'_\ell, \quad \ell = 1 \ldots L
$$
  1. **定位与目的**：出自 Section 3.1 Eq. (3)，对应 [Fig1 精读](#fig1) 右面板中编码器层后半部分，负责在 $\operatorname{MSA}$ 完成跨词元线性加权聚合之后，对每个词元的 $D$ 维表示施加逐词元非线性特征变换。
  2. **直觉与变量定义**：接收 Eq. (2) 的输出 $\mathbf{z}'_\ell \in \mathbb{R}^{(N+1) \times D}$，先做 Pre-LN 层归一化 $\operatorname{LN}(\mathbf{z}'_\ell)$，再逐行独立送入包含两层线性变换与 GELU 非线性激活的 $\operatorname{MLP}(\cdot)$，最后叠加残差 $\mathbf{z}'_\ell$ 得到第 $\ell$ 层最终输出 $\mathbf{z}_\ell \in \mathbb{R}^{(N+1) \times D}$。
  3. **逐步展开与等变性核验（定义式剖析）**：原文在 Section 3.1 未给 $\operatorname{MLP}$ 内部权重矩阵命名，仅说明其包含两层与 GELU 非线性；结合 [Table1 精读](#table1) 可核实各变体的隐藏层宽度（`MLP size`）统一设为 $4D$（Base $3072$、Large $4096$、Huge $5120$）。前向过程对序列中的每一个词元独立执行“$D \to 4D$ 线性升维 → 逐元素 GELU 激活 → $4D \to D$ 线性降维”，各词元共享同一组 MLP 权重且彼此无信息交换。由此可直接验证原文关于归纳偏置的精确论断：若输入图像块序列发生空间平移（不跨块边界的整块平移），每个块对应的 $\operatorname{MLP}$ 输出随之做完全相同的平移，且变换仅依赖该块自身特征，因此 <font color="#ff0000">在 ViT 中唯有 MLP 层具备局部性与平移等变性</font>。从参数与算力占比看，单层 MLP 权重数约为 $2 \cdot D \cdot 4D = 8D^2$（不含偏置），是单层 MSA 权重数 $4D^2$ 的两倍，占编码器主体参数量的三分之二，单层乘加量约为 $8(N+1)D^2$。
  4. **维度、光滑性与隐含设定核验**：输入输出维度恒为 $(N+1) \times D$，满足层间恒等残差叠加要求；GELU 处处光滑可微，与 BERT 保持一致；正文未在 Eq. (3) 中显式限定隐藏倍率为 $4$（需从 Table 1 核实，且 Appendix D.2 消融实验中也曾测试过 $D=1024$ 搭配 $2048$ 即 $2\times$ 的配置）。
  5. **训练与推理中的作用**：在堆叠 $L$ 层中，Eq. (2) 的全局词元混合与 Eq. (3) 的逐词元通道非线性交替作用；训练时小数据配置下在两层稠密层后施加 Dropout（Appendix B.1），推理时关闭。
  6. **结论关联与证据边界**：Eq. (3) 是 ViT 计算密度高且在 TPU/GPU 上硬件利用率优异的关键原因之一（大量规则的大矩阵乘法）；至于提升 MLP 宽度与增加深度或缩小块尺寸的相对收益，正文未展开，由 Appendix D.2 消融结果补充。
- **Eq. (4)（Section 3.1，编码器最终图像表示提取）**：
$$
\mathbf{y} = \operatorname{LN}(\mathbf{z}_L^0)
$$
  1. **定位与目的**：出自 Section 3.1 Eq. (4)，充当 $L$ 层 Transformer 编码器与下游分类头之间的表示接口，从末层所有 $N+1$ 个词元状态中抽取唯一全局图像向量 $\mathbf{y}$。
  2. **直觉与变量定义**：$\mathbf{z}_L^0 \in \mathbb{R}^D$ 表示第 $L$ 层编码器输出矩阵 $\mathbf{z}_L \in \mathbb{R}^{(N+1) \times D}$ 中索引为 $0$ 的那一行，即前置 `[class]` 词元历经 $L$ 层全图交互后汇聚而成的最终状态；对其施加一次 $\operatorname{LN}(\cdot)$ 即得到图像表示 $\mathbf{y} \in \mathbb{R}^D$。
  3. **结构推导与分类头衔接**：在 Pre-LN 编码器架构（Eqs. (2)–(3)）下，末层输出 $\mathbf{z}_L$ 等于初始嵌入 $\mathbf{z}_0$ 加上 $L$ 组未再经层归一化的 MSA 与 MLP 残差增量之和，其范数随深度 $L$ 增长可能发生漂移，因此必须在送入分类头前额外执行一次最终层归一化 $\operatorname{LN}(\mathbf{z}_L^0)$ 以规范特征尺度。随后在预训练与微调两阶段挂载不同分类头：预训练阶段挂载含单个隐藏层的 MLP 分类头（Appendix D.3 补充该隐藏层采用 $\tanh$ 激活）；下游微调阶段则移除整个预训练分类头，改为直接接一个零初始化的 $D \times K$ 单层前馈线性层（Section 3.2）。
  4. **维度与图文一致性核验**：输入 $\mathbf{z}_L^0$ 与输出 $\mathbf{y}$ 均为 $D$ 维向量。核对图文可见两处细节：其一，[Fig1 精读](#fig1) 左面板将 `MLP Head` 直接连在 `Transformer Encoder` 第 0 位输出上，未单独绘出 Eq. (4) 的最终 `Norm` 方框；其二，Section 3.1 正文文字称分类头接在 $\mathbf{z}_L^0$ 上，而 Eq. (4) 明确经 $\operatorname{LN}(\mathbf{z}_L^0)$ 得到 $\mathbf{y}$ 后再进入分类头。此外，其余 $N$ 个图像块输出 $\mathbf{z}_L^1, \dots, \mathbf{z}_L^N$ 在标准分类任务中不直接进入分类头，仅在编码器内部向第 $0$ 位传递信息（在 Appendix B.1.2 的自监督掩码块预测中，则改用各受损图像块自身的末层表示做颜色预测）。
  5. **训练、微调与少样本评测中的作用**：在预训练与微调中，$\mathbf{y}$ 经分类头输出类别预测并端到端反传更新全部参数；在 Section 4.1 的少样本线性评测中，冻结编码器并提取训练子集图像的表示 $\mathbf{y}$，通过闭式解求解正则化最小二乘回归将其映射至 $\{-1, 1\}^K$ 目标向量，用于快速在线评估表示质量（见 [Fig4 精读](#fig4)）。
  6. **结论关联与证据边界**：采用 `[class]` 词元并非 ViT 性能成立的必要前提——Appendix D.3 对比了直接对所有图像块输出做全局平均池化（GAP）接线性分类器的方案，发现其早期表现差并非 GAP 或缺少 `[class]` 词元所致，而是需要不同的学习率，调准学习率后二者表现相当。这说明 Eq. (4) 主要是为了保持与 BERT 的架构一致性。
- **归纳偏置对比（Section 3.1 `Inductive bias` 小段）**：作者将 ViT 与 CNN 的本质差异归结为归纳偏置的注入位置与强度。在 CNN 中，局部性（locality）、二维邻域结构（two-dimensional neighborhood structure）与平移等变性（translation equivariance）被硬编码进全网络每一层；而在 ViT 中，只有 MLP 层具备局部性与平移等变性，自注意力层则是全局的。二维邻域结构的使用被压至极低，仅出现在两处：模型开端的图像切块，以及高分辨率微调时对位置嵌入的二维调整。除此之外，初始化时的 1D 位置嵌入不携带任何二维空间信息，块与块之间的所有空间关系必须完全从训练数据中学得。这一机制分析直接解释了后续小数据过拟合与大数据反超的双面表现（[Fig3 精读](#fig3)、[Fig4 精读](#fig4)）。
- **混合架构变体（Section 3.1 `Hybrid Architecture` 小段）**：作为直接切分原始像素的替代方案，输入序列也可从 CNN 中间特征图构建——将 Eq. (1) 中的块投影矩阵 $\mathbf{E}$ 应用于从 CNN 特征图提取的块。一个重要特例是特征图块空间尺寸取 $1 \times 1$，此时只需将 CNN 特征图的空间维度展平并线性投影到 $D$ 维，再照常拼接 $\mathbf{x}_{\text{class}}$ 并叠加 $\mathbf{E}_{pos}$。在实验章中（Section 4.1、Section 4.4），作者使用修改后的 ResNet50（GN + 权重标准化）输出特征图构建混合模型，并在 [Fig5 精读](#fig5) 中验证混合架构在低算力预算下占优但在大算力下优势消失。
- **Section 3.2 微调与高分辨率适配（Fine-tuning and Higher Resolution）**：
  - **分类头替换策略**：遵循“大数据集预训练 → 较小下游任务微调”范式时，移除预训练预测头（含隐藏层的两层 MLP），在 $\mathbf{y}$ 后接一个零初始化的 $D \times K$ 前馈线性层（$K$ 为下游类别数）。作者在 Appendix B.1.1 补充，移除整个两层头并替换为单层零初始化线性层，比仅重新初始化最后一层略微更稳健（从优化机制看，零初始化保证微调初期各下游类别输出 logits 均等，避免随机分类头产生的剧烈初期梯度破坏预训练骨干表征）。
  - **高分辨率微调与 2D 位置嵌入插值**：沿用 Touvron et al. (2019) 与 Kolesnikov et al. (2020) 的经验，在高于预训练分辨率的输入上进行微调往往显著有益。ViT 在提高输入图像分辨率时保持图像块尺寸 $(P, P)$ 不变，从而自然产生更长的有效序列长度 $N = HW/P^2$。由于编码器内全部投影与 MLP 权重均按词元共享，ViT 在显存允许范围内可处理任意长度序列，唯独预训练得到的 $\mathbf{E}_{pos}$ 长度与新序列不匹配且语义位置错位。因此作者按预训练位置嵌入在原图中的二维坐标对其执行 <font color="#ff0000">2D 插值</font>（正文未指明具体插值核如双线性或双三次，亦未对 `[class]` 词元位置向量单独写公式，显然仅对 $N$ 个空间块位置向量做二维网格插值）。作者在段末再次收束边界：这种分辨率插值调整与开端的图像切块，是全模型唯二手工注入图像 2D 结构归纳偏置的环节。
- **本章要点与下节衔接**：Section 3 以极简的 4 条主公式（加行内长度定义）完成了纯视觉 Transformer 与混合变体的全部建模，并明确划分了“仅两处 2D 手工偏置”与“其余空间关系靠数据自学习”的理论边界；下文集中展开正文全部 9 项图表（含架构总览与实验章全部核心实证图表）的六步深度解析。

## 4.Figure & Table
本节按原文版面出现顺序对正文全部 9 项图表（含 Section 3 架构总览图与 Section 4 实验章全部 2 张表和 6 张图）执行六步详解，并逐项核对子图、脚注、轴尺度与正文论述一致性。全篇选取 [Fig1 精读](#fig1) 作为最核心图示标红。
<a id="fig1"></a>
#### <font color="#ff0000">Fig1:</font>
- **位置与目的**：位于 Section 3（Method）开篇，原题名为 *Model overview*，旨在直观回答“标准 NLP Transformer 如何在近乎不改内部结构的前提下直接处理二维图像并完成分类”。
- **选择作为全篇核心图的理由与回看重点**：<font color="#ff0000">Fig1 是全篇唯一完整串联研究问题、核心建模机制与公式 Eq. (1)–(4) 的架构总图</font>，清晰呈现了“二维切块序列化 → 叠加 1D 位置编码与 `[class]` 词元 → $L$ 层 Pre-LN 全局编码 → 单词元分类输出”的端到端通路。回看本图应重点核对三处细节：其一，位置编码与图像块嵌入是逐元素相加而非拼接；其二，编码器右面板将 `Norm` 置于 `Multi-Head Attention` 和 `MLP` 之前（Pre-LN）；其三，只有第 0 位 `[class]` 词元输出送入 `MLP Head`。
- **读法与双面板逐项展开**：全图以居中竖直虚线分为左右两面板。
  - **左面板（`Vision Transformer (ViT)`）**：自下而上依次为：左下角示例建筑风景图被切分为 $3 \times 3$ 共 $9$ 个正方形图像块（$N = 9$ 的教学示意）并向右展成一维光栅序列；浅粉色横框 `Linear Projection of Flattened Patches` 表示共享线性投影矩阵 $\mathbf{E}$；上方 `Patch + Position Embedding` 区域列出 10 个词元，其中紫色带数字 `0`–`9` 的胶囊块表示 $\mathbf{E}_{pos}$，最左侧带星号（`*`）的浅粉块标注释为 `Extra learnable [class] embedding`（$\mathbf{x}_{\text{class}}$），与 `0` 配对表明分类词元同样叠加第 0 位位置嵌入，视觉并排表示逐元素相加；10 条向上箭头全部进入灰色大框 `Transformer Encoder`；离开编码器后，仅最左侧第 0 位输出连向橙色 `MLP Head`，其余 9 个图像块位置上方无连出线；`MLP Head` 向左指向圆角类别输出框 `Class`（`Bird`、`Ball`、`Car`、`...`）。
  - **右面板（`Transformer Encoder`）**：底部粉框 `Embedded Patches` 输入重复 $L\times$ 的灰色编码器块；第一条残差支路在首个黄色 `Norm` 之前分叉，主支路经 `Norm` 分出三条平行箭头（直观暗示由同一归一化表示映射出查询、键、值）进入绿色 `Multi-Head Attention`，再于 `+` 号圆圈与残差相加；第二条残差支路在第一个 `+` 之后、第二个黄色 `Norm` 之前分叉，主支路经 `Norm` 与蓝色 `MLP` 后于第二个 `+` 号圆圈汇总输出。图注声明编码器画法受 Vaswani et al. (2017) 启发。
- **关键机制核查与图文差异**：右面板严格体现 Pre-LN 残差结构，区别于 Vaswani et al. (2017) 原论文的 Post-LN。核对正文发现两处图示简化：第一，左面板未绘出 Eq. (4) 中位于 `Transformer Encoder` 输出与 `MLP Head` 之间的最终 $\operatorname{LN}(\mathbf{z}_L^0)$；第二，图中统一标为 `MLP Head`，未区分预训练时的单隐藏层 MLP 与 Section 3.2 微调时的单层零初始化线性层，也未标示小数据训练时加在稠密层与嵌入后的 Dropout（Appendix B.1）。
- **结论与边界**：Fig1 完整支撑“除切块外直接复用标准 Transformer 编码器”的架构表述，但不展示多头拆分内部计算（见 Appendix A）及高分辨率微调的 2D 位置嵌入插值过程。
<a id="table1"></a>
#### Table1:
- **位置与目的**：位于 Section 4.1（Setup），原题名为 *Details of Vision Transformer model variants*，用于界定全文实验所用的三档 ViT 模型规模基准，明确其与 NLP 中 BERT 配置的直接对应关系。
- **读法与行列含义**：共 6 列，依次为模型名称（`Model`）、编码器层数（`Layers`，$L$）、隐向量维度（`Hidden size D`）、前馈层隐藏宽度（`MLP size`）、注意力头数（`Heads`，$k$）与参数量（`Params`，单位百万 `M`）；无合并单元格或脚注。
- **逐行展开与隐藏推算**：
  - `ViT-Base`：$12$ 层、$D = 768$、MLP 宽度 $3072$（$= 4D$）、$12$ 头（由 Appendix A 的 $D_h = D/k$ 得单头维度 $64$）、参数量 $86\text{M}$，直接沿用 BERT-Base 骨架。
  - `ViT-Large`：$24$ 层、$D = 1024$、MLP 宽度 $4096$（$= 4D$）、$16$ 头（单头维度 $64$）、参数量 $307\text{M}$，直接沿用 BERT-Large 骨架。
  - `ViT-Huge`：$32$ 层、$D = 1280$、MLP 宽度 $5120$（$= 4D$）、$16$ 头（单头维度升至 $80$）、参数量 $632\text{M}$，为本文在 BERT-Large 基础上新增的更大规模档位。
- **关键规律与缺失设定**：三档变体均严格保持 `MLP size` 等于 $4D$；从 Base 到 Large 再到 Huge，参数量大致按 $3.6\times$ 与 $2.1\times$ 阶梯增长（层数同步从 12 增至 24、32）。需要注意 Table 1 并未列出图像块尺寸 $P$（正文约定用简记如 `ViT-L/16` 标示 Large 骨架配 $16 \times 16$ 块），因此表中 `Params` 虽与具体块尺寸及分类头有微小出入（如投影矩阵 $\mathbf{E}$ 仅约百万级参数），但表格未注明该统计所对应的具体 $P$ 值与分辨率；此外，Section 4.3 的 Fig4 还额外使用了一个未入本表的缩半变体 `ViT-b/32`（将 ViT-B 所有隐藏维度减半）。
- **正文对应与边界**：Section 4.1 特别提醒，Transformer 序列长度 $N = HW/P^2$ 与块尺寸平方成反比，因此相同骨架参数量下，块越小的变体计算量越大——这也说明仅看 Table 1 的 `Params` 无法衡量实际算力需求，必须结合 [Fig5 精读](#fig5) 的总预训练 FLOPs 评估。
<a id="table2"></a>
#### Table2:
- **位置与目的**：位于 Section 4.2（Comparison to State of the Art），原题名为 *Comparison with state of the art on popular image classification benchmarks*，用于检验 ViT 最大模型在主流图像分类迁移基准上能否在更低预训练算力下追平或超越当时最先进 CNN。
- **读法与比较协议**：共 5 个模型列——本文三项 `Ours-JFT (ViT-H/14)`、`Ours-JFT (ViT-L/16)`、`Ours-I21k (ViT-L/16)`，与两项 CNN 强基线 `BiT-L (ResNet152x4)`（在 JFT-300M 上有监督预训练）及 `Noisy Student (EfficientNet-L2)`（在 ImageNet 与去标签 JFT-300M 上半监督自训练）。前 7 行为下游微调准确率（单位 `%`，报告 3 次微调运行的均值 $\pm$ 标准差，粗体标示同行最高值；`−` 表示未报告结果），末行 `TPUv3-core-days` 为预训练总算力（所用 TPU v3 核心数乘训练天数，每芯片 2 核）。脚注 `*` 注明 Noisy Student 在 ImageNet 上 `88.4/88.5*` 中略高一档的 $88.5\%$ 来自 Touvron et al. (2020)。
- **逐组展开**：
  - **大型通用识别（ImageNet 与 ImageNet ReaL）**：`Ours-JFT (ViT-H/14)` 以 **88.55 ± 0.04** 与 **90.72 ± 0.05** 居首，小幅超过 `Noisy Student`（`88.4/88.5*` 与 `90.55`）及 `BiT-L`（87.54 ± 0.02 与 90.54）；`Ours-JFT (ViT-L/16)` 在 ImageNet 上达到 87.76 ± 0.03（高于 BiT-L 0.22 个百分点），在 ImageNet ReaL 上为 90.54 ± 0.03（与 BiT-L 的 90.54 持平）；公开数据预训练的 `Ours-I21k (ViT-L/16)` 为 85.30 ± 0.02 与 88.62 ± 0.05。
  - **中小规模细粒度与标准分类（CIFAR-10 / CIFAR-100 / Pets / Flowers-102）**：`ViT-H/14` 在 CIFAR-10（**99.50 ± 0.06**）、CIFAR-100（**94.55 ± 0.04**）和 Oxford-IIIT Pets（**97.56 ± 0.03**）上全部领跑；例外出现在 Oxford Flowers-102，规模较小的 `Ours-JFT (ViT-L/16)` 以 **99.74 ± 0.00** 微弱领先 `ViT-H/14`（99.68 ± 0.02），反映在样本少且精度近饱和的数据集上继续扩容收益有限。公开预训练的 `Ours-I21k (ViT-L/16)` 在 CIFAR-10（99.15）与 Flowers-102（99.61）上非常接近 JFT 模型，但在 Pets（94.67 vs 97.32）上仍有明显差距。
  - **低样本多领域迁移（VTAB 19 tasks）**：`ViT-H/14` 取得 **77.63 ± 0.23**，高出 `BiT-L`（76.29 ± 1.70）1.34 个百分点且方差显著更小；`Ours-JFT (ViT-L/16)` 为 76.28 ± 0.46，均值比 BiT-L 低 0.01 个百分点（处于误差带内），但稳定性明显更高（标准差 0.46 vs 1.70）。
  - **预训练算力（`TPUv3-core-days`）**：`Ours-I21k (ViT-L/16)` 仅需 `0.23k`（正文说明用标准 8 核云 TPUv3 约 30 天即可完成），`Ours-JFT (ViT-L/16)` 为 `0.68k`，`Ours-JFT (ViT-H/14)` 为 `2.5k`；相比之下 `BiT-L` 消耗 `9.9k`（约为 ViT-H/14 的 $4\times$、ViT-L/16 的 $14.6\times$），`Noisy Student` 消耗 `12.3k`（约为 ViT-H/14 的 $4.9\times$）。
- **异常观察与正文口径核对**：核对正文 Section 4.2 发现一处轻微过誉表述——正文称 JFT 预训练的 `ViT-L/16` 在“所有任务（on all tasks）”上均超越 `BiT-L`，但查核 Table 2 实测数字，`ViT-L/16` 在 ImageNet ReaL 上与 `BiT-L` 完全打平（90.54 vs 90.54），在 VTAB 上均值反低 0.01 个百分点（76.28 vs 76.29），严格全胜 `BiT-L` 的是 `ViT-H/14`（全部 7 项均值均更高）。此外，Noisy Student 在 5 个下游基准上无报告值（`−`），BiT-L 与 Noisy Student 在 ImageNet ReaL 上未报告标准差。
- **结论与边界**：Table 2 有力证明在 JFT-300M 预训练条件下，ViT 可用显著更低的 TPUv3 预训练核心天数刷新多项分类基准 SOTA。但需严格区分两组混杂条件：其一，Table 2 中 ImageNet 结果使用了比默认 384 更高的微调分辨率（ViT-L/16 用 512，ViT-H/14 用 518）及 0.9999 系数 Polyak 平均（Section 4.1）；其二，作者在 Section 4.2 主动承认不同文献基线的优化器、权重衰减与训练步数不尽相同，因此纯架构算力效率须以 Section 4.4 控制变量研究（[Fig5 精读](#fig5)）为准。
<a id="fig2"></a>
#### Fig2:
- **位置与目的**：位于 Section 4.2，原题名为 *Breakdown of VTAB performance in Natural, Specialized, and Structured task groups*，旨在拆解 Table 2 中 VTAB 19 项低样本任务（每任务仅 1000 张训练图）在不同视觉域上的表现来源，验证 ViT 的优势是否局限于自然图像。
- **读法与坐标核查**：横向并排 4 个分组柱状子图，共用顶部图例，依次为蓝色 `ViT-H/14`、紫粉色 `BiT-L (R152x4)`、蓝绿色 `VIVI-Ex-100% (R50x3)`（ImageNet 与 YouTube 联合训练的 ResNet）和棕黄色 `S4L (R50x1)`（ImageNet 有监督加半监督 ResNet）。<font color="#ff0000">需特别留意纵轴截断与刻度差异</font>：四个子图纵轴均为准确率（`Accuracy [%]`），但下界与跨度完全不同——总图 65–80%，Natural 70–90%，Specialized 80–90%（刻度标为非均匀的 `80, 82, 85, 88`），Structured 50–70%；顶部图例条略微遮挡后三个子图的顶端边框线，且柱顶均未绘制误差棒。
- **逐子图展开**：
  - **`VTAB (19 tasks)` 总览**：`ViT-H/14`（约 77.6%，精确值 77.63%）居首，领先 `BiT-L`（约 76.3%，精确值 76.29%），大幅拉开 `VIVI-Ex-100%`（约 70.4%）与 `S4L`（约 67.5%）。
  - **`Natural (7 tasks)` 自然图像子组**（如 CIFAR、Pets 等）：`ViT-H/14`（约 86.7%）高于 `BiT-L`（约 85.5%），两者均大幅领先 `S4L`（约 73%）与 `VIVI-Ex-100%`（约 72%）。
  - **`Specialized (4 tasks)` 专业影像子组**（医学与卫星影像）：`ViT-H/14`（约 87.0%）与 `BiT-L`（约 86.8%）几乎并驾齐驱，均明显高于 `VIVI-Ex-100%`（约 83.4%）与 `S4L`（约 82.9%）。
  - **`Structured (8 tasks)` 结构化几何理解子组**（如定位、计数、距离估计）：`ViT-H/14`（约 65.0%）取得四个子组中对 `BiT-L`（约 62.7%）最突出的相对领先，`VIVI-Ex-100%`（约 62.2%）紧随 `BiT-L`，而 `S4L` 落后明显（约 54.6%）。
- **趋势、异常与正文对应**：正文精准概括为 `ViT-H/14` 在 Natural 和 Structured 上优于 `BiT-R152x4` 与其余基线、在 Specialized 上前两名相近。一个易被忽略的细节是：在 Natural 子组中 `S4L` 略高于 `VIVI-Ex-100%`，但在 Specialized 与 Structured 中 `VIVI-Ex-100%` 反超明显；此外，Structured 组中几何定位类任务往往被认为高度依赖 CNN 的空间偏置，ViT 在该组反获最大优势，说明大规模预训练后的全局自注意力能够有效支持几何关系推理（具体单任务分解留于 Appendix Table 9）。
- **结论与边界**：Fig2 证明 `ViT-H/14` 的低样本迁移优势覆盖自然图像与结构化几何任务，并未因缺乏卷积结构而在几何类任务中崩塌；但四类对比模型使用了截然不同的预训练数据（JFT-300M、ImageNet+YouTube、ImageNet）与不同骨干容量，因此 Fig2 反映系统级对比结果，且未展示重复运行的方差范围。
<a id="fig3"></a>
#### Fig3:
- **位置与目的**：位于 Section 4.3（Pre-training Data Requirements），原题名为 *Transfer to ImageNet*，用于直接回答全篇最核心的质疑：归纳偏置远弱于 ResNet 的 ViT，究竟需要多大规模的预训练数据才能反超 CNN，以及不同大小 ViT 模型间何时出现规模反转。
- **读法**：横轴为离散的三档递增预训练数据集——`ImageNet`（1.3M）、`ImageNet-21k`（14M）、`JFT-300M`（303M）；纵轴为微调至 ImageNet 后的 `ImageNet Top1 Accuracy [%]`（范围 70–90%）。灰色阴影带由上下两条带灰方块的折线界定，表示不同尺寸 `BiT` ResNet 模型所覆盖的性能区间；彩色圆点对应 5 个 ViT 变体，圆点半径随模型容量与序列粒度增大而变大，依次为小蓝点 `ViT-B/32`、粉点 `ViT-B/16`、绿点 `ViT-L/32`、大天蓝点 `ViT-L/16` 和最大橙点 `ViT-H/14`。预训练于小数据集时作者对权重衰减、Dropout 和标签平滑三项基础正则超参进行了调优；正文脚注 2 说明 ImageNet 预训练模型也在 ImageNet 上再次高分辨率微调（384 分辨率，不含 Table 2 的 512/518 与 Polyak 平均）。
- **逐档展开与交叉验证**：
  - **`ImageNet`（1.3M）档**：`BiT` 阴影带位于约 76.8%–81.3%。所有 ViT 均低于 BiT 上界，且出现明显“大模型反倒更差”现象：`ViT-B/16`（77.91%，落于 BiT 区间偏下部）高于 `ViT-L/16`（76.53%），`ViT-B/32`（73.38%）高于 `ViT-L/32`（71.16%）；`ViT-H/14` 在此档未绘制（Appendix Table 5 亦记为缺失 `-`）。
  - **`ImageNet-21k`（14M）档**：`BiT` 阴影带升至约 80.0%–85.2%。ViT 整体大幅跃升并追平 BiT 上界：`ViT-L/16`（85.15%）与 `ViT-B/16`（83.97%）反超至区间最上部，`ViT-B/32`（81.28%）与 `ViT-L/32`（80.99%）也已位于阴影带内部（此时 Base 与 Large 性能大体持平；Appendix Table 5 中 `ViT-H/14` 为 85.13%，图中与大号天蓝点 `ViT-L/16` 高度重合或未显露）。
  - **`JFT-300M`（303M）档**：`BiT` 阴影带上下界约为 79.0%–87.9%。更大 ViT 模型的规模红利全面释放：`ViT-H/14`（88.04%）跃居 BiT 阴影带上界之上，`ViT-L/16`（87.12%）紧贴 BiT 上界，且 `ViT-L/32`（84.37%）反超 `ViT-B/16`（84.15%），完全扭转了小数据时的强弱排序。
- **关键异常与正文对应**：视觉与 Appendix Table 5 交叉核对暴露出两项正文未强调的细微现象：其一，最小容量粗切块的 `ViT-B/32` 从 ImageNet-21k（81.28%）切换至 JFT-300M（80.73%）时精度反降约 0.55 个百分点（BiT 下界同样略降），同时 `ViT-B/16` 仅微升 0.18 个百分点——这说明当数据域从 ImageNet 超集（ImageNet-21k）转为跨分布的 JFT-300M 时，小容量模型既受限于表达容量，又受限于 JFT 上更短的训练轮数（7 epochs vs 90 epochs），只有 Large/Huge 模型才显著吃下 300M 数据红利；其二，块尺寸从 32 缩小到 16 在三档数据上都带来约 3–5 个百分点的稳定收益。
- **结论与边界**：Fig3 实证确立了“14M 是 ViT 追平同级 ResNet 的门槛，300M 才充分释放 Large/Huge 扩容收益”的核心规律；但因三个数据集在类别体系、图像域分布和正则化超参上同时变化，单凭 Fig3 尚无法完全剥离正则化与数据分布混杂因素，需要紧接着看控制同一数据分布与同一超参的 [Fig4 精读](#fig4)。
<a id="fig4"></a>
#### Fig4:
- **位置与目的**：位于 Section 4.3 右上方，原题名为 *Linear few-shot evaluation on ImageNet versus pre-training size*，旨在严格控制数据分布与训练超参（不在小子集上增加额外正则化），通过同一 JFT 数据集的随机子采样直接探测 ViT 与 ResNet 的内在样本效率与过拟合差异。
- **读法**：横轴为对数坐标的 `Number of JFT pre-training samples`，刻度标示 `10 M`、`30 M`、`100 M`、`300 M`（正文精确指出四个采样点为随机子集 `9M`、`30M`、`90M` 与全量 `300M`，故左起第 1、3 个点略偏于 `10 M`、`100 M` 刻度左侧）；纵轴为 `Linear 5-shot ImageNet Top1 [%]`（范围约 28–74%，通过冻结表示上的闭式正则化最小二乘回归计算，采用验证集早停）。6 条折线包括 2 条灰方块 BiT ResNet 基线（浅灰 `ResNet50x1 (BiT)`、深灰 `ResNet152x2 (BiT)`）和 4 条彩圆 ViT 曲线（天蓝 `ViT-L/16`、绿 `ViT-L/32`、深蓝 `ViT-B/32`、橄榄黄 `ViT-b/32`，图注定义 `ViT-b` 为将 `ViT-B` 所有隐藏维度减半的缩小版）。
- **逐组展开与交汇点**：
  - **高算力组对照（`ViT-L/16` vs `ResNet152x2 (BiT)`）**：在 9M 子集上，`ResNet152x2`（约 52.8%）大幅领先 `ViT-L/16`（约 42.0%，甚至低于小得多的 `ResNet50x1` 的 47.9%）；升至 30M 时 `ResNet152x2` 跳升至约 66.8% 后即趋于平缓（90M 约 69.0%、300M 约 69.4%）；而 `ViT-L/16` 持续陡峭爬升（30M 约 57.8%），在 **90M 处实现反超**（约 70.1% vs 69.0%）并在 300M 达约 71.5%，且曲线斜率仍略高于 ResNet。
  - **中等算力组对照（`ViT-B/32`、`ViT-L/32` vs `ResNet50x1 (BiT)`）**：`ResNet50x1` 在 9M 起步约 47.9% 随后迅速进入平台期（30M 约 50.7%、90M 约 51.8%、300M 约 52.0%）；速度略快于 ResNet50 的 `ViT-B/32` 在 9M 严重落后（约 38.0%），但到 **30M 时即已反超 `ResNet50x1`**（约 52.8% vs 50.7%），并在 90M/300M 稳居约 54.8%/55.3%。`ViT-L/32` 在 9M 垫底（约 36.1%，过拟合最重），但在 30M 反超 `ResNet50x1` 与 `ViT-B/32`（约 53.7%），到 300M 攀升至约 65.4%。
  - **极小容量对照（`ViT-b/32`）**：在 9M 起步约 37.0%，此后随数据扩大 33 倍至 300M 仅缓升至约 42.0%，全程远低于 `ResNet50x1`。
- **趋势、异常与正文核对**：图中有两项突出洞察：第一，模型容量越大、ViT 在 9M 处的过拟合越明显，但在 30M→300M 区间斜率越陡；反之 `ViT-b/32` 证明并非只要数据够大任意 ViT 都能反超 CNN——当隐藏维度过小时模型容量本身构成硬瓶颈。第二，细核正文表述可见小幅保守：正文举例称 `ViT-B/32` 在 9M 远差于 `ResNet50`、在 `90M+` 更好，而从曲线实测位置看，`ViT-B/32` 早在 30M 子集上就已超过 `ResNet50x1` 约 2 个百分点。
- **结论与边界**：Fig4 在剥离正则化调优与数据域变化后，直接证实卷积归纳偏置在小数据区（≤30M）显著抑制过拟合、但在大数据区（≥90M）导致 ResNet 更早遭遇平台期；局限在于纵轴为 5-shot 线性探测精度而非端到端全量微调精度，且未画出多次采样的误差带。
<a id="fig5"></a>
#### Fig5:
- **位置与目的**：位于 Section 4.3–4.4 之间（正文讨论于 Section 4.4 Scaling Study），原题名为 *Performance versus pre-training compute for different architectures: Vision Transformers, ResNets, and hybrids*，用于在排除数据量瓶颈（全在 JFT-300M 上预训练）和训练方案差异的前提下，建立三种架构族的严格“性能-预训练算力”帕累托前沿对照。
- **读法与模型清单**：左右两幅并排散点图共享对数横轴 `Total pre-training compute [exaFLOPs]`（刻度 $10^2$、$10^3$，覆盖约 50 至 4262 exaFLOPs），纵轴为微调迁移准确率 `Transfer accuracy [%]`（左图 `Average-5` 为 ImageNet、CIFAR-10、CIFAR-100、Pets、Flowers 五数据集均值，范围约 88–97%；右图 `ImageNet` 为单基准 Top-1 准确率，范围 75–90%）。三类标记共绘出 18 个控制变量模型（精确数值对应 Appendix Table 6）：
  - **蓝色圆点 `Transformer (ViT)`（6 个点）**：7 轮预训练的 `ViT-B/32`（55 eF）、`ViT-L/32`（196 eF）、`ViT-B/16`（224 eF）、`ViT-L/16`（783 eF），以及 14 轮预训练的 `ViT-L/16`（1567 eF）与 `ViT-H/14`（4262 eF）。
  - **灰色方块 `ResNet (BiT)`（7 个点）**：7 轮预训练的 `R50x1`（50 eF）、`R101x1`（96 eF）、`R152x1`（141 eF）、`R50x2`（199 eF）、`R152x2`（563 eF），以及 14 轮预训练的 `R152x2`（1126 eF）与 `R200x3`（3306 eF）。
  - **橙色十字 `Hybrid`（5 个点）**：7 轮预训练的 `R50+ViT-B/32`（106 eF）、`R50+ViT-L/32`（246 eF）、`R50+ViT-B/16`（274 eF）、`R50+ViT-L/16`（859 eF），以及 14 轮预训练的 `R50+ViT-L/16`（1668 eF）；此处名称末尾数字代表 ResNet50 骨干的总下采样倍率而非原始图像块边长。
- **双面板逐项展开**：
  - **左面板（`Average-5` 五基准均值）**：全算力区间内，蓝点（ViT）与橙十字（Hybrid）整体悬浮在灰方块（ResNet）上方。在同等五基准均值下，ViT 所需算力约为 ResNet 的 $1/2$ 至 $1/4$（例如 783 eF 的 `ViT-L/16` 已达约 95.1%，而 `ResNet200x3` 需耗费 3306 eF 才达到同等约 95.1%，差距逾 $4\times$）。在小算力区（100–300 eF），橙色 Hybrid 明显高于同算力纯 ViT（如 106 eF 的 `R50+ViT-B/32` 达 94.27%，超过 224 eF 的 `ViT-B/16` 的 94.08%）；但到 800–1700 eF，橙十字与蓝圆几乎重合（1567 eF 的 `ViT-L/16` 甚至微幅反超 1668 eF 的 `R50+ViT-L/16`）。
  - **右面板（`ImageNet` 单基准）**：整体层级与左图一致，ViT 与 Hybrid 全面压制 ResNet，但高端算力下的倍数差距略收窄至约 $2\times$（如 1567 eF 的 `ViT-L/16` 14 轮达 87.12%，3306 eF 的 `R200x3` 达 87.22%）。小算力区 Hybrid 同样领先纯 ViT（106 eF 达 84.90% vs 224 eF 达 84.15%），而到 1600 eF 左右两者完全汇合（均达 87.12%）。
- **细微异常与正文对应**：第一，在纯 ViT 内部约 200 eF 处，196 eF 的 `ViT-L/32` 在两张子图上均略胜算力更高的 224 eF 的 `ViT-B/16`（ImageNet 84.37% vs 84.15%），印证单纯缩小块尺寸并非总优于加深模型；第二，在最高算力点 `ViT-H/14`（4262 eF）处并未配备对应的 `Hybrid` 模型，故“大模型下 Hybrid 与纯 ViT 差距完全消失”的实证范围严格止于约 1668 eF；第三，ViT 在 4262 eF 内仍呈对数近似线性上升，未见明显折返饱和。
- **结论与边界**：Fig5 是全篇支撑“ViT 在性能-算力权衡上全面占优且尚未饱和”的最强控制变量证据，同时揭示了“卷积前端仅在中小算力预算下有增益、在大算力下被纯注意力追平”这一反直觉发现。证据边界在于：全部点均以 JFT-300M 预训练为前提，且理论 exaFLOPs 不等价于所有硬件上的真实墙钟吞吐量（TPUv3 实际速度与显存上限需另参考 Appendix D.5）。
<a id="fig6"></a>
#### Fig6:
- **位置与目的**：位于 Section 4.5（Inspecting Vision Transformer）右侧栏嵌入图，原题名为 *Representative examples of attention from the output token to the input space*，用于直观检验训练完成的 ViT 在分类决策时，最终 `[class]` 输出词元是否将注意力汇聚于图像中与类别语义相关的前景物体区域。
- **读法与计算口径**：共 3 行 × 2 列图像网格，左列为原始 `Input` 图像，右列为叠加了注意力掩膜的 `Attention` 图像（亮区表示从输出词元回溯到该空间位置的注意力权重较高，暗区表示权重较低）。根据 Appendix D.8 说明，该图基于 `ViT-L/16` 模型采用 **Attention Rollout**（Abnar & Zuidema, 2020）计算：先在每层内对所有注意力头的权重矩阵取平均，再逐层递归相乘以追踪信息跨层混合后从最终输出词元到输入图像空间的传播权重。
- **三组代表样本逐项展开**：
  - **第 1 行（草地上的棕色长毛犬）**：输入图含大片亮绿草地、蓝天与牵引绳；右侧注意力图几乎把草地与天空背景压暗，高亮区精准覆盖犬的头部与身躯。
  - **第 2 行（云层背景中的客机）**：输入图背景为高对比度白色积云与蓝天；右侧注意力图将大片白云压黑，高亮区紧贴客机机身、机翼与尾翼轮廓。
  - **第 3 行（黄叶与岩石间的斑纹蛇）**：输入图包含色泽醒目的大块黄叶与复杂纹理岩石；右侧注意力图将前景右侧灰石与上方背景压暗，重点保留蛇身盘绕区（蛇身下方紧邻黄叶边缘处也残留部分亮度）。
- **图文核对与误引发现**：核查原文发现一处明确的交叉引用笔误——Fig6 图注写着 `See Appendix D.7 for details`，但原文 Appendix D.7 实际讲述的是 `Attention Distance`（对应 Fig7 右图），真正说明 Fig6 所用 Attention Rollout 计算细节的章节是 **Appendix D.8（Attention Maps）**。
- **结论与边界**：Fig6 为“ViT 全局自注意力能够自动聚焦于分类相关前景语义区域”提供了直观视觉佐证，但解释强度有两重明确边界：其一，正文仅挑选了 3 张“代表性样本”（随机抽样的 128 张样本另置于 Appendix Fig 14，不能以 3 张精选图推断全集零误聚焦）；其二，Attention Rollout 对所有头取平均且忽略了值向量 $\mathbf{v}$ 的范数、残差比例与非线性 MLP 变换，因此仅刻画注意力权重的空间相关性，不构成严格因果归因。
<a id="fig7"></a>
#### Fig7:
- **位置与目的**：位于 Section 4.5 末尾，无总标题而分设 `Left`、`Center`、`Right` 三段图注，旨在从“底层线性投影滤波器 → 1D 位置嵌入几何结构 → 全网络各层各头注意力距离”三个纵深切面剖析 ViT 内部究竟如何处理二维图像。
- **三面板读法与逐项展开**：
  - **左面板（`RGB embedding filters (first 28 principal components)`）**：可视化 `ViT-L/32` 第一层共享线性投影矩阵 $\mathbf{E} \in \mathbb{R}^{(32^2 \cdot 3) \times 1024}$ 学得滤波器的前 28 个主成分，排成 4 行 × 7 列共 28 个正方形小块。首行左部呈现高频黑白棋盘格与竖/横条纹光栅，首行右部与次行出现定向斜边缘（类 Gabor 滤波器）及红青、绿紫、蓝黄等颜色拮抗中心-周边结构，第三、四行过渡为更复杂的局部空间频率混合纹理。这表明即便没有卷积核先验，纯全连接块投影仍能自发学出低维局部视觉基函数。
  - **中面板（`Position embedding similarity`）**：展示 `ViT-L/32` 在 $224 \times 224$ 分辨率下（$224/32 = 7$，故为 $7 \times 7 = 49$ 个图像块）学得的 1D 位置嵌入之间的余弦相似度。全图构成 $7 \times 7$ 的热力图大网格（纵轴 `Input patch row` 1–7，横轴 `Input patch column` 1–7），每个单元格内部再绘制一张 $7 \times 7$ 小热力图，颜色条 `Cosine similarity` 从深紫 `-1` 渐变至亮黄 `+1`，表示该行列位置块与全部 49 个块的位置嵌入余弦相似度。视觉上呈现两重鲜明结构：每个小格都在自身坐标及紧邻二维周边出现亮黄峰值（距离越近相似度越高），同时沿相同行与相同列延伸出清晰的亮色十字条带（行列结构）。这直接解释了为何 1D 位置嵌入足以捕获 2D 图像拓扑，从而使手工 2D 位置编码无明显额外增益（Appendix D.4）。
  - **右面板（`ViT-L/16`，平均注意力距离随深度变化）**：横轴为 `Network depth (layer)`（0 至 23，对应 `ViT-L/16` 共 24 层编码器），纵轴为 `Mean attention distance (pixels)`（0 至约 130 像素，图像宽度 224 像素；Appendix D.7 注明在 128 张样本图上按注意力权重加权平均查询位置与其他所有位置的像素距离），图例示出 `Head 1`、`Head 2`、`Head 3`、`...`。每一层垂直分布 16 个彩色圆点，分别代表该层 16 个注意力头的全图平均注意力距离。图像呈现三段清晰演化：在最底层（第 0–5 层），16 个头严重分化——部分头的平均距离极小（最低约 8–20 像素，相当于单个 $16 \times 16$ 块邻域的局部感知），同时另一些头在首层即已跨越 85–125 像素（超过半张图像宽度，实现全图全局整合）；在中层（第 5–12 层），最小注意力距离从约 20 像素迅速爬升至约 95 像素，头间离散度显著收窄；在后半段（第 12–23 层），几乎全部 16 个头紧密汇聚在 105–120 像素的高位平台（仅第 19 层存在一个约 99 像素的轻度偏低点），全头执行大范围全局聚合。
- **关键异常与正文误引核查**：<font color="#ff0000">视觉核对原文发现一处实质性图文错位</font>——Section 4.5 正文在论证低层局部注意力头类似 CNN 早期卷积层时写道：“This highly localized attention is less pronounced in hybrid models that apply a ResNet before the Transformer (Figure 7, right)”。但亲自核验 Fig7 右图可见，该图**仅绘制了纯模型 `ViT-L/16`**，完全没有出现任何混合模型曲线或散点；真正把 `ViT-L/16` 与混合模型 `R50x1 + ViT-L/16` 并排对比的图位于 **Appendix Figure 11**（在混合模型中，最底层最小平均注意力距离升至约 37–50 像素，不再出现纯 ViT 中 8–20 像素的超局部头）。此外，Fig7 左中两面板取自 `ViT-L/32`，而右面板取自 `ViT-L/16`，三面板并非同一模型实例。
- **结论与边界**：Fig7 三联图是解释 ViT“为何无需硬编码卷积偏置也能在大数据下胜任视觉识别”的核心机制证据——它表明底层投影可学出类卷积基函数、1D 位置嵌入可自发涌现 2D 网格拓扑、多头自注意力可在低层同时兼顾类卷积局部头与全图全局头。但解释边界同样清晰：PCA 主成分、余弦相似度热力图与平均注意力距离均属于对已训练参数的表征描述（且 Appendix D.4 图 10 指出位置嵌入相似度形态强烈依赖训练学习率与权重衰减等超参），能够合理解释实验趋势，但不足以替代因果干预证明其对泛化能力的充分必要性。
## 5.Conclusion Revisit
结合 `## 1` 至 `## 4` 的正文机制、公式推导与全量图表实证，回查已在 First Time（`## 3.Conclusion`）精读过的 Section 5（Conclusion），可将结论中的核心论断与具体证据一一对齐并修正边界：第一，结论声明“除初始切块外未引入图像专用归纳偏置”，而精读 Section 3.2 与 Eq. (1) 可见，高分辨率微调时对 $\mathbf{E}_{pos}$ 执行的 2D 位置插值是正文明确指出的第二处手工 2D 结构偏置；第二，结论关于“预训练相对廉价”的主张，在 [Table2 精读](#table2) 中体现为 TPUv3 核心天数降低约 $4\text{–}15\times$，在排除超参与训练策略混杂的 [Fig5 精读](#fig5) 中则严格收束为五基准均值下约 $2\text{–}4\times$ 的理论算力优势；第三，结论提出的三项后续挑战均有清晰正文对应——检测与分割受限于当前单尺度非金字塔词元网格及仅使用 $\mathbf{z}_L^0$ 的分类头，自监督掩码块预测（Section 4.6）虽比从零训练高 2 个百分点（79.9%）但仍落后有监督预训练 4 个百分点，继续扩容则基于 [Fig5 精读](#fig5) 在 4262 exaFLOPs 内尚未饱和的趋势。本篇按预设范围已跳读 Section 4 独立实验章的剩余非图表/公式文字与 Appendix A–D，不再另设剩余阅读小节。

# Overall Review

- <font color="#ff0000">主要贡献：</font> 本文提出并实证验证了两项奠基性贡献。第一，在架构层面，将二维图像切分为固定尺寸图像块并经共享线性投影与 1D 位置嵌入转化为词元序列（Eqs. (1)–(4)、[Fig1 精读](#fig1)），证明无需卷积主干、无需特化局部或轴向注意力，直接复用标准 NLP Transformer 编码器（Vision Transformer，ViT）即可在主流图像识别任务上追平甚至超越最先进 CNN。第二，在实证缩放层面，通过跨数据集规模对比（[Fig3 精读](#fig3)）、同分布 JFT 子集无额外正则消融（[Fig4 精读](#fig4)）与控制变量算力帕累托实验（[Fig5 精读](#fig5)），系统确立了“大规模预训练压倒人工归纳偏置”的边界规律，在 JFT-300M 预训练下以显著更低的算力开销刷新多项分类基准最优成绩（ViT-H/14 达 ImageNet 88.55%、ImageNet ReaL 90.72%、CIFAR-100 94.55%、VTAB 77.63%，[Table2 精读](#table2)）。需严格区分已有组件与本文创新：标准 Transformer 编码器、Pre-LN、GELU、BERT 风格 `[class]` 词元以及 BiT 的高分辨率微调与 VTAB/ReaL 迁移评测协议均为既有工作，本文的实质增量在于面向中等分辨率图像的块序列化接入方案与千万至三亿级视觉缩放的系统验证。
- <font color="#ff0000">技术优点：</font> 首先，架构极简且高度硬件友好——全程由规则稠密矩阵乘法主导，可直接复现 NLP 社区的分布式训练与加速器优化（回查 Appendix D.5 可见，ViT 在 TPUv3 上实际推理吞吐量与同级 ResNet 相当，且单核可容纳的最大批大小明显大于 ResNet，显存效率占优，避免了 Appendix D.6 中 AxialResNet 在 TPU 上极度缓慢的工程陷阱）。其次，跨层表征兼具全局视野与涌现局部性——[Fig7 精读](#fig7) 显示线性块投影 $\mathbf{E}$ 能自发学出类 Gabor 边缘与颜色拮抗基函数，1D 位置嵌入能自发涌现 2D 距离与行列拓扑（回查 Appendix D.4 消融表 8，1D、2D 与相对位置编码在 ImageNet 5-shot 上几乎无差），多头注意力则在最底层同时分化出极局部头（8–20 像素）与跨半图全局头（85–125 像素）。再次，Section 3.2 的 2D 位置嵌入插值机制使模型得以低成本地从 224 预训练分辨率平滑迁移至 384/512/518 高分辨率微调；且在大规模预训练后，ViT 在 VTAB 低样本迁移上展现出比 BiT-L 更低方差（0.23 vs 1.70，[Table2 精读](#table2)）以及在几何结构化任务上的突出优势（[Fig2 精读](#fig2)）。
- <font color="#ff0000">潜在不足：</font> 需按证据来源分层审视其局限。在**作者承认的局限**方面：中等数据集（ImageNet-1k）缺乏强正则时 ViT 明显过拟合且落后于同规模 ResNet（[Fig3 精读](#fig3)、[Fig4 精读](#fig4)）；尚未验证目标检测与语义分割等密集预测任务（Section 5）；自监督掩码块预测虽较从零训练提升 2 个百分点（ViT-B/16 达 79.9%），但仍落后有监督预训练 4 个百分点且回查 Appendix B.1.2 显示在 100k 步后边际收益递减；[Table2 精读](#table2) 所对比的外部 SOTA 基线在优化器、学习率表与训练步数上并非完全对齐。在**实证数据暴露的局限**方面：峰值 SOTA 高度依赖 Google 内部私有数据集 JFT-300M（公开 ImageNet-21k 预训练的 ViT-L/16 在 ImageNet 上为 85.30%，与 JFT 预训练 ViT-H/14 的 88.55% 存在 3.25 个百分点落差）；过小容量模型（`ViT-b/32`）即使给足 300M 数据仍在 5-shot 评测中停滞于约 42%（[Fig4 精读](#fig4)），而 `ViT-B/32` 从 ImageNet-21k 换到 JFT-300M 后 ImageNet 微调精度反而小幅下降 0.55 个百分点（[Fig3 精读](#fig3) 与 Appendix Table 5）；全局自注意力随分辨率呈 $O(H^2 W^2 / P^4 \cdot D)$ 双二次增长，对更小块或更高分辨率构成显存与算力硬约束；此外精读核查发现原文存在三处轻微表述或引用偏差——Section 4.2 称 JFT `ViT-L/16` 在所有任务上超过 `BiT-L` 但 Table 2 中 ImageNet ReaL 打平且 VTAB 均值低 0.01 个百分点、Fig6 图注误将 Attention Rollout 细节指向 Appendix D.7（实为 D.8）、Section 4.5 提及混合模型局部注意力时误引 `(Figure 7, right)`（混合模型实绘于 Appendix Figure 11）。在**尚缺验证之处**方面：[Fig5 精读](#fig5) 最高算力点（4262 exaFLOPs）缺少对应的 Hybrid 模型对照；正文未探索强数据增强或知识蒸馏在无 JFT 条件下能否补齐归纳偏置缺口；回查 Appendix D.1 与 D.3 可见优化超参极为敏感（如 ResNet 改用 Adam、GAP 头部相对 `[class]` 词元需另寻学习率），且全篇以经验归纳为主，缺乏关于数据规模阈值与泛化界的理论分析。
- <font color="#ff0000">相关工作定位：</font> ViT 是将 NLP 标准 Transformer 真正推向大规模视觉识别主战场的分水岭工作。在纯注意力脉络上，它直接推进了 Cordonnier et al. (2020) 的 $2 \times 2$ 图像块全注意力思路，用 $14 \times 14$ / $16 \times 16$ / $32 \times 32$ 切块跨过分辨率门槛，同时绕开了 Image Transformer、SASA、Sparse Transformer 与 Axial-DeepLab 等特化稀疏/局部注意力在加速器上难以高效实现的工程壁垒；在生成式视觉 Transformer 脉络上，它与低分辨率压缩色彩空间的无监督 iGPT（ImageNet 最高 72%）形成鲜明对比，用全彩中高分辨率与大规模有监督预训练打开了精度天花板；在大规模视觉迁移脉络上，它直接站在同团队 BiT（Kolesnikov et al., 2020）建立的 ImageNet-21k / JFT-300M / VTAB / ReaL 评测基础设施之上，完成了一次从 ResNet 主干到纯 Transformer 主干的范式切换。
- <font color="#ff0000">启发与延伸：</font> 结合本文机制与已暴露缺口，直接催生四条高价值延伸方向：其一，面向中小数据规模的高效训练范式——通过强数据增强、正则化或 CNN 教师蒸馏降低 ViT 对千万至三亿级私有预训练数据的依赖；其二，面向密集预测的多尺度层级视觉 Transformer——引入局部窗口注意力或金字塔下采样结构以兼顾高分辨率检测/分割的线性复杂度与多尺度特征输出；其三，突破有监督预训练天花板的视觉自监督学习——改进掩码图像建模（如像素重建或离散词元预测）与对比学习，弥合 Section 4.6 观察到的 4 个百分点鸿沟；其四，跨模态统一骨干——既然图像块与文本词元可共享完全同构的编码器与训练设施，自然引出视觉-语言原生统一架构与更大规模多模态基座模型。
- <font color="#ff0000">适合谁读：</font> 适合已熟悉经典 CNN（ResNet）与基础 Transformer（Vaswani et al., 2017、BERT）架构的深度学习研究者、计算机视觉工程师及研究生精读。若目标是理解视觉骨干如何从卷积归纳偏置转向纯注意力大规模缩放、掌握 ViT 的极简公式（Eqs. (1)–(4)）、Pre-LN、2D 位置插值以及“数据规模 × 模型容量 × 算力效率”的实证边界，本文属于必读奠基文献；对缺乏千万级预训练数据与 TPU 集群的实践者而言，直接复现 JFT-300M 预训练门槛过高，更务实的落地路径是调用开源 ImageNet-21k 预训练权重做下游高分辨率微调，或结合后续数据高效 ViT 训练方法使用。需如实说明：本篇按预设精读范围跳过了 Section 4 独立实验章的非图表/公式正文与 Appendix A–D 的逐章精读，但在本通篇总结中已回查全部可访问原文（含 Appendix A–D 的公式、超参表、消融数据与 TPUv3 硬件实测）以保障评价依据完整准确。
