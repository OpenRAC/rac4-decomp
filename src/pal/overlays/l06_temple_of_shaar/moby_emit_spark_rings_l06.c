/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0x70 - 0x20];
    f32 scale;
    u8 p74[0xC0 - 0x74];
    vu0_q basis[3];
} Moby;

extern f32 rand_range_pal(f32, f32);
extern Moby *spinning_spark_spawn_l06(Moby *, vu0_q, vu0_q, s32, s32, f32, f32, vu0_q);

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A random point beside an object and above it. */
static __inline__ vu0_q place(vu0_q v, Moby *moby) {
    f32 at, side, up, r;

    at = vu0_lane_x(moby->pos);
    r = rand_range_pal(-0.1f, 0.1f);
    at += moby->scale * 0.0f;
    at += r * moby->scale;
    v = vu0_set_x(v, vu0_float_x(at));
    side = vu0_lane_y(moby->pos);
    r = rand_range_pal(-6.0f, 6.0f);
    side += moby->scale * 7.0f;
    side += r * moby->scale;
    v = vu0_set_y(v, vu0_float_x(side));
    up = vu0_lane_z(moby->pos);
    r = rand_range_pal(-0.8f, 0.8f);
    up += moby->scale * 22.0f;
    up += r * moby->scale;
    v = vu0_set_z(v, vu0_float_x(up));
    return v;
}

/* Emits two rings of sparks around an object. velocity and pos are read before they are set, as on the disc: only their w is
 * left. */
void moby_emit_spark_rings_l06(Moby *moby) {
    vu0_q velocity, pos, dir;
    vu0_q *basis;
    s32 ring, spoke;
    f32 shell, angle, size, life;

    for (ring = 0; ring < 3; ring++) {
        for (spoke = 0; spoke < 2; spoke++) {
            basis = moby->basis;
            if (ring != 0 || !(spoke & 1)) {
                shell = (f32)ring + rand_range_pal(0.0f, 1.0f);
                angle = ((f32)spoke + shell / 3.0f) * 0.25f * 6.2831855f;
                {
                    f32 pair[2];
                    s32 vf15;
                    vu0_q lanes = vu0_call_c60(angle, vf15);

                    pair[0] = vec_x(lanes);
                    pair[1] = vec_x(__builtin_prot3w(lanes));
                    velocity = vu0_set_xyz(velocity, join(vu0_quad_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0)));
                }
                velocity = vu0_set_y(velocity, vu0_float_x(vec_y(velocity) * 0.25f));
                velocity = vu0_set_z(velocity, vu0_float_x(((f32)ring - 0.5f) * 0.25f));
                velocity = vu0_resize_at(&velocity, rand_range_pal(1.0f, 3.0f) * 0.020000001f);
                velocity = vu0_turn(velocity, moby->basis);
                pos = place(pos, moby);
                size = rand_range_pal(0.45f, 1.25f);
                life = rand_range_pal(0.45f, 1.55f);
                dir = vu0_resize_at(&basis[1], rand_range_pal(4.5f, 5.5f) * 0.020000001f);
                spinning_spark_spawn_l06(moby, pos, velocity, 0x64, 0x65, size, life, dir);
            }
        }
    }
}
