/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E72D0 (NTSC-U func_003E7188, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

typedef struct { u32 next, last, first; s32 context; s32 (*callback)(s32, u32); } GuiSweep;
/* Calls the callback for the next n indexes, wrapping from the last back to the first; returns 1
   if any call returned nonzero. */
s32 gui_sweep_step(GuiSweep *sweep, s32 n) {
    s32 any = 0;
    u32 x, v;
    while (n > 0) {
        n--;
        any |= (sweep->callback(sweep->context, sweep->next) != 0);
        x = sweep->next + 1;
        sweep->next = x;
        v = sweep->last < x ? sweep->first : x;
        sweep->next = v;
    }
    return any;
}
