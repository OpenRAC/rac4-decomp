#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_L00_005DD000(s32, s32);
extern f32 func_L00_005E6118(f32, f32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Spawns a tumbling debris piece (class 0x2455) with a position, velocity, gravity, lifetime in
   frames and random spin rates, scaling it by `size`; returns it or NULL. */
u8 *debris_piece_spawn(u128 position, u128 velocity, s32 lifetime, f32 gravity, f32 size) {
    u8 *moby;
    u8 *pvars;
    u8 *ret;
    f32 c1;
    f32 c2;

    moby = func_L00_005DD000(0x2455, 0x20);
    if (moby != NULL) {
        pvars = *(u8 **)(moby + 0xAC);
        *(s16 *)(moby + 0x32) = 0x20;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(f32 *)(moby + 0x70) = *(f32 *)(moby + 0x70) * (size * 0.4f);
        *(u128 *)(moby + 0x10) = position;
        c1 = 0.104719765f;
        c2 = 0.209439531f;
        *(u128 *)pvars = velocity;
        *(f32 *)(pvars + 0x10) = gravity;
        *(s16 *)(pvars + 0x14) = lifetime;
        *(s16 *)(pvars + 0x16) = lifetime - 0xF;
        *(f32 *)(pvars + 0x18) = func_L00_005E6118(c1, c2);
        *(f32 *)(pvars + 0x1C) = func_L00_005E6118(c1, c2);
        moby_set_state_level(moby, 0, -1);
        ret = moby;
    } else {
        ret = NULL;
    }
    return ret;
}
