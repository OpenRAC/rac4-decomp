#include "common.h"
#include "names/core.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 D_172160[];

/* Returns the stored server time at +0x130 of the net state advanced by the milliseconds,
   converted to seconds, elapsed since it was saved. */
s32 func_L00_0077CBF8(s32 player) {
    u8 *net;
    u64 now;
    u64 elapsed;

    now = timer_get_ticks();
    net = (u8 *)D_172160;
    elapsed = func_0012FEB0(now, 0x24000);
    elapsed = func_0012FEB0(elapsed - *(u64 *)(net + 0x138), 0x3E8);
    return *(s32 *)(net + 0x130) + (s32)elapsed;
}
