/* PAL SCES_532.85 near miss.
 * BYTES 8/68 (4 words differ). The count register and record-base scheduling differ.
 * The count is read once and the record table uses its existing shared C identity.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_005D1780 nonmatching/pal/l41_battledome_tower/func_L41_005D1780.c --diff
 */
#include "common.h"

typedef struct {
    u8 unknown0[0x2FEA];
    u8 slot;
    u8 unknown2FEB[0x31F0 - 0x2FEB];
} PlayerRecord;

extern s32 *D_0021DE2C;
extern PlayerRecord D_00347AA0[];

s32 func_L41_005D1780(const PlayerRecord *record)
{
    s32 i = 0;
    const s32 count = *D_0021DE2C;
    if (i < count) {
        const PlayerRecord *entry = D_00347AA0;
        do {
            if (record == entry)
                return entry->slot;
            entry++;
        } while (++i < count);
    }
    return -1;
}
