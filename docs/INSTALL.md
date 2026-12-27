# Install ProbeX for Keil MDK

[简体中文](INSTALL.zh-CN.md)

1. Close µVision and [download the Windows installer](https://github.com/probex-embedded/probex-keil-plugin/releases/download/v0.1.18/ProbeX-Keil-Debugger-Setup-0.1.18.exe).
2. Run the installer. Select the detected MDK installation (or browse to the folder containing UV4 and ARM), then choose **Install / Update**.
3. Open µVision, select **Options for Target → Debug → ProbeX Debugger**, then use **Settings** to configure the probe and target.

The same installer updates an existing version without replacing other debug drivers. Uninstall from Windows Installed Apps or the installer. The installer is unsigned; the published SHA-256 lets you check the downloaded file. Setup includes the Microsoft Visual C++ x86 runtime and OpenCSD notice.

[User guide](ProbeX-Keil-Guide-0.1.18-en.pdf) · [Examples](../examples/README.md) · [Release notes](releases/0.1.18.md)
