#include "common.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0x20];
    u8 state;
    char _p21[0x13];
    u8 mode_flags;
};


/* Returns 1 when the state is 11 or higher, or the state is 1 and bit 0 of byte 0x34 is clear. */
s32 func_L01_00512A48(Moby *moby) {
    s32 result;
    u8 state;

    state = moby->state;
    result = 0;
    if ((state >= 0xBU) || (((moby->mode_flags ^ 1) & 1) && (state == 1))) {
        result = 1;
    }
    return result;
}
