#!/usr/bin/env python3
import serial
import time
import threading
import random
import binascii


ser = serial.Serial("/dev/ttyUSB0", baudrate=115200)


def rx_thread():
    while True:
        line = ser.readline()
        print("rx: ", end="")
        for b in line:
            print(f"0x{b:02x}", end=" ")
        print()


thread = threading.Thread(target=rx_thread, daemon=True)
try:
    thread.start()
    while True:
        buffer = [random.randint(1, 10) for _ in range(5)]
        print(binascii.hexlify(bytes(buffer)))
        ser.write(buffer)
        time.sleep(1)
except KeyboardInterrupt:
    print("\nExiting...")
