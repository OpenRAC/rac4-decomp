#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(u8 *, s32, s32);

/* Creates a class 0x262B shot that takes its position, axes and hero from the source's pvars.
   With the second argument zero it fires its spread on the next update; otherwise it follows
   curves to targets. */
u8 *spread_shot_spawn(u8 *source, s32 seeking) {
    u8 *shot = moby_spawn(0x262B, 0xAA0);
    u8 *source_vars;
    u8 *basis;
    u8 *vars;

    if (shot == NULL) {
        return NULL;
    }
    if (source == NULL) {
        return NULL;
    }
    source_vars = *(u8 **)(source + 0xAC);
    *(u8 **)(shot + 0xB8) = source;
    basis = shot + 0xC0;
    *(u8 *)(shot + 0x30) = 0xFF;
    *(u16 *)(shot + 0x32) = 0xFF;
    *(u16 *)(shot + 0x34) |= 0x100;
    *(u8 *)(shot + 0x31) = 1;
    *(u8 *)(shot + 0x67) = 0;
    vars = *(u8 **)(shot + 0xAC);
    *(vu0_q *)(shot + 0x10) = *(vu0_q *)(source_vars + 0x30);
    *(vu0_q *)(shot + 0xC0) = *(vu0_q *)(source_vars + 0x0);
    *(vu0_q *)(basis + 0x10) = *(vu0_q *)(source_vars + 0x10);
    *(vu0_q *)(basis + 0x20) = *(vu0_q *)(source_vars + 0x20);
    *(s32 *)(vars + 0xF0) = *(s32 *)(source_vars + 0x40);
    *(u8 *)(vars + 0xF4) = 0xF;
    *(u8 *)(vars + 0xF6) = 0xF;
    *(u8 *)(vars + 0xF5) = *(u8 *)(source_vars + 0x45);
    *(f32 *)(vars + 0xF8) = rand_range(-3.1415927f, 3.1415927f);
    *(s32 *)(vars + 0xFC) = seeking;
    if (seeking == 0) {
        *(u8 *)(vars + 0xF7) = 1;
    } else {
        *(s32 *)(vars + 0xA98) = 0xF;
    }
    moby_set_state(shot, 0, -1);
    return shot;
}
