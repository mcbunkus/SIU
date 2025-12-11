
#if !defined(SIU_H)
#define SIU_H

#include <device.h>
#include <zephyr.h>

#define GPIO_A DT_NODELABEL(gpioa)
#define GPIO_C DT_NODELABEL(gpioc)
#define I2C_1  DT_NODELABEL(i2c1)
#define I2C_2  DT_NODELABEL(i2c2)

typedef uint8_t byte;

#endif // SIU_H
