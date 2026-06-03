# Arduino Uno 电机正反转实验

这个项目使用 Arduino Uno 和 TB6612FNG 电机驱动模块控制两线直流电机正转、停止、反转循环。

## 文件说明

- `sketch_jun03a.ino`: 主程序
- `doc/`: Arduino Uno 引脚图资料

## 当前功能

程序循环执行：

1. 正转 3 秒
2. 停止 1 秒
3. 反转 3 秒
4. 停止 1 秒

默认速度：

```cpp
const byte MOTOR_SPEED = 200;  // 0-255
```

## Arduino 引脚

```cpp
const byte MOTOR_IN1 = 7;
const byte MOTOR_IN2 = 8;
const byte MOTOR_PWM = 9;
```

对应开发板丝印：

- `D7`: 数字口 7
- `D8`: 数字口 8
- `D9`: 数字口 9，支持 PWM

## TB6612FNG 接线

以 TB6612FNG 的 A 通道为例：

| Arduino Uno | TB6612FNG | 说明 |
| --- | --- | --- |
| `D7` | `AIN1` | 方向控制 1 |
| `D8` | `AIN2` | 方向控制 2 |
| `D9` | `PWMA` | PWM 调速 |
| `5V` | `VCC` | 逻辑电源 |
| `GND` | `GND` | 共地 |
| `5V` | `STBY` | 拉高使能 |
| 外部电机电源正极 | `VM` | 电机供电 |
| 外部电机电源负极 | `GND` | 与 Arduino 共地 |
| 电机两根线 | `AO1` / `AO2` | 电机输出 |

关键点：

- Arduino `GND`
- TB6612 `GND`
- 外部电机电源负极

这三者必须连在一起。

## 供电说明

不要用 Arduino 的数字 IO 口直接给电机供电。

推荐方式：

```text
Arduino 5V  -> TB6612 VCC
Arduino GND -> TB6612 GND

外部电机电源 + -> TB6612 VM
外部电机电源 - -> TB6612 GND

TB6612 AO1/AO2 -> 电机两根线
```

`VCC` 是逻辑电源，`VM` 是电机电源。电机电源电压应根据电机额定电压选择。
`Vin` 是 Arduino 的外部输入电源端口，通常用于输入高于 5V 的外部电源，并由板载稳压器降到工作电压。

## 上传方法

当前实验使用 Arduino IDE 跑通，但更推荐使用 Arduino CLI，便于复现、检查和自动化上传。Arduino CLI 官方安装说明见：

https://arduino.github.io/arduino-cli/1.5/installation/

### Arduino IDE

使用 Arduino IDE：

1. 打开 `sketch_jun03a.ino`
2. 选择开发板 `Arduino Uno`
3. 选择正确串口
4. 点击验证/上传

### Arduino CLI

常用命令：

```powershell
arduino-cli version
arduino-cli board list
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli upload -p COMx --fqbn arduino:avr:uno .
```

将 `COMx` 替换为实际串口，例如 `COM3`。

## 调整方向或速度

如果方向反了：

- 对调电机接在 `AO1` / `AO2` 的两根线；或
- 修改代码中 `MOTOR_FORWARD` 和 `MOTOR_REVERSE` 的高低电平逻辑。

如果要调速，修改：

```cpp
const byte MOTOR_SPEED = 200;
```

取值范围是 `0-255`，数值越大速度越高。
