# 安装 ProbeX for Keil MDK

[English](INSTALL.md)

1. 关闭 µVision 并 [下载 Windows 安装包](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.3.0/ProbeX-Keil-Debugger-Setup-0.3.0.exe)。
2. 运行安装程序，选择自动识别的 MDK 安装目录（或手动选择包含 UV4 和 ARM 的目录），点击 **Install / Update**。
3. 打开 µVision，在 **Options for Target → Debug** 中选择 **ProbeX Debugger**，点击 **Settings** 配置探针和目标。

升级时可直接运行新版安装程序，不会替换其他调试驱动。也可以从 Windows 已安装的应用或安装程序中卸载。安装包尚未签名，可通过发布页的 SHA-256 校验下载完整性。安装包内附 Microsoft Visual C++ x86 运行库及 OpenCSD 授权声明。

[中文使用指南](ProbeX-Keil-Guide-0.3.0.pdf) · [例程](../examples/README.zh-CN.md) · [版本说明](releases/0.3.0.zh-CN.md)

## 校验安装包

在 PowerShell 运行以下命令，将结果与发布页校验值比较。DLL 和 Broker 应来自同一构建。

```powershell
Get-FileHash .\ProbeX-Keil-Debugger-Setup-0.3.0.exe -Algorithm SHA256
```
