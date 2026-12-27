<!-- Screenshots use immutable jsDelivr URLs with GitHub-hosted original PNG links as fallback: when replacing an image, give it a content-hash filename and update both READMEs to the commit containing that asset. Do not overwrite a published image URL. -->
<h1 align="center">ProbeX for Keil MDK</h1>
<p align="center"><strong>Native Arm Cortex-M programming and debugging in Keil µVision</strong></p>
<p align="center">USB / Ethernet · SWD / JTAG · Flash / RAM</p>
<p align="center">
  <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe"><strong>⬇ Download for Windows · v0.1.18</strong></a>
  · <a href="docs/ProbeX-Keil-Guide-0.1.18-en.pdf">User guide</a>
  · <a href="README.zh-CN.md">简体中文</a>
</p>

Use ProbeX to program, debug and inspect Arm Cortex-M applications directly in Keil µVision. Keep your existing Keil projects, device packs and Flash algorithms. No external GDB server is required.

## Core features

### Connect and program

- Automatic USB probe discovery, multi-interface Ethernet probe discovery and manual IP connection.
- SWD and JTAG, selectable debug clock and automatic target and core discovery.
- Flash erase, program, verify and reset-and-run with CMSIS Device Family Pack algorithms.
- Flash XIP and RAM application loading and debugging; multiple Flash bank selection.

<table>
  <tr>
    <td width="50%"><strong>Probe and target core selection</strong><br/><a href="docs/guide/shots/route.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/route.20f8840a0f41.webp" alt="ProbeX target settings" width="100%"/></a></td>
    <td width="50%"><strong>Flash programming configuration</strong><br/><a href="docs/guide/shots/flash.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/flash.315b160dd54a.webp" alt="ProbeX Flash settings" width="100%"/></a></td>
  </tr>
</table>

### Debug your application

| Feature | Description |
| --- | --- |
| Debug modes | Download and debug, or attach to an already running application |
| Run control | Run, halt, reset, Step Into / Over / Out and run to a location |
| Breakpoints | Hardware breakpoints, conditions, hit counts and experimental Flash software breakpoints |
| Watchpoints | DWT read/write access watchpoints, subject to target resources |
| Source and assembly | Keil source/disassembly windows, call stack and local variables |
| Registers and memory | Inspect and modify registers, Memory and Watch values |
| Multicore debugging | Discover and select the target core on supported Cortex-M devices |

## Why ProbeX instead of a standard DAPLink probe?

DAPLink is an established CMSIS-DAP interface firmware, particularly useful for USB board debugging, drag-and-drop programming and virtual serial ports. ProbeX for Keil MDK preserves the familiar µVision debugging workflow while bringing a dedicated debug protocol and a broader tool ecosystem.

| Area | Standard DAPLink USB setup | ProbeX for Keil MDK |
| --- | --- | --- |
| Core debugging | SWD/JTAG, Flash download, breakpoints, stepping, registers and memory | The same familiar Keil workflow, with Flash/RAM debugging and Attach |
| **Probe connection** | Typically local USB | **USB + Ethernet TCP/IP** with multi-interface/subnet discovery and direct network probe selection inside Keil |
| **Debug performance** | CMSIS-DAP register/block transfers and [command batching](https://arm-software.github.io/CMSIS-DAP/latest/group__DAP__ExecuteCommands__gr.html) (probe-dependent) | **Purpose-built ProbeX operations**, including APv2 and extended MEM-AP, execute on the probe to reduce round trips in supported workflows |
| **Trace extensions** | Depends on the probe and target's SWO and other capabilities | Capability-aware capture configuration and actual instruction history using on-chip DMA/ETM on RP2350 Core 0 |
| **Beyond Keil** | Broad compatibility with CMSIS-DAP-enabled IDEs | Reuse compatible ProbeX hardware with [ProbeX Insight](https://github.com/probex-embedded/probex-insight) and [Desktop / CLI / GDB Server / MCP](https://github.com/probex-embedded/probex-host-tools) for RISC-V, WCH, FPGA and hardware debugging automation |

**Performance is more than clock speed.** On 360 MHz reference hardware, the ProbeX firmware achieved **2.32 / 2.31 MB/s** SRAM read/write over 30 MHz SWD, including USB transport. Keil plugin v0.1.18 has separately passed real Flash/RAM debugging on Pico 2 at SWD 20 MHz. See the [firmware benchmark results](https://github.com/probex-embedded/probex-firmware#measured-performance-highlights).

> The comparison uses the [official DAPLink USB reference firmware](https://github.com/ARMmbed/DAPLink) and [CMSIS-DAP specification](https://arm-software.github.io/CMSIS-DAP/latest/index.html) as its baseline. Probe implementations and extensions vary. The throughput figure is a ProbeX firmware measurement, not a controlled head-to-head DAPLink benchmark. The Keil plugin targets Arm Cortex-M; separate ProbeX tools provide other architectures and MCP workflows.

## Runtime analysis

Beyond everyday debugging, ProbeX integrates with Keil's native analysis windows:

- **Live Watch / Logic Analyzer:** Read variables through MEM-AP while the application runs, and plot multiple signals.
- **Event Recorder / RTX Viewer:** Inspect application events and RTOS thread activity.
- **Semihosting:** View the application's console output in Keil.
- **Trace Data and ETM:** Review events and supported hardware trace. On RP2350 Core 0, on-chip DMA/ETM records the instructions that actually executed.

<table>
  <tr>
    <td width="50%"><strong>Logic Analyzer · Live variable waveforms</strong><br/><a href="docs/guide/shots/la-43-autoscale-clock.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/la-43-autoscale-clock.f459c8ae3bfa.webp" alt="Keil Logic Analyzer live waveforms" width="100%"/></a></td>
    <td width="50%"><strong>Event Recorder / RTX · System activity</strong><br/><a href="docs/guide/shots/rtx-dwarf4-expanded.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/rtx-dwarf4-expanded.2bc872b69e76.webp" alt="Keil Event Recorder and RTX" width="100%"/></a></td>
  </tr>
</table>

<p align="center"><a href="docs/guide/shots/etm-history-pico2.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/etm-history-pico2.d10565270a19.webp" alt="ETM · Actual RP2350 instruction history" width="760"/></a><br/><sub>ETM · Actual RP2350 instruction history</sub></p>

## Get started

1. Install Keil MDK and the target device pack, close µVision and run the [ProbeX installer](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe).
2. Under **Options for Target → Debug**, select **ProbeX Debugger**. In Settings, select your probe, interface and target.
3. Configure the Flash algorithm on the Flash page, then use Keil's familiar LOAD and Start Debug commands. To debug an existing application, use Attach and disable automatic Flash download.

## Compatibility

Works with 32-bit µVision 5 on Windows and compatible ProbeX probes. Flash support depends on the selected device pack and algorithm; physical SWO capture requires a supporting probe and target. Hardware checks include STM32F103ZE and Raspberry Pi Pico 2; the latest release verifies Flash/RAM source debugging and ETM on Pico 2 over SWD at 20 MHz. [Release notes](docs/releases/0.1.18.md)

## Guides & examples

- [English user guide (PDF)](docs/ProbeX-Keil-Guide-0.1.18-en.pdf)
- [STM32F103ZE Keil project and Cortex-M examples](examples/README.md)
- [Installation, upgrade and uninstall](docs/INSTALL.md)
- [RAM debugging](docs/RAM-DEBUG.md) · [Pico 2 ETM setup](ETM.md)
- [Releases and downloads](https://github.com/probex-embedded/probex-keil-plugin/releases) · [Feedback](https://github.com/probex-embedded/probex-keil-plugin/issues)

This repository provides product documentation and examples. The Keil plugin is distributed as a Windows binary.
