/**
 * This driver is written under the assumption that there is only one TeraRanger hooked up to the
 * SIU. If we're using more than one we have to multiplex them through a I2C multiplexer.
 */

#include "evo_mini.h"
#include <drivers/i2c.h>
#include <logging/log.h>

LOG_MODULE_REGISTER(evo_mini);

#define EVO_TRIGGER	 0x00 // command to start a reading
#define EVO_IDENTITY 0xa1 // the correct result of an identity check
#define EVO_WHOAMI	 0x01 // command to get the identity (device should return EVO_IDENTITY)
#define EVO_ADDR	 0x31

// base evo I2C address, can be modified

// needed to read/write to i2c bus regardless of device
static const struct device *i2c_dev;

byte rd_buffer[4], wr_buffer[2];

int evo_init(const struct device *dev) {
	i2c_dev = dev;
	if (!i2c_dev) {
		LOG_ERR("failed to get i2c binding");
		return -1;
	}

	// I2C bus speed safety check, the evo_mini will return bad data if the i2c bus is not running
	// on standard speed
	int rc = i2c_configure(i2c_dev, I2C_SPEED_SET(I2C_SPEED_STANDARD));
	if (rc < 0) {
		LOG_ERR("failed to configure i2c bus -> %d", rc);
		return -1;
	}

	if (!evo_identity_check()) {
		LOG_ERR("evo_mini identity check failed, should be 0xa1, got 0x%x", rd_buffer[0]);
		return -2;
	}
	return 0;
}

uint16_t evo_measure() {
	wr_buffer[0] = EVO_TRIGGER;
	i2c_write_read(i2c_dev, EVO_ADDR, wr_buffer, 1, rd_buffer, 3);

	// The evo_mini returns 3 bytes after a read, the first two are the measurement, the third is a
	// checksum we don't care about
	return (uint16_t)rd_buffer[1] | (uint16_t)rd_buffer[0] << 8;
}

bool evo_identity_check() {
	wr_buffer[0] = EVO_WHOAMI;
	i2c_write_read(i2c_dev, EVO_ADDR, wr_buffer, 1, rd_buffer, 1);
	return rd_buffer[0] && EVO_IDENTITY; // device should return 0xa1
}
