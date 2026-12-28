#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

/* Paste this into the dropdowns to fix the styling on the list parts!

            lv_obj_t * list = lv_dropdown_get_list(obj); 
            add_style_cdu_dropdown_list(list);
            lv_obj_set_style_bg_color(list, lv_color_hex(theme_colors[active_theme_index][1]),
                LV_PART_SELECTED| LV_STATE_CHECKED);

            lv_obj_set_style_text_color(list, lv_color_black(),
                LV_PART_SELECTED| LV_STATE_CHECKED);
*/
            
#include <string.h>

objects_t objects;
lv_obj_t *tick_value_change_obj;
uint32_t active_theme_index = 0;

static void event_handler_cb_main_obj0(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_thrust_bar(lv_event_t *e) {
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

static void event_handler_cb_main_obj2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj6(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj7(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj8(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj9(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj10(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_pitch_cal(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj11(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_pitch_detail(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj12(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_roll_detail(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj13(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_roll_cal(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj14(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_thrust_cal(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj15(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_yaw_cal(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj16(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_thrust_detail(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_obj17(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_main_yaw_detail(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_details_obj18(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_details_stepper_is_enabled(value);
        }
    }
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

static void event_handler_cb_settings_obj19(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_log_bus_enabled(value);
        }
    }
}

static void event_handler_cb_calibration_cal_save_btn(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
}

static void event_handler_cb_details_num_box_details_num_textarea(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            set_var_details_msg_num_value(value);
        }
    }
}

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    add_style_cdu_screen(obj);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj20 = obj;
            lv_obj_set_pos(obj, 0, 1);
            lv_obj_set_size(obj, 480, 60);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_line_create(parent_obj);
                    objects.obj21 = obj;
                    lv_obj_set_pos(obj, -16, 42);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    static lv_point_precise_t line_points[] = {
                        { 0, 0 },
                        { 480, 0 }
                    };
                    lv_line_set_points(obj, line_points, 2);
                    lv_obj_set_style_line_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_width(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_gap(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // page_banner_btn_2
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.page_banner_btn_2 = obj;
                    lv_obj_set_pos(obj, 312, -4);
                    lv_obj_set_size(obj, 136, 32);
                    lv_obj_add_event_cb(obj, action_load_screen_settings, LV_EVENT_PRESSED, (void *)0);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    add_style_cdu_button(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 16, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            add_style_cdu_banner_label_button(obj);
                            lv_label_set_text(obj, "/SETTINGS");
                        }
                    }
                }
                {
                    // page_banner_label_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.page_banner_label_2 = obj;
                    lv_obj_set_pos(obj, 9, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_banner_label(obj);
                    lv_label_set_text(obj, "MAIN");
                }
            }
        }
        {
            lv_obj_t *obj = lv_line_create(parent_obj);
            objects.obj0 = obj;
            lv_obj_set_pos(obj, 50, 180);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            static lv_point_precise_t line_points[] = {
                { 0, 0 },
                { 230, 0 }
            };
            lv_line_set_points(obj, line_points, 2);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj0, LV_EVENT_ALL, 0);
            lv_obj_set_style_line_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_dash_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_dash_gap(obj, 3, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_rounded(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_color(obj, lv_color_hex(theme_colors[active_theme_index][3]), LV_PART_MAIN | LV_STATE_DISABLED);
        }
        {
            lv_obj_t *obj = lv_line_create(parent_obj);
            objects.obj1 = obj;
            lv_obj_set_pos(obj, 163, 65);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            static lv_point_precise_t line_points[] = {
                { 0, 0 },
                { 0, 230 }
            };
            lv_line_set_points(obj, line_points, 2);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj1, LV_EVENT_ALL, 0);
            lv_obj_set_style_line_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_dash_width(obj, 3, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_dash_gap(obj, 3, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_rounded(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_color(obj, lv_color_hex(theme_colors[active_theme_index][3]), LV_PART_MAIN | LV_STATE_DISABLED);
        }
        {
            // thrust_bar
            lv_obj_t *obj = lv_bar_create(parent_obj);
            objects.thrust_bar = obj;
            lv_obj_set_pos(obj, 20, 65);
            lv_obj_set_size(obj, 10, 250);
            lv_bar_set_range(obj, 0, 2048);
            lv_obj_add_event_cb(obj, event_handler_cb_main_thrust_bar, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_bar_green(obj);
        }
        {
            // cyclic_box
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.cyclic_box = obj;
            lv_obj_set_pos(obj, 153, 170);
            lv_obj_set_size(obj, 20, 20);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            add_style_cdu_button(obj);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // yaw_slider
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.yaw_slider = obj;
            lv_obj_set_pos(obj, 50, 305);
            lv_obj_set_size(obj, 230, 8);
            lv_slider_set_range(obj, -1024, 1024);
            lv_slider_set_mode(obj, LV_SLIDER_MODE_SYMMETRICAL);
            lv_obj_add_event_cb(obj, event_handler_cb_main_yaw_slider, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_slider(obj);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 383, 65);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "calibration");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 379, 184);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "axis details");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj2 = obj;
            lv_obj_set_pos(obj, 308, 80);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj2, LV_EVENT_ALL, 0);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "pitch");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj3 = obj;
            lv_obj_set_pos(obj, 88, 100);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_update_cyclic_box, LV_EVENT_INSERT, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj3, LV_EVENT_ALL, 0);
            add_style_cdu_label_orange(obj);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj4 = obj;
            lv_obj_set_pos(obj, 312, 140);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj4, LV_EVENT_ALL, 0);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "roll");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj5 = obj;
            lv_obj_set_pos(obj, 88, 160);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_update_cyclic_box, LV_EVENT_INSERT, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj5, LV_EVENT_ALL, 0);
            add_style_cdu_label_orange(obj);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj6 = obj;
            lv_obj_set_pos(obj, 304, 200);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj6, LV_EVENT_ALL, 0);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "thrust");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj7 = obj;
            lv_obj_set_pos(obj, 88, 220);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj7, LV_EVENT_ALL, 0);
            add_style_cdu_label_orange(obj);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj8 = obj;
            lv_obj_set_pos(obj, 316, 260);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj8, LV_EVENT_ALL, 0);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "yaw");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj9 = obj;
            lv_obj_set_pos(obj, 88, 280);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj9, LV_EVENT_ALL, 0);
            add_style_cdu_label_orange(obj);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_line_create(parent_obj);
            objects.obj22 = obj;
            lv_obj_set_pos(obj, 372, 60);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            static lv_point_precise_t line_points[] = {
                { 0, 0 },
                { 0, 260 }
            };
            lv_line_set_points(obj, line_points, 2);
            lv_obj_set_style_line_color(obj, lv_color_hex(theme_colors[active_theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_dash_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_dash_gap(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj10 = obj;
            lv_obj_set_pos(obj, 383, 79);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_pitch_calibrate_axis, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj10, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // pitch_cal
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.pitch_cal = obj;
                    lv_obj_set_pos(obj, 11, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_pitch_cal, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "PITCH  --");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj11 = obj;
            lv_obj_set_pos(obj, 383, 199);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_pitch_show_details, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj11, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // pitch_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.pitch_detail = obj;
                    lv_obj_set_pos(obj, 11, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_pitch_detail, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "PITCH  --");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj12 = obj;
            lv_obj_set_pos(obj, 383, 223);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_roll_show_details, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj12, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // roll_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.roll_detail = obj;
                    lv_obj_set_pos(obj, 11, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_roll_detail, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "ROLL   --");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj13 = obj;
            lv_obj_set_pos(obj, 383, 103);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_roll_calibrate_axis, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj13, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // roll_cal
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.roll_cal = obj;
                    lv_obj_set_pos(obj, 11, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_roll_cal, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "ROLL   --");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj14 = obj;
            lv_obj_set_pos(obj, 383, 129);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_thrust_calibrate_axis, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj14, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // thrust_cal
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.thrust_cal = obj;
                    lv_obj_set_pos(obj, 11, -1);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_thrust_cal, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "THRUST --");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj15 = obj;
            lv_obj_set_pos(obj, 383, 153);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_yaw_calibrate_axis, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj15, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // yaw_cal
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.yaw_cal = obj;
                    lv_obj_set_pos(obj, 11, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_yaw_cal, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "YAW    --");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj16 = obj;
            lv_obj_set_pos(obj, 383, 249);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_thrust_show_details, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj16, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // thrust_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.thrust_detail = obj;
                    lv_obj_set_pos(obj, 11, -1);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_thrust_detail, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "THRUST --");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj17 = obj;
            lv_obj_set_pos(obj, 383, 273);
            lv_obj_set_size(obj, 97, 24);
            lv_obj_add_event_cb(obj, action_yaw_show_details, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_obj17, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // yaw_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.yaw_detail = obj;
                    lv_obj_set_pos(obj, 11, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_yaw_detail, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    add_style_cdu_label_button(obj);
                    lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "YAW    --");
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    {
        bool new_val = get_var_roll_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj0, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj0;
            if (new_val) lv_obj_add_state(objects.obj0, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj0, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj1, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj1;
            if (new_val) lv_obj_add_state(objects.obj1, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj1, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.thrust_bar, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_bar;
            if (new_val) lv_obj_add_state(objects.thrust_bar, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.thrust_bar, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_thrust_axis_value();
        int32_t cur_val = lv_bar_get_value(objects.thrust_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_bar;
            lv_bar_set_value(objects.thrust_bar, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_axis_disabled();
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
        bool new_val = get_var_pitch_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj2, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj2;
            if (new_val) lv_obj_add_state(objects.obj2, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj2, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj3, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj3;
            if (new_val) lv_obj_add_state(objects.obj3, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj3, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_pitch_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.obj3);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj3;
            lv_label_set_text(objects.obj3, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj4, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj4;
            if (new_val) lv_obj_add_state(objects.obj4, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj4, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj5, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj5;
            if (new_val) lv_obj_add_state(objects.obj5, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj5, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_roll_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.obj5);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj5;
            lv_label_set_text(objects.obj5, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj6, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj6;
            if (new_val) lv_obj_add_state(objects.obj6, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj6, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj7, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj7;
            if (new_val) lv_obj_add_state(objects.obj7, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj7, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_thrust_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.obj7);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj7;
            lv_label_set_text(objects.obj7, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj8, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj8;
            if (new_val) lv_obj_add_state(objects.obj8, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj8, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj9, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj9;
            if (new_val) lv_obj_add_state(objects.obj9, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj9, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_yaw_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.obj9);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj9;
            lv_label_set_text(objects.obj9, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj10, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj10;
            if (new_val) lv_obj_add_state(objects.obj10, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj10, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj10, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj10;
            if (new_val) lv_obj_add_flag(objects.obj10, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj10, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.pitch_cal, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pitch_cal;
            if (new_val) lv_obj_add_state(objects.pitch_cal, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.pitch_cal, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj11, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj11;
            if (new_val) lv_obj_add_state(objects.obj11, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj11, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj11, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj11;
            if (new_val) lv_obj_add_flag(objects.obj11, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj11, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_pitch_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.pitch_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pitch_detail;
            if (new_val) lv_obj_add_state(objects.pitch_detail, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.pitch_detail, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj12, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj12;
            if (new_val) lv_obj_add_state(objects.obj12, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj12, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj12, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj12;
            if (new_val) lv_obj_add_flag(objects.obj12, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj12, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.roll_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.roll_detail;
            if (new_val) lv_obj_add_state(objects.roll_detail, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.roll_detail, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj13, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj13;
            if (new_val) lv_obj_add_state(objects.obj13, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj13, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj13, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj13;
            if (new_val) lv_obj_add_flag(objects.obj13, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj13, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_roll_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.roll_cal, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.roll_cal;
            if (new_val) lv_obj_add_state(objects.roll_cal, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.roll_cal, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj14, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj14;
            if (new_val) lv_obj_add_state(objects.obj14, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj14, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj14, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj14;
            if (new_val) lv_obj_add_flag(objects.obj14, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj14, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.thrust_cal, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_cal;
            if (new_val) lv_obj_add_state(objects.thrust_cal, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.thrust_cal, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj15, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj15;
            if (new_val) lv_obj_add_state(objects.obj15, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj15, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj15, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj15;
            if (new_val) lv_obj_add_flag(objects.obj15, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj15, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.yaw_cal, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.yaw_cal;
            if (new_val) lv_obj_add_state(objects.yaw_cal, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.yaw_cal, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj16, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj16;
            if (new_val) lv_obj_add_state(objects.obj16, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj16, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj16, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj16;
            if (new_val) lv_obj_add_flag(objects.obj16, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj16, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_thrust_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.thrust_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.thrust_detail;
            if (new_val) lv_obj_add_state(objects.thrust_detail, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.thrust_detail, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.obj17, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj17;
            if (new_val) lv_obj_add_state(objects.obj17, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.obj17, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_is_connected();
        bool cur_val = lv_obj_has_flag(objects.obj17, LV_OBJ_FLAG_CLICKABLE);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj17;
            if (new_val) lv_obj_add_flag(objects.obj17, LV_OBJ_FLAG_CLICKABLE);
            else lv_obj_clear_flag(objects.obj17, LV_OBJ_FLAG_CLICKABLE);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_yaw_axis_disabled();
        bool cur_val = lv_obj_has_state(objects.yaw_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.yaw_detail;
            if (new_val) lv_obj_add_state(objects.yaw_detail, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.yaw_detail, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_details() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.details = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    add_style_cdu_screen(obj);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 85);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "physical_max: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 125);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "physical_min: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 165);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "physical_range: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 205);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "is_inferred_zero: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 260, 85);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "logical_max: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 260, 125);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "logical_min: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 260, 165);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "step_size_neg: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 260, 245);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "zero: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 260, 206);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "step_size_pos: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 245);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "is_symmetric: ");
        }
        {
            // d_physical_range_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.d_physical_range_label = obj;
            lv_obj_set_pos(obj, 184, 165);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            // d_logical_max_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.d_logical_max_label = obj;
            lv_obj_set_pos(obj, 391, 85);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            // d_logical_range_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.d_logical_range_label = obj;
            lv_obj_set_pos(obj, 391, 165);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            // d_logical_min_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.d_logical_min_label = obj;
            lv_obj_set_pos(obj, 391, 125);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            // d_step_size_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.d_step_size_label = obj;
            lv_obj_set_pos(obj, 391, 206);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 35, 285);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "filter_alpha: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 260, 285);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "Stepper enabled");
        }
        {
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.obj18 = obj;
            lv_obj_set_pos(obj, 403, 282);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, "");
            lv_obj_add_event_cb(obj, action_details_set_stepper, LV_EVENT_VALUE_CHANGED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_details_obj18, LV_EVENT_ALL, 0);
            add_style_cdu_checkbox(obj);
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 380, 240);
            lv_obj_set_size(obj, 62, 24);
            lv_obj_add_event_cb(obj, action_details_set_zero, LV_EVENT_PRESSED, (void *)0);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // d_zero_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.d_zero_label = obj;
                    lv_obj_set_pos(obj, -5, -5);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label_button(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 169, 80);
            lv_obj_set_size(obj, 62, 24);
            lv_obj_add_event_cb(obj, action_details_set_physical_max, LV_EVENT_PRESSED, (void *)0);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // d_physical_max_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.d_physical_max_label = obj;
                    lv_obj_set_pos(obj, -1, -5);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label_button(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 169, 120);
            lv_obj_set_size(obj, 62, 24);
            lv_obj_add_event_cb(obj, action_details_set_physical_min, LV_EVENT_PRESSED, (void *)0);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // d_physical_min_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.d_physical_min_label = obj;
                    lv_obj_set_pos(obj, -1, -5);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label_button(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 169, 240);
            lv_obj_set_size(obj, 62, 24);
            lv_obj_add_event_cb(obj, action_details_set_symmetric, LV_EVENT_PRESSED, (void *)0);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // d_is_symmetric_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.d_is_symmetric_label = obj;
                    lv_obj_set_pos(obj, -1, -5);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label_button(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 169, 280);
            lv_obj_set_size(obj, 62, 24);
            lv_obj_add_event_cb(obj, action_details_set_alpha, LV_EVENT_PRESSED, (void *)0);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // d_filter_alpha_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.d_filter_alpha_label = obj;
                    lv_obj_set_pos(obj, -1, -5);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label_button(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj23 = obj;
            lv_obj_set_pos(obj, 0, 1);
            lv_obj_set_size(obj, 480, 60);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_line_create(parent_obj);
                    objects.obj24 = obj;
                    lv_obj_set_pos(obj, -16, 42);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    static lv_point_precise_t line_points[] = {
                        { 0, 0 },
                        { 480, 0 }
                    };
                    lv_line_set_points(obj, line_points, 2);
                    lv_obj_set_style_line_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_width(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_gap(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // page_banner_btn_1
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.page_banner_btn_1 = obj;
                    lv_obj_set_pos(obj, 333, -4);
                    lv_obj_set_size(obj, 115, 32);
                    lv_obj_add_event_cb(obj, action_details_back, LV_EVENT_PRESSED, (void *)0);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    add_style_cdu_button(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 16, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            add_style_cdu_banner_label_button(obj);
                            lv_label_set_text(obj, "/RETURN");
                        }
                    }
                }
                {
                    // page_banner_label_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.page_banner_label_1 = obj;
                    lv_obj_set_pos(obj, 9, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_banner_label(obj);
                    lv_label_set_text(obj, "details");
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj25 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 480, 320);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_details_num_box(obj, 57);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj26 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 480, 320);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            create_user_widget_details_bool_box(obj, 63);
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 169, 200);
            lv_obj_set_size(obj, 62, 24);
            lv_obj_add_event_cb(obj, action_details_set_inferred_zero, LV_EVENT_PRESSED, (void *)0);
            add_style_cdu_button(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // d_is_inferred_zero_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.d_is_inferred_zero_label = obj;
                    lv_obj_set_pos(obj, -1, -5);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label_button(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
    
    tick_screen_details();
}

void tick_screen_details() {
    {
        const char *new_val = get_var_details_physical_range_label();
        const char *cur_val = lv_label_get_text(objects.d_physical_range_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_physical_range_label;
            lv_label_set_text(objects.d_physical_range_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_logical_max_label();
        const char *cur_val = lv_label_get_text(objects.d_logical_max_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_logical_max_label;
            lv_label_set_text(objects.d_logical_max_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_step_size_neg_label();
        const char *cur_val = lv_label_get_text(objects.d_logical_range_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_logical_range_label;
            lv_label_set_text(objects.d_logical_range_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_logical_min_label();
        const char *cur_val = lv_label_get_text(objects.d_logical_min_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_logical_min_label;
            lv_label_set_text(objects.d_logical_min_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_step_size_pos_label();
        const char *cur_val = lv_label_get_text(objects.d_step_size_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_step_size_label;
            lv_label_set_text(objects.d_step_size_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_details_stepper_is_enabled();
        bool cur_val = lv_obj_has_state(objects.obj18, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj18;
            if (new_val) lv_obj_add_state(objects.obj18, LV_STATE_CHECKED);
            else lv_obj_clear_state(objects.obj18, LV_STATE_CHECKED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_zero_label();
        const char *cur_val = lv_label_get_text(objects.d_zero_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_zero_label;
            lv_label_set_text(objects.d_zero_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_physical_max_label();
        const char *cur_val = lv_label_get_text(objects.d_physical_max_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_physical_max_label;
            lv_label_set_text(objects.d_physical_max_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_physical_min_label();
        const char *cur_val = lv_label_get_text(objects.d_physical_min_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_physical_min_label;
            lv_label_set_text(objects.d_physical_min_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_is_symmetric_label();
        const char *cur_val = lv_label_get_text(objects.d_is_symmetric_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_is_symmetric_label;
            lv_label_set_text(objects.d_is_symmetric_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_filter_alpha_label();
        const char *cur_val = lv_label_get_text(objects.d_filter_alpha_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_filter_alpha_label;
            lv_label_set_text(objects.d_filter_alpha_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_details_msg_box_num_hidden();
        bool cur_val = lv_obj_has_flag(objects.obj25, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj25;
            if (new_val) lv_obj_add_flag(objects.obj25, LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(objects.obj25, LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
    tick_user_widget_details_num_box(57);
    {
        bool new_val = get_var_details_msg_box_bool_hidden();
        bool cur_val = lv_obj_has_flag(objects.obj26, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj26;
            if (new_val) lv_obj_add_flag(objects.obj26, LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(objects.obj26, LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
    tick_user_widget_details_bool_box(63);
    {
        const char *new_val = get_var_details_is_inferred_zero_label();
        const char *cur_val = lv_label_get_text(objects.d_is_inferred_zero_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.d_is_inferred_zero_label;
            lv_label_set_text(objects.d_is_inferred_zero_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_settings() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.settings = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    add_style_cdu_screen(obj);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj27 = obj;
            lv_obj_set_pos(obj, 0, 1);
            lv_obj_set_size(obj, 480, 60);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_line_create(parent_obj);
                    objects.obj28 = obj;
                    lv_obj_set_pos(obj, -16, 42);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    static lv_point_precise_t line_points[] = {
                        { 0, 0 },
                        { 480, 0 }
                    };
                    lv_line_set_points(obj, line_points, 2);
                    lv_obj_set_style_line_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_width(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_gap(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // page_banner_btn_4
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.page_banner_btn_4 = obj;
                    lv_obj_set_pos(obj, 333, -4);
                    lv_obj_set_size(obj, 115, 32);
                    lv_obj_add_event_cb(obj, action_load_screen_main, LV_EVENT_PRESSED, (void *)0);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    add_style_cdu_button(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 16, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            add_style_cdu_banner_label_button(obj);
                            lv_label_set_text(obj, "/RETURN");
                        }
                    }
                }
                {
                    // page_banner_label_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.page_banner_label_4 = obj;
                    lv_obj_set_pos(obj, 9, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_banner_label(obj);
                    lv_label_set_text(obj, "settings");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj29 = obj;
            lv_obj_set_pos(obj, 12, 81);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_FOCUS_KEY);
            lv_label_set_text(obj, "Connection to Discostick flight controls");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 12, 120);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "Log UART enable");
        }
        {
            // discostick_bus_dropdown
            lv_obj_t *obj = lv_dropdown_create(parent_obj);
            objects.discostick_bus_dropdown = obj;
            lv_obj_set_pos(obj, 364, 75);
            lv_obj_set_size(obj, 100, 25);
            lv_dropdown_set_options(obj, "UART1\nUART2\nUART3\nUART4");
            lv_obj_add_event_cb(obj, action_discostick_uart_update, LV_EVENT_VALUE_CHANGED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_settings_discostick_bus_dropdown, LV_EVENT_ALL, 0);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            add_style_cdu_dropdown(obj);
            lv_obj_t * list = lv_dropdown_get_list(obj); 
            add_style_cdu_dropdown_list(list);
            lv_obj_set_style_bg_color(list, lv_color_hex(theme_colors[active_theme_index][1]),
                LV_PART_SELECTED| LV_STATE_CHECKED);

            lv_obj_set_style_text_color(list, lv_color_black(),
                LV_PART_SELECTED| LV_STATE_CHECKED);
        }
        {
            // log_bus_dropdown
            lv_obj_t *obj = lv_dropdown_create(parent_obj);
            objects.log_bus_dropdown = obj;
            lv_obj_set_pos(obj, 364, 114);
            lv_obj_set_size(obj, 100, 25);
            lv_dropdown_set_options(obj, "UART1\nUART2\nUART3\nUART4");
            lv_obj_add_event_cb(obj, action_log_uart_update, LV_EVENT_VALUE_CHANGED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_settings_log_bus_dropdown, LV_EVENT_ALL, 0);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            add_style_cdu_dropdown(obj);
            lv_obj_t * list = lv_dropdown_get_list(obj); 
            add_style_cdu_dropdown_list(list);
            lv_obj_set_style_bg_color(list, lv_color_hex(theme_colors[active_theme_index][1]),
                LV_PART_SELECTED| LV_STATE_CHECKED);

            lv_obj_set_style_text_color(list, lv_color_black(),
                LV_PART_SELECTED| LV_STATE_CHECKED);
        }
        {
            lv_obj_t *obj = lv_checkbox_create(parent_obj);
            objects.obj19 = obj;
            lv_obj_set_pos(obj, 296, 113);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_checkbox_set_text(obj, "");
            lv_obj_add_event_cb(obj, event_handler_cb_settings_obj19, LV_EVENT_ALL, 0);
            add_style_cdu_checkbox(obj);
        }
        {
            // reboot_btn
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.reboot_btn = obj;
            lv_obj_set_pos(obj, 5, 268);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_system_reboot, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_banner_label_button(obj);
            lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][4]), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_outline_color(obj, lv_color_hex(0xffffc200), LV_PART_MAIN | LV_STATE_PRESSED);
            lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
            lv_obj_set_style_align(obj, LV_ALIGN_LEFT_MID, LV_PART_MAIN | LV_STATE_DISABLED);
            lv_label_set_text(obj, "-- reboot");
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
        bool cur_val = lv_obj_has_state(objects.obj19, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj19;
            if (new_val) lv_obj_add_state(objects.obj19, LV_STATE_CHECKED);
            else lv_obj_clear_state(objects.obj19, LV_STATE_CHECKED);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_calibration() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.calibration = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    add_style_cdu_screen(obj);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj30 = obj;
            lv_obj_set_pos(obj, 0, 1);
            lv_obj_set_size(obj, 480, 60);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_line_create(parent_obj);
                    objects.obj31 = obj;
                    lv_obj_set_pos(obj, -16, 42);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    static lv_point_precise_t line_points[] = {
                        { 0, 0 },
                        { 480, 0 }
                    };
                    lv_line_set_points(obj, line_points, 2);
                    lv_obj_set_style_line_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_width(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_gap(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // page_banner_btn_3
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    objects.page_banner_btn_3 = obj;
                    lv_obj_set_pos(obj, 333, -4);
                    lv_obj_set_size(obj, 115, 32);
                    lv_obj_add_event_cb(obj, action_calibration_back, LV_EVENT_PRESSED, (void *)0);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    add_style_cdu_button(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 16, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            add_style_cdu_banner_label_button(obj);
                            lv_label_set_text(obj, "/RETURN");
                        }
                    }
                }
                {
                    // page_banner_label_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.page_banner_label_3 = obj;
                    lv_obj_set_pos(obj, 9, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_banner_label(obj);
                    lv_label_set_text(obj, "AXIS CALIBRATION");
                }
            }
        }
        {
            // cal_instruction_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.cal_instruction_label = obj;
            lv_obj_set_pos(obj, 0, 83);
            lv_obj_set_size(obj, 480, 48);
            add_style_cdu_label_orange(obj);
            lv_obj_set_style_text_font(obj, &ui_font_cdu_font_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // cal_next_btn
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.cal_next_btn = obj;
            lv_obj_set_pos(obj, 5, 120);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_calibration_next, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_banner_label_button(obj);
            lv_obj_set_style_align(obj, LV_ALIGN_LEFT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "-- next");
        }
        {
            // cal_save_btn
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.cal_save_btn = obj;
            lv_obj_set_pos(obj, -5, 120);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_calibration_save, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_calibration_cal_save_btn, LV_EVENT_ALL, 0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            add_style_cdu_banner_label_button(obj);
            lv_label_set_text(obj, "save --");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 15, 160);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "axis max:");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 15, 190);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "axis min:");
        }
        {
            // cal_min_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.cal_min_label = obj;
            lv_obj_set_pos(obj, 101, 190);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            // cal_max_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.cal_max_label = obj;
            lv_obj_set_pos(obj, 101, 160);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 15, 220);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "axis zero:");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj32 = obj;
            lv_obj_set_pos(obj, 101, 220);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 276, 190);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label(obj);
            lv_label_set_text(obj, "current value: ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj33 = obj;
            lv_obj_set_pos(obj, 391, 190);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            add_style_cdu_label_button(obj);
            lv_label_set_text(obj, "");
        }
    }
    
    tick_screen_calibration();
}

void tick_screen_calibration() {
    {
        const char *new_val = get_var_calibration_scr_instruction();
        const char *cur_val = lv_label_get_text(objects.cal_instruction_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.cal_instruction_label;
            lv_label_set_text(objects.cal_instruction_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_calibration_save_btn_disabled();
        bool cur_val = lv_obj_has_state(objects.cal_save_btn, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.cal_save_btn;
            if (new_val) lv_obj_add_state(objects.cal_save_btn, LV_STATE_DISABLED);
            else lv_obj_clear_state(objects.cal_save_btn, LV_STATE_DISABLED);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_calibration_second_value_label();
        const char *cur_val = lv_label_get_text(objects.cal_min_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.cal_min_label;
            lv_label_set_text(objects.cal_min_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_calibration_first_value_label();
        const char *cur_val = lv_label_get_text(objects.cal_max_label);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.cal_max_label;
            lv_label_set_text(objects.cal_max_label, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_calibration_zero_label();
        const char *cur_val = lv_label_get_text(objects.obj32);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj32;
            lv_label_set_text(objects.obj32, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_pitch_axis_label_value();
        const char *cur_val = lv_label_get_text(objects.obj33);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj33;
            lv_label_set_text(objects.obj33, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_user_widget_details_num_box(lv_obj_t *parent_obj, int startWidgetIndex) {
    (void)startWidgetIndex;
    lv_obj_t *obj = parent_obj;
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 0] = obj;
            lv_obj_set_pos(obj, 90, 60);
            lv_obj_set_size(obj, 300, 192);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // details_msg_oldval_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 1] = obj;
                    lv_obj_set_pos(obj, 168, -9);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label(obj);
                    lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 2] = obj;
                    lv_obj_set_pos(obj, -8, 12);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_cdu_font_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, ">");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, -8, -9);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label(obj);
                    lv_label_set_text(obj, "enter a new value for ");
                }
                {
                    // details_num_textarea
                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 3] = obj;
                    lv_obj_set_pos(obj, 4, 4);
                    lv_obj_set_size(obj, 270, 35);
                    lv_textarea_set_max_length(obj, 16);
                    lv_textarea_set_one_line(obj, true);
                    lv_textarea_set_password_mode(obj, false);
                    lv_obj_add_event_cb(obj, event_handler_cb_details_num_box_details_num_textarea, LV_EVENT_ALL, 0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(theme_colors[active_theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_viper_disp_font_bold_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    lv_obj_t *obj = lv_keyboard_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 4] = obj;
                    lv_obj_set_pos(obj, -9, 46);
                    lv_obj_set_size(obj, 283, 120);
                    lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_NUMBER);
                    lv_obj_add_event_cb(obj, action_details_msg_box_cancel, LV_EVENT_CANCEL, (void *)0);
                    lv_obj_add_event_cb(obj, action_details_msg_box_submit, LV_EVENT_READY, (void *)0);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_ITEMS | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_ITEMS | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_ITEMS | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_viper_disp_font_bold_14, LV_PART_ITEMS | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_ITEMS | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(theme_colors[active_theme_index][0]), LV_PART_ITEMS | LV_STATE_DEFAULT);
                }
            }
        }
    }
    lv_keyboard_set_textarea(((lv_obj_t **)&objects)[startWidgetIndex + 4], ((lv_obj_t **)&objects)[startWidgetIndex + 3]);
}

void tick_user_widget_details_num_box(int startWidgetIndex) {
    (void)startWidgetIndex;
    {
        bool new_val = get_var_details_msg_box_num_hidden();
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 0];
            if (new_val) lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_msg_label();
        const char *cur_val = lv_label_get_text(((lv_obj_t **)&objects)[startWidgetIndex + 1]);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 1];
            lv_label_set_text(((lv_obj_t **)&objects)[startWidgetIndex + 1], new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_msg_num_value();
        const char *cur_val = lv_textarea_get_text(((lv_obj_t **)&objects)[startWidgetIndex + 3]);
        uint32_t max_length = lv_textarea_get_max_length(((lv_obj_t **)&objects)[startWidgetIndex + 3]);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 3];
            lv_textarea_set_text(((lv_obj_t **)&objects)[startWidgetIndex + 3], new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_user_widget_page_banner(lv_obj_t *parent_obj, int startWidgetIndex) {
    (void)startWidgetIndex;
    lv_obj_t *obj = parent_obj;
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 0] = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 480, 60);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_line_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 1] = obj;
                    lv_obj_set_pos(obj, -16, 42);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    static lv_point_precise_t line_points[] = {
                        { 0, 0 },
                        { 480, 0 }
                    };
                    lv_line_set_points(obj, line_points, 2);
                    lv_obj_set_style_line_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_width(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_dash_gap(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_line_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // page_banner_btn
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 2] = obj;
                    lv_obj_set_pos(obj, 333, -4);
                    lv_obj_set_size(obj, 115, 32);
                    lv_obj_add_event_cb(obj, action_details_back, LV_EVENT_PRESSED, (void *)0);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    add_style_cdu_button(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 16, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            add_style_cdu_banner_label_button(obj);
                            lv_obj_set_style_align(obj, LV_ALIGN_RIGHT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "/RETURN");
                        }
                    }
                }
                {
                    // page_banner_label
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 3] = obj;
                    lv_obj_set_pos(obj, 9, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_banner_label(obj);
                    lv_label_set_text(obj, "Title");
                }
            }
        }
    }
}

void tick_user_widget_page_banner(int startWidgetIndex) {
    (void)startWidgetIndex;
}

void create_user_widget_details_bool_box(lv_obj_t *parent_obj, int startWidgetIndex) {
    (void)startWidgetIndex;
    lv_obj_t *obj = parent_obj;
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            ((lv_obj_t **)&objects)[startWidgetIndex + 0] = obj;
            lv_obj_set_pos(obj, 146, 94);
            lv_obj_set_size(obj, 188, 100);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff0dff00), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 1] = obj;
                    lv_obj_set_pos(obj, -8, 38);
                    lv_obj_set_size(obj, 84, 33);
                    lv_obj_add_event_cb(obj, action_details_msg_box_true, LV_EVENT_PRESSED, (void *)0);
                    add_style_cdu_button(obj);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 4] = obj;
                            lv_obj_set_pos(obj, 10, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            add_style_cdu_label_button(obj);
                            lv_label_set_text(obj, "true");
                        }
                    }
                }
                {
                    // details_msg_oldval_label_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 2] = obj;
                    lv_obj_set_pos(obj, 28, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, -8, -9);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    add_style_cdu_label(obj);
                    lv_label_set_text(obj, "enter a new value for ");
                }
                {
                    lv_obj_t *obj = lv_button_create(parent_obj);
                    ((lv_obj_t **)&objects)[startWidgetIndex + 3] = obj;
                    lv_obj_set_pos(obj, 80, 38);
                    lv_obj_set_size(obj, 84, 33);
                    lv_obj_add_event_cb(obj, action_details_msg_box_false, LV_EVENT_PRESSED, (void *)0);
                    add_style_cdu_button(obj);
                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_color(obj, lv_color_hex(theme_colors[active_theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_outline_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            ((lv_obj_t **)&objects)[startWidgetIndex + 5] = obj;
                            lv_obj_set_pos(obj, 6, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            add_style_cdu_label_button(obj);
                            lv_label_set_text(obj, "false");
                        }
                    }
                }
            }
        }
    }
}

void tick_user_widget_details_bool_box(int startWidgetIndex) {
    (void)startWidgetIndex;
    {
        bool new_val = get_var_details_msg_box_bool_hidden();
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 0];
            if (new_val) lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(((lv_obj_t **)&objects)[startWidgetIndex + 0], LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_details_msg_box_bool_hidden();
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 4], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 4];
            if (new_val) lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 4], LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(((lv_obj_t **)&objects)[startWidgetIndex + 4], LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_details_msg_label();
        const char *cur_val = lv_label_get_text(((lv_obj_t **)&objects)[startWidgetIndex + 2]);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 2];
            lv_label_set_text(((lv_obj_t **)&objects)[startWidgetIndex + 2], new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_details_msg_box_bool_hidden();
        bool cur_val = lv_obj_has_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = ((lv_obj_t **)&objects)[startWidgetIndex + 5];
            if (new_val) lv_obj_add_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
            else lv_obj_clear_flag(((lv_obj_t **)&objects)[startWidgetIndex + 5], LV_OBJ_FLAG_HIDDEN);
            tick_value_change_obj = NULL;
        }
    }
}

void change_color_theme(uint32_t theme_index) {
    active_theme_index = theme_index;
    
    lv_style_set_text_color(get_style_cdu_label_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][3]));
    
    lv_style_set_text_color(get_style_cdu_label_button_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][2]));
    
    lv_style_set_border_color(get_style_cdu_dropdown_list_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][1]));
    
    lv_style_set_text_color(get_style_cdu_dropdown_list_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][1]));
    
    lv_style_set_bg_color(get_style_cdu_dropdown_list_MAIN_CHECKED_PRESSED(), lv_color_hex(theme_colors[theme_index][1]));
    
    lv_style_set_bg_color(get_style_cdu_dropdown_list_SCROLLBAR_DEFAULT(), lv_color_hex(theme_colors[theme_index][1]));
    
    lv_style_set_text_color(get_style_cdu_banner_label_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    
    lv_style_set_text_color(get_style_cdu_banner_label_button_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][1]));
    
    lv_style_set_text_color(get_style_cdu_banner_label_button_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][2]));
    
    lv_style_set_bg_color(get_style_cdu_button_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][5]));
    
    lv_style_set_border_color(get_style_cdu_button_MAIN_PRESSED(), lv_color_hex(theme_colors[theme_index][1]));
    
    lv_style_set_bg_color(get_style_cdu_slider_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    
    lv_style_set_bg_color(get_style_cdu_slider_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][3]));
    
    lv_style_set_bg_color(get_style_cdu_slider_KNOB_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    
    lv_style_set_bg_color(get_style_cdu_slider_KNOB_DISABLED(), lv_color_hex(theme_colors[theme_index][3]));
    
    lv_style_set_bg_color(get_style_cdu_slider_INDICATOR_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    
    lv_style_set_bg_color(get_style_cdu_bar_green_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    
    lv_style_set_bg_color(get_style_cdu_bar_green_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][3]));
    
    lv_style_set_bg_color(get_style_cdu_bar_green_INDICATOR_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    
    lv_style_set_text_color(get_style_cdu_label_orange_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][4]));
    
    lv_style_set_text_color(get_style_cdu_label_orange_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][6]));
    
    lv_style_set_bg_color(get_style_cdu_screen_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][5]));
    
    lv_style_set_border_color(get_style_cdu_checkbox_INDICATOR_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    
    lv_style_set_text_color(get_style_cdu_checkbox_INDICATOR_CHECKED(), lv_color_hex(theme_colors[theme_index][1]));
    
    lv_obj_set_style_line_color(objects.obj0, lv_color_hex(theme_colors[theme_index][3]), LV_PART_MAIN | LV_STATE_DISABLED);
    
    lv_obj_set_style_line_color(objects.obj1, lv_color_hex(theme_colors[theme_index][3]), LV_PART_MAIN | LV_STATE_DISABLED);
    
    lv_obj_set_style_line_color(objects.obj22, lv_color_hex(theme_colors[theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
    
    lv_obj_set_style_text_color(objects.reboot_btn, lv_color_hex(theme_colors[theme_index][4]), LV_PART_MAIN | LV_STATE_DEFAULT);
    
    {
        int startWidgetIndex = 57;
        lv_obj_set_style_text_color(((lv_obj_t **)&objects)[startWidgetIndex + 1], lv_color_hex(theme_colors[theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(((lv_obj_t **)&objects)[startWidgetIndex + 2], lv_color_hex(theme_colors[theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_color(((lv_obj_t **)&objects)[startWidgetIndex + 3], lv_color_hex(theme_colors[theme_index][0]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(((lv_obj_t **)&objects)[startWidgetIndex + 3], lv_color_hex(theme_colors[theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(((lv_obj_t **)&objects)[startWidgetIndex + 4], lv_color_hex(theme_colors[theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_color(((lv_obj_t **)&objects)[startWidgetIndex + 4], lv_color_hex(theme_colors[theme_index][1]), LV_PART_ITEMS | LV_STATE_DEFAULT);
        lv_obj_set_style_outline_color(((lv_obj_t **)&objects)[startWidgetIndex + 4], lv_color_hex(theme_colors[theme_index][0]), LV_PART_ITEMS | LV_STATE_DEFAULT);
    }
    
    {
        int startWidgetIndex = 63;
        lv_obj_set_style_outline_color(((lv_obj_t **)&objects)[startWidgetIndex + 1], lv_color_hex(theme_colors[theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_outline_color(((lv_obj_t **)&objects)[startWidgetIndex + 3], lv_color_hex(theme_colors[theme_index][1]), LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    
    lv_obj_invalidate(objects.main);
    lv_obj_invalidate(objects.details);
    lv_obj_invalidate(objects.settings);
    lv_obj_invalidate(objects.calibration);
}

uint32_t theme_colors[1][7] = {
    { 0xff0dff00, 0xff00fff4, 0xff60807f, 0xff2d3a2c, 0xfffda612, 0xff000000, 0xff64553a },
};


typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
    tick_screen_details,
    tick_screen_settings,
    tick_screen_calibration,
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
    create_screen_details();
    create_screen_settings();
    create_screen_calibration();
}


