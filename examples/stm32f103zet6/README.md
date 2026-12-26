# STM32F103ZE · Flash and RAM

**English** · [简体中文](README.zh-CN.md)

Open `ProbeX_F103ZE.uvprojx` in µVision. Select Arm Compiler 6 and install Keil STM32F1xx_DFP 2.4.1. The example uses the reset clock and no board pins.

| Target | Memory layout | Before running |
| --- | --- | --- |
| Flash | Code at `0x08000000`, data at `0x20000000` | Select the matching FLM, download and reset. This replaces the application on the board. |
| RAM | Code at `0x20000000`, data at `0x20008000` | Load the image into RAM. Set SP to `0x20010000` and PC to `Reset_Handler`. Start without a reset. |

The top 4 KiB of the 64 KiB SRAM are reserved for the stack. Both targets use the startup file in this folder.

1. Set a breakpoint at `debug_step`. Add `g_counter`, `g_step`, `g_signature`, `g_checksum` and `g_buffer` to Watch.
2. Run to the breakpoint twice. With the default `g_step`, the counter advances by one per call.
3. Change `g_step` to 4 in Watch and run to the next hit. The counter should advance by four.
4. Remove the execution breakpoint and enter `BS WRITE g_counter` in Command. Run again to stop on the write.
