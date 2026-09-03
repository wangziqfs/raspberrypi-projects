# Raspberry Pi 嵌入式项目集

树莓派 4B 上的嵌入式硬件项目集合，包括热成像相机、超声波测距和无人机飞控遥测。

## 项目目录

| 目录 | 说明 | 平台 |
|------|------|------|
| [`thermal-camera/mlx90640/`](thermal-camera/mlx90640/) | MLX90640 红外热成像相机（32×24 像素） | ESP32 / STM32 / Raspberry Pi |
| [`thermal-camera/mlx90641-d55/`](thermal-camera/mlx90641-d55/) | MLX90641-D55 红外热成像相机（16×12 像素） | STM32 / Raspberry Pi |
| [`ultrasonic-distance/`](ultrasonic-distance/) | HC-SR04 超声波测距 | Raspberry Pi (Python) |
| [`drone-telemetry/`](drone-telemetry/) | ArduPilot 飞控遥测连接（DroneKit） | Raspberry Pi (Python) |

## 热成像相机

基于 Melexis MLX90640 / MLX90641 红外热成像传感器。

- **树莓派版**：C++ 程序，I2C 读取传感器数据，SDL2 实时渲染伪彩色热力图，支持 64fps、画面旋转、全屏显示
- **STM32 版**：Keil MDK 工程，支持串口输出和 LCD 屏（HX8347D / ST7789）显示
- **ESP32 版**：Arduino 工程，LCD 显示

### 树莓派版编译运行

```bash
# 依赖
sudo apt install libsdl2-dev libsdl2-ttf-dev

# MLX90640
cd thermal-camera/mlx90640/RaspberryPi/cpp
make
sudo ./main

# MLX90641-D55
cd thermal-camera/mlx90641-d55/raspberrypi/cpp
make
sudo ./main
```

> 备注：显示程序使用了阿里巴巴普惠体（`Source/Alibaba-PuHuiTi-Medium.ttf`）渲染中文界面。

## 超声波测距

HC-SR04 超声波传感器测距，接线：

- Trig → GPIO18 (BCM)
- Echo → GPIO27 (BCM)

```bash
pip install RPi.GPIO
python3 ultrasonic-distance/sr04.py
```

## 飞控遥测

通过串口连接 ArduPilot 飞控，读取 GPS、姿态、电池、EKF 状态等遥测数据。

```bash
pip install dronekit
# 默认 /dev/ttyUSB0，921600 波特率
python3 drone-telemetry/connect.py
```
