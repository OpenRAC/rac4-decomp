/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x164];
    u8 *sprite;
} ParticleTable;

extern ParticleTable bone_glow_particle_textures;
extern vu0_q cameras;
f32 D_L01_00221468 = -0.6f;
f32 D_L01_0022146C = 1.0f;
f32 bone_effect_piece_size_scale = 8.0f;
s32 D_L01_0022148C = 1;
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin,
                             s32 alpha, s32 fade, f32 size, f32 grow, f32 step, s32 mode);

/* Adds a step to a point. */
static __inline__ void push(vu0_q *point, vu0_q step) {
    *point = vu0_add_xyz(*point, step);
}

/* Moves the point one step towards the fixed target (the step follows the sign of its w) and throws two glows there, a small one and a
   faint larger one. Returns 1 if the second was made. */
s32 bone_effect_spawn_glow_piece(vu0_q position, vu0_q velocity, f32 scale) {
    vu0_q offset, way, saved[2];
    f32 step;
    f32 size;
    s32 spin;
    u8 *particle;

    step = vec_w(position) < 0.0f ? D_L01_00221468 : D_L01_0022146C;
    offset = vu0_sub_xyz(cameras, position);
    way = vu0_resize_in(offset, step, saved);
    push(&position, way);
    spin = (s32)rand_range_signed_pal(2.0f, 5.0f);
    size = rand_range_pal(3.5f, 5.0f) * scale;
    size *= bone_effect_piece_size_scale;
    func_L00_0061AB40(&position, &velocity, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x804020, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, 0.00120000006f, D_L01_0022148C);
    spin = -(spin * 2);
    particle = func_L00_0061AB40(&position, &velocity, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x804020, spin, 0x30,
                                 0x30, size * 210000.0f, 4200.0f, 0.00120000006f, 0);
    if (particle != 0) {
        particle[2] = bone_glow_particle_textures.sprite[0];
        return 1;
    }
    return 0;
}
