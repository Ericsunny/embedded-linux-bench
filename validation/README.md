# Case provenance and fixture checks

The v0.1 checks below were recorded on 2026-11-27. Paths in the command logs are relative to the benchmark root. The shipped candidate bundle reproduces the original question set byte for byte. [English overview](../README.md) · [中文说明](../README.zh-CN.md)

## D01 Encoder input ownership

The camera application submits a shared capture buffer to the Rockchip MPP encoder. The implementation matches the returned input task, frame, PTS, and buffer before requeueing the capture slot. The public source shows both the matching checks and the handling of a failed return. The timeline, identifiers, and timestamps used in D01 were constructed for the question. [Pinned matching logic](https://github.com/Ericsunny/rk3568-camera-driver/blob/fd95bdcb9a8141c08bacc0ca072b1cbdd43f9661/tools/evrec.c#L484-L514) · [Requeue and error path](https://github.com/Ericsunny/rk3568-camera-driver/blob/fd95bdcb9a8141c08bacc0ca072b1cbdd43f9661/tools/evrec.c#L2733-L2750)

## D02 IMX415 small-mode trial

The source was a 2026-11-19 board trial using a temporary kernel build identified as #67. The following summary preserves the observations used to write the ticket. The complete camera experiment archive is held separately.

| Observation | Scope |
|---|---|
| The RAW path delivered buffers at 1944×1097. The ISP sink crop was (12,8)/1920×1080. Both output nodes still had a 3840×2160 crop. | The sensor input and ISP output used different coordinate spaces. |
| After setting the output crops to (0,0)/1920×1080, the main path delivered 60 NV12 buffers and delivered frames again after reopening. | Tests buffer delivery across the mode switch. |
| Under the original IQ configuration, sampled luma was zero in three warmed-up frames, and 3A reported a missing 1920×1080 lens shading correction table. | A frame count alone could not certify image content. |
| In the same mode, adding the missing LSC configuration restored a nonzero luma distribution. Reverting the IQ configuration reproduced the black frames. | A reversible, scene-specific test. Color accuracy, low-light image quality, and long-run stability require their own measurements. |

## Fixture checks

| Environment | Check | Result |
|---|---|---|
| Windows x86-64, MinGW-w64 GCC 13.1.0 | A01 and A02, four groups each | Starter 0/8, reference 8/8. [Per-group status and commands](fixture-check.json) |
| x86-64 Linux, GCC 9.4.0 | A01 and A02, independent processes, 2 s limit per group | Starter 0/8, reference 8/8. [Execution log](linux-vm-check.log) |
| Same Linux VM, GDB 9.2 | X01 watchpoint and regression | GDB captured 37→0 in the batch reset path. Bias values 37, −5, and 91 gave the expected counts and sums after the fix. [Debugger transcript](linux-vm-check.log) |

From the repository root, `sha256sum -c validation/questions.sha256` checks the frozen JSONL prompt bundle. [Hash manifest](questions.sha256)
