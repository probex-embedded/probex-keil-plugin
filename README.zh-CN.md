# ProbeX for Keil MDK

[English](README.md) · **简体中文**

[Windows 安装包 · 0.1.16](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.16/ProbeX-Keil-Debugger-Setup-0.1.16.exe) · [中文使用指南](docs/ProbeX-Keil-Guide-0.1.16.pdf) · [测试例程](examples/README.zh-CN.md) · [发布说明](docs/releases/0.1.16.zh-CN.md)

通过 USB 或 TCP/IP 连接 ProbeX，在 **Keil µVision** 中调试 Arm Cortex-M。选好 SWD 或 JTAG 接口，扫描并选择内核，即可在 µVision 原生的 Watch、Memory、Logic Analyzer、Event Recorder 和 Trace Data 窗口中查看目标状态。

**0.1.16 更新**　双核共享 Flash 时，关闭 **Reset & halt first** 后下载，另一核可能从已经被覆盖的地址继续执行。现在擦除或编程后，另一核会保持暂停，等待复位。仅校验时，恢复另一核原有的运行或暂停状态。

## Keil 底层接口

Win32 驱动导出 15 个 AGDI 入口，并对接 µVision 提供的采样、事件记录、跟踪和 Flash 下载回调。

| µVision 功能 | 接口 | 用途 |
| --- | --- | --- |
| 驱动识别与会话 | `DllUv3Cap`、`EnumUvARM7`、`AG_Init` | 选择探针、查询能力、加载工程配置、管理调试会话。 |
| 运行控制与寄存器 | `AG_GoStep`、`AG_RegAcc`、`AG_AllReg` | 运行、暂停、单步、运行到指定地址，停核后读写寄存器。 |
| 内存与地址映射 | `AG_MemAcc`、`AG_MemAccX`、`AG_MemAtt`、`AG_TARGETMAP` | 运行中读取内存、查询内存属性、使用设备包地址映射、指定 AP 和安全访问视图。 |
| 调试访问端口 | `AG_DapAcc` | 访问 DP/AP，发送 SWJ/JTAG 序列，选择时钟。支持 APv1、APv2 路由，探针支持时可执行原子传输。 |
| 断点与观察点 | `AG_BpInfo`、`AG_BreakFunc`、`AG_BreakResAlloc` | 分配 FPB 执行断点和 DWT 数据观察点，设置条件、命中次数和跟踪点。 |
| Flash 下载 | `AG_Init` 下载命令、镜像和进度回调 | 选择 CMSIS 设备包中的 FLM 或 Flash 编程序列，执行擦除、写入、校验和取消。 |
| Logic Analyzer | `AG_QUERY_LASIG`、`AG_KILLED_LASIG` | 添加和移除信号。MEM-AP 定期采样适合观察趋势，可能漏掉短脉冲。 |
| Event Recorder | `SMF_EVTRECORDER_CONF`、`EventRecorderInfo`、`AG_MemAcc` | 注册应用里的事件记录器并读取 RAM 缓冲区。裸机和 RTOS 工程都可以接入。 |
| Trace Data | `UV_TRACE_IF_INIT`、`UV_TRACE_WIN_CONFIG` | 在原生列表查看、筛选和导出访存、ITM、异常和计数器事件。可用事件取决于采集方式。 |
| 指令历史 | `AG_HistFunc` | 需要能提供已执行指令流的跟踪源。数据写入关联的 PC 无法还原完整指令历史。 |
| 半主机 | `BKPT 0xAB`、`AG_Serial` | 处理半主机调用、控制台输入输出和支持的主机文件操作。例程输出见 **Serial Windows → UART #1**。 |

## 首次连接

1. 关闭 µVision，运行 [Windows 安装包](https://github.com/probex-embedded/probex-keil-plugin/releases/tag/v0.1.16)，选中包含 **UV4** 和 **ARM** 的 MDK 目录。在 Pack Installer 中安装芯片的设备包。
2. 打开 **Options for Target → Debug → Use → ProbeX Debugger → Settings**。选择 USB 探针，或切换到 TCP/IP，点 **Scan LAN**。不支持 Arm 的探针会置灰。
3. 选择接口和时钟，点 **Scan**。按 AXF 对应的内核选中一行。需要检查访问端口或 JTAG 链时，勾选 **Show scan details**。

![双核示例工程的探针与内核选择](docs/images/first.png)

### 接入正在运行的程序

选择 **Attach and keep running**。取消 **Run to main** 和 **Utilities → Update Target before Debugging**，确认启动脚本不会复位或写入目标。加载与固件匹配的符号，先在 Watch 观察变量，需要查看寄存器时再点 **Stop**。接入前已暂停的内核会保持暂停。退出调试时默认勾选 **Resume on debug exit**。

### 下载程序

选择覆盖镜像加载地址的 Flash 区域。点 **Select FLM…** 可选择设备包声明的算法。在 **Utilities** 勾选 **Use Debug Driver**，按 **F8** 下载，在 Build Output 查看结果。要在成功后立即启动新程序，勾选 **Reset & run**，否则请手动复位。

**Flash 软件断点为实验性功能。** 它需要兼容的 FLM，会改写 Flash 并增加擦写次数。保持运行接入和双核协同暂停模式下不可用。

### 在 Trace Data 里追踪一次写入

在支持的目标上输入 `TAP 变量名`，运行后暂停并打开 **Trace Data**。下图第 8171 至 8173 行依次为两次内存写入和一条 ITM 端口 0 消息，数值均为 `0xFFA`。按 Index 判断先后，不能用相同的延迟时间戳推算指令间隔。

![两次写入与一条 ITM 消息](docs/images/trace-data.png)

- **On-chip DMA** 需要目标芯片支持，并在 RAM 中预留缓冲区。分配前先检查链接映射。
- **SWO (UART / NRZ)** 需要芯片支持、实际接线和探针上报能力。条件不满足时相应选项不可用。本轮 0.1.16 实板未接 SWO，未测该链路。
- **Application writes** 由应用将数据写入 RAM 缓冲区，参见[单写入者例程](examples/cortex-m/README.zh-CN.md)。

## 测试例程

| 例程 | 建议先试 |
| --- | --- |
| [STM32F103ZE µVision 工程](examples/stm32f103zet6/README.zh-CN.md) | 构建 Flash 或 RAM 目标，在 `debug_step` 处断下，修改 Watch 中的 `g_step`。 |
| [通用 Cortex-M 例程](examples/cortex-m/README.zh-CN.md) | 观察 `px_phase` 波形，记录 CMSIS 事件，输出半主机消息，或用 RAM 记录变量写入。 |
| [采样数据](examples/data/) | 查看手册中的 Logic Analyzer 采样和 RTX 事件记录。 |

安装包尚未签名，下载后可核对 [SHA-256](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.16/ProbeX-Keil-Debugger-Setup-0.1.16.exe.sha256)。仓库提供文档和目标板例程，驱动以 Windows 二进制形式发布。
