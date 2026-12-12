#ifndef TTN_JOYSTICK_H
#define TTN_JOYSTICK_H

#include "utils.h"

void ttn_joystick_init(void);

/** Returns values in range `[-1.0, 1.0)` */
fixed ttn_joystick_read(void);


#endif
