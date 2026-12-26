# 调试例程

[English](README.md) · **简体中文**

| 目录 | 适用场景 |
| --- | --- |
| [stm32f103zet6](stm32f103zet6/README.zh-CN.md) | STM32F103ZE 的 µVision 工程，含 Flash、RAM 两个目标。可练习单步、Watch 和数据断点。 |
| [cortex-m](cortex-m/README.zh-CN.md) | 加入现有 Cortex-M 工程的小例程，配合手册练习 Logic Analyzer、Event Recorder、半主机和应用写入。 |
| [data](data/) | 两份来自独立测试的 CSV。无需连接探针即可查看记录格式。 |

STM32 工程和通用例程已用 Arm Compiler 6 编译。本版实板回归使用 Pico 2 测试固件。移植到其他板卡时，请按板卡实际情况配置存储器布局、启动文件和 Flash 算法。
