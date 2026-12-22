# 树莓派上的热成像、测距与飞控遥测

在光伏巡检项目中，我负责搭建树莓派图像采集端并与 Pixhawk 飞控进行地面联调。这里整理了三个可以分别检查的模块，涵盖 I²C 图像采集、GPIO 脉宽测距和串口遥测。热成像目录也保留了配套硬件示例与移植参考。

| 要检查的问题 | 数据路径 | 代码入口 |
| --- | --- | --- |
| 红外阵列是否输出完整温度帧？ | MLX90640（32×24）或 MLX90641（16×12）→ I²C → C++ → SDL2 伪彩色显示 | [90640](thermal-camera/mlx90640/RaspberryPi/cpp/main.cpp) · [90641](thermal-camera/mlx90641-d55/raspberrypi/cpp/main.cpp) |
| 回波时间怎样转换为距离？ | HC-SR04 → GPIO → Python 计时 | [sr04.py](ultrasonic-distance/sr04.py) |
| 树莓派能否读到飞控状态？ | ArduPilot → MAVLink 串口 → DroneKit → 位置、姿态、电池与 EKF 状态 | [connect.py](drone-telemetry/connect.py) |

## 地面联调时检查什么

- **热成像链路**　核对帧的像素数、温度值是否有效、图像是否持续更新。保存单调时钟时间戳，单独统计采集间隔和渲染间隔。
- **飞控链路**　核对心跳、定位状态与姿态更新，记录丢失和恢复时间。接收到心跳只能确认通信建立。
- **联合验证**　若要将异常点映射到飞行位置，需先统一时间基准，统计最近一条有效遥测与图像之间的时间差。当前材料只支持两条链路分别调通，未给出同步精度或空中闭环结果。

## 在开发板上检查

**热成像。** 树莓派 4B 需启用 I²C，具备显示环境和设备访问权限，并安装 SDL2 与 SDL2_ttf 开发包。以下命令从仓库根目录运行。在独立的工程副本中构建，现有 Makefile 会清理当前目录中匹配 `*a` 的文件。两种相机的目录大小写不同。

```bash
(cd thermal-camera/mlx90640/RaspberryPi/cpp && make && ./main)
# 另一款传感器
(cd thermal-camera/mlx90641-d55/raspberrypi/cpp && make && ./main)
```

若画面没有文字，检查相对路径 `Source/Alibaba-PuHuiTi-Medium.ttf`。传感器刷新率配置与实际窗口帧率需要分开评估。

**测距。** 脚本使用 RPi.GPIO 和 BCM 编号，Trig 为 GPIO18，Echo 为 GPIO27。先确认接口电平与树莓派兼容。脚本通过轮询等待回波，传感器未返回信号时可能阻塞。

**飞控遥测。** 在具备 DroneKit 的 Python 环境下检查串口设备及波特率，脚本默认使用 `/dev/ttyUSB0`、921600。执行 `python3 drone-telemetry/connect.py` 后，可逐项核对固件版本、心跳和定位状态。该脚本用于读取状态，仓库未提供自主巡检任务或模型训练数据。

## 其他平台与来源

[热成像目录](thermal-camera) 还包括 STM32 和 ESP32 示例，平台支持随传感器型号而异。各传感器驱动、示例、字体与构建文件保留原作者及许可信息，使用或分发前请查看相应目录中的说明。
