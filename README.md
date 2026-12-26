# ProbeX for Keil MDK

**English** · [简体中文](README.zh-CN.md)

[Windows installer · 0.1.16](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.16/ProbeX-Keil-Debugger-Setup-0.1.16.exe) · [User guide](docs/ProbeX-Keil-Guide-0.1.16-en.pdf) · [Examples](examples/) · [Release notes](docs/releases/0.1.16.md)

Debug Arm Cortex-M targets in **Keil µVision** over USB or TCP/IP. Select a ProbeX probe, choose SWD or JTAG, and scan for the core you want to debug. The native Win32 AGDI driver connects the probe to µVision’s Watch, Memory, Logic Analyzer, Event Recorder and Trace Data windows.

**New in 0.1.16** — On targets that share Flash, programming with **Reset & halt first** cleared could restart a second core in code that had just been replaced. The driver now holds that core until reset after an erase or write. A verify-only operation restores its prior state.

## Keil interfaces

The driver exports 15 AGDI entry points. µVision also provides host callbacks for recording, sampling, Trace Data and Flash download.

| µVision feature | Interface | What it does |
| --- | --- | --- |
| Driver and session | `DllUv3Cap`, `EnumUvARM7`, `AG_Init` | Select the probe, negotiate capabilities, load project settings and manage the session. |
| Run control and registers | `AG_GoStep`, `AG_RegAcc`, `AG_AllReg` | Run, pause, step, run to an address and inspect registers while halted. |
| Memory and target map | `AG_MemAcc`, `AG_MemAccX`, `AG_MemAtt`, `AG_TARGETMAP` | Live memory reads, memory attributes, pack-defined regions, explicit access ports and security views. |
| Debug Access Port | `AG_DapAcc` | DP/AP access, SWJ/JTAG sequences, clock selection and atomic transfers when the probe supports them. Supports APv1 and APv2 routes. |
| Breakpoints and watchpoints | `AG_BpInfo`, `AG_BreakFunc`, `AG_BreakResAlloc` | Allocate FPB execution breakpoints and DWT data watchpoints. Use conditions, hit counts and supported tracepoints. |
| Flash download | `AG_Init` Flash commands, image and progress callbacks | Select a CMSIS device pack’s FLM or Flash sequence. Erase, program, verify and cancel downloads. |
| Logic Analyzer | `AG_QUERY_LASIG`, `AG_KILLED_LASIG` | Add and remove signals. MEM-AP sampling reads variables periodically and can miss short pulses. |
| Event Recorder | `SMF_EVTRECORDER_CONF`, `EventRecorderInfo`, `AG_MemAcc` | Register the application recorder and read its RAM buffer. Works with instrumented bare-metal and RTOS applications. |
| Trace Data | `UV_TRACE_IF_INIT`, `UV_TRACE_WIN_CONFIG` | Expose captured data accesses, ITM output, exceptions and counters to the native list, filters and CSV export. Availability depends on the capture source. |
| Instruction history | `AG_HistFunc` | Requires a source of executed instructions. A PC associated with a data write does not provide full instruction history. |
| Semihosting | `BKPT 0xAB`, `AG_Serial` | Handle semihost calls, console input and output, and supported host file operations. Open **Serial Windows → UART #1** for the example. |

## Connect a target

1. Close µVision. Run the [Windows installer](https://github.com/probex-embedded/probex-keil-plugin/releases/tag/v0.1.16) and select the MDK folder containing **UV4** and **ARM**. Install the target’s Device Family Pack in Pack Installer.
2. Open **Options for Target → Debug → Use → ProbeX Debugger → Settings**. Select a USB probe or choose TCP/IP and use **Scan LAN**. Probes without Arm support are greyed out.
3. Set the port and clock, then click **Scan**. Select the core that matches your AXF. **Show scan details** reveals the underlying access ports and TAPs.

![ProbeX settings in a sample dual-core project](docs/images/first.png)

### Attach without interrupting a running application

Select **Attach and keep running**. Clear **Run to main** and **Utilities → Update Target before Debugging**. Check startup scripts for resets and writes. Load matching symbols, open Watch, and click **Stop** when you need to inspect registers. An already halted core stays halted on connection. **Resume on debug exit** is enabled by default.

### Program Flash

Select the bank covering the load address. **Select FLM…** lists algorithms declared by the device pack. In **Utilities**, select **Use Debug Driver**. Press **F8** and check Build Output. Choose **Reset & run** to start the new image after a successful download, or reset manually.

**Flash software breakpoints are experimental.** They rewrite Flash and increase wear. Use a compatible FLM. They are unavailable with live Attach or coordinated dual-core halt.

### Follow a write in Trace Data

On supported targets, set a write tracepoint with `TAP variable_name`. Run, stop and open **Trace Data**. In the example below, rows 8171–8173 show two writes followed by ITM port 0, all carrying `0xFFA`. Read the Index column for order. Equal delayed timestamps cannot measure the interval between instructions.

![Two memory writes followed by an ITM message](docs/images/trace-data.png)

- **On-chip DMA** requires a compatible target and a reserved RAM buffer. Check the linker map before assigning it.
- **SWO (UART / NRZ)** requires target support, a wired SWO pin and a probe that reports the capability. The setting is disabled when unavailable. SWO was not wired for the 0.1.16 hardware tests.
- **Application writes** uses an application-managed RAM buffer. See the [single-producer example](examples/cortex-m/README.md#application-writes-page-28).

## Try the examples

| Example | First check |
| --- | --- |
| [STM32F103ZE µVision project](examples/stm32f103zet6/) | Build Flash or RAM, break at `debug_step` and change `g_step` in Watch. |
| [Portable Cortex-M examples](examples/cortex-m/) | Plot `px_phase`, record a CMSIS event, print a message or log writes to RAM. |
| [Sample captures](examples/data/) | Inspect Logic Analyzer samples and RTX events from the guide. |

The release includes an unsigned installer and a [SHA-256 checksum](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.16/ProbeX-Keil-Debugger-Setup-0.1.16.exe.sha256). This repository contains documentation and target examples. The driver is distributed as a Windows binary.
