/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern s32 D_00223AD0;
extern f32 func_004725D8(f32 low, f32 high);
extern s32 func_00472560(s32 a0);
extern f32 func_00472690(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern vu0_q func_L00_005EEBD0(f32, f32);
extern void func_00493E80(vu0_q *, s32, f32, f32, s32, s32, s32, vu0_q, f32, s32);

/* Spawns count pairs of func_00493E80 effects from a randomly jittered position. */
void func_L01_00461260(vu0_q *pos, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        f32 size = func_004725D8(0.1f, 2.0f);
        s32 side = func_00472560(2);
        f32 b;
        f32 c;
        vu0_q dir;
        vu0_q offset;

        if (side == 0) {
            side--;
        }
        b = func_00472690();
        c = func_004725D8(0.34906584f, 1.5358897f);
        dir = func_004FF8C0(&D_00223AD0, func_004725D8(0.05f, 0.1f), b, c);
        offset = func_L00_005EEBD0(0.0f, 0.15f);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(*pos) : "0"(*pos), "j"(offset));
        func_00493E80(pos, 0x19, size * 0.1f, size, 0x7F204080, 0, side, dir, 0.003f, 0);
        func_00493E80(pos, 0x19, size * 0.07f, size * 0.7f, 0x7F304080, 1, -side, dir, 0.003f, 0);
    }
}
