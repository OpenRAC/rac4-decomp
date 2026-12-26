/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 pitch;
    f32 yaw;
    s16 frames_left;
    s16 duration;
    s16 scale;
    s16 weight;
    s32 colors[4];
    s32 kind;
    s32 collide;
    s32 texture;
    s16 a;
    s16 b;
} Debris;

extern vu0_q coll_normal;

extern f32 angle_add_pal(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern vu0_q moby_gravity_move_point(void *, vu0_q, f32);
extern s32 rand_below_pal(s32);
extern vu0_q vector_random_in_box(f32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern s32 vector_any_component_below(vu0_q, f32);
extern void moby_delete_pal(void *);
extern s32 timer_tick_short(s16 *);

static __inline__ void add_to(vu0_q *point, vu0_q step) {
    *point = vu0_add_xyz(*point, step);
}

static __inline__ void add_step(vu0_q *point, const vu0_q *step) {
    *point = vu0_add_xyz(*point, *step);
}

static __inline__ f32 length_at(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(*v, *v), vu0_ones()), saved));
}

/* Moves a piece of debris: turns it, flies it with collision and weight, trails smoke for some kinds, shrinks
   it near the end and removes it when its time is up or it leaves the world. */
void colliding_debris_update(u8 *moby)
{
    Debris *debris = *(Debris **)(moby + 0xAC);
    vu0_q previous_position, puff, spark;
    f32 range;
    s32 fade_frames;
    s32 i;

    *(f32 *)(moby + 0xF0) = angle_add_pal(*(f32 *)(moby + 0xF0), debris->pitch);
    *(f32 *)(moby + 0xF4) = angle_add_pal(*(f32 *)(moby + 0xF4), debris->yaw);
    if (debris->collide) {
        previous_position = *(vu0_q *)(moby + 0x10);
        add_step((vu0_q *)(moby + 0x10), &debris->velocity);
        if (coll_test_line(&previous_position, (vu0_q *)(moby + 0x10), 0x1000, moby, 0)) {
            f32 speed;

            debris->velocity = vector_reflect_off_plane(debris->velocity, coll_normal);
            speed = length_at(&debris->velocity);
            debris->velocity = vu0_resize_at(&debris->velocity, speed * 0.76f);
        }
    } else {
        add_to((vu0_q *)(moby + 0x10), debris->velocity);
    }
    debris->velocity = moby_gravity_move_point(moby, debris->velocity,
                                         (f32)debris->weight * 0.0078125f * 0.00040000002f);
    if (debris->kind == 1) {
        if (rand_below_pal(2)) {
            range = 1.0f;
            puff = vector_random_in_box(range);
            puff = vu0_resize_at(&puff, 0.020000001f);
            particle_spawn_smoke_puff((vu0_q *)(moby + 0x10), &puff, debris->colors[rand_below_pal(4)], 0, 0x25, debris->a,
                          debris->b, debris->texture);
        }
    }
    if (debris->kind == 4 || debris->kind == 2) {
        for (i = 0; i < 3; i++) {
            range = 1.0f;
            spark = vector_random_in_box(range);
            spark = vu0_resize_at(&spark, 0.020000001f);
            particle_spawn_smoke_puff((vu0_q *)(moby + 0x10), &spark, debris->colors[rand_below_pal(4)], 0, 0x25, debris->a,
                          debris->b, debris->texture);
        }
    }
    if (vector_any_component_below(*(vu0_q *)(moby + 0x10), 0.0f)) {
        moby_delete_pal(moby);
        return;
    }
    fade_frames = debris->duration / 4;
    if (debris->frames_left < fade_frames) {
        *(f32 *)(moby + 0x70) = (f32)debris->scale * 0.0078125f * (f32)debris->frames_left / (f32)fade_frames;
    }
    if (timer_tick_short(&debris->frames_left)) {
        moby_delete_pal(moby);
    }
}
