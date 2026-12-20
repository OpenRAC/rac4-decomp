/* cflags: @ee29 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/L00_00529080.c, with the US names. */
#include "common.h"

extern const u8 D_L00_004AF830[];

s32 func_L00_00528B80(const u8 *key) {
    u32 i = 0;

    do {
        u8 value = key[i];
        if (value != D_L00_004AF830[value])
            return 0;
    } while (++i < 8);
    return 1;
}
