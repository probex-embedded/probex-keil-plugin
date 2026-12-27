# ProbeX for Keil MDK

[简体中文](README.zh-CN.md) · [Download for Windows](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe) · [User guide](docs/ProbeX-Keil-Guide-0.1.18-en.pdf) · [What’s new](docs/releases/0.1.18.md)

**Your ProbeX. Your familiar µVision workflow.**

Program, debug and inspect Cortex-M applications from Keil µVision with a ProbeX connected over USB or TCP/IP. Keep using the IDE, device packs, breakpoints and analysis windows you already know.

![Live signals in Keil Logic Analyzer](docs/guide/shots/la-43-autoscale-clock.png)
*Live target variables in the native µVision Logic Analyzer, sampled through the debug port.*

## What you can do

| | |
|---|---|
| **Connect to your target** | Discover USB and Ethernet probes, select SWD or JTAG, identify available cores and choose the link clock. |
| **Program and debug** | Download and verify Flash using device-pack algorithms. Set hardware breakpoints and data watchpoints, step through code and inspect registers, memory and variables. |
| **Inspect a running system** | Attach without resetting or downloading. Observe RAM variables, collect Semihosting output and use Keil Event Recorder. |
| **Understand what happened** | Follow real application events, display live waveforms and review executed instructions with ETM on a supported target. |

## Built into the Keil experience

| Select your target | Program from µVision |
|:---:|:---:|
| ![Target core selection](docs/guide/shots/route.png) | ![Flash algorithm selection](docs/guide/shots/flash.png) |

Use the target and Flash configuration pages to select the processor and its programming algorithms. A device family pack (DFP) is still your source of device descriptions and Flash algorithms.

### See your application in action

![Keil Event Recorder and RTX application activity](docs/guide/shots/rtx-dwarf4-expanded.png)

Inspect RTOS activity and application events through Keil's own analysis windows. Live memory sampling works without adding a trace cable. On supported targets, dedicated hardware trace provides a separate capture path.

![RP2350 instruction history](docs/guide/shots/etm-history-pico2.png)

On an RP2350 Cortex-M33 Core 0, the on-chip DMA/ETM option records actual executed instructions. Press **Ctrl+T** in µVision to inspect the history in Disassembly. [Trace setup for Pico 2](ETM.md)

## Get started in three steps

1. Install [Keil MDK](https://www.keil.arm.com/) and your MCU's device family pack. Download the ProbeX Keil Debugger installer from [Releases](https://github.com/probex-embedded/probex-keil-plugin/releases).
2. In µVision, open **Options for Target → Debug** and select **ProbeX Debugger**. Open **Settings** to choose your probe, interface and core.
3. Select the Flash algorithm on the **Flash** page, then download and debug normally. For non-intrusive inspection, select **Attach and keep running** and turn off automatic Flash download.

## Compatibility

- Windows with 32-bit µVision 5 and a compatible ProbeX USB or Ethernet probe.
- Arm Cortex-M devices over SWD/JTAG; Flash support depends on the selected device pack and algorithm.
- Live variable sampling and Semihosting work over the debug connection. ETM history is currently specific to RP2350 Core 0; SWO requires a probe and target that support physical SWO capture.

## Learn more

[User guide](docs/ProbeX-Keil-Guide-0.1.18-en.pdf) · [Examples](examples/README.md) · [Installation and updates](docs/INSTALL.md) · [RAM debugging](docs/RAM-DEBUG.md) · [Release notes](docs/releases/0.1.18.md)

This repository provides documentation and target examples; the plugin is distributed as a Windows binary.
