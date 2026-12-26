# STM32F103ZE · Flash 与 RAM

[English](README.md) · **简体中文**

在 µVision 中打开 `ProbeX_F103ZE.uvprojx`。选择 Arm Compiler 6，安装 Keil STM32F1xx_DFP 2.4.1。例程使用复位后的默认时钟，不占用板上引脚。

| 目标 | 内存布局 | 运行前的操作 |
| --- | --- | --- |
| Flash | 代码从 `0x08000000` 开始，数据从 `0x20000000` 开始 | 选择匹配的 FLM，下载后复位。下载会覆盖板上程序。 |
| RAM | 代码从 `0x20000000` 开始，数据从 `0x20008000` 开始 | 加载镜像到 RAM，将 SP 设为 `0x20010000`，PC 设为 `Reset_Handler`，直接运行，不要复位。 |

64 KiB SRAM 的顶部 4 KiB 留给栈。两个目标共用本目录下的启动文件。

1. 在 `debug_step` 设置断点。把 `g_counter`、`g_step`、`g_signature`、`g_checksum` 和 `g_buffer` 加入 Watch。
2. 连续两次运行到断点。默认步长下，每次调用计数器加一。
3. 在 Watch 中将 `g_step` 改为 4，再运行到下一个断点。计数器应增加四。
4. 删除执行断点，在 Command 中输入 `BS WRITE g_counter`，再运行，观察写入触发的暂停。
