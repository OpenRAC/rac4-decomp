/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x164];
    u8 *sprite;
} ParticleTable;

extern ParticleTable D_002988C8;
extern vu0_q D_00230280;
f32 D_002213B8 = -0.6f;
f32 D_002213BC = 1.0f;
f32 D_002213E0 = 8.0f;
s32 D_002213DC = 1;
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_L00_00617B48(vu0_q *position, vu0_q *velocity, s32 life, s32 color, s32 spin,
                             s32 alpha, s32 fade, f32 size, f32 grow, f32 step, s32 mode);

/* Adds a step to a point. */
static __inline__ void push(vu0_q *point, vu0_q step) {
    *point = vu0_add_xyz(*point, step);
}

/* Moves the point one step towards the fixed target (the step follows the sign of its w) and throws two glows there, a small one and a
   faint larger one. Returns 1 if the second was made. */
s32 func_L01_00430348(vu0_q position, vu0_q velocity, f32 scale) {
    vu0_q offset, way, saved[2];
    f32 step;
    f32 size;
    s32 spin;
    u8 *particle;

    step = vec_w(position) < 0.0f ? D_002213B8 : D_002213BC;
    offset = vu0_sub_xyz(D_00230280, position);
    way = vu0_resize_in(offset, step, saved);
    push(&position, way);
    spin = (s32)func_00472630(2.0f, 5.0f);
    size = func_004725D8(3.5f, 5.0f) * scale;
    size *= D_002213E0;
    func_L00_00617B48(&position, &velocity, func_00472590(10, 15), 0x804020, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, 0.000833333354f, D_002213DC);
    spin = -(spin * 2);
    particle = func_L00_00617B48(&position, &velocity, func_00472590(10, 15), 0x804020, spin, 0x30,
                                 0x30, size * 210000.0f, 4200.0f, 0.000833333354f, 0);
    if (particle != 0) {
        particle[2] = D_002988C8.sprite[0];
        return 1;
    }
    return 0;
}
