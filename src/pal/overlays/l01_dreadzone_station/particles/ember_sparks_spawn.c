/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_00222C50;
extern u8 *D_L01_00298BC8[];
extern s32 rand_below_pal(s32);
extern f32 rand_range_signed_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);

static inline void set_x(vu0_q *v, f32 value) {
    vu0_q x = vu0_float_x(value);
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
static inline void set_y(vu0_q *v, f32 value) {
    vu0_q x = vu0_float_x(value);
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
static inline void set_z(vu0_q *v, f32 value) {
    vu0_q x = vu0_float_x(value);
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

/* Spawns sparks at pos: half the time a large ember at the point, half the time a smaller one jittered
   round it, then a short streak from a random point back to pos. */
void ember_sparks_spawn(vu0_q *pos, vu0_q *unused, f32 size) {
    vu0_q point;
    vu0_q start;
    vu0_q direction;
    u8 *particle;

    size *= 210000.0f;
    if (rand_below_pal(2)) {
        s32 spin = (s32)rand_range_signed_pal(1.0f, -1.0f);
        particle = particle_spawn_fading_ember(pos, (vu0_q *)&D_00222C50, 12, 6, 0x204090, spin, size * 6.0f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) particle[2] = D_L01_00298BC8[0][1];
    }
    set_x(&point, vu0_lane_x(*pos) + rand_range_signed_pal(0.0f, 0.04f));
    set_y(&point, vu0_lane_y(*pos) + rand_range_signed_pal(0.0f, 0.04f));
    set_z(&point, vu0_lane_z(*pos) + rand_range_signed_pal(0.0f, 0.04f));
    if (rand_below_pal(2)) {
        s32 spin = (s32)rand_range_signed_pal(1.0f, -1.0f);
        particle = particle_spawn_fading_ember(&point, (vu0_q *)&D_00222C50, 12, 127, 0x204080, spin, size * 2.4f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) {
            particle[3] = rand_below_pal(2) ? 72 : 68;
            particle[2] = D_L01_00298BC8[0][0];
        }
    }
    vector_random_speed_pal(&start, 0.0375f, 0.22500001f);
    start = vu0_add_xyz(start, *pos);
    direction = vu0_sub_xyz(*pos, start);
    direction = vu0_resize_copy(direction, 0.01875f);
    particle_spawn_ray(&start, &direction, 12, 1.0f);
}
