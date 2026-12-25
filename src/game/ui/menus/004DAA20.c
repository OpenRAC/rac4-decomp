#include "common.h"

typedef struct {
    u8 pad00[0x18];
    s32 unlocked;
    u8 pad1C[0xA];
    u8 flag;
    u8 pad27[0xF];
    s16 limit;
} ShopProgress;

extern ShopProgress D_00171B40;

/* Check the shop's always available IDs, progress limit and unlock mask. */
s32 func_004DAA20(s32 id)
{
    const ShopProgress *progress;

    if (id == 0 || id == 5) {
available:
        return 1;
    }

    progress = &D_00171B40;
    if (progress->limit >= id)
        goto available;
    if (id < 5 && progress->flag)
        return 1;
    return (D_00171B40.unlocked >> id) & 1;
}
