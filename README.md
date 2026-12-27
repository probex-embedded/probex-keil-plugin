<!-- Screenshots and diagrams use immutable jsDelivr URLs with GitHub-hosted original files as fallback: when replacing an image, give it a content-hash filename and update both READMEs to the commit containing that asset. Do not overwrite a published image URL. -->

<p align="center">
  <a href="https://github.com/probex-embedded">
    <img src="https://cdn.jsdelivr.net/gh/probex-embedded/.github@d56aaadaafcb9483eadf73a993ae3f2a01a73beb/profile/assets/probex-org-hero.svg" alt="ProbeX Embedded — One Open Debug Probe over USB, Ethernet and Wi-Fi" width="100%" />
  </a>
</p>

<h2 align="center">Full-Featured Native Arm Cortex-M Debugging &amp; Runtime Analysis in Keil µVision 5</h2>

<p align="center">
  Zero external GDB Server · Reuse existing Keil projects, CMSIS DFPs &amp; <code>.flm</code> algorithms · USB, Ethernet &amp; Wi-Fi probes
</p>

<p align="center">
  <code>IDE: Keil µVision 5 (32-bit)</code> &nbsp;·&nbsp;
  <code>Access: USB · Ethernet · Wi-Fi</code> &nbsp;·&nbsp;
  <code>Link: SWD · JTAG · APv2</code> &nbsp;·&nbsp;
  <code>Release: v0.1.18</code>
</p>

<p align="center">
  <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe"><strong>Download Windows Installer (v0.1.18)</strong></a>
  &nbsp;·&nbsp; <a href="docs/ProbeX-Keil-Guide-0.1.18-en.pdf"><strong>User Guide (PDF)</strong></a>
  &nbsp;·&nbsp; <a href="examples/README.md"><strong>Examples</strong></a>
  &nbsp;·&nbsp; <a href="README.zh-CN.md">简体中文</a>
</p>

---

<p align="center">
  <a href="docs/images/keil-capabilities-en.43f8e1b62852.svg">
    <img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@083cb7419b73603e0f02cda37588f876a439cd1b/docs/images/keil-capabilities-en.43f8e1b62852.svg" alt="ProbeX for Keil MDK — Full-Stack Native AGDI Capabilities" width="100%" />
  </a>
</p>

## 01 · Multi-Transport Connect, Target Scan & Flash / RAM Programming

- **Identical workflow over USB or LAN** — Auto-discover local USB probes, or switch to TCP/IP to scan all local network interfaces for **ProbeX Ethernet / Wi-Fi probes** or connect directly by IP—freeing high-voltage benches, thermal chambers, and remote rigs from USB cables.
- **SWD / JTAG & Arm APv2 multicore scan** — Pick debug clock per probe capability, enumerate DP, **APv2 / extended MEM-AP**, and Cortex-M cores (`Core0` / `Core1`), inspect live `Vref`, and validate connections with `Test link` and diagnostic logs.
- **CMSIS Flash & multi-bank precision** — Run project DFP or custom `.flm` algorithms with sector erase (optionally preserving untouched bytes in affected sectors), full selected-bank erase, program, verify, and Reset & Run—honoring individual DFP bank boundaries when banks share an algorithm.
- **Flash XIP & full RAM-linked ELF debugging** — Cleanly loads RAM-linked Cortex-M ELFs via their actual entry point and vector table on initial Reset & Halt without bouncing back to Flash.

<table>
  <tr>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/route.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/route.20f8840a0f41.webp" alt="ProbeX target settings" width="100%" /></a>
      <br /><sub><b>Probe &amp; target core setup</b> · USB/TCP transport, live <code>Vref</code>, APv2 multicore scan &amp; <code>Test link</code></sub>
    </td>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/flash.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/flash.315b160dd54a.webp" alt="ProbeX Flash settings" width="100%" /></a>
      <br /><sub><b>Flash algorithms &amp; multi-bank</b> · Byte-preserving sector erase, verify, Reset &amp; Run &amp; Flash SW breakpoints</sub>
    </td>
  </tr>
</table>

## 02 · Source Debugging, Breakpoints & Non-Intrusive Attach

| Module | Capabilities & Practical Impact |
| --- | --- |
| **Debug & Attach Modes** | Standard **download & reset-halt** plus **non-intrusive Attach** (halt / keep running) and **resume on exit**—inspect live faults or deadlocks without erasing Flash or resetting. |
| **Execution Control** | Run, halt, reset, **Step Into (F11) / Step Over (F10) / Step Out (Ctrl+F11)**, and run to cursor. |
| **Breakpoints** | **Hardware, conditional, and hit-count breakpoints**, plus **experimental Flash software breakpoints** on the primary bank to go beyond hardware comparator limits. |
| **DWT Watchpoints** | **Memory read/write access watchpoints** (subject to target DWT resources) to trap stray writes and corruption on the exact instruction. |
| **Source, Asm & Core Views** | Synchronized source/disassembly, **Call Stack**, **Locals**, core & FPU registers, **Memory**, and **Watch** inspection and editing. |
| **Multicore Cortex-M** | Enumerate and select target Cortex-M cores and APs on supported multicore devices. |

## 03 · Live Runtime Analysis & On-Chip ETM Instruction History

- **Live Watch & Logic Analyzer (no SWO pin needed)** — Sample running variables via **MEM-AP** to plot multi-channel waveforms inside Keil's native Logic Analyzer, even when SWO is not wired out.
- **Event Recorder / RTX Viewer & Semihosting** — Drop-in integration with Keil's RTOS thread/event timelines and console output.
- **Trace Data & On-Chip ETM History** — Capability-aware Trace/SWO setup; on supported on-chip DMA/ETM targets (currently RP2350 Core 0), captures up to **8,192 actual executed instruction PCs**—press `Ctrl+T` after halting to trace back in Disassembly with zero external trace hardware.

<table>
  <tr>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/la-43-autoscale-clock.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/la-43-autoscale-clock.f459c8ae3bfa.webp" alt="Keil Logic Analyzer live waveforms" width="100%" /></a>
      <br /><sub><b>Logic Analyzer</b> · Live multi-channel variable waveforms via MEM-AP, no SWO pin required</sub>
    </td>
    <td width="50%" align="center" valign="top">
      <a href="docs/guide/shots/rtx-dwarf4-expanded.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/rtx-dwarf4-expanded.2bc872b69e76.webp" alt="Keil Event Recorder and RTX" width="100%" /></a>
      <br /><sub><b>Event Recorder / RTX</b> · Inspect thread switches, waits, and RTOS event timelines natively</sub>
    </td>
  </tr>
</table>

<p align="center">
  <a href="docs/guide/shots/etm-history-pico2.png"><img src="https://cdn.jsdelivr.net/gh/probex-embedded/probex-keil-plugin@75527a9468f6ccd6df9de3ae302e23fcd9504c0a/docs/guide/shots/etm-history-pico2.d10565270a19.webp" alt="On-chip ETM instruction history in Keil Disassembly" width="760" /></a>
  <br /><sub><b>On-Chip ETM Instruction History</b> · Rolling buffer of up to 8,192 executed instructions via <code>Ctrl+T</code> (shown on RP2350)</sub>
</p>

## 04 · Comparison vs. Standard DAPLink & Ecosystem Reuse

| Dimension | Standard DAPLink (USB) | ProbeX for Keil MDK |
| --- | --- | --- |
| **Flash & Core Debug** | SWD/JTAG, Flash download, basic breakpoints, stepping & memory | Full Keil workflow plus **byte-preserving multi-bank erase, RAM ELF, non-intrusive Attach, Flash SW breakpoints & APv2 multicore** |
| **Transport** | Local USB cable only | **USB + Ethernet / Wi-Fi (TCP/IP)** with multi-NIC discovery or direct IP in Keil |
| **Protocol Efficiency** | Standard CMSIS-DAP register/block transfers and [command batching](https://arm-software.github.io/CMSIS-DAP/latest/group__DAP__ExecuteCommands__gr.html) | **ProbeX V2.0 protocol** offloads APv2 & extended MEM-AP sequences to the probe to slash round trips |
| **Waveforms & Trace** | Depends on probe & target SWO wiring | **MEM-AP live waveforms** (no SWO pin) + **Event Recorder / RTX** + **on-chip DMA/ETM instruction history** |
| **Beyond Keil** | CMSIS-DAP IDEs only | Same probe works with [ProbeX Insight](https://github.com/probex-embedded/probex-insight) & [Host Tools](https://github.com/probex-embedded/probex-host-tools) for **RISC-V, WCH, FPGAs, SPI NOR & AI MCP** |

> **Fast protocol & $5 entry:** ProbeX V2.0 reference firmware reaches **2.32 / 2.31 MB/s** SRAM R/W at 30 MHz SWD on 360 MHz hardware ([performance details](https://github.com/probex-embedded/probex-firmware#measured-performance-highlights)). Flash open-source [ProbeX firmware](https://github.com/probex-embedded/probex-firmware/releases) onto a $5 **Raspberry Pi Pico 2** to start debugging in Keil right away.

<sub>Baseline: [official DAPLink USB reference firmware](https://github.com/ARMmbed/DAPLink) and [CMSIS-DAP specification](https://arm-software.github.io/CMSIS-DAP/latest/index.html); 2.32 / 2.31 MB/s is a ProbeX firmware measurement, not a controlled head-to-head DAPLink benchmark. The Keil plugin targets Arm Cortex-M; other architectures and MCP workflows live in companion ProbeX tools.</sub>

## 05 · Quick Start

<table>
  <tr>
    <td width="33%" valign="top">
      <sub><b>STEP 01 · INSTALL</b></sub><br /><br />
      Close µVision, run the <a href="https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe">Windows installer (v0.1.18)</a>, confirm your MDK path and install (existing drivers stay intact).
    </td>
    <td width="33%" valign="top">
      <sub><b>STEP 02 · CONNECT</b></sub><br /><br />
      Open <b>Options for Target → Debug</b>, pick <b>ProbeX Debugger</b>, select your USB or TCP/IP probe &amp; core in Settings, and verify with <code>Test link</code>.
    </td>
    <td width="33%" valign="top">
      <sub><b>STEP 03 · DEBUG</b></sub><br /><br />
      Confirm your DFP / <code>.flm</code> algorithm on the <b>Flash</b> tab and hit <b>LOAD</b> or <b>Start Debug</b>—or select Attach without auto-download.
    </td>
  </tr>
</table>

## 06 · Compatibility & Docs

- **Requirements** — 32-bit **Keil µVision 5** on Windows + compatible ProbeX V2.0 probes (HSLink Pro, akaLink Lite, Raspberry Pi Pico 2, HPM5E00EVK Ethernet, ESP32-C6 Wi-Fi, etc.).
- **Target support** — Built for Arm Cortex-M devices (including STM32, RP2350, and multicore targets); Flash programming scales with your selected CMSIS DFP and `.flm` algorithms.
- **Notes** — ETM instruction history currently targets RP2350 Core 0 (up to 8,192 rolling instructions); physical SWO depends on probe and target wiring; Flash SW breakpoints are experimental; SHA-256 checksums are published in the [v0.1.18 release notes](docs/releases/0.1.18.md).

[User Guide (PDF)](docs/ProbeX-Keil-Guide-0.1.18-en.pdf) ·
[中文手册 (PDF)](docs/ProbeX-Keil-Guide-0.1.18.pdf) ·
[STM32F103ZE Examples](examples/README.md) ·
[Install & Upgrade](docs/INSTALL.md) ·
[RAM Debugging](docs/RAM-DEBUG.md) ·
[ETM Setup](ETM.md) ·
[Releases](https://github.com/probex-embedded/probex-keil-plugin/releases) ·
[Issues](https://github.com/probex-embedded/probex-keil-plugin/issues)

<sub>This repository hosts product documentation and examples; the Keil plugin is distributed as a Windows binary installer.</sub>
