
#include "ui.h"
#include "actions.h"
#include "vars.h"
#include "lvgl/lvgl.h"

void action_load_screen_main(lv_event_t * e)    {
    lv_event_code_t event = lv_event_get_code(e);
	if(event==LV_EVENT_PRESSED) {
        loadScreen(SCREEN_ID_MAIN);     
    }
}

void action_load_screen_settings(lv_event_t * e)    {
    lv_event_code_t event = lv_event_get_code(e);
	if(event==LV_EVENT_PRESSED) {
		//set_var_log_uart_dropdown_enabled(get_var_log_bus_enabled() ? false : true);
		loadScreen(SCREEN_ID_SETTINGS);

    }
}

void action_pitch_calibrate_axis(lv_event_t * e)    {

}

void action_discostick_uart_update(lv_event_t * e)  {
    lv_event_code_t event = lv_event_get_code(e);
	if(event==LV_EVENT_VALUE_CHANGED) {
        int32_t cur_val = lv_dropdown_get_selected(objects.discostick_bus_dropdown);
		set_var_discostick_bus_uart(cur_val);
    }
}

void action_log_uart_update(lv_event_t * e) {
    lv_event_code_t event = lv_event_get_code(e);
	if(event==LV_EVENT_VALUE_CHANGED) {
		if(event==LV_EVENT_VALUE_CHANGED) {
	        int32_t cur_val = lv_dropdown_get_selected(objects.log_bus_dropdown);
			set_var_log_bus_uart(cur_val);
	    }
	}
}

void action_log_uart_switch_toggled(lv_event_t * e)	{
    lv_event_code_t event = lv_event_get_code(e);
	if(event==LV_EVENT_VALUE_CHANGED) {

    }
}


