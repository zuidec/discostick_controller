#include "styles.h"
#include "images.h"
#include "fonts.h"

#include "ui.h"
#include "screens.h"

//
// Style: cdu_label
//

void init_style_cdu_label_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0x0dff00));
    lv_style_set_text_font(style, &ui_font_viper_disp_font_bold_14);
};

lv_style_t *get_style_cdu_label_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_label_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_label_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][3]));
};

lv_style_t *get_style_cdu_label_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_label_MAIN_DISABLED(style);
    }
    return style;
};

void add_style_cdu_label(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_label_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_label_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

void remove_style_cdu_label(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_label_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_label_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

//
// Style: cdu_label_button
//

void init_style_cdu_label_button_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0x00fff4));
    lv_style_set_text_font(style, &ui_font_viper_disp_font_bold_14);
};

lv_style_t *get_style_cdu_label_button_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_label_button_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_label_button_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][2]));
    lv_style_set_bg_opa(style, 0);
};

lv_style_t *get_style_cdu_label_button_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_label_button_MAIN_DISABLED(style);
    }
    return style;
};

void add_style_cdu_label_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_label_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_label_button_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

void remove_style_cdu_label_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_label_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_label_button_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

//
// Style: cdu_dropdown
//

void init_style_cdu_dropdown_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0x000000));
    lv_style_set_text_color(style, lv_color_hex(0x00fff4));
    lv_style_set_border_color(style, lv_color_hex(0x00fff4));
    lv_style_set_radius(style, 0);
    lv_style_set_text_font(style, &ui_font_viper_disp_font_bold_14);
};

lv_style_t *get_style_cdu_dropdown_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_dropdown_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_border_color(style, lv_color_hex(0x60807f));
    lv_style_set_text_color(style, lv_color_hex(0x60807f));
};

lv_style_t *get_style_cdu_dropdown_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_MAIN_DISABLED(style);
    }
    return style;
};

void add_style_cdu_dropdown(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_dropdown_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_dropdown_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

void remove_style_cdu_dropdown(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_dropdown_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_dropdown_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

//
// Style: cdu_dropdown_list
//

void init_style_cdu_dropdown_list_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0x000000));
    lv_style_set_radius(style, 0);
    lv_style_set_border_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_text_font(style, &ui_font_viper_disp_font_bold_14);
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
};

lv_style_t *get_style_cdu_dropdown_list_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_list_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_dropdown_list_MAIN_CHECKED_PRESSED(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_text_color(style, lv_color_hex(0x000000));
};

lv_style_t *get_style_cdu_dropdown_list_MAIN_CHECKED_PRESSED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_list_MAIN_CHECKED_PRESSED(style);
    }
    return style;
};

void init_style_cdu_dropdown_list_SCROLLBAR_DEFAULT(lv_style_t *style) {
    lv_style_set_radius(style, 0);
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
};

lv_style_t *get_style_cdu_dropdown_list_SCROLLBAR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_list_SCROLLBAR_DEFAULT(style);
    }
    return style;
};

void add_style_cdu_dropdown_list(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_dropdown_list_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_dropdown_list_MAIN_CHECKED_PRESSED(), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
    lv_obj_add_style(obj, get_style_cdu_dropdown_list_SCROLLBAR_DEFAULT(), LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
};

void remove_style_cdu_dropdown_list(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_dropdown_list_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_dropdown_list_MAIN_CHECKED_PRESSED(), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
    lv_obj_remove_style(obj, get_style_cdu_dropdown_list_SCROLLBAR_DEFAULT(), LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
};

//
// Style: cdu_banner_label
//

void init_style_cdu_banner_label_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][0]));
    lv_style_set_text_font(style, &ui_font_cdu_font_20);
};

lv_style_t *get_style_cdu_banner_label_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_banner_label_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_cdu_banner_label(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_banner_label_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_cdu_banner_label(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_banner_label_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: cdu_banner_label_button
//

void init_style_cdu_banner_label_button_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_text_font(style, &ui_font_cdu_font_20);
    lv_style_set_align(style, LV_ALIGN_RIGHT_MID);
};

lv_style_t *get_style_cdu_banner_label_button_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_banner_label_button_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_banner_label_button_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][2]));
};

lv_style_t *get_style_cdu_banner_label_button_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_banner_label_button_MAIN_DISABLED(style);
    }
    return style;
};

void add_style_cdu_banner_label_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_banner_label_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_banner_label_button_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

void remove_style_cdu_banner_label_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_banner_label_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_banner_label_button_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

//
// Style: cdu_button
//

void init_style_cdu_button_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][5]));
    lv_style_set_radius(style, 0);
    lv_style_set_shadow_width(style, 0);
};

lv_style_t *get_style_cdu_button_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_button_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_button_MAIN_PRESSED(lv_style_t *style) {
    lv_style_set_border_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_border_width(style, 1);
};

lv_style_t *get_style_cdu_button_MAIN_PRESSED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_button_MAIN_PRESSED(style);
    }
    return style;
};

void init_style_cdu_button_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_bg_grad_opa(style, 0);
    lv_style_set_bg_main_opa(style, 0);
    lv_style_set_bg_opa(style, 0);
};

lv_style_t *get_style_cdu_button_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_button_MAIN_DISABLED(style);
    }
    return style;
};

void add_style_cdu_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_button_MAIN_PRESSED(), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_add_style(obj, get_style_cdu_button_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

void remove_style_cdu_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_button_MAIN_PRESSED(), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_remove_style(obj, get_style_cdu_button_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

//
// Style: cdu_slider
//

void init_style_cdu_slider_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_radius(style, 0);
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][0]));
};

lv_style_t *get_style_cdu_slider_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_slider_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_slider_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][3]));
};

lv_style_t *get_style_cdu_slider_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_slider_MAIN_DISABLED(style);
    }
    return style;
};

void init_style_cdu_slider_KNOB_DEFAULT(lv_style_t *style) {
    lv_style_set_radius(style, 0);
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][0]));
};

lv_style_t *get_style_cdu_slider_KNOB_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_slider_KNOB_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_slider_KNOB_DISABLED(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][3]));
};

lv_style_t *get_style_cdu_slider_KNOB_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_slider_KNOB_DISABLED(style);
    }
    return style;
};

void init_style_cdu_slider_INDICATOR_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][0]));
    lv_style_set_radius(style, 0);
};

lv_style_t *get_style_cdu_slider_INDICATOR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_slider_INDICATOR_DEFAULT(style);
    }
    return style;
};

void add_style_cdu_slider(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_slider_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_slider_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_add_style(obj, get_style_cdu_slider_KNOB_DEFAULT(), LV_PART_KNOB | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_slider_KNOB_DISABLED(), LV_PART_KNOB | LV_STATE_DISABLED);
    lv_obj_add_style(obj, get_style_cdu_slider_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

void remove_style_cdu_slider(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_slider_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_slider_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_remove_style(obj, get_style_cdu_slider_KNOB_DEFAULT(), LV_PART_KNOB | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_slider_KNOB_DISABLED(), LV_PART_KNOB | LV_STATE_DISABLED);
    lv_obj_remove_style(obj, get_style_cdu_slider_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

//
// Style: cdu_bar_green
//

void init_style_cdu_bar_green_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][0]));
    lv_style_set_radius(style, 0);
};

lv_style_t *get_style_cdu_bar_green_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_bar_green_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_bar_green_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][3]));
};

lv_style_t *get_style_cdu_bar_green_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_bar_green_MAIN_DISABLED(style);
    }
    return style;
};

void init_style_cdu_bar_green_INDICATOR_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][0]));
    lv_style_set_radius(style, 0);
};

lv_style_t *get_style_cdu_bar_green_INDICATOR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_bar_green_INDICATOR_DEFAULT(style);
    }
    return style;
};

void add_style_cdu_bar_green(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_bar_green_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_bar_green_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_add_style(obj, get_style_cdu_bar_green_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

void remove_style_cdu_bar_green(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_bar_green_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_bar_green_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
    lv_obj_remove_style(obj, get_style_cdu_bar_green_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

//
// Style: cdu_label_orange
//

void init_style_cdu_label_orange_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][4]));
    lv_style_set_text_font(style, &ui_font_viper_disp_font_bold_14);
    lv_style_set_text_align(style, LV_TEXT_ALIGN_CENTER);
    lv_style_set_align(style, LV_ALIGN_TOP_MID);
};

lv_style_t *get_style_cdu_label_orange_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_label_orange_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_label_orange_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][6]));
};

lv_style_t *get_style_cdu_label_orange_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_label_orange_MAIN_DISABLED(style);
    }
    return style;
};

void add_style_cdu_label_orange(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_label_orange_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_label_orange_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

void remove_style_cdu_label_orange(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_label_orange_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_label_orange_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

//
// Style: cdu_screen
//

void init_style_cdu_screen_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][5]));
};

lv_style_t *get_style_cdu_screen_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_screen_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_cdu_screen(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_screen_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_cdu_screen(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_screen_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: cdu_checkbox
//

void init_style_cdu_checkbox_INDICATOR_DEFAULT(lv_style_t *style) {
    lv_style_set_radius(style, 0);
    lv_style_set_border_color(style, lv_color_hex(theme_colors[active_theme_index][0]));
    lv_style_set_border_width(style, 1);
    lv_style_set_bg_opa(style, 0);
};

lv_style_t *get_style_cdu_checkbox_INDICATOR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_checkbox_INDICATOR_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_checkbox_INDICATOR_CHECKED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_bg_opa(style, 0);
};

lv_style_t *get_style_cdu_checkbox_INDICATOR_CHECKED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_checkbox_INDICATOR_CHECKED(style);
    }
    return style;
};

void add_style_cdu_checkbox(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_checkbox_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_checkbox_INDICATOR_CHECKED(), LV_PART_INDICATOR | LV_STATE_CHECKED);
};

void remove_style_cdu_checkbox(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_checkbox_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_checkbox_INDICATOR_CHECKED(), LV_PART_INDICATOR | LV_STATE_CHECKED);
};

//
// Style: cdu_dropdown_child
//

void init_style_cdu_dropdown_child_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0x000000));
    lv_style_set_border_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_text_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_text_font(style, &ui_font_viper_disp_font_bold_14);
    lv_style_set_radius(style, 0);
};

lv_style_t *get_style_cdu_dropdown_child_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_child_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_dropdown_child_SCROLLBAR_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_radius(style, 0);
};

lv_style_t *get_style_cdu_dropdown_child_SCROLLBAR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_child_SCROLLBAR_DEFAULT(style);
    }
    return style;
};

void init_style_cdu_dropdown_child_SELECTED_CHECKED(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(theme_colors[active_theme_index][1]));
    lv_style_set_text_color(style, lv_color_hex(0x000000));
};

lv_style_t *get_style_cdu_dropdown_child_SELECTED_CHECKED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_malloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cdu_dropdown_child_SELECTED_CHECKED(style);
    }
    return style;
};

void add_style_cdu_dropdown_child(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cdu_dropdown_child_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_dropdown_child_SCROLLBAR_DEFAULT(), LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_cdu_dropdown_child_SELECTED_CHECKED(), LV_PART_SELECTED | LV_STATE_CHECKED);
};

void remove_style_cdu_dropdown_child(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cdu_dropdown_child_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_dropdown_child_SCROLLBAR_DEFAULT(), LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_cdu_dropdown_child_SELECTED_CHECKED(), LV_PART_SELECTED | LV_STATE_CHECKED);
};

//
//
//

void add_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*AddStyleFunc)(lv_obj_t *obj);
    static const AddStyleFunc add_style_funcs[] = {
        add_style_cdu_label,
        add_style_cdu_label_button,
        add_style_cdu_dropdown,
        add_style_cdu_dropdown_list,
        add_style_cdu_banner_label,
        add_style_cdu_banner_label_button,
        add_style_cdu_button,
        add_style_cdu_slider,
        add_style_cdu_bar_green,
        add_style_cdu_label_orange,
        add_style_cdu_screen,
        add_style_cdu_checkbox,
        add_style_cdu_dropdown_child,
    };
    add_style_funcs[styleIndex](obj);
}

void remove_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*RemoveStyleFunc)(lv_obj_t *obj);
    static const RemoveStyleFunc remove_style_funcs[] = {
        remove_style_cdu_label,
        remove_style_cdu_label_button,
        remove_style_cdu_dropdown,
        remove_style_cdu_dropdown_list,
        remove_style_cdu_banner_label,
        remove_style_cdu_banner_label_button,
        remove_style_cdu_button,
        remove_style_cdu_slider,
        remove_style_cdu_bar_green,
        remove_style_cdu_label_orange,
        remove_style_cdu_screen,
        remove_style_cdu_checkbox,
        remove_style_cdu_dropdown_child,
    };
    remove_style_funcs[styleIndex](obj);
}