/*
 * vars.c
 *
 *  Created on: Dec 3, 2025
 *      Author: zuidec
 */

#include <string.h>
#include "vars.h"

#define AXIS_LABEL_LEN 16

volatile int32_t thrust_axis_value;
volatile int32_t pitch_axis_value;
volatile int32_t roll_axis_value;
volatile int32_t yaw_axis_value;
char yaw_axis_label_value[AXIS_LABEL_LEN] = {0};
char pitch_axis_label_value[AXIS_LABEL_LEN] = {0};
char thrust_axis_label_value[AXIS_LABEL_LEN] = {0};
char roll_axis_label_value[AXIS_LABEL_LEN] = {0};

/*
 *  Thrust axis value get/set
 */
int32_t get_var_thrust_axis_value() {
    return thrust_axis_value;
}

void set_var_thrust_axis_value(int32_t value) {
    thrust_axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)snprintf(buf,sizeof(buf),"%ld",value);
    set_var_thrust_axis_label_value(buf);
}
/*
 *  Pitch axis value get/set
 */
int32_t get_var_pitch_axis_value() {
    return pitch_axis_value;
}

void set_var_pitch_axis_value(int32_t value) {
    pitch_axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)snprintf(buf,sizeof(buf),"%ld",value);
    set_var_pitch_axis_label_value(buf);
}
/*
 *  Roll axis value get/set
 */
int32_t get_var_roll_axis_value() {
    return roll_axis_value;
}

void set_var_roll_axis_value(int32_t value) {
    roll_axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)snprintf(buf,sizeof(buf),"%ld",value);
    set_var_roll_axis_label_value(buf);
}
/*
 *  Yaw axis value get/set
 */
int32_t get_var_yaw_axis_value() {
    return yaw_axis_value;
}

void set_var_yaw_axis_value(int32_t value) {
    yaw_axis_value = value;
    char buf[AXIS_LABEL_LEN] = {'\0'};
    (void)snprintf(buf,sizeof(buf),"%ld",value);
    set_var_yaw_axis_label_value(buf);

}

const char *get_var_yaw_axis_label_value() {
    return yaw_axis_label_value;
}

void set_var_yaw_axis_label_value(const char *value) {
    strncpy(yaw_axis_label_value, value, sizeof(yaw_axis_label_value) / sizeof(char));
    yaw_axis_label_value[sizeof(yaw_axis_label_value) / sizeof(char) - 1] = 0;
}

const char *get_var_roll_axis_label_value() {
    return roll_axis_label_value;
}

void set_var_roll_axis_label_value(const char *value) {
    strncpy(roll_axis_label_value, value, sizeof(roll_axis_label_value) / sizeof(char));
    roll_axis_label_value[sizeof(roll_axis_label_value) / sizeof(char) - 1] = 0;
}

const char *get_var_pitch_axis_label_value() {
    return pitch_axis_label_value;
}

void set_var_pitch_axis_label_value(const char *value) {
    strncpy(pitch_axis_label_value, value, sizeof(pitch_axis_label_value) / sizeof(char));
    pitch_axis_label_value[sizeof(pitch_axis_label_value) / sizeof(char) - 1] = 0;
}

const char *get_var_thrust_axis_label_value() {
    return thrust_axis_label_value;
}

void set_var_thrust_axis_label_value(const char *value) {
    strncpy(thrust_axis_label_value, value, sizeof(thrust_axis_label_value) / sizeof(char));
    thrust_axis_label_value[sizeof(thrust_axis_label_value) / sizeof(char) - 1] = 0;
}
