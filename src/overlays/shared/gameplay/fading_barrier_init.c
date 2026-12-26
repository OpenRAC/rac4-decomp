#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 fading_barrier_spawn_beam(u8 *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 multiplayer_match_mode;

/* Reset the object's linked record, set its flags and call `moby_set_state_level` with state 1. */
void fading_barrier_init(u8 *arg0) {
    u8 *s1;

    s1 = *(u8 **)(arg0 + 0xAC);
    *(s32 *)(s1 + 0x8) = fading_barrier_spawn_beam(arg0);
    arg0[0x31] = 0;
    *(u16 *)(arg0 + 0x34) |= 1;
    if (multiplayer_match_mode == 1) {
        arg0[0x30] = 0x80;
    }
    *(s32 *)(s1 + 0xC) = 0;
    moby_set_state_level(arg0, 1, -1);
    s1[0x16] = 1;
}
