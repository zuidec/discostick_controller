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
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // thrust_axis_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.thrust_axis_label = obj;
            lv_obj_set_pos(obj, 20, 259);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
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
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // yaw_cal_btn
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.yaw_cal_btn = obj;
            lv_obj_set_pos(obj, 350, 195);
            lv_obj_set_size(obj, 100, 25);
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
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // roll_cal_btn
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.roll_cal_btn = obj;
            lv_obj_set_pos(obj, 350, 135);
            lv_obj_set_size(obj, 100, 25);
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
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff4f564d), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // pitch_cal_btn
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.pitch_cal_btn = obj;
            lv_obj_set_pos(obj, 350, 75);
            lv_obj_set_size(obj, 100, 25);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj3 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff90f59f), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Calibrate");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj4 = obj;
            lv_obj_set_pos(obj, 0, -62);
            lv_obj_set_size(obj, 480, 115);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff252725), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // settings_btn
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.settings_btn = obj;
                    lv_obj_set_pos(obj, 416, 51);
                    lv_obj_set_size(obj, 32, 32);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff28502e), LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // settings_btn_png
                            lv_obj_t *obj = lv_image_create(parent_obj);
                            objects.settings_btn_png = obj;
                            lv_obj_set_pos(obj, -16, -10);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_image_set_src(obj, &img_gear_32x32_icon);
                            lv_image_set_pivot(obj, 0, 0);
                            lv_image_set_inner_align(obj, LV_IMAGE_ALIGN_TOP_LEFT);
                            lv_obj_set_style_image_recolor(obj, lv_color_hex(0xff7fbc88), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_image_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_image_recolor_opa(obj, 1000, LV_PART_MAIN | LV_STATE_DEFAULT);
                        }
                    }
                }
                {
                    // main_screen_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.main_screen_label = obj;
                    lv_obj_set_pos(obj, 17, 56);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff8fa28e), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Discostick Controller");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            lv_obj_set_pos(obj, 120, 75);
            lv_obj_set_size(obj, 200, 224);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // roll_axis_value_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.roll_axis_value_label = obj;
                    lv_obj_set_pos(obj, 0, 88);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE);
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
        int32_t new_val = get_var_thrust_axis_value();
        int32_t cur_val = lv_slider_get_value(objects.thrust_slider);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_slider;
            lv_slider_set_value(objects.thrust_slider, new_val, LV_ANIM_OFF);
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
        int32_t new_val = get_var_roll_axis_value();
        int32_t cur_val = lv_slider_get_value(objects.roll_slider);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.roll_slider;
            lv_slider_set_value(objects.roll_slider, new_val, LV_ANIM_OFF);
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



typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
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
}
