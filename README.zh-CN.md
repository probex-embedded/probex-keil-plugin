<!-- Screenshots and diagrams use immutable jsDelivr URLs with GitHub-hosted original files as fallback: when replacing an image, give it a content-hash filename and update both READMEs to the commit containing that asset. Do not overwrite a published image URL. -->

<p align="center">
  <a href="https://github.com/probex-embedded">
    <img src="https://cdn.jsdelivr.net/gh/probex-embedded/.github@d56aaadaafcb9483eadf73a993ae3f2a01a73beb/profile/assets/probex-org-hero.svg" alt="ProbeX Embedded — USB、以太网与 Wi-Fi 三路接入开源调试平台" width="100%" />
  </a>
</p>

<h2 align="center">原生接入 Keil µVision 5 的全功能 Arm Cortex-M 调试与运行时分析驱动</h2>

<p align="center">
  零外部 GDB Server · 沿用现有 Keil 工程、CMSIS 设备包与 <code>.flm</code> 算法 · 支持 USB、以太网与 Wi-Fi 探针
</p>

<p align="center">
  <code>IDE: Keil µVision 5 (32-bit)</code> &nbsp;·&nbsp;
  <code>接入: USB · 以太网 · Wi-Fi</code> &nbsp;·&nbsp;
  <code>协议: SWD · JTAG · APv2</code> &nbsp;·&nbsp;
  <code>版本: v0.1.18</code>
</p>

<p align="center">
  <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe"><strong>下载 Windows 安装包（v0.1.18）</strong></a>
  &nbsp;·&nbsp; <a href="docs/ProbeX-Keil-Guide-0.1.18.pdf"><strong>中文使用手册（PDF）</strong></a>
  &nbsp;·&nbsp; <a href="examples/README.zh-CN.md"><strong>示例工程</strong></a>
  &nbsp;·&nbsp; <a href="README.md">English</a>
</p>

---

<p align="center">
  <a href="docs/images/keil-capabilities-zh.2a4027c3e5d0.svg">
    <img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@083cb7419b73603e0f02cda37588f876a439cd1b/docs/images/keil-capabilities-zh.2a4027c3e5d0.svg" alt="ProbeX for Keil MDK — 全功能原生 AGDI 驱动能力全景" width="100%" />
  </a>
</p>

## 01 · 多通路连接、目标扫描与 Flash / RAM 烧录

- **USB 与网络探针同一套体验** — 自动发现本机 USB 探针；切换到 TCP/IP 后，在 Keil 内即可扫描本机多张网卡发现局域网 **ProbeX 以太网 / Wi-Fi 探针**，或直接填写 IP 连接，摆脱高压台架、温箱与远端机柜的线缆束缚。
- **SWD / JTAG 与 APv2 多核拓扑直扫** — 按探针能力选择调试频率，自动枚举 DP、**APv2 / 扩展 MEM-AP** 与多核 Cortex-M 目标（如 `Core0` / `Core1`），实时显示目标参考电压 `Vref`，内置 `Test link` 一键链路自检与日志诊断。
- **CMSIS Flash 与多 Bank 精细控制** — 直接调用工程 DFP 或自定义 `.flm` 算法，支持扇区擦除（可选保留受影响扇区的其他字节）、全选 Bank 擦除、编程、校验与 Reset & Run；共用算法时精确保留 DFP 逐个声明的 Bank 边界，不误擦空隙。
- **Flash XIP 与完整 RAM ELF 调试** — 完整打通纯 RAM 链接 ELF 的初次 Reset & Halt 装载流程，按实际 ELF 入口与向量表直接进入应用，不再因重复复位退回 Flash。

<table>
  <tr>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/route.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/route.20f8840a0f41.webp" alt="ProbeX 探针与目标配置" width="100%" /></a>
      <br /><sub><b>探针与目标核配置</b> · USB/TCP 切换、实时 <code>Vref</code>、APv2 多核扫描与 <code>Test link</code></sub>
    </td>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/flash.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/flash.315b160dd54a.webp" alt="ProbeX Flash 配置" width="100%" /></a>
      <br /><sub><b>Flash 算法与多 Bank</b> · 扇区保留擦除、校验、Reset &amp; Run 与 Flash 软断点开关</sub>
    </td>
  </tr>
</table>

## 02 · 源码调试、断点体系与无损 Attach

| 功能模块 | 支持能力与现场价值 |
| --- | --- |
| **调试模式与无损 Attach** | 常规**下载并复位暂停**之外，支持**无损 Attach**（附加暂停 / 附加保持运行）及**退出调试恢复运行**——程序跑飞或死锁时，不擦 Flash、不复位即可直接抓取寄存器、调用栈与内存现场。 |
| **执行控制** | Run、Halt、Reset、**Step Into (F11) / Step Over (F10) / Step Out (Ctrl+F11)** 与运行到光标位置。 |
| **断点体系** | 完整支持**硬件断点、条件断点、命中计数**，并提供**实验性 Flash 软件断点**（在首勾选 Bank 上扩展断点数量，突破 Cortex-M 有限硬件槽位）。 |
| **DWT 数据观察点** | 基于目标内核 DWT 的**内存读 / 写访问观察点**，精准拦截野指针越界与变量意外改写。 |
| **源码、汇编与内核视图** | Keil 原生源码/反汇编联动、**Call Stack**、**Locals**、内核与 FPU 寄存器、**Memory** 与 **Watch** 实时检视和修改。 |
| **多核 Cortex-M** | 自动发现并列出多核器件上的目标 Cortex-M 内核与 AP，按需选择目标核进行调试。 |

## 03 · 不停机运行时分析与片上 ETM 指令历史

- **Live Watch & Logic Analyzer（免 SWO 实时波形）** — 程序全速运行时通过 **MEM-AP** 持续采样变量，直接驱动 Keil 原生逻辑分析仪绘制多路波形；即使目标板未引出 SWO 引脚，也能实时观测 PID 与传感器曲线。
- **Event Recorder / RTX Viewer & Semihosting** — 原生接入 Keil 事件记录器、RTOS 线程调度视图与 Semihosting 控制台输出。
- **Trace Data 与片上 ETM 指令历史** — 能力感知的硬件 Trace / SWO 配置；在支持片上 DMA/ETM 的目标上（当前支持 RP2350 Core 0）滚动捕获最多 **8,192 条真实执行过的指令 PC**，停机按 `Ctrl+T` 即可在反汇编窗口倒推真实执行路径，无需昂贵外部 Trace 盒子。

<table>
  <tr>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/la-43-autoscale-clock.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/la-43-autoscale-clock.f459c8ae3bfa.webp" alt="Keil Logic Analyzer 实时波形" width="100%" /></a>
      <br /><sub><b>Logic Analyzer</b> · 通过 MEM-AP 实时采样绘制多路变量波形，无需 SWO 脚</sub>
    </td>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/rtx-dwarf4-expanded.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/rtx-dwarf4-expanded.2bc872b69e76.webp" alt="Keil Event Recorder 与 RTX" width="100%" /></a>
      <br /><sub><b>Event Recorder / RTX</b> · 原生查看 RTOS 线程切换、等待与事件时序</sub>
    </td>
  </tr>
</table>

<p align="center">
  <a href="docs/guide/shots/etm-history-pico2.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/etm-history-pico2.d10565270a19.webp" alt="Keil 反汇编窗口中的片上 ETM 真实指令历史" width="760" /></a>
  <br /><sub><b>片上 ETM 真实指令历史</b> · 滚动捕获最多 8,192 条真实执行指令，停机按 <code>Ctrl+T</code> 回溯（示例平台：RP2350）</sub>
</p>

## 04 · 对比标准 DAPLink 与 ProbeX 全生态延伸

| 能力维度 | 标准 DAPLink（USB） | ProbeX for Keil MDK |
| --- | --- | --- |
| **烧录与核心调试** | SWD/JTAG、Flash 下载、基础断点、单步与内存 | 沿用完整 Keil 工作流，补齐**多 Bank 字节保留擦除、RAM ELF、无损 Attach、Flash 软断点与 APv2 多核** |
| **连接通路** | 本地 USB 直连 | **USB + 以太网 / Wi-Fi（TCP/IP）**，Keil 内多网卡自动扫描或直填 IP |
| **协议与效率** | 标准 CMSIS-DAP 寄存器/块传输与[命令批处理](https://arm-software.github.io/CMSIS-DAP/latest/group__DAP__ExecuteCommands__gr.html) | **ProbeX V2.0 专用协议**：APv2 与扩展 MEM-AP 操作在探针端直接执行，减少往返开销 |
| **波形与指令历史** | 依赖探针与目标板的 SWO 硬件支持 | **MEM-AP 实时波形**（免 SWO 脚）+ **Event Recorder / RTX** + **片上 DMA/ETM 真实指令历史** |
| **跨架构与工具复用** | 仅限 CMSIS-DAP 兼容 IDE | 同一探针直接复用于 [ProbeX Insight](https://github.com/probex-embedded/probex-insight) 与 [Host Tools](https://github.com/probex-embedded/probex-host-tools)，覆盖 **RISC-V / WCH / FPGA / SPI NOR** 及 **AI MCP** |

> **高速协议 & 30 元级上手：** ProbeX V2.0 参考固件在 360 MHz 硬件、30 MHz SWD 下实测 SRAM 读写达 **2.32 / 2.31 MB/s**（含 USB 传输，[查看性能说明](https://github.com/probex-embedded/probex-firmware#measured-performance-highlights)）；手边有一块 30 元级的 **Raspberry Pi Pico 2**，刷入开源 [ProbeX 固件](https://github.com/probex-embedded/probex-firmware/releases) 即可搭配本插件开调。

<sub>基准说明：对比参考[官方 DAPLink USB 固件](https://github.com/ARMmbed/DAPLink)与 [CMSIS-DAP 规范](https://arm-software.github.io/CMSIS-DAP/latest/index.html)；2.32 / 2.31 MB/s 为 ProbeX 固件实测，非同硬件同条件双端跑分。Keil 插件专注 Arm Cortex-M，跨架构与 MCP 能力由配套 ProbeX 工具提供。</sub>

## 05 · 快速上手

<table>
  <tr>
    <td width="33%" valign="top">
      <sub><b>STEP 01 · 安装</b></sub><br /><br />
      关闭 µVision，运行 <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe">Windows 安装包 v0.1.18</a>，确认自动识别的 MDK 目录并安装（不替换其他驱动）。
    </td>
    <td width="33%" valign="top">
      <sub><b>STEP 02 · 连接</b></sub><br /><br />
      进入 <b>Options for Target → Debug</b>，选 <b>ProbeX Debugger</b>，在 Settings 中选择 USB 或 TCP/IP 探针与目标核，点 <code>Test link</code> 验证。
    </td>
    <td width="33%" valign="top">
      <sub><b>STEP 03 · 烧录开调</b></sub><br /><br />
      在 <b>Flash</b> 页确认 DFP / <code>.flm</code> 算法，直接点 <b>LOAD</b> 与 <b>Start Debug</b>；现场抓故障时改选 Attach 并关闭自动下载。
    </td>
  </tr>
</table>

## 06 · 兼容性与文档

- **运行环境** — Windows **32 位 Keil µVision 5** + 兼容 ProbeX V2.0 探针（HSLink Pro / akaLink Lite / Raspberry Pi Pico 2 / HPM5E00EVK 以太网探针 / ESP32-C6 Wi-Fi 探针等）。
- **目标支持** — 面向 Arm Cortex-M 系列器件（支持 STM32、RP2350 等常见芯片及多核平台），Flash 烧录能力随所选 CMSIS DFP 与 `.flm` 算法扩展。
- **使用说明** — ETM 指令历史目前面向 RP2350 Core 0（滚动保留最多 8,192 条指令）；物理 SWO 采集取决于探针与目标接线；Flash 软件断点为实验性功能；安装包附 SHA-256 校验值，详见 [v0.1.18 版本说明](docs/releases/0.1.18.zh-CN.md)。

[中文用户手册（PDF）](docs/ProbeX-Keil-Guide-0.1.18.pdf) ·
[English Guide (PDF)](docs/ProbeX-Keil-Guide-0.1.18-en.pdf) ·
[STM32F103ZE 示例工程](examples/README.zh-CN.md) ·
[安装与升级](docs/INSTALL.zh-CN.md) ·
[RAM 调试](docs/RAM-DEBUG.md) ·
[ETM 配置](ETM.zh-CN.md) ·
[Releases](https://github.com/probex-embedded/probex-keil-plugin/releases) ·
[Issues](https://github.com/probex-embedded/probex-keil-plugin/issues)

<sub>本仓库提供产品文档与示例工程，Keil 调试插件以 Windows 二进制安装包形式发布。</sub>
