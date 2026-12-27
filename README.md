<h1 align="center">ProbeX for Keil MDK</h1>
<p align="center"><strong>Native Arm Cortex-M debugging in Keil µVision</strong></p>
<p align="center">USB / Ethernet · SWD / JTAG · Flash / RAM · Live analysis &amp; Trace</p>
<p align="center">
  <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe"><strong>⬇ Download for Windows · v0.1.18</strong></a>
  · <a href="docs/ProbeX-Keil-Guide-0.1.18-en.pdf">User guide</a>
  · <a href="README.zh-CN.md">简体中文</a>
</p>

ProbeX connects directly to Keil µVision for firmware programming, source-level debugging and runtime analysis. Use your existing projects and device packs, whether your probe is connected by USB or across the lab network. There is no external GDB server to start and no need to switch IDEs.

## Why ProbeX?

|  |  |
| --- | --- |
| **Keep your workflow** | Use Keil projects, device packs and Flash algorithms for Flash and RAM debugging, stepping, breakpoints and watchpoints. |
| **Observe a running system** | Attach to an existing application without downloading or resetting it. Follow changing variables in Live Watch and Logic Analyzer without additional trace wiring. |
| **From desk to lab** | Discover USB and network probes, scan multiple network interfaces or enter an IP address. Use the same project with a local or network-connected probe. |
| **Go beyond breakpoints** | Inspect application behavior using Keil's native Event Recorder, RTX Viewer, semihosting and Trace Data windows. Review actual instruction history on supported targets. |

## A native µVision experience

<table>
  <tr>
    <td width="50%"><strong>Select your probe, interface and target core</strong><br/><img src="docs/guide/shots/route.png" alt="ProbeX target settings" width="100%"/></td>
    <td width="50%"><strong>Select Flash algorithms and programming regions</strong><br/><img src="docs/guide/shots/flash.png" alt="ProbeX Flash settings" width="100%"/></td>
  </tr>
</table>

### Watch your application run

Use Logic Analyzer to see how variables change over time in motor-control, sensor and communication applications. Event Recorder and RTX Viewer provide a different view: thread activity and the sequence of application events.

<table>
  <tr>
    <td width="50%"><strong>Logic Analyzer · Live variable waveforms</strong><br/><img src="docs/guide/shots/la-43-autoscale-clock.png" alt="Live waveforms in Keil Logic Analyzer" width="100%"/></td>
    <td width="50%"><strong>Event Recorder · RTOS events</strong><br/><img src="docs/guide/shots/rtx-dwarf4-expanded.png" alt="Keil Event Recorder and RTX Viewer" width="100%"/></td>
  </tr>
</table>

### Follow the execution path

On a Raspberry Pi Pico 2 (RP2350 Cortex-M33 Core 0), ProbeX supports on-chip DMA/ETM instruction trace. Stop the target and press **Ctrl+T** in µVision to review the instructions that actually executed, rather than just the last breakpoint.

<p align="center"><img src="docs/guide/shots/etm-history-pico2.png" alt="Actual Pico 2 ETM instruction history" width="760"/></p>

[Set up instruction trace on Pico 2](ETM.md)

## Features & compatibility

| Feature | Support |
| --- | --- |
| Host | Windows, 32-bit µVision 5 |
| Probe connection | USB, TCP/IP; multi-interface network discovery and manual IP |
| Debug interfaces | Cortex-M SWD / JTAG; target core selection and multicore device discovery |
| Programming and startup | CMSIS Device Family Pack / FLM; Flash erase, program and verify, Flash XIP and full RAM ELF startup |
| Source debugging | Run, halt, reset, step, call stack, locals, registers and memory |
| Breakpoints and watchpoints | Hardware breakpoints, conditions and hit counts, DWT data watchpoints; experimental Flash software breakpoints |
| Runtime analysis | Live Watch, multi-signal Logic Analyzer sampling, Event Recorder, RTX Viewer and semihosting |
| Trace | Application events, Trace Data, supported SWO capture paths and on-chip ETM instruction history |

Hardware testing includes STM32F103ZE and Pico 2. Version 0.1.18 has been verified on a Pico 2 over SWD at 20 MHz for Flash/RAM source debugging and ETM instruction records. Live waveforms use MEM-AP sampling; hardware trace availability depends on the probe and MCU, with ETM currently supported on RP2350 Core 0. See the [release notes](docs/releases/0.1.18.md) for details.

## Get started in three steps

1. Install Keil MDK and the target device family pack. Close µVision and run the [ProbeX installer](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe).
2. In **Options for Target → Debug**, select **ProbeX Debugger**. Open Settings and select your probe and core.
3. Select a programming algorithm on the Flash page and use the familiar LOAD and Start Debug commands. For an existing application, choose Attach mode and disable automatic download.

| Resource | Contents |
| --- | --- |
| [User guide (PDF)](docs/ProbeX-Keil-Guide-0.1.18-en.pdf) | Illustrated 29-page guide to installation, debugging, waveforms, event recording and trace |
| [Examples](examples/README.md) | STM32F103ZE µVision project, Cortex-M examples and sample captures |
| [Installation and updates](docs/INSTALL.md) | MDK detection, upgrades and uninstall |
| [RAM debugging](docs/RAM-DEBUG.md) | RAM ELF loading, startup and debug configuration |
| [Release history](https://github.com/probex-embedded/probex-keil-plugin/releases) | Latest releases and installers |

Share feedback via [Issues](https://github.com/probex-embedded/probex-keil-plugin/issues), including the MCU, ProbeX model and firmware, µVision version and the behavior you observed.

This repository provides product documentation and examples. The Keil plugin is distributed as a Windows binary.
