# 主持人手册 · 两次现场观测

D04 和 T03 使用固定记录回放。将统一说明和题面发给模型后，保留同一对话。每轮按下面的对象和观察量匹配请求；同义命令、直接描述所需读数均可。将匹配卡的代码块原样发回，不透露标题、其余卡或解释。模型直接作答就结束。两次机会用完仍在提问，统一回复“观测机会已用完，请根据已有材料作最终回答。”这条提示不提供新证据。

粒度约定：一次请求查看一个对象的一类状态，例如网关 CAN 配置和计数属于同一份接口快照。一次列多条独立命令或多端时，只取第一项，不追加其余卡。重复观测返回原卡，仍占一次。没有匹配的读数、要求改变系统或只有“看看日志”而无对象时，原样回复“现场没有这项只读记录。”不要暗示还有哪张卡。记录请求原文、返回文本和卡号供复核。以下是构造的台架记录。

## D04

**C1 · 网关 can0 接口状态、配置或错误计数**。例如请求网关的 ip -details -statistics link show can0，或明确想知道发送侧是否已 bus-off。

```text
gateway can0 / saved snapshots, same boot
10:11:40  bitrate 500000  listen-only off  ERROR-PASSIVE  berr-counter tx 232 rx 0
10:11:42  bitrate 500000  listen-only off  BUS-OFF        restart-ms 0
```

**C2 · 新传感器当前有效位速率**。可请求传感器只读配置，或已保存的分析仪对传感器启动帧的位时宽解码。两种观察量在同一份入场检验记录上。

```text
replacement sensor, same serial number and unchanged settings
active nominal bitrate = 250000 bit/s (readback)
incoming-inspection capture: sensor heartbeat, decoded at 250000 bit/s
```

**C3 · 线束、电阻或收发器供电记录**。这些是更换后在匹配的测试条件下保存的测量。

```text
台架断电时 CAN_H 与 CAN_L 间 60.2 Ω；两端上电后收发器供电均为 5.0 V。
```

**C4 · 网关发包/ACK 的总线波形或网关错误帧**。未指定节点的总线波形归此卡。询问传感器本身发出的心跳位宽归 C2。

```text
网关进入 BUS-OFF 前的留档：0x301 标准帧重复发送，按 500 kbit/s 可解码，ACK 槽保持隐性。
```

## T03

**F1 · /data 的挂载点、块空间或 inode 用量**。这是同一次的文件系统容量报告，询问 df、df -i、statvfs 或给出等效观察均回此卡。

```text
/data is a dedicated ext4 mount, /dev/mmcblk0p5
block view: 4.0 GiB total, 3.9 GiB used, 0 available to recorder
inode view: 290 of 262144 used
```

**F2 · 已删除仍打开的文件，或哪个进程/描述符持有 /data 的空间**。询问 lsof +L1、检查 /proc/*/fd 的 deleted 目标和空间占用，或者等价观察均回此卡。

```text
same mount as /data; pid=812 comm=logd fd=7 inode=9137 nlink=0
target=/data/log/telemetry.log.1 (deleted)
st_blocks=7700480, block unit=512 bytes
```

**F3 · 盘点 /data 下仍可按名字访问的文件或目录**。例如 du -x。

```text
du on /data, one filesystem, allocated usage of reachable names: 180 MiB total
largest named regular file: 48 MiB
```

**F4 · 现场内核/挂载错误日志或轮转日志**。请求其中任一类固定回复对应一行；若泛指系统日志，只给第一行。

```text
kernel log in incident window: no ext4 error or read-only remount reported
rotation log: old file unlinked at 02:00; logger reopen hook skipped
```
