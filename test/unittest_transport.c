#include "unittest_transport.h"
#include <device.h>
#include <drivers/uart.h>

#define UART DT_NODELABEL(usart2)

const struct device *console_uart;

void unittest_uart_begin() {
	console_uart = device_get_binding("UART_1");
	struct uart_config config = {115200U, UART_CFG_PARITY_NONE, UART_CFG_STOP_BITS_1,
								 UART_CFG_DATA_BITS_8, UART_CFG_FLOW_CTRL_NONE};

	uart_configure(console_uart, &config);
}

void unittest_uart_putchar(char c) {
	uart_poll_out(console_uart, c);
}

void unittest_uart_flush() {}
void unittest_uart_end() {}