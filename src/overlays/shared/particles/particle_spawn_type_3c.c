/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern u8 *D_00298A2C[];

extern u8 *particle_alloc(s32);
extern void *local_hero_get(s32 arg0);

// Takes a particle of type 0x3C from `particle_alloc` and fills it: position from pos, dir and arg7 in its vars,
// arg5 at vars +0x1C and, when arg5 is 1, pos minus the player position at +0x30; then colour, flags from arg6,
// 0x48 at +3, scale * 210000 at +0xC, arg4 at +8, the byte D_00298A2C points to at +2 and count at +0xA.
u8 *particle_spawn_type_3c(vu0_q pos, vu0_q dir, s32 colour, s32 lifetime, u8 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale)
{
    u8 *p;
    u8 *vars;
    vu0_q d;

    p = particle_alloc(0x3C);
    if (p != NULL) {
        vars = p + 0x20;
        *(f32 *)(vars + 0) = vec_x(dir);
        *(vu0_q *)(p + 0x10) = pos;
        *(f32 *)(vars + 4) = vec_y(dir);
        *(f32 *)(vars + 8) = vec_z(dir);
        *(s32 *)(vars + 0xC) = arg7;
        *(s32 *)(vars + 0x1C) = arg5;
        if (arg5 == 1) {
            u8 *player = local_hero_get(0);
            __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "0"(*(vu0_q *)(p + 0x10)), "j"(*(vu0_q *)(player + 0xA0)));
            vec_unpack((f32 *)(p + 0x30), d);
        }
        *(s32 *)(p + 4) = colour;
        p[9] = ((arg6 >> 5) << 4) + 1;
        p[3] = 0x48;
        *(f32 *)(p + 0xC) = scale * 210000.0f;
        p[8] = arg4;
        p[1] = 0;
        p[2] = *D_00298A2C[0];
        *(s16 *)(p + 0xA) = lifetime;
    }
    return p;
}
