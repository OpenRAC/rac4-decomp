/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    u8 pad10[0x10];
    f32 f20;
    f32 f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    s32 f34;
    s32 f38;
    u8 pad3C[8];
    void *f44;
    u8 pad48[8];
} Type1;

extern Type1 D_00223200[64];
extern void func_004FCAC8(vu0_q pos, f32 radius, s32 color, s32 alpha, s32 a3, s32 a4, f32 f13, f32 depth);

/* For each of the 64 slots of D_00223200 owned by `owner`, calls func_004FCAC8 twice at the slot position plus an offset read through the owner. */
void func_00428E80(u8 *owner)
{
    u8 *data = *(u8 **)(owner + 0xAC);
    s32 i;
    vu0_q pos;

    for (i = 0; i < 64; i++) {
        Type1 *p = &D_00223200[i];

        if (p->f44 == owner) {
            __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(p->f0), "j"(*(vu0_q *)(*(u8 **)(*(u8 **)(data + 0x1C) + 0x2EF0) + 0x10)));
            func_004FCAC8(pos, p->f20, 0x7F7F7F, p->f34, 0x31, 2, p->f2C, 0.001f);
            func_004FCAC8(pos, p->f24, p->f38, p->f34 >> 1, 0x31, 2, p->f2C, 0.001f);
        }
    }
}
