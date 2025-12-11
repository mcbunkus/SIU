# SIU - Sensory Interface Unit

This code is for the _SIU_, the microcontroller responsible for interfacing with
sensors and sending the information to the Jetson. It is built with Zephyr, a
real-time operating system. Follow the instructions
[here](https://docs.zephyrproject.org/latest/getting_started/index.html) to get
yourself set up to use Zephyr. However, replace all instances of
`~/zephyrproject` with the path to your copy of this repo instead. Once you've
finished and have the Nucleo connected, run

```bash
west flash
```

to compile and upload the code to the Nucleo. If you are running Mac/Linux, open
a new terminal and run

```bash
minicom -D /dev/<port>
```

You will probably have to install `minicom` as well.
