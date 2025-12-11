#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

typedef enum {
    uart_selector_UART1 = 1,
    uart_selector_UART2 = 2,
    uart_selector_UART3 = 3,
    uart_selector_UART4 = 4
} uart_selector;

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_THRUST_AXIS_VALUE = 0,
    FLOW_GLOBAL_VARIABLE_PITCH_AXIS_VALUE = 1,
    FLOW_GLOBAL_VARIABLE_ROLL_AXIS_VALUE = 2,
    FLOW_GLOBAL_VARIABLE_YAW_AXIS_VALUE = 3,
    FLOW_GLOBAL_VARIABLE_THRUST_AXIS_LABEL_VALUE = 4,
    FLOW_GLOBAL_VARIABLE_PITCH_AXIS_LABEL_VALUE = 5,
    FLOW_GLOBAL_VARIABLE_ROLL_AXIS_LABEL_VALUE = 6,
    FLOW_GLOBAL_VARIABLE_YAW_AXIS_LABEL_VALUE = 7,
    FLOW_GLOBAL_VARIABLE_PITCH_IS_CONNECTED = 8,
    FLOW_GLOBAL_VARIABLE_YAW_IS_CONNECTED = 9,
    FLOW_GLOBAL_VARIABLE_THRUST_IS_CONNECTED = 10,
    FLOW_GLOBAL_VARIABLE_ROLL_IS_CONNECTED = 11,
    FLOW_GLOBAL_VARIABLE_DISCOSTICK_BUS_UART = 12,
    FLOW_GLOBAL_VARIABLE_LOG_BUS_UART = 13,
    FLOW_GLOBAL_VARIABLE_LOG_BUS_ENABLED = 14,
    FLOW_GLOBAL_VARIABLE_LOG_UART_DROPDOWN_ENABLED = 15
};

// Native global variables

extern int32_t get_var_thrust_axis_value();
extern void set_var_thrust_axis_value(int32_t value);
extern int32_t get_var_pitch_axis_value();
extern void set_var_pitch_axis_value(int32_t value);
extern int32_t get_var_roll_axis_value();
extern void set_var_roll_axis_value(int32_t value);
extern int32_t get_var_yaw_axis_value();
extern void set_var_yaw_axis_value(int32_t value);
extern const char *get_var_thrust_axis_label_value();
extern void set_var_thrust_axis_label_value(const char *value);
extern const char *get_var_pitch_axis_label_value();
extern void set_var_pitch_axis_label_value(const char *value);
extern const char *get_var_roll_axis_label_value();
extern void set_var_roll_axis_label_value(const char *value);
extern const char *get_var_yaw_axis_label_value();
extern void set_var_yaw_axis_label_value(const char *value);
extern bool get_var_pitch_is_connected();
extern void set_var_pitch_is_connected(bool value);
extern bool get_var_yaw_is_connected();
extern void set_var_yaw_is_connected(bool value);
extern bool get_var_thrust_is_connected();
extern void set_var_thrust_is_connected(bool value);
extern bool get_var_roll_is_connected();
extern void set_var_roll_is_connected(bool value);
extern uart_selector get_var_discostick_bus_uart();
extern void set_var_discostick_bus_uart(uart_selector value);
extern uart_selector get_var_log_bus_uart();
extern void set_var_log_bus_uart(uart_selector value);
extern bool get_var_log_bus_enabled();
extern void set_var_log_bus_enabled(bool value);
extern bool get_var_log_uart_dropdown_enabled();
extern void set_var_log_uart_dropdown_enabled(bool value);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/
