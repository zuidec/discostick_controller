#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *settings;
    lv_obj_t *thrust_slider;
    lv_obj_t *thrust_cal_btn;
    lv_obj_t *yaw_slider;
    lv_obj_t *yaw_cal_btn;
    lv_obj_t *roll_slider;
    lv_obj_t *roll_cal_btn;
    lv_obj_t *pitch_slider;
    lv_obj_t *pitch_cal_btn;
    lv_obj_t *log_bus_dropdown;
    lv_obj_t *log_bus_enable_switch;
    lv_obj_t *thrust_axis_label;
    lv_obj_t *obj0;
    lv_obj_t *yaw_axis_label;
    lv_obj_t *obj1;
    lv_obj_t *roll_axis_label;
    lv_obj_t *obj2;
    lv_obj_t *pitch_axis_label;
    lv_obj_t *obj3;
    lv_obj_t *obj4;
    lv_obj_t *settings_btn;
    lv_obj_t *main_screen_label;
    lv_obj_t *roll_axis_value_label;
    lv_obj_t *pitch_axis_value_label;
    lv_obj_t *yaw_axis_value_label;
    lv_obj_t *thrust_axis_value_label;
    lv_obj_t *obj5;
    lv_obj_t *settings_return_btn;
    lv_obj_t *main_screen_label_1;
    lv_obj_t *discostick_bus_dropdown;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_SETTINGS = 2,
};

void create_screen_main();
void tick_screen_main();

void create_screen_settings();
void tick_screen_settings();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/