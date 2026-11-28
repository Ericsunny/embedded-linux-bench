# 嵌入式 Linux 工程能力测试集

[English](README.md) · **简体中文**

一块板子卡在启动串口，客户只发来几行日志；另一次，应用已经取到 60 帧，屏幕却仍是黑的。模型能否判断问题在哪一层、下一步该看什么，以及什么证据足以让设备交付？Embedded Linux Bench v0.1 提供 **16 道核心工单和 1 道独立的 GDB 终端实操**。题面、现场回放卡和评分表均为简体中文，可以在聊天界面或通过模型 API 发题。

## 测哪些能力

| 领域 | 四道工单 |
|---|---|
| BSP 与驱动 | [双槽启动等不到根分区](candidate/B01.md) · [I²C 驱动依赖晚到](candidate/B02.md) · [SPI 读 ID 错误](candidate/B03.md) · [硬中断里调用了可睡眠接口](candidate/B04.md) |
| 应用开发 | [用 C 修复串口短写与续发](candidate/A01.md) · [用 C 解码 IIO 采样](candidate/A02.md) · [读管道等不到 EOF](candidate/A03.md) · [工作线程退出时卡住](candidate/A04.md) |
| 跨层定位 | [V4L2 与 MPP 共享缓冲](candidate/D01.md) · [IMX415 取到了黑帧](candidate/D02.md) · [ELF 文件存在却无法启动](candidate/D03.md) · [CAN 请求没有应答](candidate/D04.md) |
| 工具与测量 | [核算 CPU 优化收益](candidate/T01.md) · [用 GDB 检查锁等待环](candidate/T02.md) · [日志轮转后仍然 ENOSPC](candidate/T03.md) · [用 ftrace 拆解取帧延迟](candidate/T04.md) |

## 第一次怎么测

1. **先抽四题。** B02、A01、D04、T04 分别考驱动改错、可编译的 C 交付、主动索取证据和时序分析。要报告完整核心成绩，再跑齐全部 16 题。
2. **每个模型每题开新会话。** 只发该题的 `messages`，其中已含统一说明、题面和所需的起始源码。核心卷关闭联网、记忆、仓库检索和终端。手动出题时也可以依次粘贴统一说明、单题 Markdown 和题面点名的源码。[JSONL 发题包](candidate/questions.jsonl) · [统一说明](candidate/instructions.md)
3. **保存第一次作答。** D04 和 T03 允许模型在最终作答前各提出最多两次观测请求，主持人每次只返回对应的固定记录。A01 和 A02 要保存模型交回的 C 文件，由评委编译并运行检查。公开的评委资料只供主持与阅卷使用。[现场回放卡](judge/replay.md) · [C 题编译与检查步骤](judge/code-checks.md)
4. **匿名评分。** 每题有四个独立的 0/1 评分点，四个领域各满分 16，核心原始分满分 64，也可换算为百分制。四题短测单独报告分母。协议另提供随机交换左右答案的同题偏好对比。[逐题评分表](judge/rubric.md) · [比较协议](judge/protocol.md) · [成绩记录模板](judge/result-template.json)

已安装 `jq` 时，在仓库根目录运行下面一条命令，即可查看 B02 要发给模型的完整消息。它只读取发题包并输出匹配的消息数组。

```sh
jq -c 'select(.id == "B02") | .messages' candidate/questions.jsonl
```

## 终端实操

X01 给模型一个采样程序、Linux 终端、C 编译器和 GDB。模型需要捕获标定值第一次被错误写入时的现场，提交最小修复，并用两个输入跑回归。评委根据实际调试输出和运行结果另计 0–4 分。模型没有终端权限时，此栏填 N/A。[实操题面](lab/X01/task.md) · [程序源码](lab/X01/sampler.c) · [实操评分说明](judge/X01.md)

## 案例来源与验证范围

两道工单取材于 RK3568 相机项目。D01 用构造的事件顺序检查异步编码器的输入归还条件。D02 取自一次 IMX415 历史板测，驱动连续交付了 60 个缓冲，暖机后的像素抽样仍显示黑图。其余 14 道核心工单及 GDB 实操均为构造场景。[案例记录与源码入口](validation/README.md)

两道 C 题在 Windows x86-64／MinGW 和 x86-64 Linux／GCC 上都得到相同结果：起始缺陷代码通过 **0/8** 组，参考实现通过 **8/8** 组。Linux 上的 GDB 捕获到了标定值从 37 被写为 0，修复后通过三个输入的回归。这些是夹具自检结果，当前版本尚无参测模型成绩或硬件在环排名。[Windows 检查结果](validation/fixture-check.json) · [Linux 编译和 GDB 原始日志](validation/linux-vm-check.log)

C 题的运行判分参考 SWE-bench，可选的匿名同题偏好对比参考 Chatbot Arena。[SWE-bench 评测说明](https://github.com/SWE-bench/SWE-bench/blob/main/docs/guides/evaluation.md) · [Chatbot Arena 论文](https://arxiv.org/abs/2403.04132)

v0.1 发题包的 SHA-256 为 `760888c2258556990f12f4262939fb681d5ecae9b5881a4642142eb976a31e21`。分享成绩时附上它，便于核对题目版本。[仓库许可证](LICENSE)
