#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_load_screen_main(lv_event_t * e);
extern void action_load_screen_settings(lv_event_t * e);
extern void action_pitch_calibrate_axis(lv_event_t * e);
extern void action_discostick_uart_update(lv_event_t * e);
extern void action_log_uart_update(lv_event_t * e);
extern void action_log_uart_switch_toggled(lv_event_t * e);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/