/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"


typedef struct {
    s32 f0;
    u8 pad4[0xC];
} StreakKind;

extern u8 *particle_alloc(s32);
extern u8 *streak_particle_textures[];
extern StreakKind particle_streak_kinds[];

static __inline__ vu0_q one_w(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Spawns a streak particle at a point, trailing half a unit behind it along the given direction. */
u8 *particle_spawn_streak(vu0_q *position, vu0_q *velocity, u8 life, s32 color, u8 rotation, f32 size) {
    u8 *particle = particle_alloc(0x1D);
    vu0_q tail;
    s32 base_color;

    if (particle == 0) {
        return 0;
    }
    base_color = color & 0xFFFFFF;
    *(s32 *)(particle + 4) = base_color | 0x80000000;
    *(s32 *)(particle + 0xC) = base_color | 0x60000000;
    particle[9] = 0x22;
    particle[3] = 0x48;
    particle[1] = 3;
    particle[2] = *streak_particle_textures[0];
    *(vu0_q *)(particle + 0x30) = *velocity;
    *(vu0_q *)(particle + 0x30) = vu0_set_w(*(vu0_q *)(particle + 0x30), vu0_w_float(size));
    *(vu0_q *)(particle + 0x10) = *position;
    tail = vu0_resize_at((vu0_q *)(particle + 0x30), 0.5f);
    *(vu0_q *)(particle + 0x20) = vu0_sub_xyz(*position, tail);
    particle[8] = rotation;
    *(s16 *)(particle + 0xA) = ((life - 5) << 8) | life;
    *(vu0_q *)(particle + 0x10) = vu0_set_w(*(vu0_q *)(particle + 0x10), vu0_load_w(particle_streak_kinds[particle[8]].f0));
    *(vu0_q *)(particle + 0x20) = one_w(*(vu0_q *)(particle + 0x20));
    return particle;
}
