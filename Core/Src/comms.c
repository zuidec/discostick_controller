/*
 *	comms.c
 *	(enter file description here)
 *
 *	Created by zuidec on 12/11/25
 */

#include <stdbool.h>
#include <string.h>
#include "comms.h"
#include "com_port.h"

extern com_port_t coll_port;

com_addr_t get_axis_addr(uint8_t axis) {
    switch(axis) {
        case axis_pitch:
        case axis_roll:
            return COM_ADDR_CYCLIC;
        case axis_yaw:
            return COM_ADDR_PEDAL;
        case axis_thrust:
            return COM_ADDR_COLL;
        default:
            return COM_ADDR_NONE;
    }
}

void send_stepper_command(uint8_t axis, bool enable) {
    com_addr_t dest = get_axis_addr(axis);
    if(dest == COM_ADDR_NONE) {
        return;
    }
    com_port_send_cmd(&coll_port, dest, enable ? CMD_STEP_ON : CMD_STEP_OFF, &axis, sizeof(axis));
}

void upload_calibration_factors(axis_handle_t* handle) {
    com_addr_t dest = get_axis_addr(handle->axis);
    if(dest == COM_ADDR_NONE) {
        return;
    }
    uint8_t data[sizeof(axis_calibration_factors_t) + sizeof(uint8_t)];
    data[COM_PACKET_AXIS_OFFSET] = handle->axis;
    memcpy(&data[COM_PACKET_DATA_OFFSET], &handle->calibration, sizeof(axis_calibration_factors_t));
    com_port_send_cmd(&coll_port, dest, CMD_SET_CAL, data, sizeof(data));
}
