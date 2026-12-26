#include "common.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *flyer_follower_take_from_pool(u128);
extern void flyer_wander_update(u8 *);
extern void func_00474368(u8 *, s32, s32);

/* Link up to vars+0x240 objects returned by `flyer_follower_take_from_pool` into the list at vars+0x244, then reset the stored positions to the moby position. */
s32 flyer_leader_gather_followers(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *member;
    u8 *mvars;
    s32 i;
    u128 pos;

    *(u8 **)(vars + 0x244) = 0;
    for (i = 0; i < *(s32 *)(vars + 0x240); i++) {
        member = flyer_follower_take_from_pool(*(u128 *)(moby + 0x10));
        if (member != 0) {
            mvars = *(u8 **)(member + 0xAC);
            *(u8 **)(mvars + 0x2A0) = moby;
            *(u8 **)(mvars + 0x2A4) = *(u8 **)(vars + 0x244);
            *(u8 **)(vars + 0x244) = member;
        } else {
            break;
        }
    }
    *(s16 *)(vars + 0x26C) = -1;
    *(f32 *)(vars + 0x258) = 1.0f;
    pos = *(u128 *)(moby + 0x10);
    *(u128 *)(vars + 0x1E0) = pos;
    *(u128 *)(vars + 0x220) = pos;
    *(u128 *)(vars + 0x230) = pos;
    *(u128 *)(vars + 0x210) = pos;
    *(u128 *)(vars + 0x200) = pos;
    *(u128 *)(vars + 0x1F0) = pos;
    flyer_wander_update(moby);
    *(f32 *)(vars + 0x258) = 1.0f;
    func_00474368(moby, 1, 0);
    return 1;
}
