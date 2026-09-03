import time
# 导入 GPIO 库
import RPi.GPIO as GPIO
# 设置 GPIO 编码模式为 BCM模式
GPIO.setmode(GPIO.BCM)
# 定义 GPIO 引脚
Trig = 18
Echo = 27
# 设置 GPIO 的工作模式(IN / OUT)
GPIO.setup(Trig, GPIO.OUT)
GPIO.setup(Echo, GPIO.IN)
def distance():
    # 发送高电平信号到 Trig 引脚
    GPIO.output(Trig, True)
    # 持续 10us
    time.sleep(0.00001)
    GPIO.output(Trig, False)
    start_time = time.time()
    stop_time = time.time()
    # 记录发送超声波的时刻1
    while GPIO.input(Echo) == 0:
        start_time = time.time()
    # 记录收到超声波的时刻2
    while GPIO.input(Echo) == 1:
        stop_time = time.time()
    # 记录超声波的往返时间 = 时刻1 - 时刻2
    time_distance = start_time - stop_time
    # 声波的速度为 343m/s, 转化为 34300cm/s
    distance = (time_distance * 34300) / 2
    return distance
if __name__ == "__main__":
    try:
        while True:
            dis = distance()
            print("Measured Distance = {:.2f} cm".format(-dis))
            time.sleep(1)
        # Reset by pressing CTRL + C
    except KeyboardInterrupt:
        print("Measurem stopped by User")
        GPIO.cleanup()