/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct ItemDispenserMoby ItemDispenserMoby;
struct ItemDispenserMoby {
    char _p0[0x20];
    u8 state;
};

/* Returns 1 when the moby is in state 1 or 4. */
s32 func_L01_00517020(ItemDispenserMoby *moby) {
    s32 result;
    u8 state;

    state = moby->state;
    result = 0;
    if ((state == 1) || (state == 4)) {
        result = 1;
    }
    return result;
}
