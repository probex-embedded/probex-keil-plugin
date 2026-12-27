<h1 align="center">ProbeX for Keil MDK</h1>
<p align="center"><strong>面向 Arm Cortex-M 的 Keil µVision 原生调试器</strong></p>
<p align="center">USB / Ethernet · SWD / JTAG · Flash / RAM · 实时观测与 Trace</p>
<p align="center">
  <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe"><strong>⬇ 下载 Windows 安装包 v0.1.18</strong></a>
  · <a href="docs/ProbeX-Keil-Guide-0.1.18.pdf">中文手册</a>
  · <a href="README.md">English</a>
</p>

ProbeX 直接接入 Keil µVision，从固件下载、源码调试，到运行时波形、RTOS 事件和指令跟踪，均在原有工程中完成。连接 USB 探针或实验室的网络探针即可开始调试，无需启动外部 GDB Server，也不必更换 IDE。

## 为什么选择 ProbeX？

|  |  |
| --- | --- |
| **调试流程不变** | 沿用 Keil 工程、器件包及 Flash 算法，支持 Flash 与 RAM 调试、运行、单步、断点和观察点。 |
| **运行中的系统也能观察** | 不下载、不复位地附加到已有应用。通过 Live Watch 和 Logic Analyzer 查看变量变化，无需额外 Trace 接线。 |
| **从桌面到远程实验室** | 自动发现 USB 探针，支持多网卡网络扫描或直接输入 IP。调试同一工程时可自由选择本地或网络探针。 |
| **不止是烧录和断点** | 使用 Keil 原生 Event Recorder、RTX Viewer、Semihosting 和 Trace Data 等窗口分析应用行为，并在支持的目标上查看真实指令历史。 |

## 原生 Keil 界面

<table>
  <tr>
    <td width="50%"><strong>选定探针、接口与目标内核</strong><br/><img src="docs/guide/shots/route.png" alt="ProbeX 目标配置界面" width="100%"/></td>
    <td width="50%"><strong>配置 Flash 算法与烧录区域</strong><br/><img src="docs/guide/shots/flash.png" alt="ProbeX Flash 配置界面" width="100%"/></td>
  </tr>
</table>

### 观察系统，而不只是停下系统

调试电机控制、传感器或通信应用时，用 Logic Analyzer 观察多路变量随时间的变化。对于实时操作系统，Event Recorder 和 RTX Viewer 则帮助你查看线程活动及事件顺序。

<table>
  <tr>
    <td width="50%"><strong>Logic Analyzer · 实时变量波形</strong><br/><img src="docs/guide/shots/la-43-autoscale-clock.png" alt="Keil 实时变量波形" width="100%"/></td>
    <td width="50%"><strong>Event Recorder · RTOS 事件</strong><br/><img src="docs/guide/shots/rtx-dwarf4-expanded.png" alt="Keil Event Recorder 和 RTX 查看器" width="100%"/></td>
  </tr>
</table>

### 追踪指令执行过程

在 Raspberry Pi Pico 2（RP2350 Cortex-M33 Core 0）上，ProbeX 支持片上 DMA/ETM 指令跟踪。暂停后按 **Ctrl+T**，在 µVision 中回看实际执行过的指令，而不只是最后一个断点。

<p align="center"><img src="docs/guide/shots/etm-history-pico2.png" alt="Pico 2 实际 ETM 指令历史" width="760"/></p>

[了解 Pico 2 指令跟踪配置](ETM.zh-CN.md)

## 功能与兼容性

| 功能 | 支持情况 |
| --- | --- |
| 主机环境 | Windows，32 位 µVision 5 |
| 探针连接 | USB、TCP/IP；多网卡扫描、手动 IP |
| 调试接口 | Cortex-M SWD / JTAG；目标内核选择与多核设备识别 |
| 下载与启动 | CMSIS Device Family Pack / FLM；Flash 擦写校验、Flash XIP、完整 RAM ELF 启动 |
| 源码调试 | 运行、暂停、复位、单步、调用栈、局部变量、寄存器、内存 |
| 断点与观察点 | 硬件断点、条件与命中计数、DWT 数据观察点；Flash 软件断点（实验性） |
| 实时分析 | Live Watch、Logic Analyzer 多信号采样、Event Recorder、RTX Viewer、Semihosting |
| Trace | 应用事件、Trace Data、受支持的 SWO 采集路径及片上 ETM 指令历史 |

已在 STM32F103ZE 和 Pico 2 上进行实板验证；v0.1.18 在 Pico 2 上以 SWD 20 MHz 验证了 Flash/RAM 源码调试及 ETM 指令记录。实时变量波形来自 MEM-AP 采样；硬件 Trace 能力取决于探针和芯片，ETM 当前支持 RP2350 Core 0。详见[版本说明](docs/releases/0.1.18.zh-CN.md)。

## 三步开始使用

1. 安装 Keil MDK 和目标 MCU 的设备支持包，关闭 µVision，运行 [ProbeX 安装程序](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe)。
2. 在工程的 **Options for Target → Debug** 中选择 **ProbeX Debugger**，打开 Settings，选择探针与内核。
3. 在 Flash 页面选择编程算法，即可使用原有 LOAD 和 Start Debug 按钮。调试已有程序时，使用 Attach 模式并关闭自动下载。

| 文档 | 内容 |
| --- | --- |
| [使用指南（PDF）](docs/ProbeX-Keil-Guide-0.1.18.pdf) | 29 页图文教程，涵盖安装、调试、波形、事件记录与 Trace |
| [快速上手例程](examples/README.zh-CN.md) | STM32F103ZE Keil 工程、Cortex-M 示例和采样数据 |
| [安装与升级](docs/INSTALL.zh-CN.md) | 自动查找 MDK、更新及卸载 |
| [RAM 调试](docs/RAM-DEBUG.md) | RAM ELF 下载、启动与调试配置 |
| [版本记录](https://github.com/probex-embedded/probex-keil-plugin/releases) | 最新发布版本及安装包 |

欢迎在 [Issues](https://github.com/probex-embedded/probex-keil-plugin/issues) 提交使用反馈。请附上 MCU 型号、ProbeX 型号和固件版本、µVision 版本以及遇到的问题。

本仓库维护客户文档与示例；Keil 插件以 Windows 二进制形式提供。
