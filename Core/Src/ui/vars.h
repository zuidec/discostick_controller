#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations



// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_THRUST_AXIS_VALUE = 0,
    FLOW_GLOBAL_VARIABLE_PITCH_AXIS_VALUE = 1,
    FLOW_GLOBAL_VARIABLE_ROLL_AXIS_VALUE = 2,
    FLOW_GLOBAL_VARIABLE_YAW_AXIS_VALUE = 3,
    FLOW_GLOBAL_VARIABLE_THRUST_AXIS_LABEL_VALUE = 4,
    FLOW_GLOBAL_VARIABLE_PITCH_AXIS_LABEL_VALUE = 5,
    FLOW_GLOBAL_VARIABLE_ROLL_AXIS_LABEL_VALUE = 6,
    FLOW_GLOBAL_VARIABLE_YAW_AXIS_LABEL_VALUE = 7
};

// Native global variables

extern int32_t get_var_thrust_axis_value();
extern void set_var_thrust_axis_value(int32_t value);
extern int32_t get_var_pitch_axis_value();
extern void set_var_pitch_axis_value(int32_t value);
extern int32_t get_var_roll_axis_value();
extern void set_var_roll_axis_value(int32_t value);
extern int32_t get_var_yaw_axis_value();
extern void set_var_yaw_axis_value(int32_t value);
extern const char *get_var_thrust_axis_label_value();
extern void set_var_thrust_axis_label_value(const char *value);
extern const char *get_var_pitch_axis_label_value();
extern void set_var_pitch_axis_label_value(const char *value);
extern const char *get_var_roll_axis_label_value();
extern void set_var_roll_axis_label_value(const char *value);
extern const char *get_var_yaw_axis_label_value();
extern void set_var_yaw_axis_label_value(const char *value);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/