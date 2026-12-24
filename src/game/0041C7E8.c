/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern void func_00472798(vu0_q *, f32, f32);
extern void *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern u8 *D_00270918[];

/* Throws a spray of spinning spark particles from a point on a visible moby. */
void func_0041C7E8(u8 *moby, vu0_q pos, s32 count, f32 radius, f32 size, f32 size2) {
    vu0_q start;
    vu0_q velocity;
    u8 *particle;
    u32 color;
    s32 i;

    if (moby[0x23] >= 0x40) {
        qzero_r(&velocity);
        for (i = 0; i < count; i++) {
            func_00472798(&start, 0.0f, radius);
            start = vu0_add_xyz(start, pos);
            color = (func_00472590(0x7F, 0xFF) << 24) | 0x804020;
            particle = func_00494FC8(&start, &velocity, func_00472590(4, 6), func_00472590(-2, 2), color, color,
                                     size * 210000.0f, size2 * 210000.0f, 0.0f, 0);
            if (particle != 0) {
                particle[3] = 0x48;
                particle[2] = D_00270918[0x68][func_00472560(4)];
            }
        }
    }
}
