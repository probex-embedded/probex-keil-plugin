# Debugging examples

**English** · [简体中文](README.zh-CN.md)

| Directory | Use it for |
| --- | --- |
| [stm32f103zet6](stm32f103zet6/) | A µVision project with Flash and RAM targets for STM32F103ZE. Start here for stepping, Watch and data breakpoints. |
| [cortex-m](cortex-m/) | Small modules for an existing Cortex-M project. Try the Logic Analyzer, Event Recorder, semihosting and application trace exercises in the guide. |
| [data](data/) | Two CSV captures from separate test runs. Open them without a probe to see the expected columns. |

The STM32 project and portable modules were compiled with Arm Compiler 6. The release hardware tests used Pico 2 firmware. Use your own board’s memory map, startup files and Flash algorithm when porting an example.
