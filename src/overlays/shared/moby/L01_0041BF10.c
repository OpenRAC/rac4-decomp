#include "common.h"
#include "names/game.h"
s32 timer_tick_short(s32);                             /* extern */
s32 moby_delete(void *);                      /* extern */

/* Ticks the timer at the start of the pvars; while it runs it also ticks the one at +4, and when
   it ends the moby is removed. */
void func_L01_0041BF10(void *moby) {
    s32 pvars;

    pvars = (*(s32 *)((u8 *)(moby) + 0xAC));
    if (timer_tick_short(pvars) == 0) {
        timer_tick_short(pvars + 4);
        return;
    }
    moby_delete(moby);
}
