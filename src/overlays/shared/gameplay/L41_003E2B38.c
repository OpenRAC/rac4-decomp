#include "common.h"

extern u8 *D_222794;
extern u8 *D_2227B0;

/* Returns the first moby of class 0x266E whose first pvar byte, probably its team, equals the
   argument, or NULL. */
u8 *func_L41_003E2B38(s32 team) {
    u8 *moby;
    u8 *result = 0;

    for (moby = D_222794; moby < D_2227B0; moby += 0x100) {
        if (*(s16 *)(moby + 0xBC) == 0x266E && *(u8 **)(moby + 0xAC) != 0 &&
            **(u8 **)(moby + 0xAC) == team) {
            result = moby;
            break;
        }
    }
    return result;
}
