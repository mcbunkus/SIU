
#include "codes.h"
#include <drivers/i2c.h>
#include <evo_mini.h>
#include <jsn_sr04t.h>
#include <logging/log.h>
#include <siucom.h>
#include <stdbool.h>

LOG_MODULE_REGISTER(main);

#define STACKSIZE 512

#define SENS_PRI 7
#define MAIN_PRI 2

// generic jsn sr04t thread function to be used in each jsn thread
static void jsn_thread_func(const struct device *dev, uint8_t cmd, gpio_port_pins_t trig_pin,
							gpio_port_pins_t echo_pin) {
	if (!dev)
		LOG_ERR("failed to get gpio binding for jsn device");
	jsn_sr04t *jsn = jsn_sr04t_register(dev, trig_pin, echo_pin);

	while (1) {
		// volatile cause it seems like the compiler likes to optimize this out for some reason
		volatile uint16_t meas = jsn_sr04t_measure(jsn);
		siucom_write_data(cmd, meas);
		k_msleep(100);
	}
}

void jsn1_thread(void *arg1, void *arg2, void *arg3) {
	const struct device *gpioa_dev = device_get_binding(DT_LABEL(GPIO_A));
	jsn_thread_func(gpioa_dev, CMD_JSN_1, 2, 3);
}

void jsn2_thread(void *arg1, void *arg2, void *arg3) {
	const struct device *gpioa_dev = device_get_binding(DT_LABEL(GPIO_A));
	jsn_thread_func(gpioa_dev, CMD_JSN_2, 6, 7);
}

void jsn3_thread(void *arg1, void *arg2, void *arg3) {
	const struct device *gpioa_dev = device_get_binding(DT_LABEL(GPIO_A));
	jsn_thread_func(gpioa_dev, CMD_JSN_3, 1, 0);
}

void jsn4_thread(void *arg1, void *arg2, void *arg3) {
	const struct device *gpioc_dev = device_get_binding(DT_LABEL(GPIO_C));
	jsn_thread_func(gpioc_dev, CMD_JSN_4, 0, 1);
}

void evo_mini_thread(void *arg1, void *arg2, void *arg3) {

	const struct device *i2c2_dev = device_get_binding(DT_LABEL(I2C_2));
	if (!i2c2_dev) {
		while (1) {
			LOG_ERR("failed to get binding for i2c2 device");
			k_sleep(K_SECONDS(5));
		}
	}

	int rc = evo_init(i2c2_dev);
	if (rc < 0) {
		while (1) {
			LOG_ERR("problem with initializing evo mini -> %d", rc);
			k_sleep(K_SECONDS(5));
		}
	}

	while (1) {
		uint16_t meas = evo_measure();
		siucom_write_data(CMD_EVO_MINI, meas);
		k_msleep(100);
	}
}

void siucom_thread(void *arg1, void *arg2, void *arg3) {
	const struct device *i2c1_dev = device_get_binding(DT_LABEL(I2C_1));
	if (!i2c1_dev)
		LOG_ERR("failed to get i2c1 binding");

	int rc = siucom_init(i2c1_dev);
	if (rc < 0) {
		LOG_ERR("failed to initialize siucom -> %d", rc);
	}

	while (1) {
		k_sleep(K_FOREVER);
	}
}

// If all the sensor threads have the same priority, some of them will never run
K_THREAD_DEFINE(main_thread_id, STACKSIZE, siucom_thread, NULL, NULL, NULL, 0, 0, 0);
K_THREAD_DEFINE(evo_mini_thread_id, STACKSIZE, evo_mini_thread, NULL, NULL, NULL, 1, 0, 0);
K_THREAD_DEFINE(jsn_thread_1, STACKSIZE, jsn1_thread, NULL, NULL, NULL, 2, 0, 0);
K_THREAD_DEFINE(jsn_thread_2, STACKSIZE, jsn2_thread, NULL, NULL, NULL, 3, 0, 0);
K_THREAD_DEFINE(jsn_thread_3, STACKSIZE, jsn3_thread, NULL, NULL, NULL, 4, 0, 0);
K_THREAD_DEFINE(jsn_thread_4, STACKSIZE, jsn4_thread, NULL, NULL, NULL, 5, 0, 0);
