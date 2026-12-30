#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_DETAILS = 2,
    SCREEN_ID_SETTINGS = 3,
    SCREEN_ID_CALIBRATION = 4,
    _SCREEN_ID_LAST = 4
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *details;
    lv_obj_t *settings;
    lv_obj_t *calibration;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *page_banner_btn_2;
    lv_obj_t *page_banner_label_2;
    lv_obj_t *obj2;
    lv_obj_t *obj3;
    lv_obj_t *thrust_bar;
    lv_obj_t *cyclic_box;
    lv_obj_t *yaw_slider;
    lv_obj_t *obj4;
    lv_obj_t *pitch_cal;
    lv_obj_t *pitch_detail;
    lv_obj_t *roll_detail;
    lv_obj_t *roll_cal;
    lv_obj_t *thrust_cal;
    lv_obj_t *yaw_cal;
    lv_obj_t *thrust_detail;
    lv_obj_t *yaw_detail;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *obj7;
    lv_obj_t *obj8;
    lv_obj_t *obj9;
    lv_obj_t *obj10;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *obj13;
    lv_obj_t *obj14;
    lv_obj_t *obj15;
    lv_obj_t *obj16;
    lv_obj_t *obj17;
    lv_obj_t *obj18;
    lv_obj_t *obj19;
    lv_obj_t *obj20;
    lv_obj_t *d_physical_range_label;
    lv_obj_t *d_logical_max_label;
    lv_obj_t *d_logical_range_label;
    lv_obj_t *d_logical_min_label;
    lv_obj_t *d_step_size_label;
    lv_obj_t *obj21;
    lv_obj_t *d_zero_label;
    lv_obj_t *d_physical_max_label;
    lv_obj_t *d_physical_min_label;
    lv_obj_t *d_is_symmetric_label;
    lv_obj_t *d_filter_alpha_label;
    lv_obj_t *obj22;
    lv_obj_t *obj23;
    lv_obj_t *page_banner_btn_1;
    lv_obj_t *page_banner_label_1;
    lv_obj_t *obj24;
    lv_obj_t *obj24__obj0;
    lv_obj_t *obj24__details_msg_oldval_label;
    lv_obj_t *obj24__obj1;
    lv_obj_t *obj24__details_num_textarea;
    lv_obj_t *obj24__obj2;
    lv_obj_t *obj25;
    lv_obj_t *obj25__obj5;
    lv_obj_t *obj25__obj6;
    lv_obj_t *obj25__details_msg_oldval_label_1;
    lv_obj_t *obj25__obj7;
    lv_obj_t *obj25__obj8;
    lv_obj_t *obj25__obj9;
    lv_obj_t *d_is_inferred_zero_label;
    lv_obj_t *obj26;
    lv_obj_t *obj27;
    lv_obj_t *page_banner_btn_4;
    lv_obj_t *page_banner_label_4;
    lv_obj_t *obj28;
    lv_obj_t *discostick_bus_dropdown;
    lv_obj_t *log_bus_dropdown;
    lv_obj_t *obj29;
    lv_obj_t *reboot_btn;
    lv_obj_t *obj30;
    lv_obj_t *obj31;
    lv_obj_t *page_banner_btn_3;
    lv_obj_t *page_banner_label_3;
    lv_obj_t *cal_instruction_label;
    lv_obj_t *cal_next_btn;
    lv_obj_t *cal_save_btn;
    lv_obj_t *cal_min_label;
    lv_obj_t *cal_max_label;
    lv_obj_t *obj32;
    lv_obj_t *obj33;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void create_screen_details();
void tick_screen_details();

void create_screen_settings();
void tick_screen_settings();

void create_screen_calibration();
void tick_screen_calibration();

void create_user_widget_details_num_box(lv_obj_t *parent_obj, int startWidgetIndex);
void tick_user_widget_details_num_box(int startWidgetIndex);

void create_user_widget_page_banner(lv_obj_t *parent_obj, int startWidgetIndex);
void tick_user_widget_page_banner(int startWidgetIndex);

void create_user_widget_details_bool_box(lv_obj_t *parent_obj, int startWidgetIndex);
void tick_user_widget_details_bool_box(int startWidgetIndex);

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

// Color themes

enum Themes {
    THEME_ID_DISCOSTICK_THEME,
};
enum Colors {
    COLOR_ID_LABEL_GREEN,
    COLOR_ID_LABEL_BLUE,
    COLOR_ID_BLUE_DISABLED,
    COLOR_ID_GREEN_DISABLED,
    COLOR_ID_LABEL_ORANGE,
    COLOR_ID_BG_BLACK,
    COLOR_ID_ORANGE_DISABLED,
};
void change_color_theme(uint32_t themeIndex);
extern uint32_t theme_colors[1][7];
extern uint32_t active_theme_index;

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/