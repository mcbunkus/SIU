/**
 * Handles communication with the Jetson via UART. The first byte of
 * incoming/outgoing messages signifies what kind of data is encoded in the
 * message. For example, the data could be a command, or data from one of the
 * sensors, etc. The second byte tells you how many bytes to read, because UART
 * doesn't have a way of knowing when to stop. The rest of the bytes in the
 * message is the data itself.
 *
 */

#if !defined(SIU_COM_H)
#define SIU_COM_H

#include "device.h"
#include "siu.h"

/**
 * @brief Initialize the uart and get it ready to talk
 *
 * @param dev UART device binding
 * @return int status code
 */
int siucom_init(const struct device *dev);

void siucom_write_data(uint8_t cmd, uint16_t val);

#endif // SIU_COM_H