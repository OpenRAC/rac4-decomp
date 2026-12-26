/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"


extern u8 *particle_alloc(s32);
extern u8 *D_L01_00298BD4[];
extern s32 game_state;

/* Spawns a streak particle with a velocity, a fade colour and a lifetime. */
u8 *particle_spawn_tailed_streak(vu0_q *position, vu0_q *velocity, s32 life, s32 color, f32 size, f32 a, f32 b, f32 tailSize) {
    u8 *particle;
    vu0_q v;
    vu0_q p;
    s32 rgb;

    particle = particle_alloc(0x5F);
    if (particle == 0) {
        return 0;
    }
    rgb = color & 0xFFFFFF;
    *(s32 *)(particle + 0x4) = rgb | 0x80000000;
    *(s32 *)(particle + 0xC) = rgb | 0x60000000;
    particle[9] = 0x22;
    particle[3] = 0x48;
    particle[1] = 3;
    particle[2] = *D_L01_00298BD4[0];
    v = *velocity;
    *(vu0_q *)(particle + 0x30) = v;
    *(vu0_q *)(particle + 0x30) = vu0_set_w(v, vu0_w_float(size));
    p = *position;
    *(vu0_q *)(particle + 0x10) = p;
    *(vu0_q *)(particle + 0x20) = *position;
    *(s16 *)(particle + 0xA) = life;
    particle[8] = *(s16 *)(particle + 0xA) - 4;
    if (game_state == 2) {
        *(vu0_q *)(particle + 0x10) = vu0_set_w(p, vu0_w_bits(0x3C23D70A));
    } else {
        *(vu0_q *)(particle + 0x10) = vu0_set_w(p, vu0_w_bits(0x3CF5C28F));
    }
    *(vu0_q *)(particle + 0x20) = vu0_set_w(*(vu0_q *)(particle + 0x20), vu0_w_float(tailSize));
    return particle;
}
