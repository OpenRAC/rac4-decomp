/* Not matching yet. BYTES 8/68 (4 words differ).
 * Differing instruction offsets include 0x8, 0xC, 0x18, 0x1C.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_005D1780 nonmatching/pal/l41_battledome_tower/func_L41_005D1780.c --diff
 */
#include "common.h"

typedef struct {
    u8 unknown0[0x2FEA];
    u8 slot;
    u8 unknown2FEB[0x31F0 - 0x2FEB];
} PlayerRecord;

extern s32 *D_0021DE2C;
extern PlayerRecord D_L41_00347AA0[];

s32 func_L41_005D1780(const PlayerRecord *record)
{
    s32 i = 0;
    if (i < *D_0021DE2C) {
        const PlayerRecord *entry = D_L41_00347AA0;
        const s32 count = *D_0021DE2C;
        do {
            if (record == entry)
                return entry->slot;
            entry++;
        } while (++i < count);
    }
    return -1;
}
