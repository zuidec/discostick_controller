#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

typedef enum {
    uart_selector_UART1 = 0,
    uart_selector_UART2 = 1,
    uart_selector_UART3 = 2,
    uart_selector_UART4 = 3
} uart_selector;

typedef enum {
    control_axis_pitch = 0,
    control_axis_roll = 1,
    control_axis_yaw = 2,
    control_axis_thrust = 3
} control_axis;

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
    FLOW_GLOBAL_VARIABLE_LOG_UART_DROPDOWN_ENABLED = 15,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_SCR_INSTRUCTION = 16,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_FIRST_VALUE = 17,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_SECOND_VALUE = 18,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_SAVE_BTN_DISABLED = 19,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_SPINNER_HIDDEN = 20,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_ZERO = 21,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_FIRST_VALUE_LABEL = 22,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_SECOND_VALUE_LABEL = 23,
    FLOW_GLOBAL_VARIABLE_DETAILS_IS_INFERRED_ZERO_LABEL = 24,
    FLOW_GLOBAL_VARIABLE_DETAILS_IS_SYMMETRIC_LABEL = 25,
    FLOW_GLOBAL_VARIABLE_DETAILS_PHYSICAL_MAX_LABEL = 26,
    FLOW_GLOBAL_VARIABLE_DETAILS_PHYSICAL_MIN_LABEL = 27,
    FLOW_GLOBAL_VARIABLE_DETAILS_PHYSICAL_RANGE_LABEL = 28,
    FLOW_GLOBAL_VARIABLE_DETAILS_LOGICAL_MAX_LABEL = 29,
    FLOW_GLOBAL_VARIABLE_DETAILS_LOGICAL_MIN_LABEL = 30,
    FLOW_GLOBAL_VARIABLE_DETAILS_LOGICAL_RANGE_LABEL = 31,
    FLOW_GLOBAL_VARIABLE_DETAILS_ZERO_LABEL = 32,
    FLOW_GLOBAL_VARIABLE_DETAILS_STEP_SIZE_POS_LABEL = 33,
    FLOW_GLOBAL_VARIABLE_DETAILS_FILTER_ALPHA_LABEL = 34,
    FLOW_GLOBAL_VARIABLE_DETAILS_MSG_LABEL = 35,
    FLOW_GLOBAL_VARIABLE_DETAILS_MSG_BOOL_VALUE = 36,
    FLOW_GLOBAL_VARIABLE_DETAILS_MSG_NUM_VALUE = 37,
    FLOW_GLOBAL_VARIABLE_DETAILS_MSG_BOX_BOOL_HIDDEN = 38,
    FLOW_GLOBAL_VARIABLE_DETAILS_MSG_BOX_NUM_HIDDEN = 39,
    FLOW_GLOBAL_VARIABLE_DETAILS_STEPPER_IS_ENABLED = 40,
    FLOW_GLOBAL_VARIABLE_PITCH_AXIS_DISABLED = 41,
    FLOW_GLOBAL_VARIABLE_ROLL_AXIS_DISABLED = 42,
    FLOW_GLOBAL_VARIABLE_THRUST_AXIS_DISABLED = 43,
    FLOW_GLOBAL_VARIABLE_YAW_AXIS_DISABLED = 44,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_ZERO_LABEL = 45,
    FLOW_GLOBAL_VARIABLE_DETAILS_STEP_SIZE_NEG_LABEL = 46,
    FLOW_GLOBAL_VARIABLE_CALIBRATION_CURRENT_VALUE_LABEL = 47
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
extern const char *get_var_calibration_scr_instruction();
extern void set_var_calibration_scr_instruction(const char *value);
extern int32_t get_var_calibration_first_value();
extern void set_var_calibration_first_value(int32_t value);
extern int32_t get_var_calibration_second_value();
extern void set_var_calibration_second_value(int32_t value);
extern bool get_var_calibration_save_btn_disabled();
extern void set_var_calibration_save_btn_disabled(bool value);
extern bool get_var_calibration_spinner_hidden();
extern void set_var_calibration_spinner_hidden(bool value);
extern int32_t get_var_calibration_zero();
extern void set_var_calibration_zero(int32_t value);
extern const char *get_var_calibration_first_value_label();
extern void set_var_calibration_first_value_label(const char *value);
extern const char *get_var_calibration_second_value_label();
extern void set_var_calibration_second_value_label(const char *value);
extern const char *get_var_details_is_inferred_zero_label();
extern void set_var_details_is_inferred_zero_label(const char *value);
extern const char *get_var_details_is_symmetric_label();
extern void set_var_details_is_symmetric_label(const char *value);
extern const char *get_var_details_physical_max_label();
extern void set_var_details_physical_max_label(const char *value);
extern const char *get_var_details_physical_min_label();
extern void set_var_details_physical_min_label(const char *value);
extern const char *get_var_details_physical_range_label();
extern void set_var_details_physical_range_label(const char *value);
extern const char *get_var_details_logical_max_label();
extern void set_var_details_logical_max_label(const char *value);
extern const char *get_var_details_logical_min_label();
extern void set_var_details_logical_min_label(const char *value);
extern const char *get_var_details_logical_range_label();
extern void set_var_details_logical_range_label(const char *value);
extern const char *get_var_details_zero_label();
extern void set_var_details_zero_label(const char *value);
extern const char *get_var_details_step_size_pos_label();
extern void set_var_details_step_size_pos_label(const char *value);
extern const char *get_var_details_filter_alpha_label();
extern void set_var_details_filter_alpha_label(const char *value);
extern const char *get_var_details_msg_label();
extern void set_var_details_msg_label(const char *value);
extern bool get_var_details_msg_bool_value();
extern void set_var_details_msg_bool_value(bool value);
extern const char *get_var_details_msg_num_value();
extern void set_var_details_msg_num_value(const char *value);
extern bool get_var_details_msg_box_bool_hidden();
extern void set_var_details_msg_box_bool_hidden(bool value);
extern bool get_var_details_msg_box_num_hidden();
extern void set_var_details_msg_box_num_hidden(bool value);
extern bool get_var_details_stepper_is_enabled();
extern void set_var_details_stepper_is_enabled(bool value);
extern bool get_var_pitch_axis_disabled();
extern void set_var_pitch_axis_disabled(bool value);
extern bool get_var_roll_axis_disabled();
extern void set_var_roll_axis_disabled(bool value);
extern bool get_var_thrust_axis_disabled();
extern void set_var_thrust_axis_disabled(bool value);
extern bool get_var_yaw_axis_disabled();
extern void set_var_yaw_axis_disabled(bool value);
extern const char *get_var_calibration_zero_label();
extern void set_var_calibration_zero_label(const char *value);
extern const char *get_var_details_step_size_neg_label();
extern void set_var_details_step_size_neg_label(const char *value);
extern const char *get_var_calibration_current_value_label();
extern void set_var_calibration_current_value_label(const char *value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/