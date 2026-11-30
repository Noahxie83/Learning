---
title: GitHub AI/CS 项目周记
date: '2026-10-12'
date_source: 文件修改日期
subject: 学习动态
note_type: 周记
tags:
- 领域/学习动态
- 类型/周记
cssclasses:
- learning-note
- subject-weekly
- learning-study
---

%% learning-vault-navigation:v1 %%
> [!abstract]- 笔记导航
> 目录：[[学习导航|学习导航]]
> 相关：[[ai-research-weekly|AI 研究与论文阅读周报]]

# 每周最有用的 GitHub AI/CS 项目 Top 3

> 唯一周度记录文件。每周追加一个自然周区块，不覆盖历史内容，不为周榜创建其他文件。

## 2026-W37（2026-09-07 至 2026-09-13）

本周基于 9 月 9 日至 11 日的新增推荐，结合当前学习阶段、可运行性、学习价值和后续路线，选出以下 3 个项目。

### 1. [Hugging Face smol-course](https://github.com/huggingface/smol-course)

- 选择理由：低硬件门槛，能把 PyTorch 基础直接连接到指令微调、评测和 DPO。
- 适合学习：SFT、数据集、chat template、模型评测、偏好对齐。
- 个人评分：88/100；分类：A — Learn Now；适配度：★★★★★
- 建议动作：完成 instruction tuning 单元，并用一个小型自定义数据集复现练习。

### 2. [tinygrad](https://github.com/tinygrad/tinygrad)

- 选择理由：适合从已经接触的 micrograd 继续理解张量、自动求导、计算图和算子融合。
- 适合学习：Tensor、反向传播、lazy evaluation、kernel fusion、硬件后端。
- 个人评分：86/100；分类：A/B — Learn Now → Stretch；适配度：★★★★★
- 建议动作：阅读 `Tensor`、`UOp` 和一个 reduction 算子，尝试添加简单算子。

### 3. [Mamba Minimal](https://github.com/johnma2006/mamba-minimal)

- 选择理由：用单文件 PyTorch 实现 Mamba，代码短且能帮助理解 Transformer 之外的序列建模路线。
- 适合学习：状态空间模型、Selective State Space、线性时间序列建模。
- 个人评分：87/100；分类：A/B — Learn Now → Stretch；适配度：★★★★★
- 建议动作：阅读 `model.py`，比较 Mamba 与 self-attention 的计算复杂度和状态更新方式。

### 本周建议顺序

`smol-course → tinygrad → mamba-minimal`
## 2026-W38（2026-09-14 至 2026-09-20）

本周按个人适配度、学习价值、仓库质量、活跃度和可运行性综合排序，选出 3 个项目。整体路线是：先学会可靠评测与数据准备，再进入 LLM 推理系统底层。

### 1. [OpenCompass](https://github.com/open-compass/opencompass)

- **检索时约 star 数**：约 7.5k；仓库约 1,230 次提交、290 个 issue、115 个 PR，近期仍有 PR 活动；README 记录了 2026-08-25 的 VLMEvalKit 集成更新。
- **核心功能**：面向大语言模型与多模态模型的开放、可复现评测平台，支持多种模型接口、数据集、零样本/少样本/CoT 评测、分布式运行和结果管理。
- **适合学习的知识点**：评测指标与数据集设计、批量推理、实验配置、可复现实验、模型接口抽象、结果汇总与误差分析。
- **为什么对我有用**：它把“跑模型”连接到论文研究中的“公平比较、实验复现和结果解释”，适合建立以后做论文复现和科研实验的工作流。
- **下一步**：先阅读 README 和 `configs/`，用一个 Hugging Face 模型跑通最小评测，再追踪一个 dataset evaluator 的调用链。
- **限制/难点**：完整评测会消耗较多 GPU、磁盘和下载时间；不同模型与数据集的环境依赖较多，不能把一次跑通简单等同于评测结论可靠。
- **分类与评分**：B — Stretch；个人评分 **87/100**；适配度 **★★★★★**。

### 2. [NVIDIA NeMo Curator](https://github.com/NVIDIA-NeMo/Curator)

- **检索时约 star 数**：约 1.8k；项目近期仍在更新并接受贡献，定位清晰，README 提供了数据处理和运行入口。
- **核心功能**：面向 LLM 训练数据的数据整理工具，覆盖数据下载/读取、清洗、去重、语义去重、质量过滤和 GPU 加速的数据准备流程。
- **适合学习的知识点**：训练数据管线、数据质量、MinHash/语义去重、批处理与并行计算、数据规模对模型训练的影响。
- **为什么对我有用**：高质量数据是大模型训练的基础；这个项目能补上从 PyTorch/模型代码走向“数据—训练—评测”完整链路时最容易忽略的数据工程部分。
- **下一步**：先用小规模文本数据跑通清洗和去重示例，记录输入样本数、过滤原因、输出规模和耗时，再阅读一个 stage 的实现。
- **限制/难点**：大规模场景更依赖 GPU、存储和分布式环境；部分优化对初学者不够直观，建议先用 CPU/小数据理解流程。
- **分类与评分**：B — Stretch；个人评分 **81/100**；适配度 **★★★★☆**。

### 3. [FlashInfer](https://github.com/flashinfer-ai/flashinfer)

- **检索时约 star 数**：约 6.5k；仓库约 3,157 次提交、328 个 issue、621 个 PR，页面显示 2026-09-19 仍有更新。
- **核心功能**：面向 LLM serving 的高性能 kernel library，提供 CUDA/C++/Python 实现，重点优化 attention、prefill/decode、分页 KV cache 和量化等推理路径。
- **适合学习的知识点**：GPU kernel、CUDA 内存与并行、attention 推理、KV cache、量化、算子融合、Python 与 C++/CUDA 扩展的边界。
- **为什么对我有用**：它把 Transformer 推理中的抽象算子与真实 GPU 性能联系起来，适合作为以后进入 AI 系统、推理优化或大厂基础设施方向的进阶材料。
- **下一步**：先阅读一个 Python API 到 CUDA kernel 的最小调用链，再用官方 benchmark 比较一个 attention 配置，记录显存、吞吐和延迟。
- **限制/难点**：明显偏 Advanced，需要 NVIDIA GPU、CUDA 工具链和一定的 C++/GPU 基础；不适合作为当前阶段的第一本深度学习教材。
- **分类与评分**：C — Advanced；个人评分 **77/100**；适配度 **★★★☆☆**。

### 本周推荐顺序

**OpenCompass → NVIDIA NeMo Curator → FlashInfer**

本周总结：先用 OpenCompass 建立可复现评测习惯，再用 NeMo Curator 补齐训练数据管线，最后把 FlashInfer 作为 CUDA/LLM 推理系统的进阶阅读目标。
## 2026-W39（2026-09-21 至 2026-09-27）

本周按个人适配度、学习价值、仓库质量、热度、活跃度和成长性综合排序。选择覆盖循序渐进的 LLM 教程、现代 Transformer 训练实现，以及近期快速增长的轻量决策模型训练案例。

### 1. [Modern LLM Notebook](https://github.com/walkinglabs/modern-llm-notebook)

- **检索时约 star 数**：约 218；仓库活跃、未归档。最近一次提交为 2026-09-14；README 记载 2026-08 对推理部分 7 个 notebook 的重写，包括量化、推测解码、推理系统和评测。
- **核心功能**：中英双语、从零实现的 PyTorch LLM 学习课程，含 26 个英文 notebook，中文课程有 30 多个 notebook；沿 tokenizer、Transformer、训练、微调/对齐、推理、评测和部署逐步展开。
- **适合学习的知识点**：BPE、注意力和 Transformer 前向流程、训练损失、RoPE/RMSNorm/SwiGLU/MoE、LoRA/DPO、KV Cache、推测解码、基准测试。
- **为什么对我有用**：课程把直觉、小算例、实现和实验放在一起，能从 Python/NumPy/PyTorch 基础自然衔接到读论文和理解生产系统，且大部分 notebook 可在 CPU 上运行。
- **下一步**：从中文课程的 tokenizer notebook 开始，依次完成自注意力和 Mini-GPT；每节记下张量形状、关键公式和实验观察，再进入训练与推理部分。
- **限制/难点**：大型训练实验仍需要较多内存或 GPU；许可证为 CC BY-NC-SA 4.0，要求注明来源、非商业使用并采用相同许可。最近提交距本周开始约一周多，建议先确认课程内容和 notebook 环境仍匹配当前依赖。
- **分类与评分**：A — Learn Now；个人评分 **90/100**；适配度 **★★★★★**。

### 2. [LLM from Scratch（fangpin）](https://github.com/fangpin/llm-from-scratch)

- **检索时约 star 数**：约 131；MIT 许可，约 53 次提交、14 个 fork、2 个开放 issue；最近一次提交在 2026-09-25，本周仍有代码更新。
- **核心功能**：用 PyTorch 从头实现 decoder-only Transformer、BPE tokenizer、数据清洗与去重，并扩展到 Triton Flash Attention、DDP/分片优化器、SFT 和 GRPO 微调；提供中文 README、文档、benchmark 和测试。
- **适合学习的知识点**：Transformer 组件拆解、BPE、训练循环、梯度与优化器、数据准备、Flash Attention、分布式训练、微调和性能测量。
- **为什么对我有用**：中文材料降低入门成本，同时代码从基础模型延伸到训练系统，适合作为课程学习后的源码练习和科研/工程方向预备。
- **下一步**：先按 README_cn 跑 tokenizer 和小模型训练，阅读 `llm/transformer.py` 并用测试对照实现；掌握单卡流程后再看 `parallel/` 和 `kernel/`。
- **限制/难点**：分布式、Triton 和 Qwen 数学微调部分需要 CUDA/GPU 及更强的工程基础；仓库规模和社区仍小，benchmark 与效果应视作项目自测，不等同于独立复现或大规模验证。
- **分类与评分**：B — Stretch；个人评分 **86/100**；适配度 **★★★★☆**。

### 3. [Kev](https://github.com/jaredpalmer/kev)

- **检索时约 star 数**：约 7.3k；仓库创建于 2026-09-17，截至检索约 296 次提交、440 个 fork；最近更新于 2026-09-27，属于本周快速上升的新项目。
- **核心功能**：基于 Qwen 的小型判定模型，可对一段文本并行完成是/否、多选和评分任务；提供 LoRA 微调、校准概率、benchmark 和本地服务代码。仓库采用 Apache-2.0 许可。
- **适合学习的知识点**：预训练模型适配、LoRA、分类式输出头、交叉熵、数据集切分、温度校准、准确率与 Brier score、训练和评测的防泄漏做法。
- **为什么对我有用**：它展示了大模型不只用于自由文本生成，也能变成可评测的小型专用模型；训练记录和测试有助于学习如何用数据验证一项模型改进。
- **下一步**：先读 README 中的模型结构、训练和 benchmark 部分，复现一个小规模微调及留出集评测；重点检查训练集与测试集的来源差异、概率校准和失败案例。
- **限制/难点**：它是面向特定判定任务的近期实验项目，不代表通用 LLM 能力；本机环境要求 Python 3.12 或 3.13（如使用 Python 3.14，需另建兼容环境），较大模型需要 GPU，README 中的效果数据是项目作者报告且与 Jev 的比较并非完全受控。
- **分类与评分**：B — Stretch；个人评分 **83/100**；适配度 **★★★★☆**。

### 本周推荐顺序

**Modern LLM Notebook → LLM from Scratch（fangpin） → Kev**

本周总结：先通过双语 notebook 建好现代 LLM 的概念地图，再从源码练习训练与分布式组件，最后借 Kev 观察如何把微调、概率校准和严谨评测用于一个具体模型任务。

## 2026-W41（2026-10-05 至 2026-10-11）

检索日期：2026-10-05（Asia/Shanghai）。这是本周周初的新推荐快照，不代表整周趋势；本周仅记录一次。本次三个项目均未出现在已有周度记录中。

归档依据：只读查阅了与 `Noahxie83/Learning` 远程地址一致的本地 `D:\Learning`，包括根 README、AI learning/README.md、Practice/README.md、Paper/README.md、MLP 个人代码与 Transformer 笔记。近期相关记录为 [9 月 30 日 Transformer 笔记提交](https://github.com/Noahxie83/Learning/commit/2c986c6) 和 [10 月 4 日 D2L Notebook 运行记录](https://github.com/Noahxie83/Learning/commit/3880f05)；后者涉及 AlexNet、BatchNorm、ResNet 等教材 Notebook，不据此认定已独立实现或完成复现。当前能力仍按你明确确认的“能独立用 PyTorch 训练模型，正在学习 Transformer / LLM”判断，不按旧 README 降回入门阶段，也不把论文笔记等同于掌握。

本周按当前适配度、原理学习价值、代码/测试质量、维护情况和最小实验资源要求综合排序。评分是个人学习优先级判断，并非仓库客观排行榜；以下实验均为建议，未安装依赖、下载权重或在你的设备上实际运行。

### 1. [LLMs-from-scratch — 从注意力实现到小型 GPT](https://github.com/rasbt/LLMs-from-scratch)

- **分类与评分**：A — Learn Now；95/100；★★★★★（5/5）。与你的 Transformer 阅读目标直接衔接，逐步展开的实现和低资源组件练习最适合现在动手；不需要重新通读整套 Python/PyTorch 入门材料。
- **检索时约 star 数**：106.0k，检索于 2026-10-05。[仓库数据](https://api.github.com/repos/rasbt/LLMs-from-scratch)
- **维护证据**：默认分支最近提交为 2026-10-02（UTC）的 [cdbd33e：修正拼写](https://github.com/rasbt/LLMs-from-scratch/commit/cdbd33e6d57a71e20ea31434841095fac50cecd8)；10 月 1 日还有 Chainlit 上下文裁剪修复。证明仍在维护，但不将文档修正包装成新的模型算法。
- **核心功能与知识点**：用 PyTorch 逐步构建注意力、GPT、预训练与微调流程。本周只聚焦 Q/K/V 投影、缩放点积、多头拆分/拼接、因果掩码以及 Transformer block 的残差和归一化。[章节导航](https://github.com/rasbt/LLMs-from-scratch#readme)
- **与你的归档衔接**：[Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 已涉及注意力与掩码；[MLP 个人练习](AI%20learning/D2L-李沐/Practice/MLP.py) 已有手写参数和矩阵运算。这次把“公式和说明”转成你自己的可检查张量运算，而不是再次收集教程。
- **前置与缺口**：需要熟悉 `view/transpose`、广播、Softmax 的维度和自动求导；尚未确认你能独立写出多头注意力，因此从这一块验证，而非直接假定已掌握完整 GPT。
- **已核实入口**：[第 3 章 Notebook](https://github.com/rasbt/LLMs-from-scratch/blob/main/ch03/01_main-chapter-code/ch03.ipynb) → [gpt.py 中的 MultiHeadAttention](https://github.com/rasbt/LLMs-from-scratch/blob/main/ch04/01_main-chapter-code/gpt.py)。先实现注意力，暂不加载预训练模型。
- **最小练习与验收**：自行实现两头因果自注意力，输入取 `[B,T,D]=[2,6,8]`，写清 `[2,2,6,4]` 的 Q/K/V 与 `[2,2,6,6]` 的分数矩阵。固定随机种子，关闭 dropout，与仓库模块使用完全相同的权重；输出最大绝对误差目标小于 `1e-5`（CPU、float32 小输入）。再只改变第 6 个 token，前 5 个位置输出应不变；检查未来位置的注意力权重为零，并说明为什么。交付一份自己的实现及这两项测试结果，才算完成，而非仅运行原 Notebook。
- **资源、限制与难点**：该组件实验只需 CPU 和小张量；完整 GPT 训练不是同等成本。仓库主线依赖列出 PyTorch ≥2.2.2（Intel macOS 另有上限），但不是对任意 Python/CUDA 组合的兼容承诺。[依赖声明](https://github.com/rasbt/LLMs-from-scratch/blob/main/requirements.txt) 注意正确比较投影权重与输出投影，避免把随机初始化差异误判为公式错误；CPU 小实验的实际耗时未测。

### 2. [CS336 Assignment 1 — 用测试驱动的现代语言模型独立实现](https://github.com/stanford-cs336/assignment1-basics)

- **分类与评分**：B — Stretch；89/100；★★★★★（5/5）。官方作业的接口契约、测试和参考快照适合检验“能否自己写出来”；低频维护和较严格的环境要求扣分。建议只选模块练习，不把整门课程当作新的前置门槛。
- **检索时约 star 数**：2.9k，检索于 2026-10-05。[仓库数据](https://api.github.com/repos/stanford-cs336/assignment1-basics)
- **维护证据**：默认分支最新提交为 2026-04-07（UTC）的 [a158843：调整排行榜时间限制](https://github.com/stanford-cs336/assignment1-basics/commit/a158843b20107949f1a8d7df1b05cd33b9166712)，距检索约半年，不能称为近期高活跃。仍保留推荐是因为其明确的作业接口、模型测试和依赖锁定有学习价值，而不是因为页面近期被抓取；安装兼容性尚未实测。
- **核心功能与知识点**：围绕 tokenizer、Transformer 语言模型、优化器和训练工具组织独立实现任务。特别适合从原始 Transformer 过渡到 RMSNorm、RoPE、SwiGLU 与稳定训练。[作业说明与目录](https://github.com/stanford-cs336/assignment1-basics#readme)
- **与你的归档衔接**：接在 [Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 的位置编码/归一化之后，用现代组件练习检验理解；也延续 [MLP 个人练习](AI%20learning/D2L-李沐/Practice/MLP.py) 的手写思路。近期教材 BatchNorm 运行记录可作为比较归一化轴的线索，但不据此认定你已掌握 LayerNorm/RMSNorm。
- **前置与缺口**：补两点即可开始：RMSNorm 的均方根缩放与 LayerNorm 去均值的区别；RoPE 的二维旋转与位置索引。会读 pytest 断言和张量形状即可做模块子集，不必先掌握分布式训练。
- **已核实入口**：[tests/adapters.py](https://github.com/stanford-cs336/assignment1-basics/blob/main/tests/adapters.py) 的 `run_rmsnorm`、`run_rope` 接口，以及 [tests/test_model.py](https://github.com/stanford-cs336/assignment1-basics/blob/main/tests/test_model.py) 的对应测试。它是需要你补实现的作业骨架，不是开箱即有完整答案的训练项目；初始 `NotImplementedError` 是预期状态。
- **最小练习与验收**：在自己的模块实现 RMSNorm 和 RoPE，再通过 adapter 接入；只运行 `test_rmsnorm` 与 `test_rope` 两个测试。通过仓库各自的参考快照比较（源码绝对容差分别为 `1e-4`、`1e-5`）；另外检查 RoPE 旋转前后每个向量的二范数在浮点误差内一致，并解释位置 0 的旋转结果。记录公式、维度、测试命令与实际结果。通过这些测试只说明对应组件符合测试，不能声称完整模型正确或复现了论文。
- **资源、限制与难点**：所选测试使用小张量，可从 CPU 开始；整份作业的训练与排行榜是另一层计算需求，不在本周目标内。[pyproject.toml](https://github.com/stanford-cs336/assignment1-basics/blob/main/pyproject.toml) 明确要求 Python `>=3.12,<3.14`、`torch~=2.11.0`，因此不要直接塞入不匹配的既有环境；将来动手时单独准备匹配环境。尚未验证 Windows/WSL 下的实际安装；完整训练显存与时间取决于配置，这里不估成固定数值。

### 3. [MiniMind — 把现代 LLM 组件接到预训练与 SFT 数据流](https://github.com/jingyaogong/minimind)

- **分类与评分**：B — Stretch；86/100；★★★★☆（4/5）。中文说明、模型与训练源码便于追踪端到端数据流；但功能面较宽，完整训练资源未知，当前优先级低于前两项。只看 dense 模型与预训练/SFT，暂不启动 MoE、强化学习或 Agent 扩展。
- **检索时约 star 数**：63.2k，检索于 2026-10-05。[仓库数据](https://api.github.com/repos/jingyaogong/minimind)
- **维护证据**：默认分支最近提交为 2026-09-22 16:07 UTC（北京时间 9 月 23 日）的 [f659b55：修正剩余训练步的处理顺序](https://github.com/jingyaogong/minimind/commit/f659b55761b754d306bd140573493a6543cafd7f)，同日还有梯度累积末尾 checkpoint 相关合并。这里依据实际提交日期，不使用搜索抓取时间代替活跃度。
- **核心功能与知识点**：提供小语言模型定义、预训练、全量 SFT、LoRA 等流程；当前 README 的 MiniMind-3 dense 路线约 64M 参数，不能沿用旧版本“默认 26M”的说法。[项目说明](https://github.com/jingyaogong/minimind#readme) 本周重点是 next-token 标签位移、SFT 的监督位置、RMSNorm/RoPE/GQA 与训练损失如何接起来，而非追求聊天演示效果。
- **与你的归档衔接**：把 [Softmax 个人练习](AI%20learning/D2L-李沐/Practice/Softmax.py) 的分类交叉熵扩展为序列逐 token 交叉熵；把 [Dropout 练习](AI%20learning/D2L-李沐/Practice/Dropout.py) 中训练/评估模式的区别用于可复核比较；承接 [Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 的因果注意力。它为之后组织一个受控小训练实验提供入口，不等于现阶段必须训练完整模型。
- **前置与缺口**：先理解 causal LM 的输入/标签错位、`ignore_index=-100`、聊天模板边界；再补现代注意力组件。SFT 只在回答目标位置计算损失，不代表提示词不参与注意力或没有梯度传播。
- **已核实入口**：[dataset/lm_dataset.py](https://github.com/jingyaogong/minimind/blob/master/dataset/lm_dataset.py) 的 `SFTDataset.generate_labels` → [model/model_minimind.py](https://github.com/jingyaogong/minimind/blob/master/model/model_minimind.py) 的 `MiniMindForCausalLM.forward` → [trainer/train_full_sft.py](https://github.com/jingyaogong/minimind/blob/master/trainer/train_full_sft.py)。当前源码在模型内对齐 `logits[..., :-1, :]` 和 `labels[..., 1:]`，不要在数据端再重复位移一次。
- **最小练习与验收**：先不用模型权重，以一条固定问答和本地 tokenizer 展示“位置—token—下一个目标—是否参与 loss”，固定随机种子，避免数据预处理随机变化影响对照。随后对同一份随机 logits，分别用手动筛选有效目标的交叉熵、源码式 `ignore_index=-100` 计算 loss，误差目标小于 `1e-6`（CPU、float32 小样本）。仅扰动被忽略目标对应的 logits，loss 应不变；样本须保留至少一个有效回答目标，不能把全被截断的回答误判为测试成功。保存这张对照表及断言结果即可完成本次练习。
- **资源、限制与难点**：标签和损失核对可在 CPU 完成，不需要下载模型权重或全量语料。作者 README 的训练参考涉及 Ubuntu 20.04、Python 3.10.16、CUDA 12.2 和 RTX 3090；这是作者环境，不是最低配置或你的设备实测。“数小时/数元”等宣传受模型、数据、训练阶段和租用价格影响，本记录不作承诺。[requirements.txt](https://github.com/jingyaogong/minimind/blob/master/requirements.txt) 固定了多项依赖，PyTorch 行为注释示例；后续应单独核对兼容性。真正训练时另设训练/验证划分和 checkpoint；小样本过拟合只能验证训练链路，不能当作泛化效果或论文结论复现。

本周推荐顺序：**LLMs-from-scratch → CS336 Assignment 1 → MiniMind**。这是递进候选，不要求本周同时开三个项目。

最优先动手的一项任务：完成第 1 项的双头因果注意力，实现“相同权重下输出对齐”和“改变未来 token 不影响过去输出”两项测试；通过后再选第 2 项的 RMSNorm/RoPE。

本周总结：先让 Transformer 公式变成你亲手写出、能用断言验证的组件，再推进到可检查的小模型训练流程。

## 2026-W42（2026-10-12 至 2026-10-18）

检索日期：2026-10-12（Asia/Shanghai）。本期为周一推荐快照，并非对尚未结束的一周作趋势总结；三个项目均未出现在已有周榜中。本周只需启动一项任务，其余作为后续候选。

归档依据：只读核对了 `D:/Learning` 的远程地址为 `https://github.com/Noahxie83/Learning.git`，抽样查看根 README、`AI learning/README.md`、`AI learning/D2L-李沐/Practice/README.md`、`Paper/README.md`、MLP/Dropout 个人代码和 Transformer 阅读笔记。最新课程进展是 [2026-10-11 的 D2L 完成记录](https://github.com/Noahxie83/Learning/commit/06c65fa)，根 README 更新到 10 月 11 日；[10 月 8 日进度整理](https://github.com/Noahxie83/Learning/commit/6e97dcc) 与 [Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 也作为衔接依据。“已学完 D2L”是归档明确记载的课程状态；个人练习目录仍主要列线性回归、Softmax、MLP、Dropout，尚未看到独立 Transformer 实现或论文复现实验记录。因此继续采用你确认的“能独立用 PyTorch 训练模型，正在学习 Transformer / LLM”，增加机制验证和实验设计的比重，不推断已经掌握整套现代 LLM。

排序综合当前适配度、原理价值、源码与测试质量、维护证据、资源要求和最小实验可行性。分数是个人学习优先级。下述步骤均为建议，本次未安装依赖、下载模型/数据或发起训练；数值容差是建议验收标准，不是本机实测结果。

### 1. [LitGPT — 验证 KV Cache 与现代解码器的数据流](https://github.com/Lightning-AI/litgpt)

- **分类、评分与适配度**：B — Stretch；**91/100；★★★★★（5/5）**。单文件模型和具体缓存测试便于把论文概念落实到张量；与小语言模型训练主线直接相接。需要补缓存位置索引、RoPE/GQA，且完整工程依赖较多，因此从小模型验证开始。
- **检索时约 star 数**：**13.7k**，检索于 2026-10-12，依据 [GitHub 主页](https://github.com/Lightning-AI/litgpt)。本次该仓库 API 遇到限流，采用主页显示的约数。
- **维护活动证据**：只读查询默认分支指向 `18c931c`；GitHub 提交页和提交订阅记录的时间为 **2026-09-09 01:49 UTC**（北京时间 9 月 9 日）。该 [提交](https://github.com/Lightning-AI/litgpt/commit/18c931c15c2398621d35371a12d2b1785e855bb6) 修复 Thunder DDP 重复启动器覆盖；同日另有提示词 token、tokenizer 配置修复。距检索约一个月，不能说本周有新提交，也不把分布式修复当成缓存算法更新。
- **核心功能与知识点**：提供 decoder-only 模型实现、预训练/微调及生成流程。当前优先追踪 Embedding → Transformer block → logits，理解因果掩码、RoPE 位置、GQA 的 K/V 共享，以及 prefill 与逐 token decode 的区别。[源码入口](https://github.com/Lightning-AI/litgpt/blob/18c931c15c2398621d35371a12d2b1785e855bb6/litgpt/model.py)
- **与你的归档衔接**：[Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 已说明掩码、Q/K/V 和生成前缀；本项目把这些解释连接到缓存实现。[Softmax 练习](AI%20learning/D2L-李沐/Practice/Softmax.py) 的分类输出也可延伸到逐 token 预测。它补充上周组件练习之后的推理数据流，不要求重新通读入门教程。
- **前置与缺口**：能跟踪 `[B,T,D]` 与多头维度；补充“缓存保存哪些位置、下一 token 使用什么位置编号”。GQA 的 query 头数与 K/V 组数不同，不能默认三者头数相同。
- **已核实入口**：[Config](https://github.com/Lightning-AI/litgpt/blob/18c931c15c2398621d35371a12d2b1785e855bb6/litgpt/config.py) → `GPT.forward`、`set_kv_cache`、`clear_kv_cache`、`KVCache`；参照 [tests/test_model.py 的 test_kv_cache 与 test_kv_cache_buffer_shape](https://github.com/Lightning-AI/litgpt/blob/18c931c15c2398621d35371a12d2b1785e855bb6/tests/test_model.py)。后续再查看 [pretrain.py 的 fit/validate](https://github.com/Lightning-AI/litgpt/blob/18c931c15c2398621d35371a12d2b1785e855bb6/litgpt/pretrain.py)：训练端将输入与目标错开一个 token，模型 forward 本身返回 logits。
- **最小练习**：仅构造随机初始化的 CPU 模型：`block_size=32, vocab_size=32, padding_multiple=1, n_layer=2, n_head=4, n_embd=32, n_query_groups=2, rotary_percentage=1.0`，不加载预训练权重。固定种子，设 `eval()`，使用 float32 和推理模式。对同一段 8-token 输入，先整段计算 logits；再初始化缓存，以前 4 个 token 做 prefill、之后逐 token 输入并正确传入 `input_pos`。拼接两条路径对应位置的输出；每次新序列前清理并重新创建缓存。
- **完成标准**：两条路径均得到 `[1,8,32]` 的输出，使用建议容差 `atol=1e-5, rtol=1e-4` 比较全部位置；解释每层 K/V 缓存为何是 `[1,2,32,8]`，并记录位置索引和误差。通过表示这组配置的缓存计算与全序列计算相符，不能据此声称所有模型正确或缓存必然加速。
- **资源、限制与难点**：该小张量实验可从 CPU 起步；实际耗时未知。极小 CPU 输入可能因管理开销而没有速度收益。完整预训练、量化、FSDP/Thunder 是其他资源层级。[pyproject.toml](https://github.com/Lightning-AI/litgpt/blob/18c931c15c2398621d35371a12d2b1785e855bb6/pyproject.toml) 声明 Python ≥3.10、PyTorch ≥2.7、Lightning ≥2.6.1；可选编译组件有独立版本/平台约束。未验证你的 Windows 环境兼容性，不能把项目的“大模型训练配方”当作 CPU 训练承诺。

### 2. [PEFT — 用小型 MLP 看清 LoRA 的参数、梯度与合并](https://github.com/huggingface/peft)

- **分类、评分与适配度**：A — Learn Now（限定普通 LoRA 小模块）；**88/100；★★★★☆（4/5）**。可以直接利用已有 MLP 和训练经验，用少量参数验证低秩更新；实现、文档和测试齐全。完整库的适配器种类与框架封装较多，当前只学普通 LoRA，不同时推进 QLoRA、DoRA 或复杂后训练。
- **检索时约 star 数**：**21.8k**，检索于 2026-10-12，依据 [GitHub API](https://api.github.com/repos/huggingface/peft) 返回的 21,781 stars。
- **维护活动证据**：默认分支最近提交为 **2026-10-09 10:21 UTC** 的 [9db0f37](https://github.com/huggingface/peft/commit/9db0f37197c95ee7010fdcff107355d1cefb3f34)，修复 seq2seq prompt generation 方法恢复并补回归测试；同日还有 HRA 前向内存优化。说明近期维护活跃，但这两项并非新的 LoRA 论文结果。
- **核心功能与知识点**：提供参数高效微调方法；普通 LoRA 在线性层增加 `ΔW=(α/r)BA`，冻结基座权重并只学习低秩矩阵。重点学习参数量、初始化、梯度路径、目标模块选择和权重合并，原理对应 [LoRA 论文](https://arxiv.org/abs/2106.09685)。论文中的大模型资源收益是作者特定实验报告，不等于你的小模型实验结果。
- **与你的归档衔接**：[MLP.py](AI%20learning/D2L-李沐/Practice/MLP.py) 已有矩阵乘法和手写参数；可直接把一个 Linear 的完整更新换成低秩增量。[Dropout.py](AI%20learning/D2L-李沐/Practice/Dropout.py) 则衔接确定性比较时的训练/评估模式。完成后才考虑把 LoRA 放到小 Transformer 的注意力投影。
- **前置与缺口**：熟悉 `requires_grad`、优化器参数组与矩阵形状即可开始；补充 rank 的意义和“冻结基座权重仍需要通过该层反向传播”的区别。默认 B 零初始化时，第一步 A 的梯度可以为零，不能要求第一步 A/B 都发生非零更新。
- **已核实入口**：[src/peft/tuners/lora/layer.py](https://github.com/huggingface/peft/blob/9db0f37197c95ee7010fdcff107355d1cefb3f34/src/peft/tuners/lora/layer.py) 的 `Linear.forward`、初始化、`get_delta_weight` 和 `merge`；[tests/test_custom_models.py](https://github.com/huggingface/peft/blob/9db0f37197c95ee7010fdcff107355d1cefb3f34/tests/test_custom_models.py) 含原生 PyTorch MLP、适配器注入和合并测试。
- **最小练习**：采用测试中的 `10→20→2` MLP 结构，去掉 bias，只向第一个 `lin0` 注入普通 LoRA，配置 `r=2, lora_alpha=2, lora_dropout=0, bias="none"`。先按公式手写增量分支，再对照库实现。使用相同基座权重和输入，在 eval 模式核对默认初始化输出；之后用一小批合成样本做一次适配器更新，再比较合并前后的输出。这里是一项模块实验建议，不是对随机基座进行有实际用途的 LLM 微调。
- **完成标准**：第一个层的 A/B 形状为 `[2,10]` / `[20,2]`，仅有 **60** 个可训练参数；未合并前基座权重不随优化器更新。默认初始化输出与基座一致；取得非零增量后，手写与库实现、合并前后输出都在建议 `atol=1e-5, rtol=1e-4` 内相符。保存参数/梯度清单并解释首步 A 梯度；合并会把增量写入基座，此时不再要求合并后的权重等于原权重。
- **资源、限制与难点**：该 MLP 验证只需 CPU，不下载模型权重或数据集。真实 SFT 仍需要基座、分词与标签处理、验证集和显存预算；不能把这个合成实验当成 LoRA 效果复现。[setup.py](https://github.com/huggingface/peft/blob/9db0f37197c95ee7010fdcff107355d1cefb3f34/setup.py) 声明 Python ≥3.10、PyTorch ≥1.13，并依赖 Transformers/Accelerate 等；最低版本声明不保证任意新版组合兼容。普通 LoRA 的 `α/r` 不适用于所有变体，实验需明确关闭额外变体并固定版本。

### 3. [vit-pytorch — 从 CNN 阅读转到图像 token 与位置编码消融](https://github.com/lucidrains/vit-pytorch)

- **分类、评分与适配度**：B — Stretch；**85/100；★★★★☆（4/5）**。基础 ViT 实现集中，能将已有视觉学习与 Transformer 连起来；适合补一个小规模受控实验。它是视觉备选，不需要为了凑三个项目同时偏离 LLM 主线；仓库包含大量变体，应只选基础 ViT。
- **检索时约 star 数**：**25.5k**，检索于 2026-10-12，依据 [GitHub API](https://api.github.com/repos/lucidrains/vit-pytorch) 返回的 25,544 stars。
- **维护活动证据**：默认分支最近提交为 **2026-09-20 17:03 UTC**（北京时间 9 月 21 日）的 [c362297](https://github.com/lucidrains/vit-pytorch/commit/c3622978f68a114b5ae45c4322b54391b24f5c3d)，调整 LeJEPA 的 EMA 选项，并更新包版本到 1.26.7。距本次约三周；这是变体维护，不能说基础 ViT 本周增加了新结果。包元数据当前将项目主页/仓库地址指向 Codeberg，推荐和源码核查以这里的 GitHub 快照为准。
- **核心功能与知识点**：实现图像 patch embedding、可学习位置编码、CLS token、Transformer encoder 和分类头。对应 [ViT 论文](https://arxiv.org/abs/2010.11929) 的图像序列建模方法；该仓库是第三方 PyTorch 实现，不是论文作者的官方训练仓库。
- **与你的归档衔接**：承接 [ResNet 笔记](Paper/Foundations/ResNet/ResNet.md)、[Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 和 D2L 的完成记录：比较卷积空间结构与图像 token 的位置表达。已有论文笔记仍只作为阅读依据，不标记你已复现 ResNet 或 ViT。
- **前置与缺口**：补图像分块顺序、`einops.rearrange`、CLS 汇聚及 encoder 双向自注意力。本项目没有语言生成的因果掩码；不能照搬 decoder-only 的 mask。小模型训练需要你自行组织数据划分、优化器、日志和 checkpoint。
- **已核实入口**：[vit_pytorch/vit.py](https://github.com/lucidrains/vit-pytorch/blob/c3622978f68a114b5ae45c4322b54391b24f5c3d/vit_pytorch/vit.py) 的 `ViT.to_patch_embedding`、`pos_embedding`、`Attention` 和 `forward`；[tests/test_vit.py](https://github.com/lucidrains/vit-pytorch/blob/c3622978f68a114b5ae45c4322b54391b24f5c3d/tests/test_vit.py) 主要验证输出形状，不能当作论文效果验证。
- **最小练习**：用灰度 `28×28` 输入、`patch_size=7, channels=1, dim=32, depth=2, heads=4, dim_head=8, mlp_dim=64, num_classes=10, pool="cls"`，关闭 dropout。先画出图像 → 16 个 49 维 patch → 16 个 32 维 token → 加 CLS 后 17 个 token → 分类 logits 的形状。然后在 eval 模式把位置编码置零，按固定排列重排完整 patch 并还原成图像，比较重排前后的 CLS 分类输出。
- **完成标准与后续消融**：输出形状为 `[B,10]`；位置编码置零、其他条件固定时，patch 重排前后 logits 在建议 `atol=1e-5, rtol=1e-4` 内相符，并解释“共享 patch 投影和自注意力的置换关系、CLS 输出不依赖 patch 排列”。若继续做训练，再在 Fashion-MNIST 训练集内部固定训练/验证划分，只比较“保留/去除位置编码”，固定初始化对应项、训练预算、增强、优化器，以至少 3 个种子记录验证准确率均值/标准差，测试集留到最终评估。完成的是这项小数据消融；不预设有位置编码一定更好，也不称为复现论文的大规模结论。
- **资源、限制与难点**：形状与置换验证可在 CPU 进行；训练耗时和显存未测，完整 ViT 预训练资源远高于上述练习。源码包含额外 LayerNorm 等实现选择，做论文对照需逐项记录差异。[pyproject.toml](https://github.com/lucidrains/vit-pytorch/blob/c3622978f68a114b5ae45c4322b54391b24f5c3d/pyproject.toml) 声明 Python ≥3.8、PyTorch ≥2.5、einops ≥0.8.2 和 torchvision；测试额外依赖固定 PyTorch 2.5.0/torchvision 0.20.0，因此不要把安装全部测试依赖当作任意环境的默认方案。Windows 实际安装情况未知。

本周推荐顺序：**LitGPT → PEFT → vit-pytorch**。先验证推理数据流，再理解低秩微调；视觉项目仅作为你选择论文实验方向时的备选。

最优先动手的一项任务：完成 LitGPT 的小随机模型 KV Cache 对照，提交一张维度/位置索引表和逐位置 logits 误差记录。如果上周的因果注意力练习还未完成，先完成该前置，再开始缓存实验。

本周总结：从课程阅读推进到可以复核的机制实验，用输出、梯度和受控消融判断自己的理解是否成立。

## 2026-W43（2026-10-19 至 2026-10-25）

检索与归档核对日期：2026-10-22（Asia/Shanghai）。本期为手动补录本周缺失区块，只补当前自然周，不追溯 W40 或更早缺周。三个项目均未出现在既有周报中；本次只读核对资料与源码，未安装依赖、下载权重/数据、运行训练或复现实验。

归档依据：只读核对本地 `D:\Learning` 与 `origin=https://github.com/Noahxie83/Learning.git` 对应关系；抽样查看根 README、`AI learning/README.md`、`AI learning/D2L-李沐/Practice/README.md`、`Paper/README.md`、概率论与随机过程总览、Transformer 笔记、GAN 笔记和 DDPM 笔记。最新相关提交为 2026-10-22 的 `0d08433`（维护规则）、2026-10-19 的 `0dfa2c1`（第 43 周论文周报）及 2026-10-18 的 `6482657`（清理 README 自动属性）。归档确认：D2L（PyTorch）已学完；个人练习仍列线性回归、Softmax、MLP、Dropout；当前学习主线为概率论与随机过程（Kira 前两章、MIT 6.041SC U3）；DDPM 笔记已覆盖正文、图表与推导，但未看到个人独立实现或复现记录。因此继续按“能独立训练基础模型、正在补概率与现代生成/语言模型机制”判断，不把长笔记或资料归档等同于实验完成。未确认项包括 Transformer 组件独立实现、完整语言模型训练和论文数值复现。

本期优先把当前概率学习接到生成模型机制，再补可复核的评测流程；第 3 项保留为资源要求较高的进阶候选，不要求同时启动。

### 1. [denoising-diffusion-pytorch — 把 DDPM 的加噪、去噪与采样写成可检查张量](https://github.com/lucidrains/denoising-diffusion-pytorch)

- **分类、评分与适配度**：B — Stretch；**90/100；★★★★★（5/5）**。与当前概率主线和 DDPM 精读笔记直接衔接，单文件实现便于追踪公式；需要补高斯条件分布、重参数化与 U-Net 时间条件，完整训练也不是小实验。
- **检索时约 star 数**：**10.7k**，检索于 2026-10-22；约 1.28k forks、169 个开放 issue，MIT 许可。[仓库元数据](https://api.github.com/repos/lucidrains/denoising-diffusion-pytorch)
- **维护证据**：默认分支最近一次抽到的提交为 2026-09-29（UTC）的 [c8155b1：修复一维扩散的条件传递](https://github.com/lucidrains/denoising-diffusion-pytorch/commit/c8155b1dc622)；最近 release 为 [2.2.6（2026-02-11）](https://github.com/lucidrains/denoising-diffusion-pytorch/releases/tag/2.2.6)。9 月提交说明仍有维护，但本次没有验证所有平台与新版依赖组合。
- **核心功能与知识点**：实现 DDPM 的正向闭式加噪、后验均值/方差、噪声、原图与 v 三种预测参数化，以及 DDPM/DDIM 采样和训练器。重点不是“调用生成图片”，而是理解 $q(x_t\mid x_0)$、$q(x_{t-1}\mid x_t,x_0)$、时间权重的噪声 MSE 与逆链采样如何对应。它是受官方 TensorFlow 实现启发的第三方 PyTorch 实现，不是论文作者官方仓库。
- **与你的归档衔接**：直接承接 [DDPM 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 的 Notation、Forward process、Reverse process 和 Simplified training objective；[GAN 笔记](Paper/Generative-Models/Foundations/GAN/GAN.md) 提供另一种生成建模路线作比较；[MLP 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 提供张量与反向传播基础。当前缺口是条件高斯、KL 化简和 U-Net，不是 PyTorch 入门。
- **已核实入口**：[`GaussianDiffusion` 初始化与 beta 日程](https://github.com/lucidrains/denoising-diffusion-pytorch/blob/c8155b1dc622/denoising_diffusion_pytorch/denoising_diffusion_pytorch.py#L478-L599) → [`q_sample`、`p_losses` 与训练前向](https://github.com/lucidrains/denoising-diffusion-pytorch/blob/c8155b1dc622/denoising_diffusion_pytorch/denoising_diffusion_pytorch.py#L775-L849) → [`p_sample`/DDIM 采样](https://github.com/lucidrains/denoising-diffusion-pytorch/blob/c8155b1dc622/denoising_diffusion_pytorch/denoising_diffusion_pytorch.py#L663-L747)。论文入口为 [DDPM 原文](https://arxiv.org/abs/2006.11239)。
- **最小练习与验收**：先不训练 U-Net。固定 `x_0`（形状 `[2,3,8,8]`）、固定标准高斯噪声 `epsilon` 和线性 beta 日程，在代码时间索引 `t=[0,500,999]` 上，用源码同一公式计算 `x_t=sqrt(alpha_bar_t)*x_0+sqrt(1-alpha_bar_t)*epsilon`。再用 `predict_start_from_noise(x_t,t,epsilon)` 反推 `x_0`。float64、CPU 下逐项与手算结果比较，建议最大绝对误差 `<1e-8`，并记录三个 `alpha_bar_t`、`x_t` 范数和恢复误差。必须解释为何 `t=0` 信息保留最多、`t=999` 接近纯噪声，以及该反推测试为何只验证代数一致性，不能说明随机初始化网络会生成图像。
- **资源、限制与难点**：上述代数检查只需 CPU 和小张量。完整 `Trainer` 默认训练 100,000 步并要求至少 100 张图片（README 建议 10k 张），真实耗时/显存未测；[pyproject.toml](https://github.com/lucidrains/denoising-diffusion-pytorch/blob/c8155b1dc622/pyproject.toml) 声明 Python ≥3.8、PyTorch ≥2.0，并依赖 accelerate、einops、torchvision 等。项目默认 `pred_v` 与 sigmoid 日程，和论文的噪声预测/线性日程不完全相同，做论文对照时必须逐项固定。FID 和样本截图属于作者或运行者的结果，不是本次独立验证。

### 2. [LightEval — 用可复算的样本与误差线检查评测结论](https://github.com/huggingface/lighteval)

- **分类、评分与适配度**：B — Stretch；**87/100；★★★★☆（4/5）**。能把“跑出一个分数”推进到“检查逐样本结果、聚合方式与不确定性”，直接服务论文复现和实验复核；但框架较大，且 README 明示 Windows 尚未测试，因此先在 WSL/Linux 做小任务。
- **检索时约 star 数**：**2.57k**，检索于 2026-10-22；约 588 forks、456 个开放 issue，MIT 许可。[仓库元数据](https://api.github.com/repos/huggingface/lighteval)
- **维护证据**：抽样到默认分支最近提交为 2026-10-06 的 [7fa19dc：更新文档构建工作流版本](https://github.com/huggingface/lighteval/commit/7fa19dc6f53a713ba8bb6541e7ed66dad2e24fd7)；9 月 30 日另有 vLLM/Transformers 兼容 CI 更新。仓库 `pushed_at` 显示 2026-10-22，但这是仓库推送时间，不替代对默认分支提交的核实。最近 release 为 [v0.13.0（2025-11-24）](https://github.com/huggingface/lighteval/releases/tag/v0.13.0)，因此不能把文档/CI 更新说成新评测算法。
- **核心功能与知识点**：统一模型后端、任务定义、提示构造、逐样本结果和指标聚合；支持 Exact Match、F1、多项选择概率、生成指标、pass@k，并提供均值标准误与 bootstrap 标准误。值得学习的是数据划分、提示与答案抽取、聚合函数、样本量和不确定性如何共同影响结论。
- **与你的归档衔接**：承接 [Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 中“小差异缺少多次运行与误差范围”的观察，以及 [DDPM 笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 对指标协议和训练随机性的限定。它补的是科研实验的记录与复核层，不替代模型原理学习；当前缺口是逐样本评测和标准误，而非 Python 基础。
- **已核实入口**：[`ExactMatches` 与 `F1_score`](https://github.com/huggingface/lighteval/blob/7fa19dc6f53a713ba8bb6541e7ed66dad2e24fd7/src/lighteval/metrics/metrics_sample.py#L81-L241) → [均值标准误与 bootstrap 实现](https://github.com/huggingface/lighteval/blob/7fa19dc6f53a713ba8bb6541e7ed66dad2e24fd7/src/lighteval/metrics/utils/stderr.py#L43-L106) → [自定义任务配置示例](https://github.com/huggingface/lighteval/blob/7fa19dc6f53a713ba8bb6541e7ed66dad2e24fd7/examples/custom_tasks_tests.py#L29-L59)。[DummyModel](https://github.com/huggingface/lighteval/blob/7fa19dc6f53a713ba8bb6541e7ed66dad2e24fd7/src/lighteval/models/dummy/dummy_model.py#L35-L118) 可用于不加载大模型的流程检查。
- **最小练习与验收**：构造 6 条固定合成样本，包含完全匹配、大小写/空格差异、部分词重叠和空预测；为每条手算 Exact Match 与 token F1，再调用库函数对照。随后把其中 1 条预测从错误改为正确，手算总体均值变化，并用 `mean_stderr` 与手算样本标准差/`sqrt(6)` 对照，建议误差 `<1e-12`。如果继续接 `DummyModel`，必须固定 `seed=42` 并保存逐样本输出；不要把随机基线分数解释为模型能力。
- **资源、限制与难点**：指标与标准误练习只需 CPU 和少量合成字符串，不需下载模型。README 明确写有“Windows 完全未测试且暂不支持”，建议 WSL/Linux；[pyproject.toml](https://github.com/huggingface/lighteval/blob/7fa19dc6f53a713ba8bb6541e7ed66dad2e24fd7/pyproject.toml) 要求 Python ≥3.10、PyTorch `>=2.0,<3.0`、Transformers ≥4.54。完整基准评测会下载数据/模型或调用远端服务，资源未测。标准误不是置信区间，bootstrap 也只是对样本重采样的近似，不能凭一个分数宣称模型或论文结论已复现。

### 3. [nanochat — 从训练流程到 GQA、滑动窗口与 KV Cache 的端到端阅读](https://github.com/karpathy/nanochat)

- **分类、评分与适配度**：C — Advanced；**84/100；★★★☆☆（3/5）**。代码集中、测试清楚，适合在完成基础组件后理解完整 LLM 训练与推理系统；完整训练需要高端 GPU，当前只建议做 CPU 小张量检查。
- **检索时约 star 数**：**58.8k**，检索于 2026-10-22；约 8.24k forks、122 个开放 issue，MIT 许可。[仓库元数据](https://api.github.com/repos/karpathy/nanochat)
- **维护证据**：抽样到默认分支最近提交为 2026-07-03（UTC）的 [92d63d4：清理脆弱代码](https://github.com/karpathy/nanochat/commit/92d63d4e8bb4df75c3b71618f31ddde2378b2bcd)，同日还有推理 benchmark 与测试更新；未发现 GitHub release。README 记录 2026 年的速度榜和实验说明，但那是作者报告，不是本周新提交或独立复现。
- **核心功能与知识点**：覆盖 tokenizer、预训练、SFT、评测与带 KV Cache 的推理；模型含 RoPE、GQA、QK norm、滑动窗口、值残差和显式计算精度。值得学习的是单个 `depth` 如何派生模型与训练超参数，以及训练前向与缓存推理为何使用不同数据流。
- **与你的归档衔接**：承接 [Transformer 笔记](Paper/Foundations/Transformer/Transformer.md) 的多头注意力、位置编码和因果掩码，以及 [Softmax 练习](AI%20learning/D2L-李沐/Practice/Softmax.py) 的逐 token 概率视角。相对 W42 的 LitGPT，本次新增学习点是 GQA 的 K/V 头共享、滑动窗口和 FA3/SDPA 两条路径的一致性；不重复把“读 README”当练习。
- **已核实入口**：[`CausalSelfAttention` 的 Q/K/V、GQA 与 RoPE](https://github.com/karpathy/nanochat/blob/92d63d4e8bb4df75c3b71618f31ddde2378b2bcd/nanochat/gpt.py#L67-L128) → [`KVCache` 的预分配、位置推进与 prefill](https://github.com/karpathy/nanochat/blob/92d63d4e8bb4df75c3b71618f31ddde2378b2bcd/nanochat/engine.py#L82-L137) → [SDPA-only 的 KV Cache 测试](https://github.com/karpathy/nanochat/blob/92d63d4e8bb4df75c3b71618f31ddde2378b2bcd/tests/test_attention_fallback.py#L254-L334)。[CPU 示例](https://github.com/karpathy/nanochat/blob/92d63d4e8bb4df75c3b71618f31ddde2378b2bcd/runs/runcpu.sh) 明确说明它只是教学演示。
- **最小练习与验收**：只用 CPU 的 SDPA fallback，构造随机初始化的小模型（例如 `n_layer=2, n_head=4, n_kv_head=2, n_embd=32, sequence_len=16, vocab_size=64`），固定随机种子，先整段输入 8 个 token 计算全部位置 logits；再新建缓存，以 4 个 token prefill、之后逐个 token decode，逐位置比较。建议 float32 下全位置最大绝对误差 `<1e-4`；记录 K/V 缓存形状 `[n_layer,B,T,n_kv_head,head_dim]`、`cache_seqlens` 与每步输出形状，并解释 Q 头数 4 与 K/V 头数 2 如何广播/共享。
- **资源、限制与难点**：该小张量对照可从 CPU 起步，但依赖 `kernels`、`rustbpe` 等包，Windows 安装未实测。完整 README 路线面向 8×H100，约 1.5–2 小时、作者报告约 48 美元；单卡可减少 batch，但 80GB 以下需调参，CPU 示例作者称在 M3 Max 上约 30 分钟训练小模型。这些都不是你的设备实测。[pyproject.toml](https://github.com/karpathy/nanochat/blob/92d63d4e8bb4df75c3b71618f31ddde2378b2bcd/pyproject.toml) 固定 `torch==2.9.1` 并要求 Python ≥3.10；不要直接并入现有环境。通过缓存对照只验证实现一致性，不验证训练质量、CORE 分数或论文结论。

本周推荐顺序：**denoising-diffusion-pytorch → LightEval → nanochat**。先把 DDPM 的概率链落到张量，再学会记录评测的不确定性，最后阅读现代 LLM 的完整工程路径。

最优先动手的一项任务：完成 DDPM 的闭式加噪与反推检查，提交一张包含 `t`、`alpha_bar_t`、恢复误差和解释的对照表；如果当前概率前置还不够，先补一维高斯条件分布与重参数化，不启动 U-Net 训练。

本周总结：让生成模型的概率公式、评测结果和推理缓存都能被小实验复核，而不是用项目热度或笔记篇幅替代个人验证。

## 2026-W44（2026-10-26 至 2026-11-01）

- **归档依据与本次判断**：2026-10-26 只读抽样核对了 [README.md](README.md)、[AI learning/README.md](AI%20learning/README.md)、[D2L 练习导航](AI%20learning/D2L-李沐/Practice/README.md)、[Paper/README.md](Paper/README.md) 及 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md)；本地 `origin` 为 `https://github.com/Noahxie83/Learning.git`。当前记录显示 D2L（PyTorch）已学完，个人练习覆盖线性回归、Softmax、MLP 与 Dropout；当前主线已从概率与随机过程转向 DDPM 系统学习，并有 Flow Matching 的第一、二次精读。近期可核对的提交包括 `70bb4f5`（2026-10-25，新增随机热力学资料）、`1b47c2d`（2026-10-24，对齐 README 学习状态与练习导航）和 `ee17878`（2026-10-23，修正本地导航引用）。因此本次按“已能训练基础模型、正在比较扩散与连续流生成机制”筛选，而不是从 PyTorch 入门开始。尚未确认：是否已独立实现 Flow Matching、完成条件流耦合实验或复现论文数值；笔记存在和源码可读都不作为实验完成的证据。
- **检索口径**：2026-10-26 实时查看三个仓库的默认分支、源码、测试、依赖和 GitHub 元数据；星数只表示当时热度。三项目都归为 B，但用途不同：第一项验证概率路径与 ODE 数据流，第二项比较训练耦合，第三项观察 Reflow 如何改变轨迹；不要求同时启动。

### 1. [flow_matching — 从概率路径、速度场到 ODE 采样](https://github.com/facebookresearch/flow_matching)

- **分类、评分与适配度**：B — Stretch；**93/100；★★★★★（5/5）**。与当前 Flow Matching 精读直接衔接，核心公式和求解器都可缩到二维 float64 小实验；前置只差把向量场、路径恒等式与数值积分连起来。
- **检索时约 star 数**：**4.8k**，检索于 2026-10-26；约 388 forks、27 个开放 issue，许可证为 CC BY-NC 4.0。[仓库元数据](https://api.github.com/repos/facebookresearch/flow_matching)
- **维护证据**：默认分支抽样提交为 [`11568d3`（2026-01-05 UTC，增加超时设置）](https://github.com/facebookresearch/flow_matching/commit/11568d37f8d5a080e12aa7b5305d9c35ae07d136)；未发现 GitHub release，[CHANGELOG](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/CHANGELOG.md) 只记录 2024-12-01 的 `0.1` 初版。这说明代码成熟但近期开发不算活跃，学习价值来自清晰实现，而非“本周新项目”热度。
- **核心功能与知识点**：用 `AffineProbPath` 表示仿射概率路径，`CondOTScheduler` 给出 `alpha_t=t`、`sigma_t=1-t`，因而 `X_t=(1-t)X_0+tX_1`，回归目标速度是 `dX_t/dt=X_1-X_0`；训练网络拟合速度场后，由 ODE solver 从噪声积分到数据。还包含条件路径、黎曼路径、离散流和似然计算，可先只读最基础的仿射路径与 ODE。
- **与你的归档衔接**：直接承接 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 中“条件路径期望等于边缘速度场”的推导，并与 [DDPM 笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 对照：DDPM 学噪声/分数并走随机反向链，Flow Matching 学速度场并解 ODE。可复用 [MLP 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 的网络训练经验；当前缺口是 ODE 初值问题、路径端点条件和数值误差，而不是张量基础。
- **已核实入口**：[`AffineProbPath` 的 `sample` 与 `target`](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/flow_matching/path/affine.py) → [`CondOTScheduler` 的线性系数](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/flow_matching/path/scheduler/scheduler.py) → [`ODESolver.sample` 与 `compute_likelihood`](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/flow_matching/solver/ode_solver.py) → [路径形状与目标转换测试](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/tests/path/test_path.py) → [解析流 `3t²` 的 ODE solver 测试](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/tests/solver/test_ode_solver.py)。最小二维示例见 [`examples/standalone_flow_matching.ipynb`](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/examples/standalone_flow_matching.ipynb)。
- **最小练习与验收**：固定 `B=2, D=2` 的 `x0`、`x1` 与 `t=[0.25, 0.75]`，手算 `x_t=(1-t)x0+t*x1` 和速度 `x1-x0`，再与 `AffineProbPath(CondOTScheduler()).sample(x0, x1, t)` 对照。验收：输出形状均为 `[2,2]`，float64 最大绝对误差 `<1e-12`，并额外检查 `t=0` 回到 `x0`、`t=1` 到达 `x1`。第二阶段用一个恒速向量场，比较手写 Euler 一步更新与 `ODESolver` 的结果，记录步长减半后误差的变化；最后解释为何这只验证路径与积分器的一致性，不验证训练后的生成质量。
- **资源、限制与难点**：二维路径和 ODE 检查只需 CPU；[`pyproject.toml`](https://github.com/facebookresearch/flow_matching/blob/11568d37f8d5a080e12aa7b5305d9c35ae07d136/pyproject.toml) 要求 Python ≥3.9，核心依赖为 `numpy`、`torch`、`torchdiffeq`。CC BY-NC 4.0 限制商用，不等于可直接复制进其他项目。二维 notebook 训练成本很低，图像/高维示例的成本未在用户设备验证；不要一开始同时跑训练、似然和黎曼路径示例。

### 2. [conditional-flow-matching — 比较独立耦合、OT-CFM 与 Schrödinger Bridge](https://github.com/atong01/conditional-flow-matching)

- **分类、评分与适配度**：B — Stretch；**88/100；★★★★☆（4/5）**。最适合补上“同一个边缘分布可由不同源—目标耦合诱导出不同路径”这一层；二维实验可控，但可选变体较多，需要主动收窄范围。
- **检索时约 star 数**：**2.6k**，检索于 2026-10-26；约 227 forks、43 个开放 issue，MIT 许可。[仓库元数据](https://api.github.com/repos/atong01/conditional-flow-matching)
- **维护证据**：默认分支抽样提交为 [`7c65385`（2026-07-20 UTC，加入 Contributor Covenant）](https://github.com/atong01/conditional-flow-matching/commit/7c653857de4c25b979a740ef8b6a5d5ddb09b6c1)；2026-04 还修正过 transport assignment 与 CFM 文档公式。最近 release 为 [v1.0.7（2025-03-11）](https://github.com/atong01/conditional-flow-matching/releases/tag/1.0.7)，近期主要是小修而非大版本功能更新。
- **核心功能与知识点**：`ConditionalFlowMatcher` 采样 `x_t=(1-t)x0+t*x1`、目标 `u_t=x1-x0`，并提供 independent CFM、exact OT-CFM、Schrödinger Bridge CFM、target CFM 和 VP 路径等变体。值得学习的是：条件路径公式本身不变，改变的是如何把源样本与目标样本配对，以及由此产生的轨迹、训练方差和采样路径。
- **与你的归档衔接**：继续承接 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 的条件路径与边缘化部分，并把 [DDPM 笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 中“加噪路径固定”与这里“训练耦合可选择”区分开。前置是线性规划/OT 的基本直觉和二维高斯采样；缺口是耦合、代价矩阵与 mini-batch OT 的近似关系，不要求先学大型图像生成。
- **已核实入口**：[`ConditionalFlowMatcher` 及各 CFM 变体](https://github.com/atong01/conditional-flow-matching/blob/7c653857de4c25b979a740ef8b6a5d5ddb09b6c1/torchcfm/conditional_flow_matching.py) → [不同变体的解析公式与形状测试](https://github.com/atong01/conditional-flow-matching/blob/7c653857de4c25b979a740ef8b6a5d5ddb09b6c1/tests/test_conditional_flow_matcher.py) → [2D 八高斯到双月分布教程](https://github.com/atong01/conditional-flow-matching/blob/7c653857de4c25b979a740ef8b6a5d5ddb09b6c1/examples/2D_tutorials/tutorial_training_8_gaussians_to_moons.ipynb) → [MNIST 示例](https://github.com/atong01/conditional-flow-matching/blob/7c653857de4c25b979a740ef8b6a5d5ddb09b6c1/examples/images/mnist_example.ipynb)。
- **最小练习与验收**：先固定 8 组二维 `(x0,x1)` 和 5 个 `t`，手算 `mu_t`、`u_t`，与 `ConditionalFlowMatcher` 的独立耦合输出逐项比较；验收为形状 `[8,2]`、float64 最大误差 `<1e-12`。再构造“同序配对”和“逆序配对”两组端点，计算平均 `||x1-x0||²` 与几条采样轨迹，说明耦合改变的是路径而不是两个边缘分布。若继续用 exact OT-CFM，必须固定 8 个点、固定代价矩阵并保存分配结果；能解释分配为何改变，才算完成，不以 notebook 出图代替理解。
- **资源、限制与难点**：[`pyproject.toml`](https://github.com/atong01/conditional-flow-matching/blob/7c653857de4c25b979a740ef8b6a5d5ddb09b6c1/pyproject.toml) 要求 `torch>=1.11`，还依赖 torchdyn、torchdiffeq、POT、pandas 等；二维部分可 CPU 运行，MNIST 示例建议单 GPU 但资源未测。POT 和精确 OT 会增加安装与数值排查成本；Schrödinger Bridge 还涉及额外随机过程，不应与基础 CFM 同一轮混做。mini-batch OT 只是批内近似，不能据此宣称得到全局最优耦合。

### 3. [rectified-flow-pytorch — 用 Reflow 观察轨迹拉直](https://github.com/lucidrains/rectified-flow-pytorch)

- **分类、评分与适配度**：B — Stretch；**84/100；★★★★☆（4/5）**。`RectifiedFlow` 与 `Reflow` 的主线清楚，适合在理解前两项后做二维轨迹实验；仓库同时包含大量后续变体和工程封装，必须只取基础类，避免被周边模块淹没。
- **检索时约 star 数**：**489**，检索于 2026-10-26；约 38 forks、8 个开放 issue，MIT 许可。[仓库元数据](https://api.github.com/repos/lucidrains/rectified-flow-pytorch)
- **维护证据**：默认分支抽样提交为 [`688cad5`（2026-10-13 UTC，调整 recurrent state/latents）](https://github.com/lucidrains/rectified-flow-pytorch/commit/688cad582422f807adffb32ab8f8bf511fec1e89)；2026-10-07 还修改了 reverse ODE 的归一化处理。最近 release 为 [v0.6.6（2026-01-28）](https://github.com/lucidrains/rectified-flow-pytorch/releases/tag/0.6.6)，但包版本已到 `0.14.0`，因此 release 标签不能代表全部最新提交。
- **核心功能与知识点**：`RectifiedFlow.forward` 在噪声与数据间做线性插值，令目标速度为 `data-noise`；`sample` 通过反向 ODE 生成，支持预测 flow、noise 或 clean。`reflow.py` 先用冻结模型生成 `(noise, sampled_output)` 新耦合，再用更直的配对继续训练。值得学习的是：一次训练学到的是某个耦合诱导的速度场，Reflow 改变的是下一轮训练样本的配对。
- **与你的归档衔接**：在 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 的直线路径基础上，进一步观察“直线插值目标”与“最终采样轨迹是否直”并非同一件事；可复用 [MLP 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 的二维回归训练流程。前置是 Euler 积分、端点配对和基本曲线/损失读取；当前缺口是 Reflow 的两阶段数据生成，不需要先掌握仓库里的图像模型。
- **已核实入口**：[`RectifiedFlow.forward` 的插值、目标速度与采样](https://github.com/lucidrains/rectified-flow-pytorch/blob/688cad582422f807adffb32ab8f8bf511fec1e89/rectified_flow_pytorch/rectified_flow.py) → [`Reflow` 的冻结生成与再配对](https://github.com/lucidrains/rectified-flow-pytorch/blob/688cad582422f807adffb32ab8f8bf511fec1e89/rectified_flow_pytorch/reflow.py) → [形状、梯度与 NanoFlow 反演测试](https://github.com/lucidrains/rectified-flow-pytorch/blob/688cad582422f807adffb32ab8f8bf511fec1e89/tests/test_flow.py) → [`pyproject.toml` 的 Python/PyTorch 约束](https://github.com/lucidrains/rectified-flow-pytorch/blob/688cad582422f807adffb32ab8f8bf511fec1e89/pyproject.toml)。
- **最小练习与验收**：先用一个只记录输入的 trivial model 调用 `RectifiedFlow.forward`，核对 `B=2, D=2, t=[0.25,0.75]` 时的 `x_t` 与 `data-noise`，要求 float64 误差 `<1e-12`。随后只训练一个二维 MLP 速度场 200–500 步，固定 3 个随机种子，用同一批评估噪声计算每个 `(noise, generated)` 对在若干 `t` 上“模型速度与端点割线 `generated-noise` 的均方偏差”；再按 `Reflow` 生成新配对并短训，比较前后该偏差的中位数与种子间波动。验收需保存 loss、评估偏差和至少 20 条轨迹图；偏差下降只能说明轨迹更直，不能单独证明分布拟合更好。
- **资源、限制与难点**：[`pyproject.toml`](https://github.com/lucidrains/rectified-flow-pytorch/blob/688cad582422f807adffb32ab8f8bf511fec1e89/pyproject.toml) 要求 Python ≥3.10、PyTorch ≥2.0，并依赖 torchdiffeq、torchvision、x-unet、einops/einx、accelerate 等。二维 MLP 实验可在 CPU 起步，但安装面明显大于前两项，图像示例的资源未测。仓库覆盖面很广，`RectifiedFlow` 之外的蒸馏、NanoFlow、图像模型等不应混入第一轮；三种子小实验也不能替代论文级复现。

本周推荐顺序：**flow_matching → conditional-flow-matching → rectified-flow-pytorch**。先验证路径与 ODE，再理解耦合如何改变路径，最后观察 Reflow 的轨迹拉直。

最优先动手的一项任务：完成 `flow_matching` 的二维路径恒等式与 Euler/ODE solver 对照，提交一张包含 `t`、手算 `x_t/u_t`、库输出、最大绝对误差及端点检查的小表；先不训练网络。

本周总结：把当前 Flow Matching 精读落到可复核的路径、耦合和积分实验上，同时明确“源码可读、示例可运行、个人独立验证”是三件不同的事。

## 2026-W45（2026-11-02 至 2026-11-08）

- **归档依据与本次判断**：2026-11-02 只读抽样核对了 [README.md](README.md)、[AI learning/README.md](AI%20learning/README.md)、[D2L 练习导航](AI%20learning/D2L-李沐/Practice/README.md)、[Paper/README.md](Paper/README.md)、[DDPM 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 与 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md)；本地 `origin` 为 `https://github.com/Noahxie83/Learning.git`。当前记录显示 D2L（PyTorch）已学完，个人练习覆盖线性回归、Softmax、MLP 与 Dropout；DDPM 系统学习是当前主线，概率与随机过程阶段已于 2026-10-23 结束，并且已有 Flow Matching 的完整精读记录。近期可核对的提交包括 `70bb4f5`（2026-10-25，新增随机热力学资料）、`1b47c2d`（2026-10-24，对齐 README 学习状态与练习导航）和 `ee17878`（2026-10-23，修正本地导航引用）。因此本次按“已能训练基础模型、需要把 DDPM 的离散加噪链连接到连续 SDE/ODE”筛选，而不是从 PyTorch 入门开始。尚未确认：是否已独立实现 score SDE、概率流 ODE 或复现论文的 FID/似然数值；笔记存在和源码可读都不等于实验完成。本任务没有安装依赖、下载模型或数据，也没有运行训练或用户代码；下面的最小实验是后续建议，不是本次已完成的验证。
- **检索口径**：2026-11-02 实时查看三个仓库的默认分支、源码、测试、依赖和 GitHub 元数据，星数只表示当时热度。W44 已记录 `flow_matching`、`conditional-flow-matching` 与 `rectified-flow-pytorch`，本周不再把同一仓库当作新推荐；以下三个项目分别补 continuous-time score SDE、可检验的 ODE 积分器和扩散模型设计空间。三个仓库是候选顺序，不要求同时启动。
- **分类口径**：A — Learn Now 可依靠现有 PyTorch 训练能力直接开始；B — Stretch 只差一两个明确前置；C — Advanced 有清晰衔接但涉及较高算力或复杂系统。本周按 A/B/C 与个人适配度排序，不以 star 数代替判断。

### 1. [score_sde_pytorch — 把 DDPM 提升到连续时间 SDE](https://github.com/yang-song/score_sde_pytorch)

- **分类、评分与适配度**：B — Stretch；**91/100；★★★★★（5/5）**。与当前 DDPM 主线和概率、随机过程背景直接衔接，能把离散噪声链、分数匹配、反向 SDE 与概率流 ODE 放在同一套代码中理解；前置缺口主要是连续时间随机微分方程与 reverse-time drift，而不是 Python 或张量基础。
- **检索时约 star 数**：**2.1k**，检索于 2026-11-02；约 360 forks、56 个开放 issue，Apache-2.0 许可。[仓库元数据](https://api.github.com/repos/yang-song/score_sde_pytorch)
- **维护证据**：默认分支抽样 HEAD 为 [`cb1f359`（2022-11-10，合并文档修正）](https://github.com/yang-song/score_sde_pytorch/commit/cb1f359f4aadf0ff9a5e122fe8fffc9451fd6e44)；GitHub 元数据的 `pushed_at` 为 2024-07-14，说明仓库页面或非默认分支有后续推送，但本次抽查的默认分支核心提交仍是旧的 2022 版本。应把它当作稳定的研究参考实现，而不是活跃框架；[`requirements.txt`](https://github.com/yang-song/score_sde_pytorch/blob/cb1f359f4aadf0ff9a5e122fe8fffc9451fd6e44/requirements.txt) 还固定了 `tensorflow==2.4.0`、`tensorflow-gan==2.0.0` 等旧依赖，完整训练流程的环境兼容性需要单独确认。
- **核心功能与知识点**：`sde_lib.py` 定义抽象 `SDE`、`VPSDE`、`subVPSDE` 与 `VESDE`，给出前向漂移/扩散、marginal mean/std、反向 SDE 和概率流 ODE；`VPSDE.discretize` 明确标注为 DDPM discretization，因此可以逐项检查“连续 SDE”如何退化成熟悉的离散 DDPM 步骤。`losses.py` 的 `get_sde_loss_fn` 用随机时间、扰动样本和 score matching 目标训练网络；`sampling.py` 则把预测器、校正器、反向 SDE 和 black-box ODE sampler 组合起来。值得学习的是漂移、扩散、score、反向时间和 ODE 之间的关系，而不是只记住某个模型名。
- **与你的归档衔接**：直接承接 [DDPM 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 中的闭式加噪、噪声预测与反向链推导，也承接 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 中速度场和 ODE 的视角。可复用 [MLP 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 的训练循环来先拟合一个小型 score 函数；当前应优先补齐连续时间系数、`E[score]` 与 reverse-time equation 的含义，暂时不需要直接训练 NCSN++ 图像模型。
- **已核实入口**：[`SDE.reverse` 的 reverse drift 与概率流分支](https://github.com/yang-song/score_sde_pytorch/blob/cb1f359f4aadf0ff9a5e122fe8fffc9451fd6e44/sde_lib.py) → [`VPSDE.sde`、`marginal_prob` 与 DDPM 离散化](https://github.com/yang-song/score_sde_pytorch/blob/cb1f359f4aadf0ff9a5e122fe8fffc9451fd6e44/sde_lib.py) → [`get_sde_loss_fn`](https://github.com/yang-song/score_sde_pytorch/blob/cb1f359f4aadf0ff9a5e122fe8fffc9451fd6e44/losses.py) → [`get_ode_sampler` 与 predictor/corrector](https://github.com/yang-song/score_sde_pytorch/blob/cb1f359f4aadf0ff9a5e122fe8fffc9451fd6e44/sampling.py) → [论文入口](https://openreview.net/forum?id=PxTIG12RRHS)。这些入口是源码检查结果，不代表作者报告的性能已经在用户设备复现。
- **最小练习与验收**：先用核心 `sde_lib.py` 做一个不需要数据集的 float64 检查。固定 `B=2`，令 `x=[[[[0.3]]], [[[-0.4]]]]`、`t=[0.25,0.75]`、`VPSDE(beta_min=0.1,beta_max=20)`；手算 `beta_t`、`drift=-0.5*beta_t*x`、`diffusion=sqrt(beta_t)`，与 `VPSDE.sde(x,t)` 比较，要求两者形状均为 `[2,1,1,1]` 且最大绝对误差 `<1e-12`。再用一个明确标注为“假模型”的 `score_fn=lambda x,t:-x` 调用 `VPSDE().reverse(..., probability_flow=True).sde(x,t)`，验收反向扩散项严格为 0，且 drift 等于 `f - 0.5*g^2*score`；保存一张包含 `t`、`beta_t`、`f`、`g`、反向 drift 和误差的对照表，并写明这不是训练后的 score，也不是生成质量验证。
- **资源、限制与难点**：上述 float64 检查只需 CPU 和 PyTorch；完整训练/评测需要图像数据、checkpoint 和旧版 TensorFlow 依赖，资源与本机兼容性未验证。`sampling.py` 的黑盒 ODE 路径使用 SciPy，默认设备与配置偏 CUDA；不要直接把某个 README 的 FID 当成个人复现结果。最大的学习难点不是 API，而是把正向 SDE、反向时间、score 的符号和概率流 ODE 的系数一一对应起来。

### 2. [torchdiffeq — 用可检验的 ODE 积分器承接 Flow Matching](https://github.com/rtqichen/torchdiffeq)

- **分类、评分与适配度**：A — Learn Now；**90/100；★★★★★（5/5）**。现有 PyTorch 能力足以直接开始，CPU 也能完成解析解对照；虽然它是通用数值库而不是完整生成模型，但正好补齐 DDPM 概率流、Flow Matching 采样和 Neural ODE 的共同地基。
- **检索时约 star 数**：**6.5k**，检索于 2026-11-02；约 1.0k forks、109 个开放 issue，MIT 许可。[仓库元数据](https://api.github.com/repos/rtqichen/torchdiffeq)
- **维护证据**：默认分支抽样提交为 [`657943a`（2025-04-04，合并 implicit solvers 相关改动）](https://github.com/rtqichen/torchdiffeq/commit/657943acefa826ef04c025ebeb1ff5e9d60dc268)；项目维护时间跨度较长，最近改动与求解器能力有关，而不是单纯文档更新。这个仓库的核心 API 很小，适合先锁定稳定版本再学习，不必等待新功能。
- **核心功能与知识点**：`odeint(func, y0, t, method=...)` 求解初值问题 `dy/dt=f(t,y)`；默认 `dopri5` 自适应步长，另有 `euler`、`midpoint`、`rk4` 等固定步长求解器。`odeint_adjoint` 通过 adjoint ODE 以较低内存反向传播，且要求可训练函数为 `nn.Module`（或显式提供参数）。值得学习的是局部截断误差、`rtol/atol`、步长控制、函数评价次数 NFE，以及为什么 ODE 采样器的数值误差会影响生成结果。
- **与你的归档衔接**：承接 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 中从速度场解 ODE 的步骤，也可把 [DDPM 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 的概率流采样改写成同一套 `odeint` 接口。它还能复用你已有的 PyTorch 梯度训练经验；当前缺口是 ODE 数值分析和 adjoint 的直觉，不是自动微分基础。
- **已核实入口**：[`odeint` 的求解器注册、默认容差与时间网格](https://github.com/rtqichen/torchdiffeq/blob/657943acefa826ef04c025ebeb1ff5e9d60dc268/torchdiffeq/_impl/odeint.py) → [`odeint_adjoint` 与伴随反向传播](https://github.com/rtqichen/torchdiffeq/blob/657943acefa826ef04c025ebeb1ff5e9d60dc268/torchdiffeq/_impl/adjoint.py) → [解析解与容差测试](https://github.com/rtqichen/torchdiffeq/blob/657943acefa826ef04c025ebeb1ff5e9d60dc268/tests/odeint_tests.py) → [梯度/adjoint 测试](https://github.com/rtqichen/torchdiffeq/blob/657943acefa826ef04c025ebeb1ff5e9d60dc268/tests/gradient_tests.py) → [二维螺旋 ODE 示例](https://github.com/rtqichen/torchdiffeq/blob/657943acefa826ef04c025ebeb1ff5e9d60dc268/examples/ode_demo.py) → [Neural ODE 论文](https://arxiv.org/abs/1806.07366)。[`setup.py`](https://github.com/rtqichen/torchdiffeq/blob/657943acefa826ef04c025ebeb1ff5e9d60dc268/setup.py) 声明 `torch>=1.5.0`、`scipy>=1.4.0` 与 Python `~=3.6`，实际现代环境仍需自行做兼容检查。
- **最小练习与验收**：固定 `f(t,y)=-y`、`y(0)=1`、`t=linspace(0,1,5)`，分别用 `euler`、`midpoint`、`rk4` 和默认 `dopri5` 求 `y(1)`，与解析解 `exp(-1)` 比较并记录最大绝对误差和 NFE。验收：各方法的误差表可重复；固定步长方法的误差在步长减半后下降；`dopri5` 在收紧 `rtol/atol` 后误差下降且 NFE 增加。第二步把 `f` 写成一层 `nn.Module`，令损失为 `y(1)^2`，比较 `odeint_adjoint` 对 `y(0)` 的梯度与直接 autograd 结果，要求相对误差 `<1e-4`，并解释 O(1) 内存换来的额外求解成本。只验证积分器和梯度，不代表已验证某个生成模型的采样质量。
- **资源、限制与难点**：解析标量/二维例子可在 CPU 上运行，依赖只有 PyTorch 与 SciPy；它不是数据集或预训练模型项目，因此学习收益取决于你是否主动做误差表和梯度对照。自适应求解器会隐藏实际步长，应同时记录 NFE 与容差；`odeint_adjoint` 的函数参数收集规则和反向容差可能造成“结果接近但梯度不同”，不能只看一次前向输出。

### 3. [edm — 扩散模型设计空间、预条件与采样器](https://github.com/NVlabs/edm)

- **分类、评分与适配度**：C — Advanced；**84/100；★★★★☆（4/5）**。与 DDPM 主线高度相关，源码把噪声水平、损失权重、网络预条件和 Euler/Heun 采样拆得很清楚；但官方训练配置是 8 张 V100、Python 3.8–3.10、PyTorch 1.12.1 的重型研究代码，适合先读公式再做 CPU 小转写，不适合当前直接启动完整训练。
- **检索时约 star 数**：**2.0k**，检索于 2026-11-02；约 216 forks、16 个开放 issue。GitHub API 将许可标记为 `NOASSERTION`，而 [README](https://github.com/NVlabs/edm/blob/008a4e5316c8e3bfe61a62f874bddba254295afb/README.md) 明确为 CC BY-NC-SA 4.0，不能按宽松软件许可直接复用。
- **维护证据**：默认分支抽样提交为 [`008a4e5`（2024-03-16，修复 PyTorch 2.1 下的 DDP 一致性问题）](https://github.com/NVlabs/edm/commit/008a4e5316c8e3bfe61a62f874bddba254295afb)。README 明确说明这是研究参考实现和一次性 code drop，不接受外部 PR；因此不要把它当作持续维护的工程依赖，而应把它当作论文方法、公式和实验配置的第二手核对材料。
- **核心功能与知识点**：`training/loss.py` 同时给出 VP、VE 与 EDM 三种去噪目标；`training/networks.py` 的 `EDMPrecond` 把网络输出通过 `c_skip`、`c_out`、`c_in` 和 `c_noise` 预条件化，降低不同噪声水平下的学习难度；`generate.py` 的 `edm_sampler` 和 `ablation_sampler` 拆出噪声 schedule、Euler/Heun、churn、缩放和步数。`fid.py` 还展示 FID 的均值/协方差统计与参考统计文件，便于区分“生成图像”和“评测结论”。
- **与你的归档衔接**：直接承接 [DDPM 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/DDPM/DDPM.md) 的噪声预测目标和采样链，但把关注点从“单个 DDPM 参数化”移到“哪些设计选择真正影响训练和采样”。Flow Matching 笔记中的连续时间与 ODE solver 也能帮助比较不同 schedule 和 solver。可复用 [D2L 的 MLP/Dropout 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 做向量化公式检查，但图像 U-Net、数据管线和 8 卡训练不在当前直接能力范围内；当前缺口是扩散预条件、FID 统计和高噪声下的数值稳定性。
- **已核实入口**：[`VPLoss`、`VELoss` 与 `EDMLoss`](https://github.com/NVlabs/edm/blob/008a4e5316c8e3bfe61a62f874bddba254295afb/training/loss.py) → [`VPPrecond`、`VEPrecond` 与 `EDMPrecond`](https://github.com/NVlabs/edm/blob/008a4e5316c8e3bfe61a62f874bddba254295afb/training/networks.py) → [`edm_sampler` 与 `ablation_sampler`](https://github.com/NVlabs/edm/blob/008a4e5316c8e3bfe61a62f874bddba254295afb/generate.py) → [`train.py` 的预条件与 loss 组装](https://github.com/NVlabs/edm/blob/008a4e5316c8e3bfe61a62f874bddba254295afb/train.py) → [FID 统计与评估入口](https://github.com/NVlabs/edm/blob/008a4e5316c8e3bfe61a62f874bddba254295afb/fid.py) → [论文](https://arxiv.org/abs/2206.00364)。这些是作者实现和论文入口，本次没有运行官方 checkpoint 或复现 FID。
- **最小练习与验收**：不加载图像数据，先做一维公式转写：取 `sigma_data=0.5`、`sigma=[0.1,1.0,10.0]`，按 `EDMPrecond` 定义手算 `c_skip=sigma_data^2/(sigma^2+sigma_data^2)`、`c_out=sigma*sigma_data/sqrt(sigma^2+sigma_data^2)`、`c_in=1/sqrt(sigma^2+sigma_data^2)` 与 `c_noise=log(sigma)/4`；检查返回值形状为 `[3,1,1,1]`、全部有限，并与源码公式逐项一致。再用 `rho=7, sigma_min=0.002, sigma_max=80, num_steps=5` 计算 EDM schedule，验收各 `sigma_t` 单调下降、最后附加 0，并用 `D(x,sigma)=x` 的假去噪器执行一次 Euler 更新，手算与程序结果最大误差 `<1e-12`。这只验证预条件与 sampler 的算术，不验证图像质量；不要用一次玩具更新宣称复现 EDM 的 FID。
- **资源、限制与难点**：[`environment.yml`](https://github.com/NVlabs/edm/blob/008a4e5316c8e3bfe61a62f874bddba254295afb/environment.yml) 指定 Python 3.8–3.10、PyTorch 1.12.1；README 说明采样需至少一张高端 NVIDIA GPU，训练示例为 8 张 V100，Windows 虽支持但 Linux 更推荐。官方脚本默认 CUDA、pickle 网络和下载模型；当前机器未验证。最大难点是预条件、噪声 schedule、Heun/Euler 与 FID 统计之间的变量很多，应先固定一个假去噪器和固定种子做算术检查，再考虑小图像实验。

本周推荐顺序：**score_sde_pytorch → torchdiffeq → edm**。先用分数 SDE 把 DDPM 的连续时间形式对齐，再用可验证的积分器检查路径和梯度，最后只在有余力时阅读 EDM 的设计空间；三个项目不是要求同时启动。

最优先动手的一项任务：完成 `score_sde_pytorch` 的 float64 `VPSDE.sde` 与 reverse probability-flow 对照表，先把 `beta_t`、`drift`、`diffusion`、score 和概率流 ODE 的公式对齐，不下载图像数据、不启动训练。

本周总结：把当前 DDPM 精读推进到连续时间 SDE、ODE 数值检查与预条件公式，同时保持“源码可读、玩具算术通过、论文数值复现”三者的证据边界。

## 2026-W46（2026-11-09 至 2026-11-15）

- **归档依据与本次判断**：2026-11-09 只读抽样核对了 [README.md](README.md)、[AI learning/README.md](AI%20learning/README.md)、[D2L 练习导航](AI%20learning/D2L-李沐/Practice/README.md)、[Paper/README.md](Paper/README.md)、[HDPS、FLAIR 论文导航](Paper/Generative-Models/Inverse-Problems/README.md)、[FLAIR 阅读笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md)、[HDPS 完整阅读](Paper/Generative-Models/Inverse-Problems/HDPS/HDPS.md)、[HDPS 代码说明](https://github.com/74587887/HDPS/blob/main/README.md) 与 [FlowDPS 阅读笔记](Paper/Generative-Models/Inverse-Problems/FlowDPS/FlowDPS.md)；本地 `origin` 为 `https://github.com/Noahxie83/Learning.git`。当前记录明确把“阅读论文学习 HDPS、FLAIR”列为学习主线；D2L（PyTorch）已学完，个人练习覆盖线性回归、Softmax、MLP 与 Dropout；概率论与随机过程阶段已于 2026-10-23 结束。近期可核对的提交包括 `721172d`（2026-11-05，整理论文入口并同步 HDPS、FLAIR 资料）、`9847d00`（2026-11-03，对齐课程导航中的当前主线）与 `a87137f`（2026-11-03，同步论文资料并更新学习导航）。因此本周从“已有流匹配与逆问题阅读、能训练基础模型”出发，重点检查后验采样中的测量一致性、潜空间梯度和像素域修正，而不是再安排 PyTorch 入门。尚未确认：是否已独立实现或复现 FLAIR、FlowDPS、HDPS 的数值结果；阅读笔记、资料归档和源码可读都不等于实验完成。本任务没有安装依赖、下载模型或数据，也没有运行训练或用户代码；下面的最小实验是后续建议，不是本次已完成的验证。
- **检索口径**：2026-11-09 实时查看三个仓库的主页、固定提交源码、依赖声明和 GitHub 元数据，星数只表示当时热度。W45 已记录 `score_sde_pytorch`、`torchdiffeq` 与 `edm`，本周不把同一仓库无实质变化地重复推荐；以下三个项目直接承接当前 HDPS、FLAIR 主线，并分别覆盖潜空间后验优化、流模型逆问题基线以及像素域与潜空间的混合修正。三个仓库是候选顺序，不要求同时启动。
- **分类口径**：A — Learn Now 可依靠现有 PyTorch 训练能力直接开始；B — Stretch 只差一两个明确前置；C — Advanced 有清晰衔接但涉及较高算力或复杂系统。本周按 A/B/C 与个人适配度排序，不以 star 数代替判断。

### 1. [FLAIR — 用变分后验采样连接流模型与图像逆问题](https://github.com/prs-eth/FLAIR)

- **分类、评分与适配度**：B — Stretch；**95/100；★★★★★（5/5）**。与当前 FLAIR 阅读、Flow Matching 笔记和逆问题主线直接衔接；现有 PyTorch 能力足以先做投影与优化玩具检查，完整推理则需要补 SD3/VAE 接口、潜空间正则和测量算子三个明确前置。扣分主要来自官方推理依赖较大的预训练模型，而不是原理无法理解。
- **检索时约 star 数**：**78**，检索于 2026-11-09；约 5 forks、0 个开放 issue，GitHub API 未识别许可证。[仓库元数据](https://api.github.com/repos/prs-eth/FLAIR)
- **维护证据**：默认分支抽样 HEAD 为 [`c208e54`（2025-10-13，更新 requirements 中的包版本）](https://github.com/prs-eth/FLAIR/commit/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14)；本次没有发现足以证明近期活跃代码开发的新提交。它更适合作为论文方法、配置和推理流程的参考实现，而不是持续维护的工程依赖；使用前应单独核对 SD3 权重、CUDA 与 Python 兼容性。
- **核心功能与知识点**：README 把 FLAIR 定义为基于流的后验采样器。`VariationalPosterior` 先由退化算子得到伪逆初值并编码到潜空间，然后在时间步上交替做生成先验更新与数据项优化；`data_term` 对解码后的图像计算 MSE，并按 `likelihood_steps` 和早停阈值优化潜变量；`_compute_regularization_term` 使用速度或噪声预测构造正则项；`projection` 用 `x - A†Ax + A†y` 的形式把观测投影回可行域。值得学习的是测量一致性、生成先验、潜空间编码和正则权重如何共同决定后验更新，而不是只记一个端到端命令。
- **与你的归档衔接**：直接承接 [FLAIR 阅读笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md) 与 [HDPS、FLAIR 论文导航](Paper/Generative-Models/Inverse-Problems/README.md)，也可用 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 中的速度场和 ODE 视角理解时间步更新。可复用 [MLP 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 的优化循环和 [Dropout 练习](AI%20learning/D2L-李沐/Practice/Dropout.py) 的正则化直觉；当前缺口是测量算子的伪逆、潜空间梯度和 SD3/VAE 接口，而不是反向传播基础。
- **已核实入口**：[`VariationalPosterior.data_term`](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/src/flair/var_post_samp.py#L68) → [`projection`](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/src/flair/var_post_samp.py#L89) → [`forward` 的时间步与优化循环](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/src/flair/var_post_samp.py#L104) → [`_compute_regularization_term`](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/src/flair/var_post_samp.py#L238) → [退化算子](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/src/flair/degradations.py#L8) → [推理入口](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/inference_scripts/run_image_inv.py#L49) → [x12 配置](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/configs/x12.yaml) → [论文](https://arxiv.org/abs/2506.02680)。这些是源码和论文入口，本次没有运行官方 SD3 推理或复现指标。
- **最小练习与验收**：不加载 SD3，先做一个 float64 的线性逆问题检查。取 `A=[[1,0,0,0],[0,1,0,0]]`、`x0=[1,2,3,4]`、`y=A x0`，实现 `P(x)=x-A^T(AA^T)^(-1)(Ax-y)`，核对 `P(x)` 的形状为 `[1,4]`、`A P(x)` 与 `y` 的最大绝对误差 `<1e-12`、观测坐标等于 `y` 且未观测坐标保持为 `3,4`。第二步令 `z∈R^2`、`D(z)=[z1,z2,0,0]`，用固定种子跑 5 步数据项 SGD 和 5 步二次正则 SGD，分别记录 `||AD(z)-y||_2`、`||z-z_init||_2` 与每步更新量。验收：数据项残差总体下降，正则项单独更新可能提高数据残差，交替顺序不同会得到不同最终 `z`；保存一张可重复的步骤表并解释 `data_term`、正则项和投影各自的职责。这个玩具检查只验证公式与更新方向，不验证图像质量。
- **资源、限制与难点**：上述检查只需 CPU 和 PyTorch；官方配置使用 `SD3`、768 分辨率、50 个采样步、15 个 likelihood 步和 guidance 2，[requirements.txt](https://github.com/prs-eth/FLAIR/blob/c208e54a84263cfc4ec1620cd1f8e77b5bca7d14/requirements.txt) 固定 `torch==2.4.1`、`diffusers==0.32.2` 与 `transformers==4.45.1`。完整推理需要预训练 SD3/VAE 权重，实际显存和 Windows 兼容性未在本次核实；`use_tiny_ae` 也不能替代对模型下载和 CUDA 环境的检查。最大难点是把“像素测量残差”与“潜空间正则梯度”分开解释，并避免把一次可运行推理误写成论文数值复现。

### 2. [FlowDPS — 将扩散逆问题求解器推进到流模型](https://github.com/FlowDPS-Inverse/FlowDPS)

- **分类、评分与适配度**：B — Stretch；**89/100；★★★★☆（4/5）**。它是 FLAIR 与 HDPS 的直接前序基线，代码集中展示了如何把扩散中的 likelihood gradient 改写成流模型潜空间的数据一致性更新；前置只有线性逆算子、伪逆和流 ODE，适合先做二维对照，再阅读 SD3 版本。
- **检索时约 star 数**：**79**，检索于 2026-11-09；约 7 forks、4 个开放 issue，GitHub API 未识别许可证。[仓库元数据](https://api.github.com/repos/FlowDPS-Inverse/FlowDPS)
- **维护证据**：默认分支 HEAD 为 [`8361843`（2025-07-17，更新 README）](https://github.com/FlowDPS-Inverse/FlowDPS/commit/83618433cece8cbcd056344cf11c021c37f5e186)；更早的代码改动可追到 2025-03-14 对 `solve_arbitrary.py` 与 requirements 的更新。仓库近期没有明显的新开发活动，因此按“稳定的论文参考代码”使用，而不是按活跃框架对待；依赖和 SD3 接口需要单独验证。
- **核心功能与知识点**：README 说明 FlowDPS 将扩散逆问题求解器中的“去噪先验 + likelihood gradient”扩展到 flow matching，并且不需要额外训练。`SD3FlowDPS.data_consistency` 在超分辨率任务中使用 `A†y-A†Ax`，在其他线性任务中使用 `A^T y-A^T A x`，通过解码器把图像残差反传到潜变量，迭代 3 次后用步长更新；主采样循环再把数据一致性结果与流模型的 `z0t` 混合，并按噪声 schedule 重新加噪。值得学习的是流模型速度预测、潜变量解码、测量算子和后验更新之间的数据流。
- **与你的归档衔接**：直接承接 [FlowDPS 阅读笔记](Paper/Generative-Models/Inverse-Problems/FlowDPS/FlowDPS.md) 与 [HDPS、FLAIR 论文导航](Paper/Generative-Models/Inverse-Problems/README.md)，也是理解 HDPS 为什么进一步引入像素域修正的基线。可用 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 对照速度场和 ODE 采样，用 [MLP 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 复用梯度下降循环；当前缺口是伪逆、测量矩阵的零空间和“潜空间梯度不能表示所有像素方向”这一几何直觉。
- **已核实入口**：[`SD3FlowDPS.data_consistency`](https://github.com/FlowDPS-Inverse/FlowDPS/blob/83618433cece8cbcd056344cf11c021c37f5e186/sd3_sampler.py#L247) → [采样循环中的混合与重新加噪](https://github.com/FlowDPS-Inverse/FlowDPS/blob/83618433cece8cbcd056344cf11c021c37f5e186/sd3_sampler.py#L262) → [solve.py 的测量生成与入口](https://github.com/FlowDPS-Inverse/FlowDPS/blob/83618433cece8cbcd056344cf11c021c37f5e186/solve.py#L29) → [退化算子注册](https://github.com/FlowDPS-Inverse/FlowDPS/blob/83618433cece8cbcd056344cf11c021c37f5e186/functions/degradation.py#L11) → [超分辨率算子](https://github.com/FlowDPS-Inverse/FlowDPS/blob/83618433cece8cbcd056344cf11c021c37f5e186/functions/degradation.py#L76) → [requirements.txt](https://github.com/FlowDPS-Inverse/FlowDPS/blob/83618433cece8cbcd056344cf11c021c37f5e186/requirements.txt) → [论文](https://arxiv.org/abs/2503.08136)。本次没有运行作者脚本或复现四个逆问题指标。
- **最小练习与验收**：做二维线性逆问题的 float64 对照。令 `A=I_2`、`y=[1,2]`、`W=[1,0]^T`、`D(z)=Wz`、`z0=0`，把 FlowDPS 的潜空间更新写成 `g_z=W^T(A†y-A†A D(z))`，同时实现像素空间的直接投影 `x'=x-A†(Ax-y)`。各跑 3 步并记录残差向量 `r=[r1,r2]`、`||r||_2` 和轨迹。验收：像素投影一步后 `||r||_2<1e-12`；潜空间路径只能改变第一坐标，第二坐标残差保持为 2；把 `W` 改成 `I_2` 后两条路径应一致。最后解释为什么秩亏解码器会使某些测量方向无法通过一阶潜空间梯度修正。这个检查不等同于训练 SD3 或验证 FlowDPS 的生成质量。
- **资源、限制与难点**：上述练习只需 CPU；官方推理依赖 SD3、CUDA 和图像数据，README 说明使用 `--efficient_memory` 可在单张 24GB GPU 上运行，但这是作者说明，未在用户设备验证。[requirements.txt](https://github.com/FlowDPS-Inverse/FlowDPS/blob/83618433cece8cbcd056344cf11c021c37f5e186/requirements.txt) 固定 `torch==2.4.1`、`diffusers==0.30.1`、`accelerate==1.4.0`，并包含 CUDA 11.8 相关包。难点是测量矩阵的尺度、伪逆与转置的选择、潜变量半步混合，以及重新加噪的方差是否与时间 schedule 对齐。

### 3. [HDPS — 像素域修正与潜空间对齐的混合后验采样](https://github.com/74587887/HDPS)

- **分类、评分与适配度**：C — Advanced；**84/100；★★★★☆（4/5）**。它和当前 HDPS 精读直接对应，核心问题“解码器秩亏导致潜空间一阶梯度丢失高频测量更新”很有价值；但官方示例使用 SD3、768 分辨率、CUDA 11.8 和较大的显存，仓库又较新且很小，因此列为有明确衔接路径的进阶候选，而不是本周直接启动的工程。
- **检索时约 star 数**：**3**，检索于 2026-11-09；约 0 forks、0 个开放 issue，GitHub API 未识别许可证。[仓库元数据](https://api.github.com/repos/74587887/HDPS)
- **维护证据**：默认分支抽样 HEAD 为 [`1105b54`（2026-10-05，将引用从会议文章改为期刊文章）](https://github.com/74587887/HDPS/commit/1105b54c2c29f7702a34cba677a1b93e74187a4a)；更早还有 `f077236`（2026-08-04，更新论文和 clone 链接）、`d04fad8`（2026-07-26，格式修正）与 `e5f29c0`（2026-07-26，初始版本）。提交历史短且 star 很少，不能把“新近创建”当作成熟维护；本次也没有验证完整论文数值。
- **核心功能与知识点**：README 将问题表述为 First-Order Manifold Blindness：潜空间维度远小于像素空间时，解码器 Jacobian 秩亏，测量残差中位于其零空间的高频方向无法通过一阶潜变量梯度表达。代码用 `data_consistency_x` 在像素空间做带数据项、先验项和随机扰动的 Langevin 式修正，再用 `data_consistency_z` 通过最小化 `sigma * ||x_anchor-D(z)||` 把修正后的图像对齐回潜空间；主循环交替执行二者，并配合 SD3 的速度预测与重新加噪。值得学习的是两个域各自承担的角色、步长与噪声尺度、以及“对齐”不是简单的直接编码。
- **与你的归档衔接**：直接承接 [HDPS 完整阅读](Paper/Generative-Models/Inverse-Problems/HDPS/HDPS.md) 与 [HDPS 代码说明](https://github.com/74587887/HDPS/blob/main/README.md)，也可对照 [FLAIR 阅读笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md) 理解两种后验更新策略的差别。Flow Matching 笔记提供速度场与 ODE 基础，D2L 的 [MLP 练习](AI%20learning/D2L-李沐/Practice/MLP.py) 可复用优化循环；当前缺口是解码器 Jacobian、零空间投影、Langevin 动力学和 SD3 推理资源。
- **已核实入口**：[`SD3HDPS.data_consistency_z`](https://github.com/74587887/HDPS/blob/1105b54c2c29f7702a34cba677a1b93e74187a4a/sd3_sampler.py#L813) → [`data_consistency_x` 的像素域更新](https://github.com/74587887/HDPS/blob/1105b54c2c29f7702a34cba677a1b93e74187a4a/sd3_sampler.py#L828) → [`sample` 的交替循环](https://github.com/74587887/HDPS/blob/1105b54c2c29f7702a34cba677a1b93e74187a4a/sd3_sampler.py#L865) → [solve.py 的测量与算子入口](https://github.com/74587887/HDPS/blob/1105b54c2c29f7702a34cba677a1b93e74187a4a/solve.py#L30) → [退化算子](https://github.com/74587887/HDPS/blob/1105b54c2c29f7702a34cba677a1b93e74187a4a/functions/degradation.py#L11) → [requirements.txt](https://github.com/74587887/HDPS/blob/1105b54c2c29f7702a34cba677a1b93e74187a4a/requirements.txt) → [论文](https://arxiv.org/abs/2608.00537)。这些是源码和论文入口，本次没有运行官方 SD3 实验或复现作者指标。
- **最小练习与验收**：构造一个线性秩亏解码器来检查“一阶失明”，不要加载 SD3。令 `W=[[1,0],[0,1],[0,0],[0,0]]`、`D(z)=Wz`、`z0=0`、`x=Wz`、`y=[1,2,3,4]`、`A=I_4`。分别计算像素梯度 `g_x=2(x-y)` 和潜空间回传梯度 `g_z=W^T g_x`，各做 5 步固定步长更新；记录每步的 `g_x[3:4]`、`g_z`、像素残差和潜空间残差。验收：`g_z` 的最后两个分量严格为 0；潜空间路径无法降低最后两个测量方向的残差；像素路径可以降低全部四个方向。再把像素修正后的 `x` 用最小二乘 `z=W†x` 对齐，记录可表示部分与不可表示部分，说明线性玩具中零空间仍无法恢复，而真实论文依赖非线性解码器的曲率。这个练习只验证“一阶失明”的几何机制，不等同于复现 HDPS 的生成结果。
- **资源、限制与难点**：上述 float64 检查只需 CPU；官方示例固定 `--img_size 768`、SD3 和 CUDA 11.8，[requirements.txt](https://github.com/74587887/HDPS/blob/1105b54c2c29f7702a34cba677a1b93e74187a4a/requirements.txt) 还显式包含 CUDA 相关包，README 说明 `--efficient_memory` 可在单张 24GB GPU 上运行。实际显存、Windows 兼容性和推理时间未在本次验证。难点是区分像素域的 `data_term`、潜空间回传、Langevin 噪声和 decoder inversion 的误差，不要把玩具线性结论外推成对真实 SD3 解码器的定量结论。

本周推荐顺序：**FLAIR → FlowDPS → HDPS**。先读 FLAIR 的投影与数据项更新，再用 FlowDPS 的秩亏例子理解一阶潜空间梯度丢失，最后把同一几何直觉带到 HDPS 的像素域修正；三个项目不是要求同时启动。

最优先动手的一项任务：完成 FLAIR 的 float64 投影与 5 步数据项、正则项对照表，明确 `A†`、`D(z)`、`data_term` 和正则项各自改变什么，不下载 SD3、不启动官方推理。

本周总结：把 HDPS、FLAIR 的论文阅读落到可复核的测量一致性和秩亏梯度实验上，同时保持“源码可读、玩具算术通过、论文数值复现”三者的证据边界。

## 2026-W47（2026-11-16 至 2026-11-22）

- **查阅与检索日期**：2026-11-16，北京时间（Asia/Shanghai）。本周围绕“测量算子与梯度 → DPS 条件修正 → DAPS 内层采样”选择 3 个此前未推荐的仓库。它们是候选顺序，不要求同时启动。
- **本地归档依据**：只读核对 `origin=https://github.com/Noahxie83/Learning.git`；实际抽样采用 [根 README](README.md)、[AI learning/README.md](AI%20learning/README.md)、[D2L 个人练习导航](AI%20learning/D2L-李沐/Practice/README.md)、[Paper/README.md](Paper/README.md)、[HDPS、FLAIR 导航](Paper/Generative-Models/Inverse-Problems/README.md)，并抽样读取 [HDPS 完整阅读](Paper/Generative-Models/Inverse-Problems/HDPS/HDPS.md)、[FLAIR 阅读笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md)、[FlowDPS 阅读笔记](Paper/Generative-Models/Inverse-Problems/FlowDPS/FlowDPS.md) 的开头与结构/相关段落。本次没有进入论文实验目录、课程内部仓库或运行其中代码。指定的 `Paper/GLM/Flow Matching/Flow Matching for Generative Modeling.md` 当前路径不存在；不据此推翻用户已明确确认的 Flow Matching 学习完成状态，也不扩大扫描寻找替代文件。
- **近期提交依据**：本地只读日志显示 `17e3fbd`（2026-11-10 20:59 +08:00，更新 HDPS 阅读笔记）、`721172d`（2026-11-05 21:00 +08:00，整理论文入口）、`a87137f`（2026-11-03 18:35 +08:00，论文资料及主线导航更新）。这是本地历史，未把缓存引用当作远端实时状态，也未执行 fetch/pull。
- **能力判断与未确认事项**：本地仍明确以阅读 HDPS、FLAIR 为主线；D2L（PyTorch）已学完，个人练习导航覆盖线性回归、Softmax、MLP、Dropout。Kira 概率论前两章、MIT 6.041SC 的 U3 已学范围不扩大。三份论文笔记已有系统内容，但笔记完整、提交日期和代码存在不能证明个人已读完、独立实现或完成数值复现；本次仍将这些事项标为待确认。实验完成必须由用户明确确认。
- **历史去重与证据边界**：已核对整个现有周报的 W37、W38、W39、W41–W46 项目标题及仓库链接；本周三仓库均未出现，不补 W40。星数和默认分支提交本次实时通过 GitHub API 查询；固定源码链接使用该次查到的完整 SHA。以下只有资料/源码静态核查及练习设计，没有安装依赖、下载权重或数据、跑通官方程序、复现论文数值或独立复核实验结论。分级面向下述限定练习，不能外推为整库训练难度。

### 1. [DeepInverse / deepinv — 先把测量算子、伴随与高斯数据项验证清楚](https://github.com/deepinv/deepinv)

- **检索日期、约 star 数**：2026-11-16，约 **850**（本次 API 为 853）。[仓库实时元数据](https://api.github.com/repos/deepinv/deepinv)。
- **维护证据**：默认分支最近提交为 [`cd2e33e`](https://github.com/deepinv/deepinv/commit/cd2e33eb79397224677c39b1369d1e382a2aa8c4)，2026-11-15 16:32:38 UTC，即北京时间 11 月 16 日 00:32。实际 diff 将信号处理与测试中的硬编码复数类型改为类型转换方法；属于维护改进，不是新的逆问题算法或效果证据。
- **核心功能与原理价值**：PyTorch 图像逆问题库，将物理前向算子、噪声模型、数据项、优化/采样分开组织。当前值得学的是 `A`、`A_adjoint`、向量—雅可比积，以及高斯负对数似然的梯度；暂不展开全部重建网络。[项目说明](https://github.com/deepinv/deepinv/blob/cd2e33eb79397224677c39b1369d1e382a2aa8c4/README.rst)。
- **与当前主线的衔接**：HDPS 笔记讨论像素域修正与潜空间回映射，FLAIR/FlowDPS 笔记讨论测量一致性。先确认像素域的算子和梯度，再讨论穿过解码器的梯度，可以减少把转置、归一化或广播错误误认为论文差异的风险。
- **前置、缺口与分级评分**：需要已有 PyTorch 自动求导、矩阵转置、内积和链式法则；待补的是“伴随满足内积等式”和“残差范数、平方误差、噪声方差的尺度关系”。**A — Learn Now；92/100；★★★★★**。加分：主线适配、模块清楚、可无权重做精确检查、近期有维护；减分：库较大，整库可选依赖与具体算法并非都适合当前直接运行。
- **已核实源码入口**：[`physics/inpainting.py` 的 `Inpainting`](https://github.com/deepinv/deepinv/blob/cd2e33eb79397224677c39b1369d1e382a2aa8c4/deepinv/physics/inpainting.py) → [`physics/forward.py` 的 `DecomposablePhysics.A/A_adjoint`](https://github.com/deepinv/deepinv/blob/cd2e33eb79397224677c39b1369d1e382a2aa8c4/deepinv/physics/forward.py) → [`optim/data_fidelity.py` 的 `L2` 与 `L2.grad`](https://github.com/deepinv/deepinv/blob/cd2e33eb79397224677c39b1369d1e382a2aa8c4/deepinv/optim/data_fidelity.py)。本次源码确认：线性情形梯度为 `(A_adjoint_A(x)-A_adjoint(y))/sigma**2`。
- **最小练习与验收（仅建议，未执行）**：使用 CPU、float64、固定种子；`x_true,x,v` 形状均为 `(1,1,16,16)`，构造同时含 0/1 的固定掩码 `M`，定义 `A(x)=M*x`、`y=M*x_true`。使用无噪声观测和数据项尺度参数 `sigma=0.5`，明确此处 sigma 只是检查用权重，不能称其为本轮实际观测噪声。
  1. 验证 `<A(x),v>=<x,A_adjoint(v)>`；归一化内积差小于 `1e-10`。
  2. 对 `L=sum((A(x)-y)**2)/(2*sigma**2)`，比较手写梯度 `M*(M*x-y)/sigma**2`、自动求导和库的 `L2.grad`，最大绝对误差小于 `1e-10`；掩码为 0 的位置梯度为 0。
  3. 用 `eta=sigma**2/2=0.125` 做一步 `x_new=x-eta*grad`。在本无噪声二值掩码设定中，观测位置残差应减半、L 应成为原来的四分之一；未观测位置保持不变。核对 batch/channel/空间维度，不用默认 mean 代替 sum。
  4. 可选仅改变观测为 `M*(x_true+0.1*epsilon)`：梯度仍可验证，但无先验的数据项不能恢复未观测像素，也不保证消除观测噪声。这是数据项机制检查，不是 HDPS/FLAIR 数值复现。
- **资源、平台与限制**：上述小张量练习只需 CPU，无需数据集或 checkpoint；耗时/显存未实测。固定快照的 [pyproject.toml](https://github.com/deepinv/deepinv/blob/cd2e33eb79397224677c39b1369d1e382a2aa8c4/pyproject.toml) 声明 Python ≥3.11、PyTorch ≥2.2.0，并列出 torchvision、torchmetrics 等依赖；Pixi 配置列有 win-64/Linux 与 CPU 环境，但不能据此宣称你的 Windows 环境已经通过验证。可选 GPU 配置另有 CUDA 12.0 要求，不是本 CPU 练习的要求。固定开发快照与 PyPI 版本可能不同，不能混用源码和环境说明。

### 2. [Diffusion Posterior Sampling / DPS — 检查去噪估计上的梯度到底传到哪里](https://github.com/DPS2022/diffusion-posterior-sampling)

- **检索日期、约 star 数**：2026-11-16，约 **680**（本次 API 为 682）。[实时元数据](https://api.github.com/repos/DPS2022/diffusion-posterior-sampling)。
- **维护证据与降级**：默认分支最新提交仍为 [`effbde7`，Update README.md](https://github.com/DPS2022/diffusion-posterior-sampling/commit/effbde7325b22ce8dc3e2c06c160c021e743a12d)，2023-03-02 07:12:08 UTC。距今超过三年，不能称活跃维护；明确降级为“原理与局部源码参考”，本周不把整套旧程序安装/运行作为验收目标。
- **核心功能、论文与实验边界**：ICLR 2023 官方实现，将去噪得到的干净图像估计接入观测修正。[论文 v4](https://arxiv.org/html/2209.14687v4) 的 §3 讨论似然近似，§4 用 FFHQ/ImageNet 图像报告 FID、LPIPS 等指标；附录 C.6 说明速度、感知—失真权衡与相位恢复稳定性局限。这些是作者报告，本次未独立验证。
- **与归档的具体联系**：`Paper/GLM/HDPS、FLAIR/FlowDPS/FlowDPS.md` 开头明确连接 DPS 与 FlowDPS；主题导航也已列 DPS 原文。它适合用来补清“为什么要对当前噪声状态求梯度”，为后续比较流模型中的修正和停止梯度提供基线，而非重新学习整套扩散入门。
- **前置、缺口与分级评分**：已有自动求导、基础训练能力；需按需补去噪均值估计、复合函数梯度。**B — Stretch；86/100；★★★★☆**。加分：与 FlowDPS 直接相连、关键条件更新短且可解析核验；减分：长期无提交、旧依赖与外部算子依赖、完整采样较重。评分认可局部学习收益，不表示整库已验证可运行。
- **已核实源码与关键差异**：[`ConditioningMethod.grad_and_value`、`PosteriorSampling.conditioning`](https://github.com/DPS2022/diffusion-posterior-sampling/blob/effbde7325b22ce8dc3e2c06c160c021e743a12d/guided_diffusion/condition_methods.py) 的 Gaussian 分支对 `torch.linalg.norm(measurement-operator.forward(x_0_hat))` 求导，求导输入是 `x_prev`，随后对 `x_t` 减去 `scale*norm_grad`。这不是直接对平方残差或 x_0_hat 求导；范数梯度与平方范数梯度相差残差相关系数，不能照抄相同步长当成等价算法。[实际入口](https://github.com/DPS2022/diffusion-posterior-sampling/blob/effbde7325b22ce8dc3e2c06c160c021e743a12d/sample_condition.py) 与 [inpainting 配置](https://github.com/DPS2022/diffusion-posterior-sampling/blob/effbde7325b22ce8dc3e2c06c160c021e743a12d/configs/inpainting_config.yaml) 也已核对。
- **最小练习与验收（仅建议，未执行）**：只隔离 Gaussian 条件梯度，不运行扩散网络。用 float64，设 `u` 形状 `(2,4)`；逐样本以列向量记 `xhat_b=W*u_b`，其中 `W=diag(1,2,0.5,1.5)`，`M=diag(1,0,1,0)`，固定 `y_b=M*v_b`，选非零残差。令 `r_b=M*W*u_b-y_b`，`R=sqrt(sum_b ||r_b||²)`，这是与源码默认全张量范数一致的归约。
  1. 比较自动求导与解析式 `g_b=W^T*M^T*r_b/R`，形状为 `(2,4)`，最大绝对误差小于 `1e-10`；中心差分步长 `1e-6`，相对误差目标小于 `1e-5`。
  2. 改用平方范数 `S=R²`，验证 `grad(S)=2*R*grad(R)`，不要把 mean/sum 或 batch 范数口径一起改掉。
  3. 只将 xhat detach 作为对照：损失应失去通往 u 的梯度（可能表现为 None 或自动求导报错），不能把它误认作一个有效的零梯度结果。
  4. 在玩具变量 u 上检查 `u-alpha*g` 的方向，alpha 从 0.1 开始，若 R 不降则减半。这里只验证孤立目标的下降方向；官方算法将梯度施加到另一采样状态 x_t，不能将该下降检查冒充整条 DPS 轨迹单调性或后验正确性。
- **资源、平台与限制**：玩具练习只需 CPU 与基本 PyTorch，不下载权重；时间/显存未知。官方 [README](https://github.com/DPS2022/diffusion-posterior-sampling/blob/effbde7325b22ce8dc3e2c06c160c021e743a12d/README.md) 示例使用 Python 3.8、PyTorch 1.11.0、CUDA 11.3.1；[requirements.txt](https://github.com/DPS2022/diffusion-posterior-sampling/blob/effbde7325b22ce8dc3e2c06c160c021e743a12d/requirements.txt) 固定一批旧依赖，PyTorch 另装。[`measurements.py`](https://github.com/DPS2022/diffusion-posterior-sampling/blob/effbde7325b22ce8dc3e2c06c160c021e743a12d/guided_diffusion/measurements.py) 顶层就导入外部 motionblur，因此不能保证“只选 inpainting 就能忽略外部库”；Windows 和当前新版依赖组合未验证。残差接近零时范数梯度要另查数值行为；本次不修改旧仓库或你的实验环境。

### 3. [DAPS — 将内层 Langevin 更新与“真正采到分布”区分开](https://github.com/zhangbingliang2019/DAPS)

- **检索日期、约 star 数**：2026-11-16，约 **200**（本次 API 为 198）。[实时元数据](https://api.github.com/repos/zhangbingliang2019/DAPS)。
- **维护证据**：默认分支最新提交为 [`0b18272`](https://github.com/zhangbingliang2019/DAPS/commit/0b182726f84df1ad26fde4dccebefda4747b82d8)，2026-07-20 03:23:31 UTC；合并“fix/IndexError”，实际 diff 修复 `posterior_sample.py` 最后不足一个 batch 时的切片与保存循环。约四个月未见默认分支新提交，不能说本周更新；这也是工程修复，不能作为算法效果证据。
- **核心功能与一手入口**：对连续噪声层采用去噪估计、内层 MCMC、重新加噪的解耦采样。[作者项目页](https://daps-inverse-problem.github.io/) 的 Code 链接确认这个仓库为作者入口；项目标注 CVPR 2025 Oral。本次方法定位采用 [arXiv v2 的 §3.1–3.3、附录 E.2](https://arxiv.org/html/2407.01521v2)，不把该 2024-12-18 版本当作最终会议版逐字一致的承诺。作者在 FFHQ/ImageNet 及线性/非线性任务报告 PSNR、SSIM、LPIPS 等结果；潜空间近似和有限采样仍有局限。
- **与当前主线的衔接**：`Paper/GLM/HDPS、FLAIR/README.md` 已归档 DAPS 原文；其噪声层解耦和像素域更新可帮助理解 HDPS、FLAIR 中数据修正、先验约束及再加噪各自做什么。这里只接一段采样机制，不要求同时开启另一项完整复现。
- **前置、缺口与分级评分**：需要高斯条件分布、二次势能梯度和 Langevin 噪声；待补固定步长离散采样的平稳方差偏差。**B — Stretch；83/100；★★★★☆**。加分：方法与当前阅读直接相关、模块化采样代码和公开配置齐全；减分：MCMC 误差、依赖复杂、Windows 可用性未核实，当前代码尺度需逐项对齐论文。
- **已核实源码与系数检查**：[`sampler.py` 的 `DAPS.sample`](https://github.com/zhangbingliang2019/DAPS/blob/0b182726f84df1ad26fde4dccebefda4747b82d8/sampler.py) → [`cores/mcmc.py` 的 `score_fn/prepare_prior_score/mc_update`](https://github.com/zhangbingliang2019/DAPS/blob/0b182726f84df1ad26fde4dccebefda4747b82d8/cores/mcmc.py) → [`forward_operator/__init__.py` 的 `Operator.loss/gradient/log_likelihood`](https://github.com/zhangbingliang2019/DAPS/blob/0b182726f84df1ad26fde4dccebefda4747b82d8/forward_operator/__init__.py)。当前 Gaussian prior 分支的两项合起来是 `(x0hat-x)/sigma**2`；数据项使用 `-gradient(sum((A(x)-y)**2))/tau**2`。而 `Operator.log_likelihood` 使用 `-loss/(2*operator.sigma**2)`。因此 tau 与观测 sigma 不能未经检查就设为同一量并宣称两个梯度严格相同；当 tau=operator.sigma 时，前者的数据力是后者的两倍。这里只记录静态实现差异，不擅自修正作者代码。
- **最小练习与验收（仅建议，未执行）**：固定一个噪声层，采用 Gaussian prior 分支，手写当前代码对应的二维内层更新；不使用真实生成模型、外层退火或解码器。令 `m=x0hat=(0,0)`、`r=sigma=1`、`tau=1`、`A=[1,0]`、`y=1`。与本快照数据项系数一致的势能为 `U(x)=||x-m||²/(2*r²)+||A*x-y||²/tau²`，精度矩阵 `Lambda=diag(3,1)`，目标均值 `mu=(2/3,0)`、协方差 `Lambda^-1=diag(1/3,1)`。它是代码系数对应的解析高斯，不是默认观测噪声为 tau 的标准似然。
  1. 用 `X` 形状 `(4096,2)` 的独立链、float64，固定种子与 m，从全零开始。更新 `X_next=X-eta*grad(U)+sqrt(2*eta)*epsilon`；分别用 eta=0.1、0.05，各迭代 1000 步后只取每条链末态。二者均满足 `0<eta<2/lambda_max=2/3`；不要把同一条链相邻步当独立样本。
  2. 验证每个坐标的离散平稳方差公式 `v_eta=1/(lambda-eta*lambda²/2)`：eta=0.1 时约为 `(0.39216,1.05263)`，eta=0.05 时约为 `(0.36036,1.02564)`。经验均值各坐标与 mu 的绝对误差目标 <0.05，经验协方差各元素与对应离散理论值的误差目标 <0.06；记录有限样本波动，失败先查实现与种子，不据单次波动下结论。理论离散偏差随步长减半缩小；不强求有限样本估计每次都单调改善。
  3. 同样初值去掉噪声项做对照，均值可接近 mu，但所有链会重合、协方差为零。这说明优化到某点与采样分布不同。验收产物为均值/协方差对照表，以及 tau 对齐后系数如何改变的推导；这不是 DAPS 完整退火算法或论文数值复现。
- **资源、平台与限制**：二维练习可在 CPU 进行，计算量和实际时间未测；4096 是练习样本量，不是官方图像 batch。官方 [README](https://github.com/zhangbingliang2019/DAPS/blob/0b182726f84df1ad26fde4dccebefda4747b82d8/README.md) 环境示例是 Python 3.8、PyTorch 2.3、CUDA 12.1，其他组合未充分测试；图像示例的 A100 时间/显存是作者特定设置，不能外推到你的消费级 GPU。[requirements.txt](https://github.com/zhangbingliang2019/DAPS/blob/0b182726f84df1ad26fde4dccebefda4747b82d8/requirements.txt) 含 Triton 2.3.0、旧 Lightning、多个模型依赖及 `regex-2024==11.6` 这一需核实的条目；本次不承诺直接安装可用，后续如运行整库需先在独立 Linux/WSL 环境核对依赖。源码内遇 NaN 返回零张量的分支也不能视为采样成功；玩具检查应直接把非有限数视为失败。

### 本周推荐顺序与唯一优先任务

- **推荐顺序**：DeepInverse → DPS → DAPS。先确认算子和平方数据项，再比较范数梯度，最后才讨论含噪更新的分布；多个候选不表示现在同时启动。
- **本周唯一最优先动手任务**：只做 DeepInverse 的二值掩码算子检查，交付伴随内积误差、三种梯度最大差值、一步更新前后残差/损失比例，以及未观测位置不变的证据。全部可用合成张量完成，不下载模型或数据，不触碰现有 HDPS 实验。后两项留作可选后续。
- **一句总结**：本周先把“对哪个变量、以什么尺度求梯度”核实清楚，再用解析高斯区分优化结果和后验采样，给 HDPS、FLAIR 的方法比较补上可检验的机制基础。

## 2026-W48（2026-11-23 至 2026-11-29）

2026-11-23（北京时间）核对本地 `README.md`、`AI learning/README.md`、`AI learning/D2L-李沐/Practice/README.md`、`Paper/README.md`、`Paper/GLM/HDPS、FLAIR/README.md`，以及全部历史项目标题。配置的 origin 为 `https://github.com/Noahxie83/Learning.git`。本地提交 `ddb0048`（11 月 20 日）、`fd290e7`（11 月 19 日）均更新 HDPS 阅读笔记。当前仍以 HDPS、FLAIR 为主线。D2L 已学完，练习包括线性回归、Softmax、MLP、Dropout。Flow Matching 学习完成以用户确认为准。HDPS、FLAIR、FlowDPS 的阅读完成、独立实现和论文数值复现仍待确认。

本周选两项。第一项承接 W47 的测量算子检查，进入实际求解。第二项补上分布评估。两者已有明确分工，第三项留待有独立练习目标时再选。本次只核对公开资料与源码。

### 1. [torch_linops](https://github.com/cvxgrp/torch_linops)

- **检索日期与星数** 2026-11-23，约 16 star。默认分支 [2026-08-22 UTC 提交](https://github.com/cvxgrp/torch_linops/commit/1a4361a931b7fb229bd7bc7592481f4aacc93261) 修正 MINRES，约三个月前，属于求解器维护。
- **功能与衔接** 用 PyTorch 张量表达线性算子并实现矩阵自由迭代。把 D2L 线性回归里的显式矩阵计算接到 HDPS、FLAIR 导航所指的逆问题，通过共轭梯度（CG）建立可复算的像素域修正基线。重点读 [CG 源码](https://github.com/cvxgrp/torch_linops/blob/1a4361a931b7fb229bd7bc7592481f4aacc93261/linops/cg.py) 的 `cg_batch_Kis1`、残差停止条件和初值约定，以及 [README](https://github.com/cvxgrp/torch_linops/blob/1a4361a931b7fb229bd7bc7592481f4aacc93261/README.md) 的算子接口。
- **分级** A — Learn Now，90/100，★★★★★。已有矩阵乘和基础梯度即可开始。先补对称正定与伴随。加分在于参考答案可直接计算，减分在于单右端项示例不能覆盖复杂成像算子，Windows 兼容性也未实测。
- **最小练习** CPU float64，固定种子，取 A 形状 (8,16)、y 形状 (8,1)，从零开始求解 Hx=b，H=AᵀA+0.5I，b=Aᵀy。CG 的算子只计算 Aᵀ(Av)+0.5v，从而避免显式构造 H。对照组用显式 H 和 torch.linalg.solve。在最多 32 步、rtol=1e-10 下，检查输出 (16,1)、相对残差小于 1e-9、与直接解的最大元素差小于 1e-8。用自动求导核对该点的二次目标梯度与 Hx−b，最大差小于 1e-10。保留残差序列，无需每步单调。这个线性二次子问题仅用作机制基线。
- **环境** [依赖声明](https://github.com/cvxgrp/torch_linops/blob/1a4361a931b7fb229bd7bc7592481f4aacc93261/pyproject.toml) 要求 torch ≥2.0，未声明明确的 Python 最低版本。练习只需 CPU PyTorch，无 CUDA、模型或数据。实际耗时未知。

### 2. [DPS Benchmark](https://github.com/zacmar/dps-benchmark)

- **检索日期与星数** 2026-11-23，约 13 star。默认分支 [2025-09-17 UTC 提交](https://github.com/zacmar/dps-benchmark/commit/d999e2a9bac2e5a115f81b0b1d3425681d80411b) 更新 README 以匹配目录结构。超过一年无更新，降级为评估方法与局部源码参考。
- **功能与衔接** 在线性逆问题中以参考后验样本比较扩散方法，公开数据生成、参数搜索和采样流程。承接 W47 的 DAPS 高斯练习和 `Paper/GLM/HDPS、FLAIR/README.md` 中的后验采样主线，把检查重点从单张重建移向分布的均值和协方差。[ICLR 2026 论文](https://openreview.net/pdf/5732554e5aceee7068809afab5386954c356a830.pdf) 与 [README](https://github.com/zacmar/dps-benchmark/blob/d999e2a9bac2e5a115f81b0b1d3425681d80411b/README.md) 给出实验设置及参考采样。读 [linop.py](https://github.com/zacmar/dps-benchmark/blob/d999e2a9bac2e5a115f81b0b1d3425681d80411b/linop.py) 的算子组合和矩阵实现。论文比较属于作者结果，官方流程与数值本次未运行或独立复核。
- **分级** B — Stretch，83/100，★★★★☆。需补线性高斯条件分布和样本协方差。加分在于定义了参考后验，减分在于整套工具链较重且维护证据较旧。
- **最小练习** 固定 y=1，令二维先验为 N(0,I₂)，A=[1,0]，独立观测噪声方差为 1。解析后验均值 (0.5,0)，协方差 diag(0.5,1)。固定种子，在 CPU 用 float64 生成 (8192,2) 个独立参考样本。对照用相同随机数和相同第一坐标，仅把第二坐标置零。验收要求两组的观测残差逐样本相同，参考样本均值与协方差各元素离解析值小于 0.05，对照组第二坐标方差为零。记录两组残差均值与协方差表。这里用解析高斯替代作者的参考采样流程，隔离检查指标能否识别未观测方向的多样性损失。
- **环境** 玩具练习只用 CPU PyTorch。官方完整流程的 README 建议 Linux x86_64、NVIDIA 驱动支持 CUDA 12.x、NVIDIA Container Toolkit，容器固定 PyTorch/CUDA 栈，并含自定义 CUDA/C++ 和 Triton 内核。未核实容器内 Python/PyTorch 精确版本，作者给出全流程约 171 GB 磁盘需求。Windows 兼容性、实际显存与耗时均未验证。

**推荐顺序** torch_linops → DPS Benchmark。

**唯一优先任务** 先完成 CG 与直接求解对照，留下相对残差、解差与梯度差三项结果。

**本周总结** 先用直接解校准测量一致性求解，再用解析后验判断采样是否保留未观测方向的变异。

## 2026-W49（2026-11-30 至 2026-12-06）

- **查阅与检索日期**：2026-11-30，北京时间（Asia/Shanghai）。本周三项均未出现在既有 W37–W48 历史周报中（不补录 W40）。本次仅作本地归档核对与公开仓库静态源码核查，未安装依赖、下载权重或数据集，未执行任何训练或候选项目代码。
- **本地归档依据**：只读核对 `D:\Learning` 与 `origin=https://github.com/Noahxie83/Learning.git` 的对应关系；实际抽样查看 [根 README](README.md)、[AI learning/README.md](AI%20learning/README.md)、[D2L 个人练习导航](AI%20learning/D2L-李沐/Practice/README.md)、[Paper/README.md](Paper/README.md)、[生成模型总览](Paper/Generative-Models/README.md)、[逆问题求解导航](Paper/Generative-Models/Inverse-Problems/README.md)、[Paper/AGENTS.md](Paper/AGENTS.md) 与 [学习进度记录规则](Concepts/学习进度记录.md)，并抽看 [HDPS 笔记](Paper/Generative-Models/Inverse-Problems/HDPS/HDPS.md)、[FLAIR 笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md)、[FlowDPS 笔记](Paper/Generative-Models/Inverse-Problems/FlowDPS/FlowDPS.md)、[FlowLPS 笔记](Paper/Generative-Models/Inverse-Problems/FlowLPS/FlowLPS.md) 及 [Flow Matching 笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md) 的开头相关段落。严格未访问进行中的 `HDPS/Experiments/`、同级 `Code/` 与本地 `*导航.md`。
- **近期本地提交依据**：只读 `git log` 显示 `7a4afc6`（2026-11-29，将 Paper README 的本地 PDF 链接替换为 arXiv/官方 URL）、`11d5046`（2026-11-29，合并 `codex/rewrite-paper-notes-20261128`）、`1ec93b2`（2026-11-29，精简更新 16 篇论文精读笔记并补充 `.gitignore` 规则），以及目录重构基线 `4a13db4`（2026-11-25）。提交日期不代表阅读或复现完成。
- **当前判断与未确认事项**：当前学习主线仍为“阅读论文学习 HDPS、FLAIR”（2026-11-03 确认）；D2L（PyTorch）已学完（个人练习含线性回归、Softmax、MLP、Dropout），概率论阶段于 2026-10-23 结束（Kira 前两章、MIT 6.041SC U3），Flow Matching 阅读已确认完成。HDPS 与 FLAIR 仍标为阅读中，FlowDPS、FlowLPS 的阅读完成、独立实现及全部论文数值复现仍标为待确认或未复现。
- **本周选题理由**：承接 W47 的前向算子与 Langevin 采样、W48 的线性 CG 求解与分布评估，本周推荐满 3 项（A + B + C）：先用 **POT** 建立最优传输耦合与可微 Sinkhorn 基准，再切入本地待读清单内的 **PnP-Flow** 练习“梯度步 + 线性流重插值 + 单步去噪”并理清时间方向反转，最后通过四篇逆问题笔记均引用的 **FlowChef** 审计“停流模型反传但仍穿过解码器”的潜空间引导边界。

### 1. [POT: Python Optimal Transport](https://github.com/PythonOT/POT)

1. **名称、链接、检索日期与约 star 数**：[PythonOT/POT](https://github.com/PythonOT/POT)，检索于 2026-11-30，约 **2.9k** stars（本次 API 为 2,868；约 594 forks、89 个开放 issue，MIT 许可）。[仓库实时元数据](https://api.github.com/repos/PythonOT/POT)。
2. **维护证据**：默认分支 `master` 最新提交为 [`3fe33de`](https://github.com/PythonOT/POT/commit/3fe33dec51b1a129164e0c15f94eeaab300aba06)（2026-11-27 13:07:02 UTC，为惰性正则化求解器 `ot.solve_sample` 补充目标值计算与后端测试）；最近 release 为 [`0.9.7.post1`](https://github.com/PythonOT/POT/releases/tag/0.9.7.post1)（2026-07-29 UTC）。说明核心库当前维护活跃，但它是通用最优传输工具库，不代表新的逆问题算法结果。
3. **核心功能、机制与归档衔接**：实现精确线性规划传输（`ot.emd`/`ot.emd2`）、熵正则 Sinkhorn（`ot.sinkhorn`/`ot.sinkhorn2`）及多后端自动分发（通过 `TorchBackend` 直接接收 PyTorch 张量并回传梯度）。直接衔接 [Flow Matching 精读笔记](Paper/Generative-Models/Diffusion-and-Flow/Flow-Matching/Flow-Matching.md)（OT 位移插值）、[生成模型资料总览](Paper/Generative-Models/README.md) 中归档的 `OT-CFM`（`arXiv:2302.00482`），以及 [FLAIR 笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md) 第 3.3 节的 Wasserstein 梯度流视角；同时第 2 项 `PnP-Flow` 的流匹配训练阶段也直接调用 `ot.emd` 构造 minibatch OT 耦合。
4. **前置、缺口与分级评分**：具备 D2L 的矩阵运算与 PyTorch 自动求导即可开始；只需补最优传输的边缘分布约束、熵正则 `reg` 对耦合稀疏度的影响，以及 `sinkhorn2` 对支持点求导。**A — Learn Now；91/100；★★★★★（5/5）**。加分：MIT 许可、支持 Windows、近期持续维护、可在 CPU `float64` 做精确解析核对；减分：自身不带逆问题成像算子与生成网络，需结合下游流模型代码理解。
5. **已核实入口**：[`ot/lp/__init__.py`（`emd`、`emd2` 入口）](https://github.com/PythonOT/POT/blob/3fe33dec51b1a129164e0c15f94eeaab300aba06/ot/lp/__init__.py) → [`ot/lp/_network_simplex.py`（精确网络单纯形与 `emd2_lazy`）](https://github.com/PythonOT/POT/blob/3fe33dec51b1a129164e0c15f94eeaab300aba06/ot/lp/_network_simplex.py) → [`ot/bregman/_sinkhorn.py`（`sinkhorn` 与 `sinkhorn2`）](https://github.com/PythonOT/POT/blob/3fe33dec51b1a129164e0c15f94eeaab300aba06/ot/bregman/_sinkhorn.py) → [`ot/backend.py`](https://github.com/PythonOT/POT/blob/3fe33dec51b1a129164e0c15f94eeaab300aba06/ot/backend.py)。源码确认：`sinkhorn2` 求解 $\min_\gamma \langle \gamma, M\rangle_F + \mathrm{reg}\cdot\Omega(\gamma)$，但默认返回不含熵正则项的纯传输代价 $\langle \gamma^*, M\rangle_F$。
6. **最小练习与验收（仅建议，未执行）**：在 CPU 上使用 PyTorch `float64` 与固定种子。令 `X_s = [[0.0], [1.0]]`（形状 `(2, 1)`）、`X_t = [[0.0], [2.0]]`（形状 `(2, 1)`），均匀权重 `a = b = [0.5, 0.5]`，平方欧氏代价 `M = ((X_s[:, None, :] - X_t[None, :, :])**2).sum(-1)`（即 `[[0, 4], [1, 1]]`）。
   - 核对 `ot.emd(a, b, M)` 与解析最优方案 `P_emd = [[0.5, 0.0], [0.0, 0.5]]`、代价 `W_emd = 0.5` 的最大绝对误差 `< 1e-12`；再将 `X_t` 倒序为 `[[2.0], [0.0]]`，验证最优传输矩阵翻转为反对角阵且代价仍为 `0.5`。
   - 分别取 `reg ∈ {1.0, 0.2, 0.05}` 调用 `ot.bregman.sinkhorn(a, b, M, reg, method="sinkhorn_log", stopThr=1e-10)` 与 `ot.sinkhorn2(...)`：验收行/列边缘和与 `a, b` 误差 `< 1e-8`，且纯传输代价 `W_reg = (P_reg * M).sum()` 随 `reg` 减小单调逼近 `0.5`（始终 `>= 0.5`）。
   - 对 `X_s` 设置 `requires_grad_(True)`，计算 `loss = ot.sinkhorn2(a, b, M, reg=0.2, method="sinkhorn_log")` 并反向传播，将 `X_s.grad` 与中心有限差分（步长 `1e-6`）比较，最大绝对误差 `< 1e-6`。该检查只验证小矩阵 OT 与可微性，不代表高维 minibatch OT 质量。
7. **平台、依赖与难点**：[`setup.py`](https://github.com/PythonOT/POT/blob/3fe33dec51b1a129164e0c15f94eeaab300aba06/setup.py) 声明支持 Linux/macOS/Windows、Python `>=3.7`、核心依赖 `numpy>=1.16` 与 `scipy>=1.6`，PyTorch 后端对应可选依赖 `torch`。本练习仅需 CPU 与小张量，无需权重或数据集，实际耗时未测。难点在于源码编译 `emd` C++ 扩展需编译环境（优先使用预编译 wheel），以及区分 `sinkhorn2` 优化目标与返回值中是否包含熵正则项。

### 2. [PnP-Flow — 把流匹配逆问题拆成“梯度步 + 线性重插值 + 单步去噪”](https://github.com/annegnx/PnP-Flow)

1. **名称、链接、检索日期与约 star 数**：[annegnx/PnP-Flow](https://github.com/annegnx/PnP-Flow)，检索于 2026-11-30，约 **189** stars（本次 API 为 189；14 forks、1 个开放 issue，BSD-3-Clause 许可）。[仓库实时元数据](https://api.github.com/repos/annegnx/PnP-Flow)。
2. **维护证据**：默认分支 `main` 最新提交为 [`ee5b159`](https://github.com/annegnx/PnP-Flow/commit/ee5b159e6edff4d585ebf36c9a5333ffa85e066c)（2026-07-06 13:22:19 UTC，`REFACTO`，统一 `train_denoiser.py` 与 `train_flow_matching.py` 的 `output_root` 输出路径）；无 GitHub release。属于 2026 年中期的工程整理，后续未见算法改动。
3. **核心功能、机制与归档衔接**：ICLR 2025 论文 [arXiv:2410.02423](https://arxiv.org/abs/2410.02423) 官方实现，原论文已归档于 [逆问题求解导航](Paper/Generative-Models/Inverse-Problems/README.md)（`PnP-Flow_2410.02423.pdf`），并在 [FlowDPS 笔记](Paper/Generative-Models/Inverse-Problems/FlowDPS/FlowDPS.md) 与 [FlowLPS 笔记](Paper/Generative-Models/Inverse-Problems/FlowLPS/FlowLPS.md) 中被讨论。`PNP_FLOW` 在每个离散步依次执行：（1）数据保真梯度步 `z = x - lr_t * grad_datafit`；（2）条件流路径重插值 `z_tilde = t * z + (1 - t) * eps`；（3）单步流去噪器 `z_tilde + (1 - t) * v(z_tilde, t)`（多样本均值），无需穿过 ODE 求解器或去噪网络反向传播；同库 `D_FLOW` 则提供穿过 ODE 的 L-BFGS 潜变量优化对照。**关键对照**：本仓库沿用 `t=0` 噪声、`t=1` 数据的流时间轴，与 [HDPS 笔记](Paper/Generative-Models/Inverse-Problems/HDPS/HDPS.md) 和 [FLAIR 笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md) 的 `t=1` 噪声、`t=0` 数据轴恰好反向（`t_HDPS = 1 - t_PnP`）。
4. **前置、缺口与分级评分**：已有 W47 核实的 `H`/`H_adj` 算子与 PyTorch 梯度基础；待补“重插值回时刻 `t` 再单步去噪”与“显式似然反传”的差异，以及两种流匹配时间约定的公式转换。**B — Stretch；93/100；★★★★★（5/5）**。加分：直接命中本地待读清单、2026 年有维护记录、`pnp_flow.py` 结构紧凑且同库包含 `d_flow.py` 与单元测试；减分：完整实验依赖 CelebA/AFHQ 数据集、预训练权重及较重的科学计算可选依赖。
5. **已核实入口**：[`pnpflow/methods/pnp_flow.py`（`grad_datafit`、`interpolation_step`、`denoiser`、`solve_ip`）](https://github.com/annegnx/PnP-Flow/blob/ee5b159e6edff4d585ebf36c9a5333ffa85e066c/pnpflow/methods/pnp_flow.py) → [`pnpflow/methods/d_flow.py`（`D_FLOW` 对照）](https://github.com/annegnx/PnP-Flow/blob/ee5b159e6edff4d585ebf36c9a5333ffa85e066c/pnpflow/methods/d_flow.py) → [`pnpflow/degradations.py`](https://github.com/annegnx/PnP-Flow/blob/ee5b159e6edff4d585ebf36c9a5333ffa85e066c/pnpflow/degradations.py) → [`pnpflow/train_flow_matching.py`](https://github.com/annegnx/PnP-Flow/blob/ee5b159e6edff4d585ebf36c9a5333ffa85e066c/pnpflow/train_flow_matching.py) → [`pnpflow/tests/test_unit.py`](https://github.com/annegnx/PnP-Flow/blob/ee5b159e6edff4d585ebf36c9a5333ffa85e066c/pnpflow/tests/test_unit.py) → [arXiv:2410.02423](https://arxiv.org/abs/2410.02423)。本次仅作静态源码核查，未运行官方图像基准或复现论文指标。
6. **最小练习与验收（仅建议，未执行）**：不下载 U-Net 权重或图像数据，在 CPU `float64` 上复写 `pnp_flow.py` 的核心三步。取二维向量 `x ∈ R^2`、退化矩阵 `A = [[1.0, 0.0]]`、观测 `y = [1.0]`、`sigma_noise = 0.5`，并构造解析玩具速度场 `v(x, t) = c - x`（先验锚点 `c = [0.0, 2.0]`）。
   - 验证 `grad_datafit(x) = A^T(Ax - y)/sigma_noise^2` 与 `0.5 * ||Ax - y||^2 / sigma_noise^2` 的自动求导梯度最大绝对误差 `< 1e-12`，且未观测第二维梯度严格为 `0`。
   - 固定 `eps = 0`（关闭插值随机噪声），对 `t ∈ {0.0, 0.5, 0.9}` 核对 `z = x - lr*(1-t)*g`、`z_tilde = t*z`、`x_new = z_tilde + (1-t)*(c - z_tilde)` 与解析式 `t^2 * z + (1 - t) * c` 的最大绝对误差 `< 1e-12`；解释为何 `t=0` 时完全回到先验锚点 `c`，而 `t -> 1` 时保留更多数据步结果。
   - 固定种子在 `steps=20`、`lr=0.1`、`num_samples=16` 下对比 `gamma_style="1_minus_t"` 与 `"constant"`，记录最终观测残差 `|A x_final - y|` 与第二维距先验偏差 `|x_final[1] - c[1]|`，并附一张 `PnP-Flow`（`t: 0→1`）与 `HDPS/FLAIR`（`t: 1→0`）的时间符号与去噪公式换算表。该检查只验证单步代数与时间轴对齐，不代表图像复原质量。
7. **平台、依赖与难点**：[`pyproject.toml`](https://github.com/annegnx/PnP-Flow/blob/ee5b159e6edff4d585ebf36c9a5333ffa85e066c/pyproject.toml) 声明依赖 `torch`、`torchdiffeq`、`deepinv`、`POT`、`lpips`、`torchmetrics` 等；[`requirements.txt`](https://github.com/annegnx/PnP-Flow/blob/ee5b159e6edff4d585ebf36c9a5333ffa85e066c/requirements.txt) 额外固定 `deepinv==0.3.2` 并含 `jax`、`pykeops`、`ninja`，在 Windows 上整库安装易遇到编译或依赖冲突，但上述玩具练习仅需纯 PyTorch CPU。难点在于正确核对 `solve_ip` 中 `lr_pnp` 乘以 `sigma_noise**2` 的尺度约定，以及避免与 HDPS/FLAIR 的时间变量 `t` 混用。

### 3. [FlowChef — 审计潜空间流引导“停骨干反传”的工程边界](https://github.com/FlowChef/FlowChef)

1. **名称、链接、检索日期与约 star 数**：[FlowChef/FlowChef](https://github.com/FlowChef/FlowChef)，检索于 2026-11-30，约 **49** stars（本次 API 为 49；1 fork、1 个开放 issue，仓库根目录未检测到显式 `LICENSE` 文件）。[仓库实时元数据](https://api.github.com/repos/FlowChef/FlowChef)。
2. **维护证据**：默认分支 `main` 抽样最新提交为 [`340541f`](https://github.com/FlowChef/FlowChef/commit/340541f3c69e76f6d84be15542466baee09fd6a7)（2025-06-08 01:20:36 UTC，`image changed`）；仓库 `pushed_at` 为 2025-06-27 UTC，无 GitHub release。超过一年半未见更新，明确归类为论文对照与源码审计参考，不作为活跃维护工程依赖。
3. **核心功能、机制与归档衔接**：对应论文 [arXiv:2412.00100](https://arxiv.org/abs/2412.00100)（作者标注 ICCV 接受），被本地 [HDPS 笔记](Paper/Generative-Models/Inverse-Problems/HDPS/HDPS.md)、[FLAIR 笔记](Paper/Generative-Models/Inverse-Problems/FLAIR/FLAIR.md)、[FlowDPS 笔记](Paper/Generative-Models/Inverse-Problems/FlowDPS/FlowDPS.md) 与 [FlowLPS 笔记](Paper/Generative-Models/Inverse-Problems/FlowLPS/FlowLPS.md) 多处作为潜空间流引导基线引用。源码 `optimize_latents` 计算 `latents_p = latents + (t / 1000) * v_pred`，在内部 `Adam` 循环中把 `v_pred` 当作常量（跳过 U-Net/DiT 反向传播），但对超分和去模糊仍必须穿过 `vae.decode(latents_p)` 求导；而 `inpainting` 分支则将掩码缩放至潜空间分辨率并直接对 `masked_latents` 计算 MSE。另外，源码核查发现 [`src/inverse_operators.py`](https://github.com/FlowChef/FlowChef/blob/340541f3c69e76f6d84be15542466baee09fd6a7/src/inverse_operators.py) 中 `GaussianDeblurOperator.degradation_transpose` 直接 `return x`，并未实现真实伴随卷积。
4. **前置、缺口与分级评分**：需具备潜编码解码流程与 PyTorch 计算图分离基础；待补“冻结速度场预测 vs 穿过速度场求导”的梯度缩放差异，以及即便冻结骨干、穿过秩亏解码器 `D` 仍无法感知正交高频残差的几何机制。**C — Advanced；82/100；★★★★☆（4/5）**。加分：与四篇逆问题笔记直接对应，短小实现直观暴露了潜空间引导的核心瓶颈；减分：官方流程依赖 FLUX.1[dev]/InstaFlow/Rectified-Diffusion 权重、`xformers` 与 CUDA，仓库较旧且缺开源许可证。
5. **已核实入口**：[`src/pipeline_rf_inverseproblems.py`（`perform_denoising_step` 与 `optimize_latents`）](https://github.com/FlowChef/FlowChef/blob/340541f3c69e76f6d84be15542466baee09fd6a7/src/pipeline_rf_inverseproblems.py#L669-L713) → [`src/instaflow_inverseproblems.py`](https://github.com/FlowChef/FlowChef/blob/340541f3c69e76f6d84be15542466baee09fd6a7/src/instaflow_inverseproblems.py) → [`src/inverse_operators.py`](https://github.com/FlowChef/FlowChef/blob/340541f3c69e76f6d84be15542466baee09fd6a7/src/inverse_operators.py) → [`setup.py`](https://github.com/FlowChef/FlowChef/blob/340541f3c69e76f6d84be15542466baee09fd6a7/setup.py) → [arXiv:2412.00100](https://arxiv.org/abs/2412.00100)。本次仅作源码核查，未下载模型权重或复现论文报告数值。
6. **最小练习与验收（仅建议，未执行）**：在 CPU `float64` 上隔离复核 FlowChef 的“停骨干梯度 + 潜空间解码器反传”机制，不加载扩散模型或 VAE 权重。构造线性秩亏解码器 `D(z) = W z`（`W = [[1, 0], [0, 1], [0, 0], [0, 0]]`，`z ∈ R^2`, `x ∈ R^4`）、`A = I_4`、`y = [1.0, 2.0, 3.0, 4.0]`、`t_norm = 0.5`，并设玩具速度场 `v(z) = -0.5 * z`（初值 `z_init = [0.4, -0.8]` 处 `v_pred = [-0.2, 0.4]`）。
   - 对照 A（FlowChef 式停骨干梯度）：固定 `v_pred` 为常量，令 `z_p = z + t_norm * v_pred`，对 `loss = mse_loss(W @ z_p, y)` 求 `grad_A`；对照 B（穿过速度场求导）：令 `z_p = z + t_norm * (-0.5 * z) = 0.75 * z` 后对同一损失求 `grad_B`。验收：在 `z = z_init` 处 `grad_B` 与 `0.75 * grad_A` 的最大绝对误差 `< 1e-12`。
   - 在对照 A 下用 `SGD(lr=0.2)` 迭代 100 步优化 `z`（避免固定步长 Adam 在最小点附近的振荡干扰收敛观测），记录 `D(z_p)` 前两维与后两维对 `y` 的误差：前两维误差应降至 `< 1e-3`，而后两维残差恒定为 `sqrt(3^2 + 4^2) = 5.0`（最大漂移 `< 1e-12`），从而直接验证 HDPS 笔记指出的“只要梯度仍穿过秩亏解码器 `D`，正交高频残差依旧不可见”。
7. **平台、依赖与难点**：上述玩具练习仅需 CPU PyTorch。官方 [`setup.py`](https://github.com/FlowChef/FlowChef/blob/340541f3c69e76f6d84be15542466baee09fd6a7/setup.py) 列出 `diffusers`、`transformers`、`accelerate`、`xformers`、`gradio==5.6.0` 等（未锁定 Python/PyTorch 精确版本，README 示例使用 `python=3.10` conda 环境），脚本硬编码 CUDA；Windows 兼容性、FLUX/Rectified-Diffusion 显存与耗时均未实测，且仓库缺显式开源许可，仅宜作机制对照学习。

### 本周推荐顺序与唯一优先任务

- **推荐顺序**：**POT → PnP-Flow → FlowChef**。先补齐最优传输耦合与可微 Sinkhorn，再做像素空间流逆问题单步分解，最后借 FlowChef 审计潜空间解码器梯度瓶颈。
- **本周唯一最优先动手任务**：完成 `PnP-Flow` 的二维线性玩具去噪与时间轴对照（若 `POT` 尚未接触可先花 15 分钟做 2×2 `emd` vs `sinkhorn` 数值校验），交付 `grad_datafit` 梯度差、不同 `t` 下 `x_new` 对照表及 `PnP-Flow` 与 `HDPS/FLAIR` 时间方向换算说明。
- **一句总结**：本周用最优传输、像素域重插值去噪和潜空间停骨干反传三块小积木，把 HDPS、FLAIR 笔记里的耦合、时间方向与一阶流形盲区变成可逐项验算的张量实验。
