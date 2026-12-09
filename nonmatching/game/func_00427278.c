/*
 * Native NTSC-U match; held for PAL binding verification. The PAL occupancy
 * array D_00222DD0 needs independent proof in main and Frontbin; the NTSC-U
 * bindings are verified.
 * Check: python3 tools/check_func.py --version us func_00427278 nonmatching/game/func_00427278.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 player;
    u8 pad14[0x204];
    s32 time;
} Type1;

typedef struct {
    s32 slot;
    s32 time;
} Type2;

extern Type1 D_00172160;
extern s32 D_00222DD0[][6];
extern Type2 D_003CEDD0[8];

s32 func_00427278(void)
{
    s32 slot;
    s32 *occupied = D_00222DD0[D_00172160.player];

    for (slot = 0; slot < 6; slot++) {
        s32 i;

        if (occupied[slot] != 0)
            continue;

        for (i = 0; i < 8; i++) {
            if (D_003CEDD0[i].slot == slot) {
                if (D_00172160.time - 2000 < D_003CEDD0[i].time)
                    break;
                D_003CEDD0[i].slot = -1;
            }
        }
        if (i < 8)
            continue;

        for (i = 0; i < 8; i++) {
            if (D_003CEDD0[i].slot == -1) {
                D_003CEDD0[i].slot = slot;
                D_003CEDD0[i].time = D_00172160.time;
                break;
            }
        }
        return slot;
    }
    return -1;
}
