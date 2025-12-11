
#if !defined(evo_mini_H)
#define evo_mini_H

#include "siu.h"
#include <device.h>
#include <stdbool.h>
#include <zephyr.h>

#define ERR_CONFIGURE -1
#define ERR_IDENTITY  -2
#define OK			  0

/**
 * @brief Get the i2c device binding and initialize the device pointer. It will also change the I2C
 * bus speed to standard I2C bus speed.
 *
 * @return int Status code indicating success or error
 */
int evo_init(const struct device *dev);

/**
 * @brief A safety check to make sure the SIU is communicating ok with the Evo
 *
 * @return boolean Result of identity check
 */
bool evo_identity_check();

/**
 * @brief Trigger a read and return the measurement in millimeters (as an int, not float)
 *
 * @return uint16_t Measurement in millimeters
 */
uint16_t evo_measure();

/**
 * @brief Change the base I2C address
 *
 * @param new_addr The new address, must be below 127 (decimal base) per normal I2C
 */
void evo_change_addr(byte new_addr);

#endif // evo_mini_H
