/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern u8 *func_00493888(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *D_00298AC4[];
extern u8 *D_00298ADC[];

/* Spawn a spark effect at a position with a random size and tint. */
void func_L01_004E5A70(vu0_q pos, vu0_q dir, f32 a, f32 b, s32 c, s32 d)
{
    f32 size;
    s32 alpha;
    u8 *r;

    if (b < a) {
        f32 up;
        alpha = 0x7F;
        size = func_004725D8(15.0f, 25.0f) * 0.00027777778f;
        up = func_004725D8(1.0f, 6.0f) * 0.016666668f;
        {
            vu0_q h;
            __asm__("qmtc2 %2, %1\n\tvaddx.z %0, %0, %1x" : "+j"(dir), "=&j"(h) : "r"((s64)*(s32 *)&up));
        }
    } else {
        alpha = 0x40;
        size = func_004725D8(15.0f, 25.0f) * 0.00027777778f;
    }
    r = func_00493888(&pos, &dir, c, 0x808080, func_00472590(-2, 4), alpha, 0, 0, a * 3.0f * 210000.0f, b * 3.0f * 210000.0f, size);
    if (r) {
        if (d) {
            *(s32 *)(r + 4) = d;
            r[2] = D_00298ADC[0][3];
        } else {
            r[2] = D_00298AC4[0][4];
            r[3] = 0x48;
        }
    }
}