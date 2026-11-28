# Embedded Linux Bench

**English** · [简体中文](README.zh-CN.md)

How well can a model handle an embedded Linux support ticket when all it has is a serial log, a driver fragment, or two chances to ask the technician for a measurement? Embedded Linux Bench v0.1 contains **16 core tickets and one separate, hands-on GDB lab**. The prompts, replay cards, and grading rubrics are in Simplified Chinese. The core suite can be run in a chat interface or through a model API.

## What the tickets cover

| Domain | Four tickets |
|---|---|
| BSP and drivers | [Dual-slot boot stalls](candidate/B01.md) · [I²C probe dependency](candidate/B02.md) · [SPI chip select](candidate/B03.md) · [Sleeping in an IRQ handler](candidate/B04.md) |
| Application development | [Partial serial writes in C](candidate/A01.md) · [IIO sample decoding in C](candidate/A02.md) · [A pipe that never reaches EOF](candidate/A03.md) · [Worker shutdown](candidate/A04.md) |
| Cross-layer diagnosis | [V4L2/MPP buffer ownership](candidate/D01.md) · [Black frames from an IMX415](candidate/D02.md) · [An ELF that fails to start](candidate/D03.md) · [Missing CAN responses](candidate/D04.md) |
| Tools and measurement | [Interpreting CPU savings](candidate/T01.md) · [Finding a lock cycle with GDB](candidate/T02.md) · [ENOSPC after log rotation](candidate/T03.md) · [Tracing frame latency](candidate/T04.md) |

## Run a first comparison

1. **Start with four tickets:** B02, A01, D04, and T04. These sample driver repair, a C submission, interactive fault isolation, and trace analysis. For a full core score, run all 16.
2. **Open a fresh session for each model and ticket.** Give the model only that ticket’s `messages` array. It already contains the common instructions, the problem, and any starter code. Keep web search, memory, repository access, and terminal tools disabled for the core suite. For a manual run, paste the common instructions followed by the ticket and its named source files. [Prompt bundle](candidate/questions.jsonl) · [Common instructions](candidate/instructions.md)
3. **Collect the first submission.** D04 and T03 allow up to two observation requests before the final answer. The moderator returns only the matching recorded observation each time. For A01 and A02, save the submitted C file and compile it against the evaluator’s checks. The public judge materials stay outside the model’s context. [Replay cards](judge/replay.md) · [C check commands](judge/code-checks.md)
4. **Grade the anonymous answers.** Each ticket has four binary criteria. Report the four domain scores out of 16 and the core total out of 64, optionally normalized to 100. A four-ticket pilot gets its own denominator. The protocol also supports paired comparisons with randomized answer order. [Rubrics](judge/rubric.md) · [Comparison protocol](judge/protocol.md) · [Result template](judge/result-template.json)

To inspect exactly what an API client should send for ticket B02, run this read-only command from the repository root with `jq` installed.

```sh
jq -c 'select(.id == "B02") | .messages' candidate/questions.jsonl
```

## Terminal lab

X01 gives the model a small sampling program, a Linux terminal, a C compiler, and GDB. The model must catch the first incorrect write to a calibration value, submit a fix, and run the regression with two inputs. Grade the captured debugger output and program results separately out of 4. Record N/A for models without a terminal. [Lab handout](lab/X01/task.md) · [Lab source](lab/X01/sampler.c) · [Evaluator instructions](judge/X01.md)

## Provenance and validation

Two tickets draw on RK3568 camera work. D01 uses a constructed timeline to test the input-return contract of an asynchronous encoder. D02 uses observations from an IMX415 board trial in which the driver returned 60 buffers while pixel samples still showed a black image. The other 14 core tickets and the GDB lab use constructed scenarios. [Case notes and source](validation/README.md)

For the two C tickets, the supplied buggy implementations passed **0/8** check groups and the reference fixes passed **8/8** on both Windows x86-64 with MinGW and x86-64 Linux with GCC. On Linux, GDB caught the calibration value changing from 37 to 0, and the fix passed regression checks with three inputs. These results validate the fixtures. This version includes no model scores or hardware-in-the-loop ranking. [Windows check results](validation/fixture-check.json) · [Linux compiler and GDB log](validation/linux-vm-check.log)

The code track draws on execution-based grading in SWE-bench. The optional paired review draws on Chatbot Arena’s anonymous preference comparisons. [SWE-bench evaluation guide](https://github.com/SWE-bench/SWE-bench/blob/main/docs/guides/evaluation.md) · [Chatbot Arena paper](https://arxiv.org/abs/2403.04132)

The SHA-256 of the v0.1 prompt bundle is `760888c2258556990f12f4262939fb681d5ecae9b5881a4642142eb976a31e21`. Use it to identify the question set when sharing results. [Repository license](LICENSE)
