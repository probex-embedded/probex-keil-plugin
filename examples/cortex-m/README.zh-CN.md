# ProbeX 调试例程

[English](README.md)

在已有的 Cortex-M 测试工程中运行。工程负责启动、时钟和定时任务。例程本身不配置 SysTick。

1. 将 px_demo.c 加入工程，在调用处包含 px_demo.h。板级初始化结束后调用一次 px_init()。只从一个任务每 100 ms 调用一次 px_tick()。
2. 第一次构建不定义额外宏。按手册第 11 页打开 Watch，加入 px_count、px_step 和 px_phase。将 px_step 从 1 改为 4 后，px_count 仍每次加 1，px_phase 每 16 次调用重复一次。
3. 在 Logic Analyzer 中添加 px_phase，显示范围设为 0 至 63。若要练习第 13 页的条件断点，先将 px_step 恢复为 1，重新初始化相位。
4. 按第 17 页添加 Event Recorder 组件和 PX_USE_EVR=1。若应用或 RTX 已经启动记录器，再定义 PX_EVR_EXTERNAL_INIT=1。确保允许记录 EventLevelOp 级别的事件。
5. 每次调用会记录组件 0xA0、事件 1，两个参数分别是计数和相位。若工程占用该组件号，请在 px_demo.c 中改用空闲的编号。

## Semihosting

仅在调试构建中加入 px_hello.c。声明 void px_hello(void); 并在调试器接入后调用一次。独立运行时移除该文件和调用，否则 BKPT 0xAB 可能引发异常。

## 应用写入（第 28 页）

把 `application_trace.c` 和 `probex_trace.h` 放在同一目录，将 C 文件加入工程。声明 `void motor_update(uint32_t rpm)`，在一个任务中调用它。按 map 文件中的 `trace_buffer` 地址和大小配置 Trace。只使用 SWO 硬件跟踪时，无需加入这两个文件。

手册的实测数据来自独立的测试工程。这里的示例未包含特定开发板的启动文件或链接脚本。
