/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x6C];
    s32 time_limit_seconds;
    s32 timer;
} Sub4CF9B8;

typedef struct {
    u8 pad0[0xAC];
    Sub4CF9B8 *fAC;
} Arg4CF9B8;

/* Returns true when the objective has a time limit and its timer has run out. */
s64 func_L02_004CF9B8(Arg4CF9B8 *moby) {
    Sub4CF9B8 *pvars = moby->fAC;
    s64 time_up = 0;
    s32 t;

    if (pvars->time_limit_seconds > 0) {
        time_up = (t = pvars->timer <= 0);
    }
    return time_up;
}
