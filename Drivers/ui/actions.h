#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_load_screen_main(lv_event_t * e);
extern void action_load_screen_settings(lv_event_t * e);
extern void action_discostick_uart_update(lv_event_t * e);
extern void action_log_uart_update(lv_event_t * e);
extern void action_log_uart_switch_toggled(lv_event_t * e);
extern void action_details_back(lv_event_t * e);
extern void action_details_msg_box_cancel(lv_event_t * e);
extern void action_details_msg_box_submit(lv_event_t * e);
extern void action_details_set_physical_max(lv_event_t * e);
extern void action_details_set_physical_min(lv_event_t * e);
extern void action_details_set_inferred_zero(lv_event_t * e);
extern void action_details_set_symmetric(lv_event_t * e);
extern void action_details_set_alpha(lv_event_t * e);
extern void action_details_set_stepper(lv_event_t * e);
extern void action_details_set_zero(lv_event_t * e);
extern void action_calibration_save(lv_event_t * e);
extern void action_calibration_back(lv_event_t * e);
extern void action_calibration_next(lv_event_t * e);
extern void action_pitch_calibrate_axis(lv_event_t * e);
extern void action_pitch_show_details(lv_event_t * e);
extern void action_roll_calibrate_axis(lv_event_t * e);
extern void action_roll_show_details(lv_event_t * e);
extern void action_thrust_calibrate_axis(lv_event_t * e);
extern void action_thrust_show_details(lv_event_t * e);
extern void action_yaw_calibrate_axis(lv_event_t * e);
extern void action_yaw_show_details(lv_event_t * e);
extern void action_details_msg_box_false(lv_event_t * e);
extern void action_details_msg_box_true(lv_event_t * e);
extern void action_system_reboot(lv_event_t * e);
extern void action_update_cyclic_box(lv_event_t * e);

    


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/
