#ifndef EEZ_LVGL_UI_STYLES_H
#define EEZ_LVGL_UI_STYLES_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Style: cdu_label
lv_style_t *get_style_cdu_label_MAIN_DEFAULT();
lv_style_t *get_style_cdu_label_MAIN_DISABLED();
void add_style_cdu_label(lv_obj_t *obj);
void remove_style_cdu_label(lv_obj_t *obj);

// Style: cdu_label_button
lv_style_t *get_style_cdu_label_button_MAIN_DEFAULT();
lv_style_t *get_style_cdu_label_button_MAIN_DISABLED();
void add_style_cdu_label_button(lv_obj_t *obj);
void remove_style_cdu_label_button(lv_obj_t *obj);

// Style: cdu_dropdown
lv_style_t *get_style_cdu_dropdown_MAIN_DEFAULT();
lv_style_t *get_style_cdu_dropdown_MAIN_DISABLED();
void add_style_cdu_dropdown(lv_obj_t *obj);
void remove_style_cdu_dropdown(lv_obj_t *obj);

// Style: cdu_dropdown_list
lv_style_t *get_style_cdu_dropdown_list_MAIN_DEFAULT();
lv_style_t *get_style_cdu_dropdown_list_MAIN_CHECKED_PRESSED();
lv_style_t *get_style_cdu_dropdown_list_SCROLLBAR_DEFAULT();
void add_style_cdu_dropdown_list(lv_obj_t *obj);
void remove_style_cdu_dropdown_list(lv_obj_t *obj);

// Style: cdu_banner_label
lv_style_t *get_style_cdu_banner_label_MAIN_DEFAULT();
void add_style_cdu_banner_label(lv_obj_t *obj);
void remove_style_cdu_banner_label(lv_obj_t *obj);

// Style: cdu_banner_label_button
lv_style_t *get_style_cdu_banner_label_button_MAIN_DEFAULT();
lv_style_t *get_style_cdu_banner_label_button_MAIN_DISABLED();
void add_style_cdu_banner_label_button(lv_obj_t *obj);
void remove_style_cdu_banner_label_button(lv_obj_t *obj);

// Style: cdu_button
lv_style_t *get_style_cdu_button_MAIN_DEFAULT();
lv_style_t *get_style_cdu_button_MAIN_PRESSED();
lv_style_t *get_style_cdu_button_MAIN_DISABLED();
void add_style_cdu_button(lv_obj_t *obj);
void remove_style_cdu_button(lv_obj_t *obj);

// Style: cdu_slider
lv_style_t *get_style_cdu_slider_MAIN_DEFAULT();
lv_style_t *get_style_cdu_slider_MAIN_DISABLED();
lv_style_t *get_style_cdu_slider_KNOB_DEFAULT();
lv_style_t *get_style_cdu_slider_KNOB_DISABLED();
lv_style_t *get_style_cdu_slider_INDICATOR_DEFAULT();
void add_style_cdu_slider(lv_obj_t *obj);
void remove_style_cdu_slider(lv_obj_t *obj);

// Style: cdu_bar_green
lv_style_t *get_style_cdu_bar_green_MAIN_DEFAULT();
lv_style_t *get_style_cdu_bar_green_MAIN_DISABLED();
lv_style_t *get_style_cdu_bar_green_INDICATOR_DEFAULT();
void add_style_cdu_bar_green(lv_obj_t *obj);
void remove_style_cdu_bar_green(lv_obj_t *obj);

// Style: cdu_label_orange
lv_style_t *get_style_cdu_label_orange_MAIN_DEFAULT();
lv_style_t *get_style_cdu_label_orange_MAIN_DISABLED();
void add_style_cdu_label_orange(lv_obj_t *obj);
void remove_style_cdu_label_orange(lv_obj_t *obj);

// Style: cdu_screen
lv_style_t *get_style_cdu_screen_MAIN_DEFAULT();
void add_style_cdu_screen(lv_obj_t *obj);
void remove_style_cdu_screen(lv_obj_t *obj);

// Style: cdu_checkbox
lv_style_t *get_style_cdu_checkbox_INDICATOR_DEFAULT();
lv_style_t *get_style_cdu_checkbox_INDICATOR_CHECKED();
void add_style_cdu_checkbox(lv_obj_t *obj);
void remove_style_cdu_checkbox(lv_obj_t *obj);

// Style: cdu_dropdown_child
lv_style_t *get_style_cdu_dropdown_child_MAIN_DEFAULT();
lv_style_t *get_style_cdu_dropdown_child_SCROLLBAR_DEFAULT();
lv_style_t *get_style_cdu_dropdown_child_SELECTED_CHECKED();
void add_style_cdu_dropdown_child(lv_obj_t *obj);
void remove_style_cdu_dropdown_child(lv_obj_t *obj);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_STYLES_H*/