# HC-SR04 超声波测距

基于树莓派 GPIO 的 HC-SR04 超声波传感器测距脚本。

## 接线

| HC-SR04 引脚 | 树莓派 GPIO (BCM) |
|-------------|-------------------|
| VCC         | 5V                |
| Trig        | GPIO18            |
| Echo        | GPIO27            |
| GND         | GND               |

> 注意：Echo 引脚输出 5V 电平，建议使用分压电阻降到 3.3V 后再接树莓派 GPIO。

## 运行

```bash
pip install RPi.GPIO
python3 sr04.py
```

每秒打印一次距离（cm），按 `Ctrl+C` 停止。

## 原理

Trig 发送 10µs 高电平触发脉冲，传感器发出超声波；Echo 引脚的高电平持续时间即声波往返时间。声速取 343m/s（20°C 空气）。
