/* cflags: -G16 */
#include "common.h"

s32 D_0021E0D8[3] = {0};
extern u8 D_0021DC18[];
extern u8 D_0021DC20[3];

/* A slot is available when it is unblocked and any active cooldown has expired. */
s32 func_00163290(s32 slot)
{
    if (D_0021E0D8[slot] == 1) {
        if (D_0021DC18[slot] == 0 && D_0021DC20[slot] == 0) {
            return 1;
        }
        return 0;
    }
    if (D_0021DC18[slot] == 0) {
        return 1;
    }
    return 0;
}

