#include "jsn_sr04t.h"
#include "siu.h"
#include <stdio.h>
#include <unity.h>

const struct device *gpioa;
const struct device *gpioc;

typedef struct {
	const struct device *gpio;
	gpio_port_pins_t trig_pin;
	gpio_port_pins_t echo_pin;
	jsn_sr04t *sensor;

} sensor;

sensor sensors[3];

void setUp(void) {
	gpioa = device_get_binding(DT_LABEL(GPIO_A));
	gpioc = device_get_binding(DT_LABEL(GPIO_C));

	// sensors[0] = (sensor){gpioa, 2, 3, NULL};
	sensors[0] = (sensor){gpioa, 6, 7, NULL};
	sensors[1] = (sensor){gpioa, 1, 0, NULL};
	sensors[2] = (sensor){gpioc, 0, 1, NULL};
}

void test_device_bindings() {
	TEST_ASSERT_NOT_NULL_MESSAGE(gpioa, "failed to bind to GPIO A");
	TEST_ASSERT_NOT_NULL_MESSAGE(gpioc, "failed to bind to GPIO C");
}

void test_jsn_sr04t_register() {
	char err_msg_buf[64];
	for (int i = 0; i < 2; i++) {
		sensors[i].sensor =
			jsn_sr04t_register(sensors[i].gpio, sensors[i].trig_pin, sensors[i].echo_pin);
		sprintf(err_msg_buf, "failed to register sensor %d", i + 1);
		TEST_ASSERT_NOT_NULL_MESSAGE(sensors[i].sensor, err_msg_buf);
	}
}

void test_jsn_sr04t_measure() {
	char err_msg_buf[64];
	for (int i = 0; i < 2; i++) {
		uint16_t measurement = jsn_sr04t_measure(sensors[i].sensor);
		sprintf(err_msg_buf, "failed to get measurement from sensor %d", i + 1);
		TEST_ASSERT_GREATER_THAN_UINT16_MESSAGE(0, measurement, err_msg_buf);
	}
}

int main() {
	// a 2 second delay is required since the nucleo doesn't support software resetting via
	// Serial.DTS/RTS
	k_msleep(2000);
	UNITY_BEGIN();

	RUN_TEST(test_device_bindings);
	RUN_TEST(test_jsn_sr04t_register);
	RUN_TEST(test_jsn_sr04t_measure);

	UNITY_END();
	while (1) {
	}
}
