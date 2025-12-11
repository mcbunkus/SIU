#include "siucom.h"
#include "codes.h"
#include <drivers/gpio.h>
#include <drivers/i2c.h>
#include <logging/log.h>

LOG_MODULE_REGISTER(siucom);

// led only used for visual feedback
static const struct device *led;
#define LED_NODE DT_ALIAS(led0)
#define LED		 DT_GPIO_LABEL(LED_NODE, gpios)
#define PIN		 DT_GPIO_PIN(LED_NODE, gpios)
#define FLAGS	 DT_GPIO_FLAGS(LED_NODE, gpios)

#define SLAVE_ADDR 0x45

// tx_buf acts like a register you'd find in a sensor. Data from sensor threads are written to their
// corresponding location in tx_buf, and written to the master when it requests it. Because each
// sensor has their own "address" in tx_buf, and there's only one producer/consumer, there's no need
// for synchronization. We're just shoveling data out of here
static uint16_t tx_buf[8];

// callback functions for i2c in slave mode
static int write_requested(struct i2c_slave_config *config);
static int read_requested(struct i2c_slave_config *config, uint8_t *val);
static int write_received(struct i2c_slave_config *config, uint8_t val);
static int read_processed(struct i2c_slave_config *config, uint8_t *val);
static int stop(struct i2c_slave_config *config);

static const struct i2c_slave_callbacks callbacks = {
	.write_requested = write_requested,
	.read_requested = read_requested,
	.write_received = write_received,
	.read_processed = read_processed,
	.stop = stop,
};

static struct i2c_slave_config conf = {
	.address = SLAVE_ADDR,
	.callbacks = &callbacks,
};

// i2c callback functions use this struct for transmitting data to master device
static struct siucom_i2c_device {
	uint8_t cmd;
	uint8_t buf[2];
	uint32_t buf_idx;
} siucom_device;

// this function isn't super important for communication, so it just flashes the led to provide a
// visual confirmation for coms
static int write_requested(struct i2c_slave_config *config) {
	gpio_pin_toggle(led, PIN);
	return 0;
}

// strangely enough, the first byte of data to send back to the master passes through this function,
// subsequent bytes are transmitted in the read_processed function
static int read_requested(struct i2c_slave_config *config, uint8_t *val) {
	(*val) = siucom_device.buf[siucom_device.buf_idx];
	return 0;
}

// field requests from the master device
static int write_received(struct i2c_slave_config *config, uint8_t cmd) {
	// check that the requested "register" is within the acceptable range
	if (cmd > (sizeof(tx_buf) - 1))
		return -1;

	uint16_t val = tx_buf[cmd];
	siucom_device.buf[0] = (uint8_t)val;
	siucom_device.buf[1] = (uint8_t)(val >> 8);

	return 0;
}

// data is transmitted here
static int read_processed(struct i2c_slave_config *config, uint8_t *val) {
	siucom_device.buf_idx += 1;
	(*val) = siucom_device.buf[siucom_device.buf_idx];
	return 0;
}

// this is called AFTER the write but BEFORE the read functions
static int stop(struct i2c_slave_config *config) {
	siucom_device.buf_idx = 0;
	return 0;
}

// configure the led and i2c devices
int siucom_init(const struct device *dev) {
	led = device_get_binding(LED);

	if (!led)
		LOG_ERR("failed to get gpio binding");

	gpio_pin_configure(led, PIN, GPIO_OUTPUT_ACTIVE | FLAGS);

	int rc = i2c_configure(dev, I2C_SPEED_SET(I2C_SPEED_STANDARD));
	if (rc < 0) {
		LOG_ERR("failed to configure i2c device -> %d", rc);
		return rc;
	}

	rc = i2c_slave_register(dev, &conf);
	if (rc < 0)
		LOG_ERR("failed to register i2c device as slave -> %d", rc);

	siucom_device.cmd = 0;
	siucom_device.buf_idx = 0;

	return rc;
}

// update the data in the transmit buffer from one of the sensor threads
void siucom_write_data(uint8_t cmd, uint16_t val) {
	tx_buf[cmd] = val;
}