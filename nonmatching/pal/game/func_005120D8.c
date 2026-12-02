/* Not matching yet. BYTES 13/72 (6 words differ).
 * Differing instruction offsets include 0x8, 0xC, 0x10, 0x14 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_005120D8 nonmatching/pal/game/func_005120D8.c --diff
 */
#include "common.h"
#include "pal/profile_001721E0.h"

s32 func_005120D8(s32 id)
{
    s32 count = D_001721E0.f1C;
    if (count > 0) {
        s64 index = 0;
        const u8 *entry = (const u8 *)&D_001721E0 + 0x228;
        do {
            if (*(const s32 *)entry == id)
                return 1;
            index++;
            entry += sizeof(s32);
        } while (index < count);
    }
    return 0;
}
