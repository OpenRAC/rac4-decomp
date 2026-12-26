/* cflags: -mvu0-use-vf0-vf7 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 D_00222B50[8];
typedef struct {
    u8 pad0[0x170];
    u8 *x170;
} ParticleTextureTable;

extern ParticleTextureTable particle_texture_table;
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);

static __inline__ void vec_set_x(vu0_q *v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
static __inline__ void vec_set_y(vu0_q *v, vu0_q x) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
static __inline__ void vec_set_z(vu0_q *v, vu0_q x) {
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

/* Spawns sparks at pos: half the time a large ember there, half the time a smaller one jittered by up to 0.04 units, then a streak along a random direction. point is read before it is set, as on the disc: only its w is left. */
void ember_sparks_spawn(vu0_q *pos, f32 size) {
    vu0_q point;
    vu0_q dir;
    vu0_q back;
    u8 *particle;
    f32 x, y, z;

    size *= 210000.0f;
    if (rand_below(2)) {
        s32 spin = (s32)rand_range_signed(1.0f, -1.0f);
        particle = particle_spawn_fading_ember(pos, (vu0_q *)D_00222B50, 0xF, 6, 0x204090, spin, size * 6.0f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) particle[2] = particle_texture_table.x170[1];
    }
    x = vu0_lane_x(*pos);
    x += rand_range_signed(0.0f, 0.04f);
    vec_set_x(&point, vu0_float_x(x));
    y = vu0_lane_y(*pos);
    y += rand_range_signed(0.0f, 0.04f);
    vec_set_y(&point, vu0_float_x(y));
    z = vu0_lane_z(*pos);
    z += rand_range_signed(0.0f, 0.04f);
    vec_set_z(&point, vu0_float_x(z));
    if (rand_below(2)) {
        s32 spin = (s32)rand_range_signed(1.0f, -1.0f);
        particle = particle_spawn_fading_ember(&point, (vu0_q *)D_00222B50, 0xF, 0x7F, 0x204080, spin, size * 2.4f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = particle_texture_table.x170[0];
        }
    }
    vector_random_speed(&dir, 0.0375f, 0.22500001f);
    dir = vu0_add_xyz(dir, *pos);
    back = vu0_sub_xyz(*pos, dir);
    back = vu0_resize_at(&back, 0.015625002f);
    particle_spawn_ray(&dir, &back, 0xF, 1.0f);
}
