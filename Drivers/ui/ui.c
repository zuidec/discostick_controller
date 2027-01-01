#include "ui.h"
#include "screens.h"
#include "images.h"
#include "actions.h"
#include "vars.h"
#include "logger.h"

#define LOG_PREFIX "[ui]"
#define KEYPAD_CANCEL_ID (3)
#define KEYPAD_SUBMIT_ID (7)
#define KEYPAD_ACTION_FLAGS (LV_BUTTONMATRIX_CTRL_NO_REPEAT | LV_BUTTONMATRIX_CTRL_CLICK_TRIG)

static const char* const keypad_map[] = {
    "1", "2", "3", LV_SYMBOL_CLOSE, "\n",
    "4", "5", "6", LV_SYMBOL_OK, "\n",
    "7", "8", "9", LV_SYMBOL_BACKSPACE, "\n",
    "+/-", "0", ".", LV_SYMBOL_LEFT, LV_SYMBOL_RIGHT, ""};

static const lv_buttonmatrix_ctrl_t keypad_ctrl[] = {
    1, 1, 1, KEYPAD_ACTION_FLAGS | 2,
    1, 1, 1, KEYPAD_ACTION_FLAGS | 2,
    1, 1, 1, 2,
    1, 1, 1, 1, 1};

#include <string.h>

static int16_t currentScreen = -1;

static lv_obj_t *getLvglObjectFromIndex(int32_t index) {
    if (index == -1) {
        return 0;
    }
    return ((lv_obj_t **)&objects)[index];
}

void loadScreen(enum ScreensEnum screenId) {
    currentScreen = screenId - 1;
    lv_obj_t *screen = getLvglObjectFromIndex(currentScreen);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
    switch(screenId)    {
        case SCREEN_ID_MAIN:
            log_debug("%sLoaded main screen",LOG_PREFIX);
            break;
        case SCREEN_ID_SETTINGS:
            log_debug("%sLoaded settings screen",LOG_PREFIX);
            break;
        case SCREEN_ID_CALIBRATION:
            log_debug("%sLoaded calibration screen",LOG_PREFIX);
            break;
        case SCREEN_ID_DETAILS:
            log_debug("%sLoaded details screen",LOG_PREFIX);
            break;
        default:
            log_warning("%sAttempted to load unknown screen",LOG_PREFIX);
            break;
    }
}

void ui_init() {
    create_screens();
    ui_setup_keypad();
    loadScreen(SCREEN_ID_MAIN);

}

void ui_tick() {
    tick_screen(currentScreen);
}

static void keypad_draw_cb(lv_event_t* e) {
    lv_draw_task_t* task = lv_event_get_draw_task(e);
    lv_draw_label_dsc_t* label = lv_draw_task_get_label_dsc(task);
    if(label == NULL || label->base.part != LV_PART_ITEMS) {
        return;
    }

    if(label->base.id1 == KEYPAD_CANCEL_ID) {
        label->color = lv_color_hex(0xFF0000);
    }
    else if(label->base.id1 == KEYPAD_SUBMIT_ID) {
        label->color = lv_color_hex(0x00FF00);
    }
}

void ui_setup_keypad(void) {
    lv_obj_t* keypad = objects.details_num_box__details_num_box;
    lv_keyboard_set_map(keypad, LV_KEYBOARD_MODE_NUMBER, keypad_map, keypad_ctrl);
    lv_obj_add_flag(keypad, LV_OBJ_FLAG_SEND_DRAW_TASK_EVENTS);
    lv_obj_add_event_cb(keypad, keypad_draw_cb, LV_EVENT_DRAW_TASK_ADDED, NULL);
}