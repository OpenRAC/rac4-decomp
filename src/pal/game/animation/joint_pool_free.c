#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 joint_pool_entries;
extern s32 D_00221554;
extern s32 D_00221560;
extern s32 D_00221564;
extern s32 D_00221568;
extern s32 D_0022156C;

/* Marks a moby's block in the joint pool as freed, to be reclaimed by the next compaction. */
void joint_pool_free(u8 *moby) {
    s32 key;
    s32 lo;
    s32 hi;
    s32 mid;
    u8 *s;

    if (*(s32 *)(moby + 0x58) == 0 || *(u8 **)(moby + 0x24) == 0 || (*(u8 **)(moby + 0x24))[8] == 0) {
        return;
    }
    key = (*(s32 *)(moby + 0x58) - D_00221554) >> 6;
    lo = 0;
    hi = D_00221564;
    mid = (hi + lo) >> 1;
    while (1) {
        s = (u8 *)(mid * 8 + joint_pool_entries);
        if (key < *(u16 *)(s + 4)) {
            hi = mid - 1;
        } else if (*(u16 *)(s + 4) < key) {
            lo = mid + 1;
        } else {
            break;
        }
        mid = (hi + lo) >> 1;
    }
    s[7] = 1;
    D_00221568++;
    D_00221560 += (*(u8 **)(moby + 0x24))[8];
    if (mid < D_0022156C) {
        D_0022156C = mid;
    }
}
