/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *D_00298A2C[];
extern s32 D_00222B50[2];
extern u8 draw_callbacks;
extern void gravity_get_direction(vu0_q, s32);
extern s16 hero_held_class_id(s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern s32 timer_tick(void *);
extern void moby_delete(void *);
extern s32 rand_below(s32);
extern u8 *particle_spawn_falling_flame(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void callback_list_append(void *, void (*)(void), void *);
extern void func_0041C3E8(void);

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 flag;
    u8 pad21[0xAC - 0x21];
    u8 *pvars;
} Spark;

static __inline__ s32 out_of_bounds(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f ||
        vec_z(p) < 2.0f || vec_z(p) > 1021.0f)
        r = 1;
    return r;
}

/* Advances the emitter, spawns its paired particles and drops it outside the level. */
void shot_streak_update(Spark *moby) {
    u8 *pvars = moby->pvars;
    vu0_q *pos = &moby->pos;
    vu0_q spawn_point;
    u8 *particle;
    s32 phase;

    gravity_get_direction(moby->pos, 1);
    if (hero_held_class_id(0)) {
        platform_carry_point(pos, pos, 0);
        platform_carry_point((vu0_q *)(pvars + 0x50), (vu0_q *)(pvars + 0x50), 0);
        platform_carry_point((vu0_q *)pvars, (vu0_q *)pvars, 0);
    }
    if (moby->flag == 0) {
        *(vu0_q *)(pvars + 0x50) = vu0_add_xyz(*(vu0_q *)(pvars + 0x50), *(vu0_q *)(pvars + 0x20));
        if (timer_tick(pvars + 0x38)) {
            moby_delete(moby);
            return;
        }
        spawn_point = vu0_resize_copy(*(vu0_q *)(pvars + 0x20), -0.5f);
        spawn_point = vu0_add_xyz(moby->pos, spawn_point);
        phase = rand_below(0xFF);
        particle = particle_spawn_falling_flame(&spawn_point, D_00222B50, 2, 0x202080, phase, 0x20, 0x10, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle)
            particle[2] = *D_00298A2C[0];
        phase = (phase + 0x80) % 0xFF;
        particle = particle_spawn_falling_flame(&spawn_point, D_00222B50, 2, 0x204080, phase, 0x20, 0x10, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle)
            particle[2] = *D_00298A2C[0];
        callback_list_append(&draw_callbacks, func_0041C3E8, moby);
    }
    if ((u8)out_of_bounds(moby->pos))
        moby_delete(moby);
}
