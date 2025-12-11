#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;
lv_obj_t *tick_value_change_obj;
uint32_t active_theme_index = 0;

static void event_handler_cb_main_thrust_slider(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_slider_get_value(ta);
            set_var_thrust_axis_value(value);
        }
    }
}

static void event_handler_cb_main_thrust_cal_btn(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_yaw_slider(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_slider_get_value(ta);
            set_var_yaw_axis_value(value);
        }
    }
}

static void event_handler_cb_main_yaw_cal_btn(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_roll_slider(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_slider_get_value(ta);
            set_var_roll_axis_value(value);
        }
    }
}

static void event_handler_cb_main_roll_cal_btn(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_pitch_slider(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_slider_get_value(ta);
            set_var_pitch_axis_value(value);
        }
    }
}

static void event_handler_cb_main_pitch_cal_btn(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_settings_discostick_bus_dropdown(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_dropdown_get_selected(ta);
            set_var_discostick_bus_uart(value);
        }
    }
}

static void event_handler_cb_settings_log_bus_dropdown(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_dropdown_get_selected(ta);
            set_var_log_bus_uart(value);
        }
    }
}

static void event_handler_cb_settings_log_bus_enable_switch(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_log_bus_enabled(value);
        }
    }
}

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff15171a), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // thrust_slider
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.thrust_slider = obj;
            lv_obj_set_pos(obj, 120, 260);
            lv_obj_set_size(obj, 200, 15);
            lv_slider_set_range(obj, 0, 2047);
            lv_obj_add_event_cb(obj, event_handler_cb_main_thrust_slider, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff3b7643), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // thrust_axis_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.thrust_axis_label = obj;
            lv_obj_set_pos(obj, 20, 259);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Collective");
        }
        {
            // thrust_cal_btn
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.thrust_cal_btn = obj;
            lv_obj_set_pos(obj, 350, 255);
            lv_obj_set_size(obj, 100, 25);
            lv_obj_add_event_cb(obj, event_handler_cb_main_thrust_cal_btn, LV_EVENT_ALL, 0);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj0 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Calibrate");
                }
            }
        }
        {
            // yaw_axis_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.yaw_axis_label = obj;
            lv_obj_set_pos(obj, 41, 199);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Yaw");
        }
        {
            // yaw_slider
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.yaw_slider = obj;
            lv_obj_set_pos(obj, 120, 200);
            lv_obj_set_size(obj, 200, 15);
            lv_slider_set_range(obj, -1023, 1023);
            lv_slider_set_mode(obj, LV_SLIDER_MODE_SYMMETRICAL);
            lv_obj_add_event_cb(obj, event_handler_cb_main_yaw_slider, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff3b7643), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // yaw_cal_btn
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.yaw_cal_btn = obj;
            lv_obj_set_pos(obj, 350, 195);
            lv_obj_set_size(obj, 100, 25);
            lv_obj_add_event_cb(obj, event_handler_cb_main_yaw_cal_btn, LV_EVENT_ALL, 0);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj1 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Calibrate");
                }
            }
        }
        {
            // roll_axis_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.roll_axis_label = obj;
            lv_obj_set_pos(obj, 42, 139);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Roll");
        }
        {
            // roll_slider
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.roll_slider = obj;
            lv_obj_set_pos(obj, 120, 140);
            lv_obj_set_size(obj, 200, 15);
            lv_slider_set_range(obj, -1023, 1023);
            lv_slider_set_mode(obj, LV_SLIDER_MODE_SYMMETRICAL);
            lv_obj_add_event_cb(obj, event_handler_cb_main_roll_slider, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff3b7643), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // roll_cal_btn
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.roll_cal_btn = obj;
            lv_obj_set_pos(obj, 350, 135);
            lv_obj_set_size(obj, 100, 25);
            lv_obj_add_event_cb(obj, event_handler_cb_main_roll_cal_btn, LV_EVENT_ALL, 0);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj2 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Calibrate");
                }
            }
        }
        {
            // pitch_axis_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.pitch_axis_label = obj;
            lv_obj_set_pos(obj, 37, 79);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Pitch");
        }
        {
            // pitch_slider
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.pitch_slider = obj;
            lv_obj_set_pos(obj, 120, 80);
            lv_obj_set_size(obj, 200, 15);
            lv_slider_set_range(obj, -1023, 1023);
            lv_slider_set_mode(obj, LV_SLIDER_MODE_SYMMETRICAL);
            lv_obj_add_event_cb(obj, event_handler_cb_main_pitch_slider, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff3b7643), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // pitch_cal_btn
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.pitch_cal_btn = obj;
            lv_obj_set_pos(obj, 350, 75);
            lv_obj_set_size(obj, 100, 25);
            lv_obj_add_event_cb(obj, action_pitch_calibrate_axis, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_pitch_cal_btn, LV_EVENT_ALL, 0);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            add_style_discostick_button(obj);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj3 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Calibrate");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj4 = obj;
            lv_obj_set_pos(obj, 0, -57);
            lv_obj_set_size(obj, 480, 115);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff212121), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff0e160d), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // settings_btn
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.settings_btn = obj;
                    lv_obj_set_pos(obj, 416, 51);
                    lv_obj_set_size(obj, 32, 32);
                    lv_obj_add_event_cb(obj, action_load_screen_settings, LV_EVENT_PRESSED, (void *)0);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_image_src(obj, &img_icon_gear, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_image_recolor(obj, lv_color_hex(0xffa3c890), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_image_recolor_opa(obj, 999, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // main_screen_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.main_screen_label = obj;
                    lv_obj_set_pos(obj, 17, 56);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffd9ffd7), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Discostick Controller");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            lv_obj_set_pos(obj, 120, 75);
            lv_obj_set_size(obj, 200, 229);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // roll_axis_value_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.roll_axis_value_label = obj;
                    lv_obj_set_pos(obj, 0, 88);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // pitch_axis_value_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.pitch_axis_value_label = obj;
                    lv_obj_set_pos(obj, 0, 28);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // yaw_axis_value_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.yaw_axis_value_label = obj;
                    lv_obj_set_pos(obj, 0, 148);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // thrust_axis_value_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.thrust_axis_value_label = obj;
                    lv_obj_set_pos(obj, 0, 208);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_AUTO, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    {
        bool new_val = get_var_thrust_is_connected();
        bool cur_val = lv_obj_has_state(objects.thrust_slider, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_slider;
            if (new_val) lv_obj_add_state(objects.thrust_slider, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.thrust_slider, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_thrust_axis_value();
        int32_t cur_val = lv_slider_get_value(objects.thrust_slider);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_slider;
            lv_slider_set_value(objects.thrust_slider, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_is_connected();
        bool cur_val = lv_obj_has_state(objects.thrust_cal_btn, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_cal_btn;
            if (new_val) lv_obj_add_state(objects.thrust_cal_btn, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.thrust_cal_btn, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_is_connected();
        bool cur_val = lv_obj_has_state(objects.yaw_slider, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.yaw_slider;
            if (new_val) lv_obj_add_state(objects.yaw_slider, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.yaw_slider, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_yaw_axis_value();
        int32_t cur_val = lv_slider_get_value(objects.yaw_slider);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.yaw_slider;
            lv_slider_set_value(objects.yaw_slider, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_is_connected();
        bool cur_val = lv_obj_has_state(objects.yaw_cal_btn, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.yaw_cal_btn;
            if (new_val) lv_obj_add_state(objects.yaw_cal_btn, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.yaw_cal_btn, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_is_connected();
        bool cur_val = lv_obj_has_state(objects.roll_slider, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.roll_slider;
            if (new_val) lv_obj_add_state(objects.roll_slider, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.roll_slider, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_roll_axis_value();
        int32_t cur_val = lv_slider_get_value(objects.roll_slider);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.roll_slider;
            lv_slider_set_value(objects.roll_slider, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_is_connected();
        bool cur_val = lv_obj_has_state(objects.roll_cal_btn, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.roll_cal_btn;
            if (new_val) lv_obj_add_state(objects.roll_cal_btn, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.roll_cal_btn, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_is_connected();
        bool cur_val = lv_obj_has_state(objects.pitch_slider, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pitch_slider;
            if (new_val) lv_obj_add_state(objects.pitch_slider, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.pitch_slider, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_pitch_axis_value();
        int32_t cur_val = lv_slider_get_value(objects.pitch_slider);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pitch_slider;
            lv_slider_set_value(objects.pitch_slider, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_is_connected();
        bool cur_val = lv_obj_has_state(objects.pitch_cal_btn, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pitch_cal_btn;
            if (new_val) lv_obj_add_state(objects.pitch_cal_btn, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.pitch_cal_btn, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_roll_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.roll_axis_value_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.roll_axis_value_label;
            lv_label_set_text(objects.roll_axis_value_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_pitch_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.pitch_axis_value_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.pitch_axis_value_label;
            lv_label_set_text(objects.pitch_axis_value_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_yaw_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.yaw_axis_value_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.yaw_axis_value_label;
            lv_label_set_text(objects.yaw_axis_value_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_thrust_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.thrust_axis_value_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.thrust_axis_value_label;
            lv_label_set_text(objects.thrust_axis_value_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_settings() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.settings = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj5 = obj;
            lv_obj_set_pos(obj, 0, -56);
            lv_obj_set_size(obj, 480, 115);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff252725), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // settings_return_btn
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.settings_return_btn = obj;
                    lv_obj_set_pos(obj, 416, 51);
                    lv_obj_set_size(obj, 32, 32);
                    lv_obj_add_event_cb(obj, action_load_screen_main, LV_EVENT_PRESSED, (void *)0);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_image_src(obj, &img_icon_backarrow, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_image_recolor(obj, lv_color_hex(0xffa3c890), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_image_recolor_opa(obj, 999, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // main_screen_label_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.main_screen_label_1 = obj;
                    lv_obj_set_pos(obj, 17, 56);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffd9ffd7), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Settings");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 73);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_discostick_label(obj);
            lv_label_set_text(obj, "Connection to Discostick flight controls");
        }
        {
            // discostick_bus_dropdown
            lv_obj_t *obj = lv_dropdown_create(parent_obj);
            objects.discostick_bus_dropdown = obj;
            lv_obj_set_pos(obj, 366, 68);
            lv_obj_set_size(obj, 100, 25);
            lv_dropdown_set_options(obj, "UART1\nUART2\nUART3\nUART4");
            lv_obj_add_event_cb(obj, action_discostick_uart_update, LV_EVENT_VALUE_CHANGED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_settings_discostick_bus_dropdown, LV_EVENT_ALL, 0);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            add_style_discostick_dropdown(obj);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 113);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_discostick_label(obj);
            lv_label_set_text(obj, "Log UART enable");
        }
        {
            // log_bus_dropdown
            lv_obj_t *obj = lv_dropdown_create(parent_obj);
            objects.log_bus_dropdown = obj;
            lv_obj_set_pos(obj, 366, 108);
            lv_obj_set_size(obj, 100, 25);
            lv_dropdown_set_options(obj, "UART1\nUART2\nUART3\nUART4");
            lv_obj_add_event_cb(obj, action_log_uart_update, LV_EVENT_VALUE_CHANGED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_settings_log_bus_dropdown, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            add_style_discostick_dropdown(obj);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff494949), LV_PART_MAIN | LV_STATE_DISABLED);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff59705c), LV_PART_MAIN | LV_STATE_DISABLED);
        }
        {
            // log_bus_enable_switch
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.log_bus_enable_switch = obj;
            lv_obj_set_pos(obj, 283, 111);
            lv_obj_set_size(obj, 40, 20);
            lv_obj_add_event_cb(obj, event_handler_cb_settings_log_bus_enable_switch, LV_EVENT_ALL, 0);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff52ba4f), LV_PART_INDICATOR | LV_STATE_CHECKED);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff8f938e), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff5d5555), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff951010), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff434040), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_settings();
}

void tick_screen_settings() {
    {
        if (!(lv_obj_get_state(objects.discostick_bus_dropdown) & LV_STATE_EDITED)) {
            int32_t new_val = get_var_discostick_bus_uart();
            int32_t cur_val = lv_dropdown_get_selected(objects.discostick_bus_dropdown);
            if (new_val != cur_val) {
                tick_value_change_obj = objects.discostick_bus_dropdown;
                lv_dropdown_set_selected(objects.discostick_bus_dropdown, new_val);
                tick_value_change_obj = NULL;
            }
        }
    }
    {
        bool new_val = get_var_log_uart_dropdown_enabled();
        bool cur_val = lv_obj_has_state(objects.log_bus_dropdown, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.log_bus_dropdown;
            if (new_val) lv_obj_add_state(objects.log_bus_dropdown, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.log_bus_dropdown, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_log_bus_enabled();
        bool cur_val = lv_obj_has_flag(objects.log_bus_dropdown, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.log_bus_dropdown;
            if (new_val) lv_obj_add_flag(objects.log_bus_dropdown, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.log_bus_dropdown, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        if (!(lv_obj_get_state(objects.log_bus_dropdown) & LV_STATE_EDITED)) {
            int32_t new_val = get_var_log_bus_uart();
            int32_t cur_val = lv_dropdown_get_selected(objects.log_bus_dropdown);
            if (new_val != cur_val) {
                tick_value_change_obj = objects.log_bus_dropdown;
                lv_dropdown_set_selected(objects.log_bus_dropdown, new_val);
                tick_value_change_obj = NULL;
            }
        }
    }
    {
        bool new_val = get_var_log_bus_enabled();
        bool cur_val = lv_obj_has_state(objects.log_bus_enable_switch, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.log_bus_enable_switch;
            if (new_val) lv_obj_add_state(objects.log_bus_enable_switch, LV_STATE_CHECKED);
            else lv_obj_clear_state(objects.log_bus_enable_switch, LV_STATE_CHECKED);
            tick_value_change_obj = NULL;
        }
    }
}



typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
    tick_screen_settings,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

void create_screens() {
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    create_screen_main();
    create_screen_settings();
}
