/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby/L15_004A2560.c, with the US names. */
#include "common.h"
#include "names/resident_data.h"

extern s32 current_level;

/* Returns 1 when the word at pvars+0x70 is zero, unless the level is 15 and the word at +0x78 is
   set. */
s32 func_L15_004A0E30(void *moby) {
    void *vars;

    vars = (*(void **)((s8 *)(moby) + (0xAC)));
    if (((*(s32 *)((s8 *)(vars) + (0x70))) == 0) && ((current_level != 0xF) || ((*(s32 *)((s8 *)(vars) + (0x78))) == 0))) {
        return 1;
    }
    return 0;
}
