#ifndef EEZ_LVGL_UI_STYLES_H
#define EEZ_LVGL_UI_STYLES_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Style: discostick_button
lv_style_t *get_style_discostick_button_MAIN_DEFAULT();
void add_style_discostick_button(lv_obj_t *obj);
void remove_style_discostick_button(lv_obj_t *obj);

// Style: discostick_label
lv_style_t *get_style_discostick_label_MAIN_DEFAULT();
void add_style_discostick_label(lv_obj_t *obj);
void remove_style_discostick_label(lv_obj_t *obj);

// Style: discostick_slider
lv_style_t *get_style_discostick_slider_KNOB_DEFAULT();
lv_style_t *get_style_discostick_slider_INDICATOR_DEFAULT();
lv_style_t *get_style_discostick_slider_MAIN_DEFAULT();
void add_style_discostick_slider(lv_obj_t *obj);
void remove_style_discostick_slider(lv_obj_t *obj);

// Style: discostick_dropdown
lv_style_t *get_style_discostick_dropdown_MAIN_DEFAULT();
void add_style_discostick_dropdown(lv_obj_t *obj);
void remove_style_discostick_dropdown(lv_obj_t *obj);



#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_STYLES_H*/