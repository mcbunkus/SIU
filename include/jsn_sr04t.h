#include <device.h>
#include <drivers/gpio.h>
#include <drivers/timer/system_timer.h>

#if !defined(JSN_SR04T_H)
#define JSN_SR04T_H

/**
 * @brief Represents a JSN SR04T ultrasonic sensor. It contains the pins used on the board and a
 * device pointer to the GPIO driver the pins are mapped to. There is more than one.
 */
typedef struct {
	int trig_pin;
	int echo_pin;
	struct gpio_callback echo_cb;
	struct k_sem echo_sem;
	const struct device *gpio_dev;
	uint32_t start_cycles;
	uint32_t elapsed_cycles;
} jsn_sr04t;

/**
 * @brief Register a new ultrasonic sensor with the driver
 *
 * @param gpio_dev The GPIO driver the trigger and echo pins are mapped to
 * @param trig_pin Trigger pin
 * @param echo_pin Echo pin
 * @return jsn_sr04t A new instance of an ultrasonic sensor
 */
jsn_sr04t *jsn_sr04t_register(const struct device *gpio_dev, gpio_port_pins_t trig_pin,
							  gpio_port_pins_t echo_pin);

/**
 * @brief Take a measurement from the sensor
 *
 * @param sensor An instantiated pointer to a jsn-sr04t sensor
 * @return uint16_t The measurement in mm
 */
uint16_t jsn_sr04t_measure(jsn_sr04t *sensor);

#endif // JSN_SR04T_H
