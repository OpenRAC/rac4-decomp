/* NTSC-U: MATCH (76 bytes; native US).
 * The table relocation agrees. The legacy overlay catalogue cuts this function
 * at 56 bytes and lists its loop tail as func_L00_0077B8D8.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0077B8A0 nonmatching/l00_multiplayer_menu/func_L00_0077B8A0.c --diff
 */
#include "common.h"

extern u8 D_172160[];

/* Returns the first tier whose threshold is above value, capped at ten. */
s32 func_L00_0077B8A0(f32 value)
{
    s32 i = 0;
    u8 *base = D_172160;
    s16 *threshold = (s16 *)(base + 0x15F0);

    for (; i < 10; ++i, ++threshold) {
        if (value < *threshold)
            return i + 1;
    }
    return 10;
}
