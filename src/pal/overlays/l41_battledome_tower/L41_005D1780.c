/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0061BF68. */
#include "common.h"

typedef struct {
    u8 pad00[0x2FEA];
    u8 slot;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} PlayerRecord;

extern s32 *D_0021DE2C;
extern PlayerRecord D_00347AA0[];

s32 func_L41_005D1780(const PlayerRecord *record)
{
    s32 i;

    for (i = 0; i < *D_0021DE2C; i++) {
        const PlayerRecord *entry = &D_00347AA0[i];
        if (record == entry) {
            return entry->slot;
        }
    }
    return -1;
}
