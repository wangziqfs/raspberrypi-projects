# 飞控遥测连接（DroneKit）

通过串口连接 ArduPilot 飞控并读取遥测数据。

## 依赖

```bash
pip install dronekit
```

## 使用

1. 飞控通过 USB 或串口连接树莓派（默认 `/dev/ttyUSB0`，波特率 921600）
2. 运行：

```bash
python3 connect.py
```

## 读取的数据

- 固件版本、飞控能力
- GPS 位置（全局/相对高度）
- 姿态（欧拉角）、速度、航向
- 电池、EKF 状态、心跳
- 测距仪、系统状态、飞行模式、解锁状态

如需修改串口或波特率，编辑 `connect.py` 中的 `connect()` 参数。
