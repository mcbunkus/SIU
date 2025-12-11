#include "jsn_sr04t.h"
#include <logging/log.h>

#define MAX_PULSE K_MSEC(25)

#define OFF 0
#define ON	1

LOG_MODULE_REGISTER(jsn);

// Mostly just configures the trigger pin as an output and the echo pin as an input.
jsn_sr04t *jsn_sr04t_register(const struct device *gpio_dev, gpio_port_pins_t trig_pin,
							  gpio_port_pins_t echo_pin) {

	jsn_sr04t *sensor = k_malloc(sizeof(jsn_sr04t));
	sensor->gpio_dev = gpio_dev;
	sensor->trig_pin = trig_pin;
	sensor->echo_pin = echo_pin;

	k_sem_init(&(sensor->echo_sem), 0, 1);

	int rc = gpio_pin_configure(sensor->gpio_dev, sensor->trig_pin, GPIO_OUTPUT_INACTIVE);
	rc = gpio_pin_configure(sensor->gpio_dev, sensor->echo_pin, GPIO_INPUT);
	rc = gpio_pin_interrupt_configure(sensor->gpio_dev, sensor->echo_pin, GPIO_INT_EDGE_BOTH);
	gpio_init_callback(&(sensor->echo_cb), echo_interrupt, BIT(sensor->echo_pin));
	gpio_add_callback(sensor->gpio_dev, &(sensor->echo_cb));

	if (rc != 0)
		LOG_ERR("failed to configure GPIO pins for JSN -> %d", rc);

	return sensor;
}

uint16_t jsn_sr04t_measure(jsn_sr04t *sensor) {
	gpio_pin_set(sensor->gpio_dev, sensor->trig_pin, ON);

	// per jsn-sr04t docs, wait 10 microseconds after triggering device before turning it off
	k_usleep(10);
	gpio_pin_set(sensor->gpio_dev, sensor->trig_pin, OFF);

	// now we wait for the echo gpio interrupt handler to do its thing
	if (k_sem_take(&(sensor->echo_sem), K_FOREVER) < 0)
		return 0;

	uint32_t pulse_time = k_cyc_to_us_floor32(sensor->elapsed_cycles);

	// by 0.34 to get the measurement in mm
	return (uint16_t)(pulse_time * 0.3438 / 2);
}

// Called when device detects a change on the echo pin. When the pin turns back off it gives a
// semaphore back to jsn_sr04t_measure, letting it know the measurement is done and it can continue
static void echo_interrupt(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {
	jsn_sr04t *sensor = CONTAINER_OF(cb, jsn_sr04t, echo_cb);
	switch (gpio_pin_get(dev, sensor->echo_pin)) {
	case ON:
		sensor->start_cycles = k_cycle_get_32();
		break;
	case OFF:
		sensor->elapsed_cycles = k_cycle_get_32() - sensor->start_cycles;
		k_sem_give(&(sensor->echo_sem));
		break;
	default:
		break;
	}
}
