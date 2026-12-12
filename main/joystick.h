#ifndef PONG_JOYSTICK_H
#define PONG_JOYSTICK_H


enum
{
    PONG_JOYSTICK_MAX = (1 << 12) - 1
};

void pong_joystick_init(void);

/** Returns values in range `[0, PONG_JOYSTICK_MAX]` */
int pong_joystick_read(void);


#endif
