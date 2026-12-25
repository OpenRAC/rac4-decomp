/* cflags: @divpad */
#include "common.h"

#include "vu0.h"
#include "names/levels.h"
extern s32 func_L00_005BC9B8(void *);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);
extern void func_L00_00607960(void *);

/* Frees a particle that leaves 2 to 1021 on any axis or runs out of time; otherwise shrinks it
   and blends its color, faster and toward a dark tone when its flag word is 0. */
void particle_update_shrinking_ember(u8 *particle) {
    s32 *flag = (s32 *)(particle + 0x20);
    s32 outside = 0;
    vu0_q position = *(vu0_q *)(particle + 0x10);
    f32 f;
    s32 life;

    f = vec_x(position);
    if (f < 2.0f || f > 1021.0f) {
        outside = 1;
    } else {
        f = vec_y(position);
        if (f < 2.0f || f > 1021.0f) {
            outside = 1;
        } else {
            f = vec_z(position);
            if (f < 2.0f || f > 1021.0f) {
                outside = 1;
            }
        }
    }
    if ((u8)outside || func_L00_005BC9B8(particle + 0xA) != 0) {
        func_L00_00607960(particle);
    } else if (*flag != 0) {
        life = *(s16 *)(particle + 0xA);
        *(f32 *)(particle + 0xC) *= 0.99f;
        *(u32 *)(particle + 4) = func_L00_005BD140(0x30FFFFFF, *(u32 *)(particle + 4),
            (f32)(life - 1) / (f32)life);
    } else {
        life = *(s16 *)(particle + 0xA);
        *(f32 *)(particle + 0xC) *= 0.95f;
        *(u32 *)(particle + 4) = func_L00_005BD140(0x603F1008, *(u32 *)(particle + 4),
            (f32)(life - 1) / (f32)life);
    }
}
