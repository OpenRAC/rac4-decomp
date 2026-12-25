/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Table;

extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern vu0_q D_00221A20[];

vu0_q *D_00221A30 = D_00221A20;
extern Table D_00298958;

/* Throws fifteen sparks from in front of the moby in random directions. */
void moby_throw_sparks(u8 *moby) {
    vu0_q point[1];
    vu0_q velocity[1];
    f32 r;
    u8 *particle;
    f32 scale;
    u32 color, mask;
    s32 i;
    s32 a, b;

    color = 0xFF458383;
    mask = 0xFFFFFF;
    qzero_r(velocity);
    for (i = 0; i < 15; i++) {
        r = rand_range(2.0f, 12.0f);
        point[0] = vu0_add_xyz(*(vu0_q *)(moby + 0x10), vu0_scale_xyz(*D_00221A30, vu0_float_x(r)));
        r = rand_range_signed(0.0f, 0.4f);
        point[0] = vu0_add_x(point[0], vu0_float_x(r));
        r = rand_range_signed(0.0f, 0.4f);
        point[0] = vu0_add_y(point[0], vu0_float_x(r));
        scale = 210000.0f;
        a = rand_int(0x64, 0xC8);
        r = rand_range(0.14f, 0.25f);
        b = rand_int(-2, 2);
        particle = func_00494FC8(point, velocity, a, b, color, color & mask, r * scale, 10500.0f, 0.3f, 0);
        if (particle != NULL) {
            particle[2] = *D_00298958.fD4;
            particle[3] = rand_below(3) ? 0x48 : 0x44;
        }
    }
}
