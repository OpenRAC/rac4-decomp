#include "common.h"

/* Returns 1 when a state 0x17 is pending for a frame, or the last state received is 0x17 to
   0x19. */
s32 func_L00_006EE770(void *hero) {
    if ((((*(u8 *)((s8 *)(hero) + (0x2F2F))) != 0xFF) && ((*(u8 *)((s8 *)(hero) + (0x2F2D))) == 0x17)) || (((*(u32 *)((s8 *)(hero) + (0x3A80))) - 0x17U) < 3U)) {
        return 1;
    }
    return 0;
}
