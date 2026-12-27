# RP2350 指令执行历史

在探针设置的 Trace 页面选择 **On-chip DMA / ETM instruction history**。为 Core 0 在链接文件中预留对齐的 4、8、16 或 32 KiB SRAM 环形区；通过 USB/SWD 连接，使用硬件断点。

暂停目标后，点击 Go 才开始采集；程序停止时，在 µVision 反汇编窗口按 Ctrl+T 查看历史记录。该模式记录真实执行的指令地址，不是回放寄存器或反向执行。

目前支持 RP2350 Core 0 单核采集。运行时请保持代码不变；完整性受环形缓冲区与实际传输能力约束。详见 [中文使用指南](docs/ProbeX-Keil-Guide-0.1.18.pdf) 和 [0.1.18 版本说明](docs/releases/0.1.18.zh-CN.md)。
