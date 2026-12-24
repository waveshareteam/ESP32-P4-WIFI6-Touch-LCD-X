# LCD-X 分屏固件包

[English](ci-artifacts.md)

[共享构建](../.github/workflows/build.yml)打包默认示例。[LCD-X 工作流](../.github/workflows/lcd-x.yml)还会用 ESP-IDF v6.1.1 分屏构建 Rev3.x 固件，完整运行时每个型号包含示例 07–12 和出厂工程。ZIP 记录型号、屏幕、选板参数、芯片版本范围、提交、偏移和校验值。开发构建与[实测固件](../firmware/)分开存放。

Windows 用户在干净且已设置上游的分支中使用 [Flash-CI-Firmware.cmd](Flash-CI-Firmware.cmd)，当前提交须有一个非草稿的开放拉取请求。安装 Git、已登录的 GitHub CLI、Python 和 esptool。[助手](Flash-CI-Firmware.ps1)会检查提交、型号、串口、下载摘要和包清单。选择型号和串口，确认映像后保持连接。所选型号须有一次完整运行生成的七个包。运行 `Flash-CI-Firmware.cmd -ListOnly` 可离线查看列表。
