/* Not matching yet. BYTES 19/72 (14 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00713F30 nonmatching/pal/l00_multiplayer_menu/func_L00_00713F30.c --diff
 */
#include "common.h"
#include "pal/profile_001721E0.h"

extern s32 D_003B1738[];

s32 D_00220BCC = -1;
s32 D_00220BDC = -1;

void func_L00_00713F30(void)
{
    s32 *dest = (s32 *)&D_001721E0.region20.bytes[0x1DC];
    const s32 *record = D_003B1738;
    s32 i;

    for (i = 4; i >= 0; i--) {
        *dest++ = *record;
        record += 11;
    }

    *(s32 *)&D_001721E0.region20.bytes[0x1F4] = D_00220BCC;
    *(s32 *)&D_001721E0.region20.bytes[0x1F0] = D_00220BDC;
}
