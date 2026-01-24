/*
 *	ui_types.h
 *	(enter file description here)
 *
 *	Created by zuidec on 12/11/25
 */

#ifndef UI_TYPES_H
#define UI_TYPES_H	// BEGIN UI_TYPES_H

#ifdef __cplusplus
extern "C"  {
#endif

/*
 *	Includes
 */
#include "calibration.h"

/*
 *	Defines
 */
#define NANOPRINTF_IMPLEMENTATION

/*
 *	Structs, unions, etc...
 */
typedef enum axis_t {
    axis_pitch,
    axis_roll,
    axis_yaw,
    axis_thrust,
    axis_none,
}axis_t;

typedef enum {
	d_UART1 = 0, d_UART2 = 1, d_UART3 = 2, d_UART4 = 3
} uart_dropdown_value_t;

typedef struct calibration_instructions_t   {
    char* step_one;
    uint32_t step_one_len;
    char* step_two;
    uint32_t step_two_len;
    char* step_three;
    uint32_t step_three_len;
    char* complete;
    uint32_t complete_len;
    uint8_t current_step;
} calibration_instructions_t;

typedef struct axis_handle_t    {
    axis_t axis;
    const char* axis_name;
    bool is_connected;
    bool stepper_enabled;
    char* value_label;
    volatile int32_t axis_value;
    calibration_instructions_t* instructions;
    axis_calibration_factors_t* cal_factors;
} axis_handle_t;

typedef struct {
} uart_dropdown_item_t;

typedef struct {
	char* label;
	uart_dropdown_value_t selected_uart;
} uart_dropdown_t;



/*
 *	Function prototypes
 */
axis_t get_var_selected_axis();
void set_var_selected_axis(axis_t value);
axis_handle_t* get_axis_handle(axis_t value);
void init_axis_handle(axis_handle_t*, axis_t, axis_calibration_factors_t*); 
void set_vars_details_preload(axis_handle_t*);
void set_vars_details_unload(void);
void update_vars_details(axis_handle_t*);
 



#ifdef __cplusplus
}
#endif
#endif	// END UI_TYPES_H
