/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *animated_puff_particle_texture[];

extern u8 *particle_alloc(s32);

// Takes a particle of type 8 from `particle_alloc` when count is not zero and fills it: position from pos,
// colour, 0xA4 at +9 and 0x48 at +3, the byte the pointer `animated_puff_particle_texture` points to, dir, count at +0xA,
// arg3, colour and count again in its vars, and the rate total / count.
void particle_spawn_animated_puff(u128 *pos, u128 *dir, s32 colour, s32 arg3, s32 count, f32 total)
{
    u8 *p;
    u8 *vars;

    if (count == 0) {
        return;
    }
    p = particle_alloc(8);
    if (p != NULL) {
        vars = p + 0x20;
        *(u128 *)(p + 0x10) = *pos;
        p[9] = 0xA4;
        p[3] = 0x48;
        *(s32 *)(p + 4) = colour;
        p[1] = 0;
        *(s32 *)(p + 0xC) = 0;
        p[8] = 0;
        p[2] = *animated_puff_particle_texture[0];
        *(u128 *)(p + 0x20) = *dir;
        *(s16 *)(p + 0xA) = count;
        *(f32 *)(vars + 0x1C) = total / (f32)count;
        *(s32 *)(vars + 0x10) = colour;
        *(s32 *)(vars + 0x18) = count;
        *(s32 *)(vars + 0x14) = arg3;
    }
}
