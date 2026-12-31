/*
 * vars.c
 *
 *  Created on: Dec 3, 2025
 *      Author: zuidec
 */

#include <string.h>
#include <stdio.h>
#include "nanoprintf.h"
#include "logger.h"
#include "vars.h"
#include "ui_types.h"
#include "screens.h"

#define LOG_PREFIX "[ui]"

#define AXIS_LABEL_LEN 16
/*
 *
 *  Const definitions
 *
 */
const char UART1_LABEL[6] = "UART1\0";
const char UART2_LABEL[6] = "UART2\0";
const char UART3_LABEL[6] = "UART3\0";
const char UART4_LABEL[6] = "UART4\0";
const char default_instruction[6] = "ERROR\0";
calibration_instructions_t pitch_instructions = {
    .step_one = "Push cyclic all the way forward\0",
    .step_two = "Push cyclic all the way back\0",
    .step_three = "Center the cyclic on the pitch axis\0",
    .complete = "Calibration complete\0",
};
calibration_instructions_t roll_instructions = {
    .step_one = "Push cyclic all the way left\0",
    .step_two = "Push cyclic all the way right\0",
    .step_three = "Center the cyclic on the roll axis\0",
    .complete = "Calibration complete\0",
};
calibration_instructions_t yaw_instructions = {
    .step_one = "Push right pedal all the way forward\0",
    .step_two = "Push left pedal all the way forward\0",
    .step_three = "Center the pedals\0",
    .complete = "Calibration complete\0",
};
calibration_instructions_t thrust_instructions = {
    .step_one = "Pull thrust all the way up\0",
    .step_two = "Push thrust all the way down\0",
    .step_three = "Keep thrust all the way down\0",
    .complete = "Calibration complete\0",
};

/*
 *
 *  Axis/main screen globals
 *
 */

axis_t selected_axis = axis_none;

volatile int32_t pitch_axis_value;
char pitch_axis_label_value[AXIS_LABEL_LEN] = {0};
bool pitch_is_connected = false;
bool pitch_axis_disabled = true;
extern axis_handle_t pitch;
ui_axis_handle_t pitch_ui;
const char* pitch_name = "pitch";

volatile int32_t roll_axis_value;
char roll_axis_label_value[AXIS_LABEL_LEN] = {0};
bool roll_is_connected = false;
bool roll_axis_disabled = true;
extern axis_handle_t roll;
ui_axis_handle_t roll_ui;
const char* roll_name = "roll";

volatile int32_t yaw_axis_value;
char yaw_axis_label_value[AXIS_LABEL_LEN] = {0};
bool yaw_is_connected = false;
bool yaw_axis_disabled = true;
extern axis_handle_t yaw;
ui_axis_handle_t yaw_ui;
const char* yaw_name = "yaw";

volatile int32_t thrust_axis_value;
char thrust_axis_label_value[AXIS_LABEL_LEN] = {0};
bool thrust_is_connected = false;
bool thrust_axis_disabled = true;
extern axis_handle_t thrust;
ui_axis_handle_t thrust_ui;
const char* thrust_name = "thrust";

/*
 *
 * Settings screen globals
 *
 */
bool log_bus_enabled = false;
bool log_uart_dropdown_enabled = false;
uart_dropdown_t log_bus_uart = {.label = UART2_LABEL,
                                .selected_uart = d_UART2};
uart_dropdown_t discostick_bus_uart = {.label = UART3_LABEL,
                                       .selected_uart = d_UART3};
/*
 *
 *  Calibration screen globals
 *
 */
const char* calibration_scr_instructions = (char*)&default_instruction;
bool calibration_save_btn_disabled = true;
bool calibration_spinner_hidden = false;
int32_t calibration_first_value = 0;
int32_t calibration_second_value = 0;
int32_t calibration_third_value = 0;
int32_t calibration_zero = 0;
char first_value_label[AXIS_LABEL_LEN] = "0\0";
char second_value_label[AXIS_LABEL_LEN] = "0\0";
char calibration_first_value_label[AXIS_LABEL_LEN] = {0};
char calibration_second_value_label[AXIS_LABEL_LEN] = {0};
char calibration_zero_label[AXIS_LABEL_LEN] = {0};
char calibration_current_value_label[AXIS_LABEL_LEN] = "0";

/*
 *
 *  Details screen globals
 *
 */

char details_is_inferred_zero_label[AXIS_LABEL_LEN] = "FALSE\0";
char details_is_symmetric_label[AXIS_LABEL_LEN] = "TRUE\0";
char details_physical_max_label[AXIS_LABEL_LEN] = "0\0";
char details_physical_min_label[AXIS_LABEL_LEN] = "0\0";
char details_physical_range_label[AXIS_LABEL_LEN] = "0\0";
char details_logical_max_label[AXIS_LABEL_LEN] = "0\0";
char details_logical_min_label[AXIS_LABEL_LEN] = "0\0";
char details_logical_range_label[AXIS_LABEL_LEN] = "0\0";
char details_zero_label[AXIS_LABEL_LEN] = "0\0";
char details_step_size_pos_label[AXIS_LABEL_LEN] = "0\0";
char details_step_size_neg_label[AXIS_LABEL_LEN] = "0\0";
char details_filter_alpha_label[AXIS_LABEL_LEN] = "0\0";
char details_msg_label[AXIS_LABEL_LEN] = "0\0";
char details_msg_num_value[AXIS_LABEL_LEN] = "0\0";
bool details_msg_bool_value = false;
bool details_msg_num_hidden = true;
bool details_msg_bool_hidden = true;
bool details_stepper_enabled = true;

/******************************************************************************
 *  Thrust axis get/set
 *****************************************************************************/
int32_t get_var_thrust_axis_value() {
    return thrust_axis_value;
}

void set_var_thrust_axis_value(int32_t value) {
    thrust_axis_value = value;
    thrust_ui.axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)npf_snprintf(buf, sizeof(buf), "%ld", value);
    set_var_thrust_axis_label_value(buf);
}

const char* get_var_thrust_axis_label_value() {
    return thrust_axis_label_value;
}

void set_var_thrust_axis_label_value(const char* value) {
    strncpy(thrust_axis_label_value, value,
            sizeof(thrust_axis_label_value) / sizeof(char));
    thrust_axis_label_value[sizeof(thrust_axis_label_value) / sizeof(char) - 1] =
        0;
}

bool get_var_thrust_is_connected() {
    return thrust_is_connected;
}

void set_var_thrust_is_connected(bool value) {
    thrust_is_connected = value;
}

bool get_var_thrust_axis_disabled() {
    return thrust_axis_disabled;
}

void set_var_thrust_axis_disabled(bool value) {
    thrust_axis_disabled = value;
}

/******************************************************************************
 *  Pitch axis get/set
 *****************************************************************************/
int32_t get_var_pitch_axis_value() {
    return pitch_axis_value;
}

void set_var_pitch_axis_value(int32_t value) {
    pitch_axis_value = value;
    pitch_ui.axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)npf_snprintf(buf, sizeof(buf), "%ld", value);
    set_var_pitch_axis_label_value(buf);
}

const char* get_var_pitch_axis_label_value() {
    return pitch_axis_label_value;
}

void set_var_pitch_axis_label_value(const char* value) {
    strncpy(pitch_axis_label_value, value,
            sizeof(pitch_axis_label_value) / sizeof(char));
    pitch_axis_label_value[sizeof(pitch_axis_label_value) / sizeof(char) - 1] =
        0;
}

bool get_var_pitch_is_connected() {
    return pitch_is_connected;
}

void set_var_pitch_is_connected(bool value) {
    pitch_is_connected = value;
}

bool get_var_pitch_axis_disabled() {
    return pitch_axis_disabled;
}

void set_var_pitch_axis_disabled(bool value) {
    pitch_axis_disabled = value;
}

/******************************************************************************
 *  Roll axis get/set
 *****************************************************************************/
int32_t get_var_roll_axis_value() {
    return roll_axis_value;
}

void set_var_roll_axis_value(int32_t value) {
    roll_axis_value = value;
    roll_ui.axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)npf_snprintf(buf, sizeof(buf), "%ld", value);
    set_var_roll_axis_label_value(buf);
}

const char* get_var_roll_axis_label_value() {
    return roll_axis_label_value;
}

void set_var_roll_axis_label_value(const char* value) {
    strncpy(roll_axis_label_value, value,
            sizeof(roll_axis_label_value) / sizeof(char));
    roll_axis_label_value[sizeof(roll_axis_label_value) / sizeof(char) - 1] = 0;
}

bool get_var_roll_is_connected() {
    return roll_is_connected;
}

void set_var_roll_is_connected(bool value) {
    roll_is_connected = value;
}

bool get_var_roll_axis_disabled() {
    return roll_axis_disabled;
}

void set_var_roll_axis_disabled(bool value) {
    roll_axis_disabled = value;
}

/******************************************************************************
 *  Yaw axis get/set
 *****************************************************************************/
int32_t get_var_yaw_axis_value() {
    return yaw_axis_value;
}

void set_var_yaw_axis_value(int32_t value) {
    yaw_axis_value = value;
    yaw_ui.axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)npf_snprintf(buf, sizeof(buf), "%ld", value);
    set_var_yaw_axis_label_value(buf);
}

const char* get_var_yaw_axis_label_value() {
    return yaw_axis_label_value;
}

void set_var_yaw_axis_label_value(const char* value) {
    strncpy(yaw_axis_label_value, value,
            sizeof(yaw_axis_label_value) / sizeof(char));
    yaw_axis_label_value[sizeof(yaw_axis_label_value) / sizeof(char) - 1] = 0;
}

bool get_var_yaw_is_connected() {
    return yaw_is_connected;
}

void set_var_yaw_is_connected(bool value) {
    yaw_is_connected = value;
}

bool get_var_yaw_axis_disabled() {
    return yaw_axis_disabled;
}

void set_var_yaw_axis_disabled(bool value) {
    yaw_axis_disabled = value;
}

/******************************************************************************
 *  Settings screen get/set
 *****************************************************************************/
uart_selector get_var_discostick_bus_uart() {

    uart_selector ret;
    switch(discostick_bus_uart.selected_uart) {

        case d_UART1:
            ret = uart_selector_UART1;
            break;
        case d_UART2:
            ret = uart_selector_UART2;
            break;
        case d_UART3:
            ret = uart_selector_UART3;
            break;
        case d_UART4:
            ret = uart_selector_UART4;
            break;
        default:
            ret = uart_selector_UART2;
            break;
    }
    return ret;
}

void set_var_discostick_bus_uart(uart_selector value) {
    switch(value) {
        case uart_selector_UART1:
            discostick_bus_uart.selected_uart = d_UART1;
            discostick_bus_uart.label = UART1_LABEL;
            break;
        case uart_selector_UART2:
            discostick_bus_uart.selected_uart = d_UART2;
            discostick_bus_uart.label = UART2_LABEL;
            break;
        case uart_selector_UART3:
            discostick_bus_uart.selected_uart = d_UART3;
            discostick_bus_uart.label = UART3_LABEL;
            break;
        case uart_selector_UART4:
            discostick_bus_uart.selected_uart = d_UART4;
            discostick_bus_uart.label = UART4_LABEL;
            break;
        default:
            break;
    }
}

uart_selector get_var_log_bus_uart() {
    uart_selector ret;
    switch(log_bus_uart.selected_uart) {

        case d_UART1:
            ret = uart_selector_UART1;
            break;
        case d_UART2:
            ret = uart_selector_UART2;
            break;
        case d_UART3:
            ret = uart_selector_UART3;
            break;
        case d_UART4:
            ret = uart_selector_UART4;
            break;
        default:
            ret = uart_selector_UART3;
            break;
    }
    return ret;
}

void set_var_log_bus_uart(uart_selector value) {
    switch(value) {
        case uart_selector_UART1:
            log_bus_uart.selected_uart = d_UART1;
            log_bus_uart.label = UART1_LABEL;
            break;
        case uart_selector_UART2:
            log_bus_uart.selected_uart = d_UART2;
            log_bus_uart.label = UART2_LABEL;
            break;
        case uart_selector_UART3:
            log_bus_uart.selected_uart = d_UART3;
            log_bus_uart.label = UART3_LABEL;
            break;
        case uart_selector_UART4:
            log_bus_uart.selected_uart = d_UART4;
            log_bus_uart.label = UART4_LABEL;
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

/******************************************************************************
 *  Calibration screen get/set
 *****************************************************************************/

const char* get_var_calibration_scr_instruction() {
    return calibration_scr_instructions;
}

void set_var_calibration_scr_instruction(const char* value) {
    calibration_scr_instructions = value;
}

int32_t get_var_calibration_first_value() {
    return calibration_first_value;
}

void set_var_calibration_first_value(int32_t value) {
    calibration_first_value = value;
    npf_snprintf(first_value_label, AXIS_LABEL_LEN, "%ld", value);
}

const char* get_var_calibration_first_value_label() {
    return first_value_label;
}

void set_var_calibration_first_value_label(const char* value) {
    npf_snprintf(first_value_label, AXIS_LABEL_LEN, "%s", value);
}

int32_t get_var_calibration_second_value() {
    return calibration_second_value;
}

void set_var_calibration_second_value(int32_t value) {
    calibration_second_value = value;
    npf_snprintf(second_value_label, AXIS_LABEL_LEN, "%ld", value);
}

const char* get_var_calibration_second_value_label() {
    return second_value_label;
}

void set_var_calibration_second_value_label(const char* value) {

    npf_snprintf(second_value_label, AXIS_LABEL_LEN, "%s", value);
}

int32_t get_var_calibration_zero() {
    return calibration_zero;
}

void set_var_calibration_zero(int32_t value) {
    calibration_zero = value;
    npf_snprintf(calibration_zero_label, AXIS_LABEL_LEN, "%ld", value);
}

const char* get_var_calibration_zero_label() {
    return calibration_zero_label;
}

void set_var_calibration_zero_label(const char* value) {

    npf_snprintf(calibration_zero_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_calibration_current_value_label() {
    return calibration_current_value_label;
}

void set_var_calibration_current_value_label(const char* value) {
    npf_snprintf(calibration_current_value_label, AXIS_LABEL_LEN, "%s", value);
}
bool get_var_calibration_save_btn_disabled() {
    return calibration_save_btn_disabled;
}

void set_var_calibration_save_btn_disabled(bool value) {
    calibration_save_btn_disabled = value;
}

bool get_var_calibration_spinner_hidden() {
    return calibration_spinner_hidden;
}

void set_var_calibration_spinner_hidden(bool value) {
    calibration_spinner_hidden = value;
}

axis_t get_var_selected_axis() {
    return selected_axis;
}

void set_var_selected_axis(axis_t value) {
    switch(value) {
        case axis_pitch:
            selected_axis = value;
            break;
        case axis_roll:
            selected_axis = value;
            break;
        case axis_yaw:
            selected_axis = value;
            break;
        case axis_thrust:
            selected_axis = value;
            break;
        default:
            selected_axis = axis_none;
            break;
    }
}

axis_handle_t* get_axis_handle(axis_t value) {

    axis_handle_t* ret;

    switch(value) {
        case axis_pitch:
            ret = &pitch;
            break;
        case axis_roll:
            ret = &roll;
            break;
        case axis_yaw:
            ret = &yaw;
            break;
        case axis_thrust:
            ret = &thrust;
            break;
        default:
            ret = NULL;
            break;
    }
    return ret;
}

ui_axis_handle_t* get_ui_axis_handle(axis_t value) {

    ui_axis_handle_t* ret;

    switch(value) {
        case axis_pitch:
            ret = &pitch_ui;
            break;
        case axis_roll:
            ret = &roll_ui;
            break;
        case axis_yaw:
            ret = &yaw_ui;
            break;
        case axis_thrust:
            ret = &thrust_ui;
            break;
        default:
            ret = NULL;
            break;
    }
    return ret;
}

void init_ui_axis_handle(axis_handle_t* handle, axis_t axis) {
    ui_axis_handle_t* ui_handle = get_ui_axis_handle(axis);
    switch(axis) {
        case axis_pitch:
            handle->axis = axis;
            ui_handle->axis = axis;
            ui_handle->axis_name = pitch_name;
            ui_handle->axis_value = 0;
            ui_handle->value_label = (char*)&default_instruction;
            ui_handle->instructions = &pitch_instructions;
            ui_handle->instructions->current_step = 0;
            ui_handle->instructions->step_one_len = strlen(ui_handle->instructions->step_one);
            ui_handle->instructions->step_two_len = strlen(ui_handle->instructions->step_two);
            ui_handle->instructions->step_three_len = strlen(ui_handle->instructions->complete);
            ui_handle->instructions->complete_len = strlen(ui_handle->instructions->complete);
            handle->is_connected = false;
            break;
        case axis_roll:
            handle->axis = axis;
            ui_handle->axis = axis;
            ui_handle->axis_name = roll_name;
            ui_handle->axis_value = 0;
            ui_handle->value_label = (char*)&default_instruction;
            ui_handle->instructions = &roll_instructions;
            ui_handle->instructions->current_step = 0;
            ui_handle->instructions->step_one_len = strlen(ui_handle->instructions->step_one);
            ui_handle->instructions->step_two_len = strlen(ui_handle->instructions->step_two);
            ui_handle->instructions->step_three_len = strlen(ui_handle->instructions->complete);
            ui_handle->instructions->complete_len = strlen(ui_handle->instructions->complete);
            ui_handle->is_connected = false;
            break;
        case axis_yaw:
            handle->axis = axis;
            ui_handle->axis = axis;
            ui_handle->axis_name = yaw_name;
            ui_handle->axis_value = 0;
            ui_handle->value_label = (char*)&default_instruction;
            ui_handle->instructions = &yaw_instructions;
            ui_handle->instructions->current_step = 0;
            ui_handle->instructions->step_one_len = strlen(ui_handle->instructions->step_one);
            ui_handle->instructions->step_two_len = strlen(ui_handle->instructions->step_two);
            ui_handle->instructions->step_three_len = strlen(ui_handle->instructions->complete);
            ui_handle->instructions->complete_len = strlen(ui_handle->instructions->complete);
            ui_handle->is_connected = false;
            break;
        case axis_thrust:
            handle->axis = axis;
            ui_handle->axis = axis;
            ui_handle->axis_name = thrust_name;
            ui_handle->axis_value = 0;
            ui_handle->value_label = (char*)&default_instruction;
            ui_handle->instructions = &thrust_instructions;
            ui_handle->instructions->current_step = 0;
            ui_handle->instructions->step_one_len = strlen(ui_handle->instructions->step_one);
            ui_handle->instructions->step_two_len = strlen(ui_handle->instructions->step_two);
            ui_handle->instructions->step_three_len = strlen(ui_handle->instructions->complete);
            ui_handle->instructions->complete_len = strlen(ui_handle->instructions->complete);
            ui_handle->is_connected = false;
            break;
        default:
            break;
    }
}
const char* get_var_details_is_inferred_zero_label() {
    return details_is_inferred_zero_label;
}

void set_var_details_is_inferred_zero_label(const char* value) {
    npf_snprintf(details_is_inferred_zero_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_is_symmetric_label() {
    return details_is_symmetric_label;
}

void set_var_details_is_symmetric_label(const char* value) {
    npf_snprintf(details_is_symmetric_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_physical_max_label() {
    return details_physical_max_label;
}

void set_var_details_physical_max_label(const char* value) {
    npf_snprintf(details_physical_max_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_physical_min_label() {
    return details_physical_min_label;
}

void set_var_details_physical_min_label(const char* value) {
    npf_snprintf(details_physical_min_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_physical_range_label() {
    return details_physical_range_label;
}

void set_var_details_physical_range_label(const char* value) {
    npf_snprintf(details_physical_range_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_logical_max_label() {
    return details_logical_max_label;
}

void set_var_details_logical_max_label(const char* value) {
    npf_snprintf(details_logical_max_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_logical_min_label() {
    return details_logical_min_label;
}

void set_var_details_logical_min_label(const char* value) {
    npf_snprintf(details_logical_min_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_logical_range_label() {
    return details_logical_range_label;
}

void set_var_details_logical_range_label(const char* value) {
    npf_snprintf(details_logical_range_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_zero_label() {
    return details_zero_label;
}

void set_var_details_zero_label(const char* value) {
    npf_snprintf(details_zero_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_step_size_pos_label() {
    return details_step_size_pos_label;
}

void set_var_details_step_size_pos_label(const char* value) {
    npf_snprintf(details_step_size_pos_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_step_size_neg_label() {
    return details_step_size_neg_label;
}

void set_var_details_step_size_neg_label(const char* value) {
    npf_snprintf(details_step_size_neg_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_filter_alpha_label() {
    return details_filter_alpha_label;
}

void set_var_details_filter_alpha_label(const char* value) {
    npf_snprintf(details_filter_alpha_label, AXIS_LABEL_LEN, "%s", value);
}

const char* get_var_details_msg_label() {
    return details_msg_label;
}

void set_var_details_msg_label(const char* value) {
    npf_snprintf(details_msg_label, AXIS_LABEL_LEN, "%s", value);
}

bool get_var_details_msg_bool_value() {
    return details_msg_bool_value;
}

void set_var_details_msg_bool_value(bool value) {
    details_msg_bool_value = value;
}

const char* get_var_details_msg_num_value() {
    return details_msg_num_value;
}

void set_var_details_msg_num_value(const char* value) {
    npf_snprintf(details_msg_num_value, AXIS_LABEL_LEN, "%s", value);
}

bool get_var_details_msg_box_bool_hidden() {
    return details_msg_bool_hidden;
}

void set_var_details_msg_box_bool_hidden(bool value) {
    details_msg_bool_hidden = value;
}

bool get_var_details_msg_box_num_hidden() {
    return details_msg_num_hidden;
}

void set_var_details_msg_box_num_hidden(bool value) {
    details_msg_num_hidden = value;
}

bool get_var_details_stepper_is_enabled() {
    return details_stepper_enabled;
}

void set_var_details_stepper_is_enabled(bool value) {
    details_stepper_enabled = value;
}

static void update_zero_button(const axis_handle_t* handle) {
    bool disabled = handle->calibration.is_inferred_zero;
    lv_obj_set_state(lv_obj_get_parent(objects.d_zero_label), LV_STATE_DISABLED, disabled);
    lv_obj_set_state(objects.d_zero_label, LV_STATE_DISABLED, disabled);
}

void set_vars_details_preload(axis_handle_t* handle) {
    if(handle == NULL) {
        log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
        return;
    }
    npf_snprintf(details_physical_max_label, AXIS_LABEL_LEN, "%d", handle->calibration.physical_max);
    npf_snprintf(details_physical_min_label, AXIS_LABEL_LEN, "%d", handle->calibration.physical_min);
    npf_snprintf(details_physical_range_label, AXIS_LABEL_LEN, "%d", handle->calibration.physical_range);
    npf_snprintf(details_logical_max_label, AXIS_LABEL_LEN, "%d", handle->calibration.logical_max);
    npf_snprintf(details_logical_min_label, AXIS_LABEL_LEN, "%d", handle->calibration.logical_min);
    npf_snprintf(details_logical_range_label, AXIS_LABEL_LEN, "%d", handle->calibration.logical_range);
    npf_snprintf(details_zero_label, AXIS_LABEL_LEN, "%d", handle->calibration.zero);
    npf_snprintf(details_filter_alpha_label, AXIS_LABEL_LEN, "%f", handle->calibration.alpha);
    npf_snprintf(details_step_size_pos_label, AXIS_LABEL_LEN, "%f", handle->calibration.step_size_pos);
    npf_snprintf(details_step_size_neg_label, AXIS_LABEL_LEN, "%f", handle->calibration.step_size_neg);

    npf_snprintf(details_is_symmetric_label, AXIS_LABEL_LEN, "%s", handle->calibration.is_symmetric ? "TRUE\0" : "FALSE\0");
    npf_snprintf(details_is_inferred_zero_label, AXIS_LABEL_LEN, "%s", handle->calibration.is_inferred_zero ? "TRUE\0" : "FALSE\0");
    details_stepper_enabled = handle->motor.master_enable;
    update_zero_button(handle);
}

void set_vars_details_unload(void) {
    memset(details_physical_max_label, 0, AXIS_LABEL_LEN);
    memset(details_physical_min_label, 0, AXIS_LABEL_LEN);
    memset(details_physical_range_label, 0, AXIS_LABEL_LEN);
    memset(details_logical_max_label, 0, AXIS_LABEL_LEN);
    memset(details_logical_min_label, 0, AXIS_LABEL_LEN);
    memset(details_logical_range_label, 0, AXIS_LABEL_LEN);
    memset(details_zero_label, 0, AXIS_LABEL_LEN);
    memset(details_filter_alpha_label, 0, AXIS_LABEL_LEN);
    memset(details_is_symmetric_label, 0, AXIS_LABEL_LEN);
    memset(details_is_inferred_zero_label, 0, AXIS_LABEL_LEN);
    memset(details_step_size_pos_label, 0, AXIS_LABEL_LEN);
    memset(details_step_size_neg_label, 0, AXIS_LABEL_LEN);
}

void update_vars_details(axis_handle_t* handle) {
    if(handle == NULL) {
        log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
        return;
    }
    npf_snprintf(details_physical_max_label, AXIS_LABEL_LEN, "%d", handle->calibration.physical_max);
    npf_snprintf(details_physical_min_label, AXIS_LABEL_LEN, "%d", handle->calibration.physical_min);
    npf_snprintf(details_physical_range_label, AXIS_LABEL_LEN, "%d", handle->calibration.physical_range);
    npf_snprintf(details_logical_max_label, AXIS_LABEL_LEN, "%d", handle->calibration.logical_max);
    npf_snprintf(details_logical_min_label, AXIS_LABEL_LEN, "%d", handle->calibration.logical_min);
    npf_snprintf(details_logical_range_label, AXIS_LABEL_LEN, "%d", handle->calibration.logical_range);
    npf_snprintf(details_zero_label, AXIS_LABEL_LEN, "%d", handle->calibration.zero);
    npf_snprintf(details_filter_alpha_label, AXIS_LABEL_LEN, "%f", handle->calibration.alpha);
    npf_snprintf(details_step_size_pos_label, AXIS_LABEL_LEN, "%f", handle->calibration.step_size_pos);
    npf_snprintf(details_step_size_neg_label, AXIS_LABEL_LEN, "%f", handle->calibration.step_size_neg);

    npf_snprintf(details_is_symmetric_label, AXIS_LABEL_LEN, "%s", handle->calibration.is_symmetric ? "TRUE\0" : "FALSE\0");
    npf_snprintf(details_is_inferred_zero_label, AXIS_LABEL_LEN, "%s", handle->calibration.is_inferred_zero ? "TRUE\0" : "FALSE\0");
    details_stepper_enabled = handle->motor.master_enable;
    update_zero_button(handle);
}
