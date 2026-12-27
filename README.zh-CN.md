# ProbeX for Keil MDK

[English](README.md) · [下载 Windows 安装包](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe) · [中文使用指南](docs/ProbeX-Keil-Guide-0.1.18.pdf) · [版本更新](docs/releases/0.1.18.zh-CN.md)

**只换调试器，不换你熟悉的开发环境。**

在 Keil µVision 中直接使用 ProbeX 的 USB 或以太网连接，完成 Cortex-M 应用的烧录、调试和实时观测。继续使用你熟悉的工程、芯片支持包、断点和分析窗口。

![Keil Logic Analyzer 实时波形](docs/guide/shots/la-43-autoscale-clock.png)
*通过调试接口采样目标板的实时变量，并在 µVision 原生 Logic Analyzer 中显示。*

## 你可以用它做什么

| | |
|---|---|
| **连接目标板** | 搜索 USB 和网络探针，选择 SWD 或 JTAG，识别目标内核并设置连接时钟。 |
| **烧录和调试** | 使用芯片支持包中的 Flash 算法下载并校验程序。设置硬件断点、数据观察点，单步执行并查看寄存器、内存和局部变量。 |
| **观测运行中的程序** | 不复位、不下载即可 Attach。实时查看 RAM 变量，收集 Semihosting 输出与 Event Recorder 事件。 |
| **分析程序行为** | 观察实时波形、RTOS 活动与应用事件；在支持的目标芯片上回看 ETM 指令执行历史。 |

## 与 Keil 自然融合

| 选择目标内核 | 配置 Flash 烧录 |
|:---:|:---:|
| ![目标内核选择](docs/guide/shots/route.png) | ![Flash 算法配置](docs/guide/shots/flash.png) |

按工程需要选择内核和 Flash 算法，沿用 Keil 的 Device Family Pack，不必重新配置一套调试环境。

### 让运行状态看得见

![Keil Event Recorder 和 RTX 运行状态](docs/guide/shots/rtx-dwarf4-expanded.png)

使用 Keil 原生分析窗口观察 RTOS 活动和应用事件。实时变量采样不需要额外 Trace 线；具备硬件跟踪能力的设备可以选择独立捕获路径。

![RP2350 真实指令执行历史](docs/guide/shots/etm-history-pico2.png)

RP2350 Cortex-M33 Core 0 支持片上 DMA/ETM 指令捕获。在 µVision 中按 **Ctrl+T**，即可在反汇编窗口中回看真实执行过的指令。 [Pico 2 ETM 设置](ETM.zh-CN.md)

## 三步开始

1. 安装 [Keil MDK](https://www.keil.arm.com/) 和目标 MCU 的设备支持包，从 [Releases](https://github.com/probex-embedded/probex-keil-plugin/releases) 下载 ProbeX Keil Debugger 安装程序。
2. 打开工程的 **Options for Target → Debug**，选择 **ProbeX Debugger**。点击 **Settings** 配置探针、接口和目标内核。
3. 在 **Flash** 页面选择算法，即可按原有方式下载和调试。若只需要观察运行中的应用，选择 **Attach and keep running** 并关闭自动 Flash 下载。

## 兼容性

- Windows 上的 32 位 µVision 5，配合兼容的 ProbeX USB 或以太网探针。
- 支持 Cortex-M 的 SWD/JTAG 调试，Flash 烧录取决于所选设备支持包和对应算法。
- 实时变量采样和 Semihosting 通过调试连接实现；ETM 指令历史目前支持 RP2350 Core 0。物理 SWO 需要探针和目标共同支持相应的硬件采集能力。

## 进一步了解

[中文使用指南](docs/ProbeX-Keil-Guide-0.1.18.pdf) · [例程](examples/README.zh-CN.md) · [安装与升级](docs/INSTALL.zh-CN.md) · [RAM 调试](docs/RAM-DEBUG.md) · [版本更新](docs/releases/0.1.18.zh-CN.md)

本仓库提供文档与目标板例程，插件以 Windows 二进制形式发布。
