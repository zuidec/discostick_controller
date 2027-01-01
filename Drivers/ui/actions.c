#include <stdlib.h>
#include <string.h>
#include "ui.h"
#include "actions.h"
#include "vars.h"
#include "ui_types.h"
#include "nanoprintf.h"
#include "logger.h"
#include "axis_control.h"
#include "comms.h"
#include "screens.h"
#include "lvgl/lvgl.h"

#define LOG_PREFIX "[ui]"
/*
 *
 *  Load screen actions
 *
 */

void action_load_screen_settings(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        loadScreen(SCREEN_ID_SETTINGS);
        set_var_log_uart_dropdown_enabled(get_var_log_bus_enabled() ? false : true);
    }
    else if(event == LV_EVENT_SCREEN_LOADED) {
        set_var_log_uart_dropdown_enabled(get_var_log_bus_enabled() ? false : true);
    }
}

void action_load_screen_main(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        loadScreen(SCREEN_ID_MAIN);
    }
}

/*
 *
 *  Main screen actions
 *
 */

#define AXIS_LINE_LENGTH    (int32_t)(230)
#define CYCLIC_BOX_WIDTH    (int32_t)(20)
#define CYCLIC_BOX_X_BASE   (int32_t)(153)
#define CYCLIC_BOX_Y_BASE   (int32_t)(170)
#define CALIBRATION_TIMEOUT (250)

const float cyc_box_step_size = (AXIS_LINE_LENGTH - CYCLIC_BOX_WIDTH) / 2048.0f;

static bool calibration_active = false;
static bool calibration_saving = false;
static uint32_t last_raw_time = 0;

static void calibration_preload(axis_t cur_axis) {
    ui_axis_handle_t* handle = get_ui_axis_handle(cur_axis);
    if(handle == NULL) {
        log_error("%sui_axis_handle_t pointer is NULL!", LOG_PREFIX);
        return;
    }
    set_var_calibration_save_btn_disabled(true);
    set_var_selected_axis(cur_axis);
    handle->instructions->current_step = 0;
    set_var_calibration_scr_instruction(handle->instructions->step_one);
    set_var_calibration_current_value_label("0");
    lv_label_set_text(objects.cal_next_btn, "-- next");
    set_var_calibration_first_value(0);
    set_var_calibration_second_value(0);
    set_var_calibration_zero(0);
    calibration_active = true;
    calibration_saving = false;
    last_raw_time = 0;
}

static void details_preload(axis_t cur_axis) {
    axis_handle_t* handle = get_axis_handle(cur_axis);
    if(handle == NULL) {
        log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
        return;
    }
    set_var_selected_axis(cur_axis);
    set_vars_details_preload(handle);
}

static bool send_calibration(const axis_handle_t* handle, axis_calibration_factors_t* new_cal)   {
    recalculate_calibration(new_cal);
    if(new_cal->physical_range == 0 || !verify_calibration(new_cal)) {
        log_error("%sCalibration is invalid, not sent", LOG_PREFIX);
        return false;
    }
    axis_handle_t newhandle = *handle;
    newhandle.calibration = *new_cal;
    upload_calibration_factors(&newhandle);
    return true;
}

void action_update_cyclic_box(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    (void)event;
    // if(event==LV_EVENT_INSERT)   {
    int32_t x_val = CYCLIC_BOX_X_BASE;
    int32_t y_val = CYCLIC_BOX_Y_BASE;
    if(get_var_pitch_is_connected()) {
        y_val = CYCLIC_BOX_Y_BASE + (int32_t)(get_var_pitch_axis_value() * cyc_box_step_size);
    }
    if(get_var_roll_is_connected()) {
        x_val = CYCLIC_BOX_X_BASE + (int32_t)(get_var_roll_axis_value() * cyc_box_step_size);
    }
    lv_obj_set_pos(objects.cyclic_box, x_val, y_val);
    //}
}

void action_pitch_calibrate_axis(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        calibration_preload(axis_pitch);
        loadScreen(SCREEN_ID_CALIBRATION);
    }
}

void action_pitch_show_details(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        details_preload(axis_pitch);
        loadScreen(SCREEN_ID_DETAILS);
    }
}

void action_roll_calibrate_axis(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        calibration_preload(axis_roll);
        loadScreen(SCREEN_ID_CALIBRATION);
    }
}

void action_roll_show_details(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        details_preload(axis_roll);
        loadScreen(SCREEN_ID_DETAILS);
    }
}

void action_yaw_calibrate_axis(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        calibration_preload(axis_yaw);
        loadScreen(SCREEN_ID_CALIBRATION);
    }
}

void action_yaw_show_details(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        details_preload(axis_yaw);
        loadScreen(SCREEN_ID_DETAILS);
    }
}

void action_thrust_calibrate_axis(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        calibration_preload(axis_thrust);
        loadScreen(SCREEN_ID_CALIBRATION);
    }
}

void action_thrust_show_details(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        details_preload(axis_thrust);
        loadScreen(SCREEN_ID_DETAILS);
    }
}

/*
 *
 *  Settings screen actions
 *
 */

void action_discostick_uart_update(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_VALUE_CHANGED) {
        int32_t cur_val = lv_dropdown_get_selected(objects.discostick_bus_dropdown);
        set_var_discostick_bus_uart(cur_val);
    }
}

void action_log_uart_update(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_VALUE_CHANGED) {
        if(event == LV_EVENT_VALUE_CHANGED) {
            int32_t cur_val = lv_dropdown_get_selected(objects.log_bus_dropdown);
            set_var_log_bus_uart(cur_val);
        }
    }
}

void action_log_uart_switch_toggled(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_VALUE_CHANGED) {
    }
}

void action_system_reboot(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        log_info("%sSystem will reboot now!", LOG_PREFIX);
        NVIC_SystemReset();
    }
}
/*
 *
 *  Calibration screen actions
 *
 */

const char* null_axis = "Axis handle ptr is null!\0";
void action_calibration_next(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_t cur_axis = get_var_selected_axis();
        axis_handle_t* cur_handle = get_axis_handle(cur_axis);
        ui_axis_handle_t* ui_handle = get_ui_axis_handle(cur_axis);

        if(cur_handle == NULL || ui_handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            set_var_calibration_scr_instruction(null_axis);
            return;
        }
        if(ui_handle->instructions->current_step < 3 && HAL_GetTick() - last_raw_time >= CALIBRATION_TIMEOUT) {
            return;
        }
        if(ui_handle->instructions->current_step == 0) {
            ui_handle->instructions->current_step = 1;
            set_var_calibration_scr_instruction(ui_handle->instructions->step_two);
        }
        else if(ui_handle->instructions->current_step == 1) {
            ui_handle->instructions->current_step = 2;
            set_var_calibration_scr_instruction(ui_handle->instructions->step_three);
        }
        else if(ui_handle->instructions->current_step == 2) {
            ui_handle->instructions->current_step = 3;
            set_var_calibration_scr_instruction(ui_handle->instructions->complete);
            set_var_calibration_save_btn_disabled(false);
            lv_label_set_text(objects.cal_next_btn, "-- reset");
        }
        else if(!calibration_saving) {
            calibration_preload(cur_axis);
        }
    }
}

void action_calibration_save(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        axis_calibration_factors_t new_cal = handle->calibration;
        new_cal.physical_max = get_var_calibration_first_value();
        new_cal.physical_min = get_var_calibration_second_value();
        new_cal.zero = get_var_calibration_zero();
        new_cal.is_inferred_zero = !new_cal.is_symmetric;// use the captured center on two-way axes
        if(false == send_calibration(handle, &new_cal)) {
            set_var_calibration_scr_instruction("Invalid calibration, press reset");
            return;
        }
        calibration_active = false;
        calibration_saving = true;
        set_var_calibration_save_btn_disabled(true);
        set_var_calibration_scr_instruction("Saving...");
    }
}

void calibration_save_result(bool saved)    {
    if(!calibration_saving)    {
        return;     // user already left the screen
    }
    calibration_saving = false;
    set_var_calibration_scr_instruction(saved ? "Calibration saved" : "Save failed, press save to retry");
    set_var_calibration_save_btn_disabled(saved);
}
void action_calibration_back(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        set_var_selected_axis(axis_none);
        set_var_calibration_first_value(0);
        set_var_calibration_second_value(0);
        set_var_calibration_zero(0);
        calibration_active = false;
        calibration_saving = false;
        loadScreen(SCREEN_ID_MAIN);
    }
}

bool calibration_is_active(void) {
    return calibration_active;
}

void calibration_raw_received(axis_t axis, uint16_t raw) {
    if(!calibration_active || axis != get_var_selected_axis()) {
        return;
    }
    last_raw_time = HAL_GetTick();
    switch(get_ui_axis_handle(axis)->instructions->current_step) {
        case 0:
            set_var_calibration_first_value(raw);
            break;
        case 1:
            set_var_calibration_second_value(raw);
            break;
        case 2:
            set_var_calibration_zero(raw);
            break;
        default:
            break;
    }
    char buf[16] = {0};
    npf_snprintf(buf, sizeof(buf), "%u", raw);
    set_var_calibration_current_value_label(buf);
}

/*
 *
 *  Details screen actions
 *
 */

void action_details_back(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        set_vars_details_unload();
        set_var_selected_axis(axis_none);
        loadScreen(SCREEN_ID_MAIN);
    }
}

void action_details_msg_box_cancel(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event != LV_EVENT_CANCEL) {
        return;
    }

    set_var_details_msg_label("\0");
    if(false == get_var_details_msg_box_bool_hidden()) {
        set_var_details_msg_box_bool_hidden(true);
    }
    else if(false == get_var_details_msg_box_num_hidden()) {
        set_var_details_msg_num_value("\0");
        set_var_details_msg_box_num_hidden(true);
    }
}

void action_details_msg_box_submit(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event != LV_EVENT_READY) {
        return;
    }
    axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
    ui_axis_handle_t* ui_handle = get_ui_axis_handle(get_var_selected_axis());
    if(handle == NULL || ui_handle == NULL) {
        log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
        return;
    }

    bool changed = true;
    if(false == get_var_details_msg_box_num_hidden()) {
        const char* curval = get_var_details_msg_num_value();
        axis_calibration_factors_t new_cal = handle->calibration;
        long newval = strtol(curval, NULL, 10);

        if(0 == strncmp(get_var_details_msg_label(), "filter_alpha\0", 16)) {
            new_cal.alpha = strtof(curval, NULL);
            log_info("%sSet new %s filter_alpha: %f", LOG_PREFIX, ui_handle->axis_name, new_cal.alpha);
        }
        else if(newval > 4095 || newval < 0)    {
            log_warning("%sSuggested parameter is out of bounds, ignoring", LOG_PREFIX);
            changed = false;
        }
        else if(0 == strncmp(get_var_details_msg_label(), "physical_max\0", 16)) {
            new_cal.physical_max = newval;
            log_info("%sSet new %s physical_max: %d", LOG_PREFIX, ui_handle->axis_name, new_cal.physical_max);
        }
        else if(0 == strncmp(get_var_details_msg_label(), "physical_min\0", 16)) {
            new_cal.physical_min = newval;
            log_info("%sSet new %s physical_min: %d", LOG_PREFIX, ui_handle->axis_name, new_cal.physical_min);
        }
        else if(0 == strncmp(get_var_details_msg_label(), "zero\0", 16)) {
            new_cal.zero = newval;
            log_info("%sSet new %s zero: %d", LOG_PREFIX, ui_handle->axis_name, new_cal.zero);
        }
        else    {
            changed = false;
        }

        if(changed) {
            send_calibration(handle, &new_cal);
        }
        set_var_details_msg_num_value("\0");
        set_var_details_msg_box_num_hidden(true);
    }
    set_var_details_msg_label(" \0");
}

void action_details_set_physical_max(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        set_var_details_msg_label("physical_max\0");
        char temp[16] = {0};
        npf_snprintf(temp, 16, "%d", handle->calibration.physical_max);
        set_var_details_msg_num_value(temp);
        set_var_details_msg_box_num_hidden(false);
    }
}

void action_details_set_physical_min(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        set_var_details_msg_label("physical_min\0");
        char temp[16] = {0};
        npf_snprintf(temp, 16, "%d", handle->calibration.physical_min);
        set_var_details_msg_num_value(temp);
        set_var_details_msg_box_num_hidden(false);
    }
}

void action_details_set_zero(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        set_var_details_msg_label("zero\0");
        char temp[16] = {0};
        npf_snprintf(temp, 16, "%d", handle->calibration.zero);
        set_var_details_msg_num_value(temp);
        set_var_details_msg_box_num_hidden(false);
    }
}

void action_details_set_inferred_zero(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        set_var_details_msg_label("is_inferred_zero\0");
        set_var_details_msg_bool_value(handle->calibration.is_inferred_zero);
        set_var_details_msg_box_bool_hidden(false);
    }
}

void action_details_set_symmetric(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        set_var_details_msg_label("is_symmetric\0");
        set_var_details_msg_box_bool_hidden(false);
    }
}

void action_details_set_alpha(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        set_var_details_msg_label("filter_alpha\0");
        char temp[16] = {0};
        npf_snprintf(temp, 16, "%f", handle->calibration.alpha);
        set_var_details_msg_num_value(temp);
        set_var_details_msg_box_num_hidden(false);
    }
}

void action_details_set_stepper(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_VALUE_CHANGED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        ui_axis_handle_t* ui_handle = get_ui_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        bool enable = lv_obj_has_state(lv_event_get_target_obj(e), LV_STATE_CHECKED);
        log_info("%s%s %s stepper...", LOG_PREFIX, enable ? "Enabling" : "Disabling", ui_handle->axis_name);
        send_stepper_command(handle->axis, enable);
    }
}

void action_details_msg_box_false(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        ui_axis_handle_t* ui_handle = get_ui_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        handle->calibration.is_symmetric = false;
        recalculate_calibration(&handle->calibration);
        update_vars_details(handle);
        set_var_details_msg_box_bool_hidden(true);
        set_var_details_msg_label(" \0");
        log_info("%sSet %s is_symmetric to false", LOG_PREFIX, ui_handle->axis_name);
    }
}

void action_details_msg_box_true(lv_event_t* e) {
    lv_event_code_t event = lv_event_get_code(e);
    if(event == LV_EVENT_PRESSED) {
        axis_handle_t* handle = get_axis_handle(get_var_selected_axis());
        ui_axis_handle_t* ui_handle = get_ui_axis_handle(get_var_selected_axis());
        if(handle == NULL) {
            log_error("%saxis_handle_t pointer is NULL!", LOG_PREFIX);
            return;
        }
        handle->calibration.is_symmetric = true;
        recalculate_calibration(&handle->calibration);
        update_vars_details(handle);
        set_var_details_msg_box_bool_hidden(true);
        set_var_details_msg_label(" \0");
        log_info("%sSet %s is_symmetric to true", LOG_PREFIX, ui_handle->axis_name);
    }
}
