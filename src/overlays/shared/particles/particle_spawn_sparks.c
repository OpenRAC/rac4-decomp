/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x170];
    u8 *x170;
} ParticleTextureTable;

extern ParticleTextureTable particle_texture_table;
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_fading_ember(void *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Sets the x lane of a vector from the x lane of another. */
static __inline__ void vec_set_x(vu0_q *v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
/* Sets the y lane of a vector from the x lane of another. */
static __inline__ void vec_set_y(vu0_q *v, vu0_q x) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
/* Sets the z lane of a vector from the x lane of another. */
static __inline__ void vec_set_z(vu0_q *v, vu0_q x) {
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

/* Spawns sparks at pos: half the time a large one at the point, and half the time a smaller one jittered by up to 0.04 units. */
void particle_spawn_sparks(f32 size, vu0_q *pos, vu0_q *vel, s32 color)
{
    vu0_q dir;
    vu0_q point;
    u8 *p;
    f32 x, y, z;

    dir = vu0_scale_xyz(*vel, vu0_const_x(0x3F666666));
    size *= 210000.0f;
    if (rand_below(2)) {
        s32 c = color & 0xF8F8F8;
        s32 spin = (s32)rand_range_signed(1.0f, -1.0f);
        p = particle_spawn_fading_ember(pos, &dir, 10, 6, c, spin, size * 6.0f, -500.0f, 1.0f, 0.0f, 0.0f);
        if (p != NULL) {
            p[2] = particle_texture_table.x170[1];
        }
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
        p = particle_spawn_fading_ember(&point, &dir, 10, 0x40, color, spin, size * 2.4f, -500.0f, 1.0f, 0.0f, 0.0f);
        if (p != NULL) {
            p[3] = rand_below(2) ? 0x48 : 0x44;
            p[2] = particle_texture_table.x170[0];
        }
    }
}
