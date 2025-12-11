/*
 * vars.c
 *
 *  Created on: Dec 3, 2025
 *      Author: zuidec
 */

#include <string.h>
#include "vars.h"

#define AXIS_LABEL_LEN 16

volatile int32_t pitch_axis_value;
char pitch_axis_label_value[AXIS_LABEL_LEN] = { 0 };
bool pitch_is_connected = false;

volatile int32_t roll_axis_value;
char roll_axis_label_value[AXIS_LABEL_LEN] = { 0 };
bool roll_is_connected = false;

volatile int32_t yaw_axis_value;
char yaw_axis_label_value[AXIS_LABEL_LEN] = { 0 };
bool yaw_is_connected = false;

volatile int32_t thrust_axis_value;
char thrust_axis_label_value[AXIS_LABEL_LEN] = { 0 };
bool thrust_is_connected = false;

bool log_bus_enabled = false;
bool log_uart_dropdown_enabled;

typedef enum {
	UART1 = 1, UART2 = 2, UART3 = 3, UART4 = 4
} uart_dropdown_value_t;

typedef struct {
	char label[6];
	uart_dropdown_value_t uart;
} uart_dropdown_item_t;

typedef struct {
	uart_dropdown_item_t uart1;
	uart_dropdown_item_t uart2;
	uart_dropdown_item_t uart3;
	uart_dropdown_item_t uart4;
	uart_dropdown_value_t selected_uart;
} uart_dropdown_t;

uart_dropdown_t log_bus_uart = { .uart1.uart = UART1,
                                 .uart1.label = "UART1\0",
                                 .uart2.uart = UART2,
                                 .uart2.label = "UART2\0",
                                 .uart3.uart = UART3,
                                 .uart3.label = "UART3\0",
                                 .uart4.uart = UART4,
                                 .uart4.label = "UART4\0",
                                 .selected_uart = UART2 };
uart_dropdown_t discostick_bus_uart = { .uart1.uart = UART1, .uart1.label =
        "UART1\0",
                                        .uart2.uart = UART2, .uart2.label =
                                                "UART2\0",
                                        .uart3.uart = UART3, .uart3.label =
                                                "UART3\0",
                                        .uart4.uart = UART4, .uart4.label =
                                                "UART4\0",
                                        .selected_uart = UART3 };

/*
 *  Thrust axis value get/set
 */
int32_t get_var_thrust_axis_value() {
	return thrust_axis_value;
}

void set_var_thrust_axis_value(int32_t value) {
	thrust_axis_value = value;
	char buf[AXIS_LABEL_LEN] = { '\0' };
	(void) snprintf(buf, sizeof(buf), "%ld", value);
	set_var_thrust_axis_label_value(buf);
}
/*
 *  Pitch axis value get/set
 */
int32_t get_var_pitch_axis_value() {
	return pitch_axis_value;
}

void set_var_pitch_axis_value(int32_t value) {
	pitch_axis_value = value;
	char buf[AXIS_LABEL_LEN] = { '\0' };
	(void) snprintf(buf, sizeof(buf), "%ld", value);
	set_var_pitch_axis_label_value(buf);
}
/*
 *  Roll axis value get/set
 */
int32_t get_var_roll_axis_value() {
	return roll_axis_value;
}

void set_var_roll_axis_value(int32_t value) {
	roll_axis_value = value;
	char buf[AXIS_LABEL_LEN] = { '\0' };
	(void) snprintf(buf, sizeof(buf), "%ld", value);
	set_var_roll_axis_label_value(buf);
}
/*
 *  Yaw axis value get/set
 */
int32_t get_var_yaw_axis_value() {
	return yaw_axis_value;
}

void set_var_yaw_axis_value(int32_t value) {
	yaw_axis_value = value;
	char buf[AXIS_LABEL_LEN] = { '\0' };
	(void) snprintf(buf, sizeof(buf), "%ld", value);
	set_var_yaw_axis_label_value(buf);

}

const char* get_var_yaw_axis_label_value() {
	return yaw_axis_label_value;
}

void set_var_yaw_axis_label_value(const char *value) {
	strncpy(yaw_axis_label_value, value,
	        sizeof(yaw_axis_label_value) / sizeof(char));
	yaw_axis_label_value[sizeof(yaw_axis_label_value) / sizeof(char) - 1] = 0;
}

const char* get_var_roll_axis_label_value() {
	return roll_axis_label_value;
}

void set_var_roll_axis_label_value(const char *value) {
	strncpy(roll_axis_label_value, value,
	        sizeof(roll_axis_label_value) / sizeof(char));
	roll_axis_label_value[sizeof(roll_axis_label_value) / sizeof(char) - 1] = 0;
}

const char* get_var_pitch_axis_label_value() {
	return pitch_axis_label_value;
}

void set_var_pitch_axis_label_value(const char *value) {
	strncpy(pitch_axis_label_value, value,
	        sizeof(pitch_axis_label_value) / sizeof(char));
	pitch_axis_label_value[sizeof(pitch_axis_label_value) / sizeof(char) - 1] =
	        0;
}

const char* get_var_thrust_axis_label_value() {
	return thrust_axis_label_value;
}

void set_var_thrust_axis_label_value(const char *value) {
	strncpy(thrust_axis_label_value, value,
	        sizeof(thrust_axis_label_value) / sizeof(char));
	thrust_axis_label_value[sizeof(thrust_axis_label_value) / sizeof(char) - 1] =
	        0;
}
bool get_var_pitch_is_connected() {
	return pitch_is_connected;
}

void set_var_pitch_is_connected(bool value) {
	pitch_is_connected = value;
}

bool get_var_yaw_is_connected() {
	return yaw_is_connected;
}

void set_var_yaw_is_connected(bool value) {
	yaw_is_connected = value;
}

bool get_var_thrust_is_connected() {
	return thrust_is_connected;
}

void set_var_thrust_is_connected(bool value) {
	thrust_is_connected = value;
}

bool get_var_roll_is_connected() {
	return roll_is_connected;
}

void set_var_roll_is_connected(bool value) {
	roll_is_connected = value;
}

uart_selector get_var_discostick_bus_uart() {

	uart_selector ret;
	switch (discostick_bus_uart.selected_uart) {

	case UART1:
		ret = uart_selector_UART1;
		break;
	case UART2:
		ret = uart_selector_UART2;
		break;
	case UART3:
		ret = uart_selector_UART3;
		break;
	case UART4:
		ret = uart_selector_UART4;
		break;
	default:
		ret = uart_selector_UART2;
		break;
	}
	return ret;
}

void set_var_discostick_bus_uart(uart_selector value) {
	switch (value) {
	case uart_selector_UART1:
		discostick_bus_uart.selected_uart = discostick_bus_uart.uart1.uart;
		break;
	case uart_selector_UART2:
		discostick_bus_uart.selected_uart = discostick_bus_uart.uart2.uart;
		break;
	case uart_selector_UART3:
		discostick_bus_uart.selected_uart = discostick_bus_uart.uart3.uart;
		break;
	case uart_selector_UART4:
		discostick_bus_uart.selected_uart = discostick_bus_uart.uart4.uart;
		break;
	default:
		break;
	}
}

uart_selector get_var_log_bus_uart() {
	uart_selector ret;
	switch (log_bus_uart.selected_uart) {

	case UART1:
		ret = uart_selector_UART1;
		break;
	case UART2:
		ret = uart_selector_UART2;
		break;
	case UART3:
		ret = uart_selector_UART3;
		break;
	case UART4:
		ret = uart_selector_UART4;
		break;
	default:
		ret = uart_selector_UART3;
		break;
	}
	return ret;

}

void set_var_log_bus_uart(uart_selector value) {
	switch (value) {
	case uart_selector_UART1:
		log_bus_uart.selected_uart = log_bus_uart.uart1.uart;
		break;
	case uart_selector_UART2:
		log_bus_uart.selected_uart = log_bus_uart.uart2.uart;
		break;
	case uart_selector_UART3:
		log_bus_uart.selected_uart = log_bus_uart.uart3.uart;
		break;
	case uart_selector_UART4:
		log_bus_uart.selected_uart = log_bus_uart.uart4.uart;
		break;
	default:
		break;
	}

}

bool get_var_log_bus_enabled() {
	return log_bus_enabled;
}

void set_var_log_bus_enabled(bool value) {
	log_bus_enabled = value;
	value = value ? false : true;
	set_var_log_uart_dropdown_enabled(value);
}

bool get_var_log_uart_dropdown_enabled() {
	return log_uart_dropdown_enabled;
}

void set_var_log_uart_dropdown_enabled(bool value) {
	log_uart_dropdown_enabled = value;
}
