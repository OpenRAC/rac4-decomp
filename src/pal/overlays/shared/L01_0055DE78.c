/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "vu0.h"

/* Spawns count particles with a random speed and colour, moving along a direction offset by offset. */

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
} Type2;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[6];
    union {
        s16 s;
        u8 b;
    } fA;
    u8 padC[0x14];
    Type2 f20;
} Type1;

extern f32 func_004725D8(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_00472FB8(vu0_q *, f32, f32);
extern Type1 *func_00492E68(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

void func_L01_0055DE78(vu0_q pos, vu0_q offset, s32 count, s32 arg3, s32 arg4, f32 arg5, f32 arg6, f32 arg7)
{
    vu0_q dir;
    Type1 *p;
    Type2 *q;
    s32 color;
    s32 i;
    f32 speed;

    for (i = 0; i < count; i++) {
        speed = arg6 * func_004725D8(70000.0f, 150000.0f);
        color = func_00454480(0, arg3, func_004725D8(0.2f, 1.0f));
        func_00472FB8(&dir, 0.0f, arg5);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(dir) : "0"(dir), "j"(offset));
        p = func_00492E68(&pos, arg6 * 0.5f, 1.0f, arg7, speed, 0, &dir, arg3, 0);
        if (p != NULL) {
            p->fA.s = 100;
            q = &p->f20;
            q->f4 = 2;
            q->fA = color >> 24;
            q->fB = p->fA.b;
            if (arg4 != 0) {
                p->f3 = 0x44;
            }
        }
    }
}
