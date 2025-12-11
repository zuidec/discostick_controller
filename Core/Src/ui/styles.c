#include "styles.h"
#include "images.h"
#include "fonts.h"

#include "ui.h"
#include "screens.h"

//
// Style: discostick_button
//

void init_style_discostick_button_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff28502e));
    lv_style_set_text_color(style, lv_color_hex(0xff90f59f));
};

lv_style_t *get_style_discostick_button_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_discostick_button_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_discostick_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_discostick_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_discostick_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_discostick_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: discostick_label
//

void init_style_discostick_label_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xff90f59f));
};

lv_style_t *get_style_discostick_label_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_discostick_label_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_discostick_label(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_discostick_label_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_discostick_label(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_discostick_label_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: discostick_slider
//

void init_style_discostick_slider_KNOB_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff3b7643));
    lv_style_set_outline_width(style, 1);
    lv_style_set_outline_color(style, lv_color_hex(0xff4f564d));
};

lv_style_t *get_style_discostick_slider_KNOB_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_discostick_slider_KNOB_DEFAULT(style);
    }
    return style;
};

void init_style_discostick_slider_INDICATOR_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff28502e));
};

lv_style_t *get_style_discostick_slider_INDICATOR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_discostick_slider_INDICATOR_DEFAULT(style);
    }
    return style;
};

void init_style_discostick_slider_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff28502e));
};

lv_style_t *get_style_discostick_slider_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_discostick_slider_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_discostick_slider(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_discostick_slider_KNOB_DEFAULT(), LV_PART_KNOB | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_discostick_slider_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_discostick_slider_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_discostick_slider(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_discostick_slider_KNOB_DEFAULT(), LV_PART_KNOB | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_discostick_slider_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_discostick_slider_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: discostick_dropdown
//

void init_style_discostick_dropdown_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xff90f59f));
    lv_style_set_bg_color(style, lv_color_hex(0xff252725));
};

lv_style_t *get_style_discostick_dropdown_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_discostick_dropdown_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_discostick_dropdown(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_discostick_dropdown_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_discostick_dropdown(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_discostick_dropdown_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
//
//

void add_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*AddStyleFunc)(lv_obj_t *obj);
    static const AddStyleFunc add_style_funcs[] = {
        add_style_discostick_button,
        add_style_discostick_label,
        add_style_discostick_slider,
        add_style_discostick_dropdown,
    };
    add_style_funcs[styleIndex](obj);
}

void remove_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*RemoveStyleFunc)(lv_obj_t *obj);
    static const RemoveStyleFunc remove_style_funcs[] = {
        remove_style_discostick_button,
        remove_style_discostick_label,
        remove_style_discostick_slider,
        remove_style_discostick_dropdown,
    };
    remove_style_funcs[styleIndex](obj);
}

