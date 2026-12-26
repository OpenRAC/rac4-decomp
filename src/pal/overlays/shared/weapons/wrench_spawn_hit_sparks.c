/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x266D];
    u8 is_local;
    u8 pad266E[0x2CD0 - 0x266E];
    vu0_q position;
    u8 pad2CE0[0x2EFC - 0x2CE0];
    vu0_q *camera;
} Hero;

typedef struct {
    u8 pad0[0x78];
    s16 kind;
} WrenchInfo;

typedef struct {
    u8 pad0[0xAC];
    WrenchInfo *info;
} Wrench;

static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

extern vu0_q collision_hit_point;
extern s32 D_00223220;
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u128_t vector_from_angles_pal(void *, f32, f32, f32);
extern vu0_q vector_random_components_in_range(f32, f32);
extern s32 particle_spawn_streak(vu0_q *, vu0_q *, s32, s32, s32, f32, f32);
extern void *particle_spawn_trailing_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, f32);
extern void wrench_spawn_spark_rings(vu0_q *, s32);

/* Sparks for a wrench hit: 20 streaks from the hit point towards the hero and 10 short
   flashes around it, plus an extra burst for one kind of swing. */
void wrench_spawn_hit_sparks(Wrench *wrench, Hero *hero) {
    vu0_q point;
    vu0_q direction;
    vu0_q camera;
    vu0_q offset;
    f32 pitch;
    f32 angle;
    f32 length;
    s32 i;

    if (hero == 0) {
        return;
    }
    if (hero->is_local != 0) {
        camera = *hero->camera;
    } else {
        camera = hero->position;
    }
    direction = vu0_sub_xyz(camera, collision_hit_point);
    pitch = -math_atan2_pal(flat_length(direction), vu0_lane_z(direction));
    math_atan2_pal(vec_x(direction), vec_y(direction));
    for (i = 0; i < 20; i++) {
        angle = angle_add_pal(rand_range_signed_pal(0.0f, 3.1415927f), pitch);
        *(u128_t *)&direction = vector_from_angles_pal(&D_00223220, 0.2f, angle_add_pal(rand_range_signed_pal(0.0f, 3.1415927f), pitch), angle);
        length = rand_range_pal(1.0f, 3.0f);
        point = vu0_scale_xyz(direction, vu0_float_x(length));
        point = vu0_add_xyz(point, collision_hit_point);
        particle_spawn_streak(&point, &direction, 17, 0x80204080, 0, 0.002f, 0.10000001f);
    }
    for (i = 0; i < 10; i++) {
        offset = vector_random_components_in_range(0.0f, 0.1f);
        point = vu0_add_xyz(collision_hit_point, offset);
        angle = angle_add_pal(rand_range_signed_pal(0.0f, 3.1415927f), pitch);
        *(u128_t *)&direction = vector_from_angles_pal(&D_00223220, 0.05f, angle_add_pal(rand_range_signed_pal(0.0f, 3.1415927f), pitch), angle);
        particle_spawn_trailing_spark(&point, &direction, 0x4F007FFF, 0x1FFFFFFF, rand_int_pal(8, 17), 1, 20000.0f);
    }
    if (wrench->info->kind == 0x2B) {
        wrench_spawn_spark_rings(&collision_hit_point, 10);
    }
}
