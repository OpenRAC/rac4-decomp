/* cflags: @divpad -mvu0-use-vf0-vf8 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char pad[0x1A0];
    u8 *frames;
} Defs;

extern Defs particle_texture_lists;
extern s32 shield_build_corner_points(void *, vu0_q *);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Makes one puff whose colour fades from half opaque to clear. */
static __inline__ u8 *puff(vu0_q *position, vu0_q *speed, s32 life, s32 frame, s32 color)
{
    return particle_spawn_size_color_blend(position, speed, life, frame, (color & 0xFFFFFF) | 0x7F000000, color & 0xFFFFFF, 63000.004f, 105000.0f, 0.0f, 0);
}

/* Puts three smoke puffs at random points of the object's list, which is built in the scratchpad. */
void homing_device_spawn_smoke(void *moby)
{
    vu0_q pos;
    vu0_q velocity;
    s32 color = 0x804020;
    s32 count;
    s32 i;

    count = shield_build_corner_points(moby, (vu0_q *)0x70000000);

    for (i = 0; i < 3; i++) {
        u8 *particle;
        s32 life;
        s32 index;
        s32 frame;

        vector_random_speed_pal(&pos, 0.0f, 0.2f);
        index = rand_below_pal(count);
        pos = vu0_add_xyz(pos, ((vu0_q *)0x70000000)[index]);
        qzero(&velocity);
        life = (rand_int_pal(1, 2) * 5 + 2) / 6;
        frame = rand_below_pal(10);
        particle = puff(&pos, &velocity, life, frame, color);
        if (particle != 0) {
            particle[3] = 0x48;
            particle[2] = particle_texture_lists.frames[rand_below_pal(4)];
        }
    }
}
