/*
 *	comms.h
 *	(enter file description here)
 *
 *	Created by zuidec on 12/11/25
 */

#ifndef COMMS_H
#define COMMS_H	// BEGIN COMMS_H

#ifdef __cplusplus
extern "C"  {
#endif

/*
 *	Includes
 */
#include <stdbool.h>
#include "axis_control.h"
#include "com_port.h"

/*
 *	Defines
 */



/*
 *	Structs, unions, etc...
 */



/*
 *	Function prototypes
 */

void upload_calibration_factors(axis_handle_t*);
com_addr_t get_axis_addr(uint8_t axis);
void send_stepper_command(uint8_t, bool);


#ifdef __cplusplus
}
#endif

#endif	// END COMMS_H
