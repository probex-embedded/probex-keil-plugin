# RAM debugging / RAM 调试

The normal Flash workflow is unchanged. To start a fully RAM-linked Cortex-M executable, disable **Update Target before Debugging** in Utilities, enable **Load Application at Startup**, and select **Reset and Halt**. The driver uses the ELF supplied by µVision, its entry point and vector table, and the DFP's RAM map. For custom linker layouts or targets without a writable VTOR, use the project's Keil Debug Initialization File to load and enter the program. On a multicore target, ensure that other applications are not writing the RAM occupied by the new program; a single-core debug selection is not a whole-chip halt.

正常 Flash 调试流程不变。对完整链接到 RAM 的 Cortex-M 应用，请关闭 Utilities 中的 **Update Target before Debugging**，启用 **Load Application at Startup**，选择 **Reset and Halt**。驱动根据 µVision 提供的 ELF、入口、向量表和 DFP 的 RAM 定义完成启动。自定义链接布局或没有可写 VTOR 的芯片，使用工程的 Keil Debug Initialization File。多核芯片须先停止仍在写入新程序所在共享 RAM 的其他应用；仅选择一个调试内核不等于停止整颗芯片。

## Verification / 验证

- Pico 2 (RP2350 Core 0), ProbeX Lite, SWD 20 MHz, native µVision 5.43.1: Flash XIP then RAM ELF; source breakpoint, F10/F11 and Step Out, target return value checked. Original Flash restored and read back independently.
- GCC 13.2.1 DWARF4 fixture: Keil showed incorrect local-variable values when resolving CFA-relative locations, although the DLL's register and RAM reads were correct. Arm Compiler 6.24 fixture showed the expected locals and call stack. This is an observed toolchain/µVision combination, not a generic statement about GCC.
