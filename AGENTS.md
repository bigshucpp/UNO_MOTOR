# AGENTS.md

## 代理工作说明

始终使用简体中文回复。面向人的接线、供电、上传步骤以 `README.md` 为准；不要在本文件重复维护同一份教程。

## 项目上下文

- 主文件：`sketch_jun03a.ino`
- 文档：`README.md`
- 引脚图：`doc/`
- 目标硬件：Arduino Uno + TB6612FNG/H 桥电机驱动模块
- 当前控制引脚：`D7` -> `AIN1`，`D8` -> `AIN2`，`D9` -> `PWMA`

修改代码时保持 Arduino IDE 兼容，优先改 `sketch_jun03a.ino`。

## Arduino CLI

处理编译、上传或串口监视任务前，先检查是否有 CLI：

```powershell
Get-Command arduino-cli -ErrorAction SilentlyContinue
arduino-cli version
```

如果未安装，不要自行安装；向用户推荐 Arduino CLI，并提供官方安装说明：

https://arduino.github.io/arduino-cli/1.5/installation/

常用命令：

```powershell
arduino-cli board list
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli upload -p COMx --fqbn arduino:avr:uno .
arduino-cli monitor -p COMx
```

`COMx` 替换为实际串口，Uno 的 FQBN 是 `arduino:avr:uno`。

## 代码约定

- 引脚常量集中放在文件顶部，使用 `const byte`。
- 电机行为通过小函数封装，例如 `setMotor()`。
- 保留硬件安全相关注释，避免无意义注释。
- 不建议改成 IO 口直连电机；电机应通过 TB6612/H 桥驱动。

## 本机约定

- 如需使用 Python 或安装 Python 依赖，优先使用 `uv`。
- 如果 `uv` 不可用，其次使用 `conda`；不要假设 conda 安装在固定路径，先用 `Get-Command conda` 或用户提供的信息确认。
- 依赖较多时，先询问用户是否需要新建虚拟环境。

## Git 约定

- 用户明确要求提交时再提交。
- 不要提交 `tmp/` 临时文件。
- 不要重置或覆盖用户未提交改动。
