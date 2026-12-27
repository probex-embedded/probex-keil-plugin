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

<p align="center"><a href="docs/guide/shots/flash.png"><img src="docs/guide/shots/flash.webp" width="650" alt="ProbeX Flash settings"/></a></p>
<p align="center"><sub>Native Flash configuration · <a href="docs/guide/shots/route.png">Probe and target settings</a></sub></p>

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

## Runtime analysis

Beyond everyday debugging, ProbeX integrates with Keil's native analysis windows:

- **Live Watch / Logic Analyzer:** Read variables through MEM-AP while the application runs, and plot multiple signals.
- **Event Recorder / RTX Viewer:** Inspect application events and RTOS thread activity.
- **Semihosting:** View the application's console output in Keil.
- **Trace Data and ETM:** Review events and supported hardware trace. On RP2350 Core 0, on-chip DMA/ETM records the instructions that actually executed.

<p align="center"><a href="docs/guide/shots/la-43-autoscale-clock.png"><img src="docs/guide/shots/la-43-autoscale-clock.webp" width="760" alt="Live variables in Keil Logic Analyzer"/></a></p>
<p align="center"><sub>Live variable waveforms · <a href="docs/guide/shots/rtx-dwarf4-expanded.png">Event Recorder / RTX</a> · <a href="docs/guide/shots/etm-history-pico2.png">ETM instruction history</a></sub></p>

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
