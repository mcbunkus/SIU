import matplotlib.pyplot as plt
import matplotlib.animation as animation
import numpy as np
import random
import serial

# open serial port
ser = serial.Serial()
ser.port = "/dev/ttyACM0"
ser.baudrate = 115200
ser.timeout = 10
ser.open()

if ser.is_open:
    print("Yay, serial port is open, ready to plot")
else:
    print("Uh oh, something is wrong, try again")

fig = plt.figure()
ax = fig.add_subplot(1, 1, 1)
xs = []
ys = []


def animate(i, xs, ys):
    line = ser.readline()  # ascii

    try:
        mm = int(line.strip())
    except ValueError:
        return

    # Add x and y to lists
    xs.append(i)
    ys.append(mm)

    # Limit x and y lists to 20 items
    xs = xs[-250:]
    ys = ys[-250:]

    # Draw x and y lists
    ax.clear()
    ax.plot(xs, ys)

    # Format plot
    plt.title("TeraRanger Evo Mini Measurements")
    plt.ylabel("Measurements (mm)")
    # plt.axis([1, None, 0, 1.1])  # Use for arbitrary number of trials
    # plt.axis([1, 100, 0, 1.1]) #Use for 100 trial demo


# Set up plot to call animate() function periodically
ani = animation.FuncAnimation(fig, animate, fargs=(xs, ys), interval=100)
plt.show()