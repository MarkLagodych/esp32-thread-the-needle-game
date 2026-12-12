#ifndef TTN_JOYSTICK_H
#define TTN_JOYSTICK_H


enum
{
    TTN_JOYSTICK_MAX = (1 << 12) - 1
};

void ttn_joystick_init(void);

/** Returns values in range `[0, TTN_JOYSTICK_MAX]` */
int ttn_joystick_read(void);


#endif
