#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00223900;

extern u8 *moby_spawn_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_update_bounds(u8 *);

// Creates a moby of class 0x201C with 0x80 bytes of data: copies pos and dir, random angles
// from `rand_range_pal`(-pi, pi), twice its class scale at +0x70, the arguments, then calls
// `moby_update_bounds` and stores it in D_00223900. Returns the moby or NULL.
u8 *moby_201c_spawn(u128 *position, u128 *direction, s32 arg2, s32 arg3, s32 arg4, u128 *target) {
    u8 *moby = moby_spawn_pal(0x201C, 0x80);

    if (moby != NULL) {
        u8 *vars;
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x1FF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        vars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *position;
        *(u128 *)(vars + 0) = *direction;
        *(s32 *)(vars + 0x50) = 0;
        *(f32 *)(moby + 0xF0) = rand_range_pal(-3.1415927f, 3.1415927f);
        *(f32 *)(moby + 0xF4) = rand_range_pal(-3.1415927f, 3.1415927f);
        *(f32 *)(moby + 0xF8) = rand_range_pal(-3.1415927f, 3.1415927f);
        *(s32 *)(moby + 0xFC) = 0;
        *(f32 *)(moby + 0x70) = 2.0f * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(s32 *)(vars + 0x68) = arg4;
        *(u128 *)(vars + 0x40) = *target;
        moby_update_bounds(moby);
        D_00223900 = moby;
        *(s32 *)(vars + 0x58) = 0x2A;
        *(s32 *)(vars + 0x60) = arg3;
        *(s32 *)(vars + 0x64) = arg2;
    }
    return moby;
}
