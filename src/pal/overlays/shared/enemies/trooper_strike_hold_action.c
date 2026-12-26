#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern int timer_tick_short(void *);
extern short rand_int_pal(int, int);
extern void moby_stop_action(void *, int, int);
extern void encounter_refund_reinforcement(void *);
extern void func_00474368(void *, int, int);

// PAL version of func_L01_004C22F0: handle an event for the object; event 0 stores a
// `rand_int_pal` frame count at +0x4A0, converted to 50 Hz ((n * 5 + 2) / 6), event 1
// runs `moby_stop_action` once the +0x4A0 check passes, event 4 runs `encounter_refund_reinforcement` and
// moves to state 3 (-1). Always returns 1.
int trooper_strike_hold_action(void *object, int event) {
    unsigned char *linked = *(unsigned char **)((char *)object + 0xAC);
    switch (event) {
    case 0:
        *(short *)(linked + 0x4A0) = (rand_int_pal(0x1E, 0x2D) * 5 + 2) / 6;
        break;
    case 1:
        if (timer_tick_short(linked + 0x4A0) != 0)
            moby_stop_action(object, linked[0x123], 0);
        break;
    case 4:
        encounter_refund_reinforcement(object);
        func_00474368(object, 3, -1);
        break;
    }
    return 1;
}
