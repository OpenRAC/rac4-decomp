/* PAL SCES_532.85 near miss.
 * BYTES 4/84 (1 word differs). The result narrowing instruction replaces a register move at +0x38. All 14 PAL
 * overlays give the same result and the player query call relocation matches in each.
 * The input object holds the table at +0x26E4, slot at +0x2F10 and state at +0x25D4. The typed call uses the
 * matched C symbol func_L00_006FF400 for the PAL query family.
 * Run python3 tools/check_func.py --version pal func_L00_006CF328
 * nonmatching/pal/shared/func_L00_006CF328.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x25D4];
    s32 f25D4;
    u8 pad25D8[0x10C];
    u8 *f26E4;
    u8 pad26E8[0x828];
    u8 f2F10;
} Type1;

extern s32 func_L00_006FF400(u8 *, s32);

/* Test the player slot and check that its state differs from 20. */
s32 func_L00_006CF328(const Type1 *object)
{
    s32 flag;
    s32 result = 0;

    if (func_L00_006FF400(object->f26E4, object->f2F10)) {
        flag = object->f25D4 != 0x14;
        result = (u16)flag;
    }
    return result;
}
