#include "siu.h"
#include <evo_mini.h>
#include <unity.h>

const struct device *dev;
void setUp(void) {
	dev = device_get_binding(DT_LABEL(I2C_1));
}

// Able to get binding to i2c device
void test_device_binding(void) {
	TEST_ASSERT_NOT_NULL(dev);
}

// Able to properly initialize device
void test_evo_init() {
	int rc = evo_init(dev);
	TEST_ASSERT_EQUAL_INT_MESSAGE(
		OK, rc, rc == ERR_CONFIGURE ? "failed to configure evo" : "device failed identity check");
}

// Identity check responds with correct value
void test_evo_identity_check() {
	TEST_ASSERT_TRUE(evo_identity_check());
}

// Able to get a measurement
void test_evo_measure() {
	uint16_t measurement = evo_measure();
	TEST_ASSERT_GREATER_THAN_UINT16(0, measurement);
}

int main() {
	// a 2 second delay is required since the nucleo doesn't support software resetting via
	// Serial.DTS/RTS
	k_msleep(2000);
	UNITY_BEGIN();

	RUN_TEST(test_device_binding);
	RUN_TEST(test_evo_init);
	RUN_TEST(test_evo_identity_check);
	RUN_TEST(test_evo_measure);

	UNITY_END();
	while (1) {
	}
}