#!/usr/bin/env python3
import serial
import time
import threading
import random
import binascii

JSN = 0xC1

ser = serial.Serial("/dev/ttyUSB0", baudrate=115200, timeout=1)
i = 0

try:
    ser.flush()
    while True:
        time.sleep(0.25)
        ser.write(bytes([JSN]))
        buf = ser.read(size=3)

        if not buf or buf[0] != JSN:
            continue

        data = buf[2] << 8 | buf[1]
        print(f"{data:5} mm")
        i += 1

except KeyboardInterrupt:
    print("\nExiting...")
