/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 rand_range(f32 low, f32 high);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void particle_spawn_growing(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern void *particle_spawn_growing_puff(vu0_q *, vu0_q *, s32);
extern void vehicle_release_rider(void *);
extern s32 D_00222010[2];

/* Each sets one lane of a vector. */
static __inline__ void put_x(vu0_q *v, f32 value)
{
    *v = vu0_set_x(*v, vu0_float_x(value));
}

static __inline__ void put_y(vu0_q *v, f32 value)
{
    *v = vu0_set_y(*v, vu0_float_x(value));
}

static __inline__ void put_z(vu0_q *v, f32 value)
{
    *v = vu0_set_z(*v, vu0_float_x(value));
}

/* Bursts the object into two sprays of particles, more of each when big is set, and then
   finishes it off. place is read before it is set, as on the disc: only its w is left. */
void vehicle_explode_sprays(u8 *moby, s32 big)
{
    vu0_q pos;
    vu0_q vel;
    vu0_q place;
    vu0_q speed;
    s32 i;
    s32 j;
    f32 a, b, c;
    f32 len, angle;
    f32 x, y, z;
    f32 d;

    for (i = 0; i < (big ? 0x28 : 0x14); i++) {
        a = rand_range(0.0f, 0.37f);
        b = rand_angle();
        c = rand_angle();
        pos = vector_from_angles(D_00222010, a, b, c);
        a = rand_range(0.35f, 0.6f);
        pos = vu0_add_z(pos, vu0_float_x(a));
        pos = vu0_add_xyz(pos, *(vu0_q *)(moby + 0x10));
        a = rand_range(0.0016666668f, 0.016666668f);
        b = rand_angle();
        c = rand_angle();
        vel = vector_from_angles(D_00222010, a, b, c);
        particle_spawn_growing(&pos, &vel, 0x4F20507F, 0x102F, rand_int(0x1E, 0x39), 150000.0f);
    }
    for (j = 0; j < (big ? 0x32 : 0x1E); j++) {
        x = vu0_lane_x(*(vu0_q *)(moby + 0x10));
        x += rand_range_signed(0.0f, 0.15f);
        put_x(&place, x);
        y = vu0_lane_y(*(vu0_q *)(moby + 0x10));
        y += rand_range_signed(0.0f, 0.15f);
        put_y(&place, y);
        z = vu0_lane_z(*(vu0_q *)(moby + 0x10));
        z += rand_range_signed(0.0f, 0.15f);
        put_z(&place, z);
        len = rand_range(0.9f, 1.1f) * 0.13333334f;
        angle = rand_angle();
        speed = vector_level_from_angle(D_00222010, len, angle);
        d = rand_range(0.9f, 1.1f) * 0.15f;
        put_z(&speed, d);
        particle_spawn_growing_puff(&place, &speed, 0x12C);
    }
    if (big) {
        vehicle_release_rider(moby);
    }
}
