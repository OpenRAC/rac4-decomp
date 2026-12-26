#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern u8 *flyer_follower_take_from_pool(u128 arg0);
extern void flyer_wander_update(u8 *object);

// Links the objects handed out by `flyer_follower_take_from_pool` into this object's child list, then resets its state and switches to state 1.
s32 flyer_leader_gather_followers(u8 *arg0) {
    u8 *state;
    u8 *child;
    u8 *link;
    u128 seed;
    f32 one;
    s32 i;

    state = *(u8 **)(arg0 + 0xAC);
    *(u8 **)(state + 0x244) = 0;
    for (i = 0; i < *(s32 *)(state + 0x240); i++) {
        child = flyer_follower_take_from_pool(*(u128 *)(arg0 + 0x10));
        if (child != 0) {
            link = *(u8 **)(child + 0xAC);
            *(u8 **)(link + 0x2A0) = arg0;
            *(u8 **)(link + 0x2A4) = *(u8 **)(state + 0x244);
            *(u8 **)(state + 0x244) = child;
        } else {
            break;
        }
    }
    one = 1.0f;
    *(s16 *)(state + 0x26C) = -1;
    *(f32 *)(state + 0x258) = one;
    seed = *(u128 *)(arg0 + 0x10);
    *(u128 *)(state + 0x1E0) = seed;
    *(u128 *)(state + 0x220) = seed;
    *(u128 *)(state + 0x230) = seed;
    *(u128 *)(state + 0x210) = seed;
    *(u128 *)(state + 0x200) = seed;
    *(u128 *)(state + 0x1F0) = seed;
    flyer_wander_update(arg0);
    *(f32 *)(state + 0x258) = one;
    moby_set_state_level(arg0, 1, 0);
    return 1;
}
