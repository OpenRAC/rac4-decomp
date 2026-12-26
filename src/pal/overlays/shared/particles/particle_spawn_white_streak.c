/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 *white_streak_particle_texture[];
extern u8 *particle_alloc(s32);

/* Spawns a white two-ended streak flying with the given velocity; the velocity's w is its gravity. */
u8 *particle_spawn_white_streak(vu0_q *position, vu0_q *velocity, s32 life, f32 gravity) {
    u8 *p = particle_alloc(0x5A);
    vu0_q tail;

    if (p != 0) {
        *(s32 *)(p + 4) = 0x7FFFFFFF;
        *(s32 *)(p + 0xC) = 0x7FFFFFFF;
        p[9] = 0x22;
        p[3] = 0x48;
        p[1] = 3;
        p[2] = *white_streak_particle_texture[0];
        *(vu0_q *)(p + 0x30) = *velocity;
        *(vu0_q *)(p + 0x30) = vu0_set_w(*(vu0_q *)(p + 0x30), vu0_w_float(gravity));
        *(vu0_q *)(p + 0x10) = *position;
        tail = vu0_resize_at((vu0_q *)(p + 0x30), 0.9f);
        *(vu0_q *)(p + 0x20) = vu0_sub_xyz(*position, tail);
        *(s16 *)(p + 0xA) = life;
        *(vu0_q *)(p + 0x10) = vu0_set_w(*(vu0_q *)(p + 0x10), vu0_w_bits(0x3D4CCCCD));
        p[8] = *(s16 *)(p + 0xA) - 0xC;
        *(vu0_q *)(p + 0x20) = vu0_set_w(*(vu0_q *)(p + 0x20), vu0_w_bits(0x40000000));
    }
    return p;
}
