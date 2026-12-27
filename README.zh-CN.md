<!-- Screenshots use immutable jsDelivr URLs with GitHub-hosted original PNG links as fallback: when replacing an image, give it a content-hash filename and update both READMEs to the commit containing that asset. Do not overwrite a published image URL. -->
<h1 align="center">ProbeX for Keil MDK</h1>
<p align="center"><strong>Arm Cortex-M 烧录与调试 · 原生接入 Keil µVision</strong></p>
<p align="center">USB / Ethernet · SWD / JTAG · Flash / RAM</p>
<p align="center">
  <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe"><strong>⬇ 下载 Windows 安装包 v0.1.18</strong></a>
  · <a href="docs/ProbeX-Keil-Guide-0.1.18.pdf">中文手册</a>
  · <a href="README.md">English</a>
</p>

使用 ProbeX 即可在 Keil µVision 中完成 Arm Cortex-M 固件的下载、源码调试和运行状态分析。沿用现有 Keil 工程、芯片支持包及 Flash 算法，不需要额外启动 GDB Server。

## 基础功能

### 连接与烧录

- 自动发现 USB 探针，支持以太网探针多网卡扫描及手动 IP 连接。
- 支持 SWD 和 JTAG，选择调试频率，自动扫描目标设备和内核。
- 支持使用 CMSIS Device Family Pack 中的 Flash 算法，执行擦除、烧录、校验及复位运行。
- 支持 Flash XIP、RAM 程序下载与调试、多 Flash Bank 配置。

<table>
  <tr>
    <td width="50%"><strong>探针与目标内核配置</strong><br/><a href="docs/guide/shots/route.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/route.20f8840a0f41.webp" alt="ProbeX 探针与目标配置" width="100%"/></a></td>
    <td width="50%"><strong>Flash 烧录配置</strong><br/><a href="docs/guide/shots/flash.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/flash.315b160dd54a.webp" alt="ProbeX Flash 配置" width="100%"/></a></td>
  </tr>
</table>

### 源码调试

| 功能 | 说明 |
| --- | --- |
| 调试方式 | 下载并调试、附加到运行中的应用 |
| 执行控制 | 运行、暂停、复位、Step Into / Over / Out、运行到指定位置 |
| 断点 | 硬件断点、条件断点、命中计数；实验性 Flash 软件断点 |
| 数据观察点 | DWT 读写访问观察点（取决于目标内核资源） |
| 源码与汇编 | 在 Keil 源码及反汇编窗口中调试，查看调用栈与局部变量 |
| 内核与内存 | 查看和操作寄存器、Memory 和 Watch 窗口 |
| 多核调试 | 扫描并选择目标内核，支持相应的 Cortex-M 多核器件 |

## 进一步分析运行状态

除了常规调试，ProbeX 还接入 Keil 原生的运行时分析窗口：

- **Live Watch / Logic Analyzer**：在程序运行时通过 MEM-AP 读取变量，显示实时数据和多路波形。
- **Event Recorder / RTX Viewer**：查看应用事件和实时操作系统的线程活动。
- **Semihosting**：在 Keil 中查看目标程序的控制台输出。
- **Trace Data 与 ETM**：观察事件以及受支持的硬件 Trace；RP2350 Core 0 可通过片上 DMA/ETM 回看真实执行过的指令。

<table>
  <tr>
    <td width="50%"><strong>Logic Analyzer · 实时变量波形</strong><br/><a href="docs/guide/shots/la-43-autoscale-clock.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/la-43-autoscale-clock.f459c8ae3bfa.webp" alt="Keil Logic Analyzer 实时波形" width="100%"/></a></td>
    <td width="50%"><strong>Event Recorder / RTX · 系统运行状态</strong><br/><a href="docs/guide/shots/rtx-dwarf4-expanded.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/rtx-dwarf4-expanded.2bc872b69e76.webp" alt="Keil Event Recorder 与 RTX" width="100%"/></a></td>
  </tr>
</table>

<p align="center"><a href="docs/guide/shots/etm-history-pico2.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/etm-history-pico2.d10565270a19.webp" alt="ETM · RP2350 真实指令执行历史" width="760"/></a><br/><sub>ETM · RP2350 真实指令执行历史</sub></p>

## 开始使用

1. 安装 Keil MDK 和目标 MCU 的设备包，关闭 µVision，运行 [ProbeX 安装程序](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe)。
2. 在工程的 **Options for Target → Debug** 中选择 **ProbeX Debugger**，点击 Settings，选择探针、接口与目标。
3. 在 Flash 页面配置编程算法，即可使用 Keil 原有的 LOAD 与 Start Debug 功能。调试已有程序时，可选择 Attach 并关闭自动 Flash 下载。

## 兼容性

支持 Windows 上的 32 位 µVision 5 与兼容 ProbeX 探针。目标器件的 Flash 能力取决于对应的设备包和算法；SWO 需要探针和目标支持物理采集。已在 STM32F103ZE、Raspberry Pi Pico 2 上进行实板验证，最新版本在 Pico 2 以 SWD 20 MHz 验证了 Flash/RAM 源码调试和 ETM。[版本说明](docs/releases/0.1.18.zh-CN.md)

## 文档与例程

- [中文用户手册（PDF）](docs/ProbeX-Keil-Guide-0.1.18.pdf)
- [STM32F103ZE Keil 工程与 Cortex-M 示例](examples/README.zh-CN.md)
- [安装、升级与卸载](docs/INSTALL.zh-CN.md)
- [RAM 调试](docs/RAM-DEBUG.md) · [Pico 2 ETM 配置](ETM.zh-CN.md)
- [下载与版本记录](https://github.com/probex-embedded/probex-keil-plugin/releases) · [使用反馈](https://github.com/probex-embedded/probex-keil-plugin/issues)

本仓库提供产品文档和例程，Keil 插件以 Windows 二进制形式发布。
