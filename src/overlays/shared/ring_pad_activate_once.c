#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f00[0x20];
    u8 state;
    u8 f21[0x0F];
    u8 f30;
} Moby;

typedef Moby Obj;

extern void func_00591BD8(Obj *o, u8 state, s32 type);

/* Sets the update distance of a pad in state 0 to 0xFF and moves it to state 1; returns whether it did. */
s32 ring_pad_activate_once(Moby *arg0) {
    s32 res;

    if (arg0->state == 0) {
        arg0->f30 = 0xFF;
        func_00591BD8(arg0, 1, -1);
        res = 1;
    } else {
        res = 0;
    }
    return res;
}
