/* NTSC-U: BYTES 1/64 (1 word differs).
 * At +0x18 the address addition uses $v0 then $v1; retail uses $v1 then $v0.
 * The legacy catalogue also cuts this function before the tier-one return.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0077A638 nonmatching/l00_multiplayer_menu/func_L00_0077A638.c --diff
 */
#include "common.h"

extern u8 D_172160[];

/* Looks up the threshold for a one-based tier; tier one starts at zero. */
f32 func_L00_0077A638(s32 tier)
{
    s32 i;
    s16 *base;

    if (tier == 1) {
        return 0.0f;
    }
    i = tier - 2;
    base = (s16 *)D_172160;
    base += i;
    return base[0xAF8];
}
