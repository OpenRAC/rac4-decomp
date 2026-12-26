/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q frame[3];
} Moby;

s32 platform_waiting_spark_count = 1;
f32 platform_waiting_spark_box_size = 0.3f;
f32 platform_waiting_spark_drift_min = -5.0f;
f32 platform_waiting_spark_drift_max = 5.0f;
f32 platform_waiting_spark_rise_min = -0.2f;
f32 platform_waiting_spark_rise_max = 0.3f;
f32 platform_waiting_spark_camera_offset = 0.5f;
extern s32 platform_waiting_spark_nozzle_offset[2];
extern vu0_q camera_position_l07;
extern u8 platform_waiting_spark_particle_spec[];
extern vu0_q vector_random_in_box(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *platform_spark_particle_spawn_l07(vu0_q *, vu0_q *, void *, s32, s32);

/* A quadword of the same two words twice. */
static __inline__ vu0_q all(vu0_q pair) {
    return pcpyld_asm(pair, pair);
}

/* Sets the x of the vector. */
static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

/* Sets the y of the vector. */
static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

/* Sets the z of the vector. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Adds the x, y and z of offset to the vector. */
static __inline__ void add_to(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

/* Throws a number of sparks from a nozzle of an object, a little way from it towards the camera. */
void platform_emit_waiting_sparks(Moby *moby) {
    vu0_q velocity = all(vu0_pair_const_q(0, 0));
    vu0_q position;
    vu0_q camera_offset;
    s32 i;

    position = vu0_turn(*(vu0_q *)&platform_waiting_spark_nozzle_offset, moby->frame);
    position = vu0_add_xyz(moby->position, position);
    camera_offset = vu0_sub_xyz(camera_position_l07, position);
    camera_offset = vu0_resize_at(&camera_offset, platform_waiting_spark_camera_offset);
    add_to(&position, camera_offset);
    for (i = 0; i < platform_waiting_spark_count; i++) {
        s32 kind;

        position = vector_random_in_box(platform_waiting_spark_box_size);
        set_x(&velocity, rand_range(platform_waiting_spark_drift_min, platform_waiting_spark_drift_max) * 0.016666668f);
        set_y(&velocity, rand_range(platform_waiting_spark_drift_min, platform_waiting_spark_drift_max) * 0.016666668f);
        set_z(&velocity, rand_range(platform_waiting_spark_rise_min, platform_waiting_spark_rise_max) * 0.016666668f);
        kind = rand_below(2);
        platform_spark_particle_spawn_l07(&position, &velocity, platform_waiting_spark_particle_spec, kind, rand_below(3) - 1);
    }
}
