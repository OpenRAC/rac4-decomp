/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EAB210(u32 *);
extern u32 D_00168BA4[], D_00168BA8[];

/* Add the elapsed ticks to the running total. */
s32 func_01EABC10__pal(u32 *out)
{
    u32 now, delta, result;
    u32 *previous, *total;
    s32 status = func_01EAB210(&now);

    previous = D_00168BA4;
    total = D_00168BA8;
    delta = now - *previous;
    result = *total + delta;
    *previous = now;
    *total = result;
    *out = result;
    return status;
}
