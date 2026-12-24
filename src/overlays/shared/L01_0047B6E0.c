/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Table;

extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern void *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern vu0_q D_00221A20[];

vu0_q *D_00221A30 = D_00221A20;
extern Table D_00298958;

/* Throws fifteen sparks from in front of the moby in random directions. */
void func_L01_0047B6E0(u8 *moby) {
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
        r = func_004725D8(2.0f, 12.0f);
        point[0] = vu0_add_xyz(*(vu0_q *)(moby + 0x10), vu0_scale_xyz(*D_00221A30, vu0_float_x(r)));
        r = func_00472630(0.0f, 0.4f);
        point[0] = vu0_add_x(point[0], vu0_float_x(r));
        r = func_00472630(0.0f, 0.4f);
        point[0] = vu0_add_y(point[0], vu0_float_x(r));
        scale = 210000.0f;
        a = func_00472590(0x64, 0xC8);
        r = func_004725D8(0.14f, 0.25f);
        b = func_00472590(-2, 2);
        particle = func_00494FC8(point, velocity, a, b, color, color & mask, r * scale, 10500.0f, 0.3f, 0);
        if (particle != NULL) {
            particle[2] = *D_00298958.fD4;
            particle[3] = func_00472560(3) ? 0x48 : 0x44;
        }
    }
}
