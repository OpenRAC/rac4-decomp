/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Whether two vectors lie on the same side of an axis. */
static inline s32 below_x(vu0_q a, vu0_q b) {
    return vu0_lane_x(a) < 0.0f && vec_x(b) < 0.0f;
}

static inline s32 below_y(vu0_q a, vu0_q b) {
    return vu0_lane_y(a) < 0.0f && vu0_lane_y(b) < 0.0f;
}

static inline s32 above_x(vu0_q a, vu0_q b) {
    return vu0_lane_x(a) > 0.0f && vu0_lane_x(b) > 0.0f;
}

static inline s32 above_y(vu0_q a, vu0_q b) {
    return vu0_lane_y(a) > 0.0f && vu0_lane_y(b) > 0.0f;
}

/* Throws one spark from a random place round a point, moving towards it. offset and speed
   are read before they are set, as on the disc: only the lanes that are never written are left of it. */
void spark_spawn_inward(vu0_q position, f32 scale) {
    f32 sc[2];
    s32 vf15;
    vu0_q offset;
    vu0_q speed;
    f32 distance, angle, value;

    rand_range(0.1f, 0.2f);
    distance = rand_range(scale * 0.1f, scale * 0.5f);
    angle = rand_range(0.0f, 6.2831855f);
    vu0_sin_cos(angle, sc, vf15);
    offset = vu0_set_xyz(offset, vu0_join(vu0_quad_floats(sc[1] * distance, sc[0] * distance), vu0_pair_const(0, 0)));
    value = rand_range(scale * -0.8f, scale * 1.2f);
    offset = vu0_add_z(offset, vu0_float_x(value));
    value = rand_range(-0.02f, 0.02f);
    speed = vu0_set_x(speed, vu0_float_x(value));
    value = rand_range(-0.02f, 0.02f);
    speed = vu0_set_y(speed, vu0_float_x(value));
    value = rand_range(-0.02f, 0.05f);
    speed = vu0_set_z(speed, vu0_float_x(value));
    if ((u8)below_x(offset, speed)) {
        speed = vu0_set_x(speed, vu0_float_x(-vec_x(speed)));
    }
    if ((u8)below_y(offset, speed)) {
        speed = vu0_set_y(speed, vu0_float_x(-vec_y(speed)));
    }
    if ((u8)above_x(offset, speed)) {
        speed = vu0_set_x(speed, vu0_float_x(-vec_x(speed)));
    }
    if ((u8)above_y(offset, speed)) {
        speed = vu0_set_y(speed, vu0_float_x(-vec_y(speed)));
    }
    offset = vu0_add_xyz(offset, position);
    rand_below(16);
    rand_below(2);
    particle_type_61_spawn(&offset, &speed, 30, 0x50FFFF, 1, 0x60, 0, scale * 42000.0f, scale * 420000.0f,
                      0.00069444446f, 14);
}
