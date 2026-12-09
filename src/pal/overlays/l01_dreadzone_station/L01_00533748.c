/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
} Type1;

extern s32 D_00223AD0;
extern vu0_q D_0022FE10[25];
extern f32 func_004725D8(f32 low, f32 high);
extern f32 func_00472690(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* Fills the 25 entries of D_0022FE10 with random func_004FF8C0(&D_00223AD0, ...) vectors offset by obj->f10 (xyz). */
void func_L01_00533748(Type1 *obj)
{
    vu0_q *slot = D_0022FE10;
    s32 i;

    for (i = 24; i >= 0; i--) {
        f32 a = func_004725D8(0.01f, 7.0f);
        f32 b = func_00472690();
        f32 c = func_004725D8(0.0f, 3.1415927f);
        vu0_q dir = func_004FF8C0(&D_00223AD0, a, b, c);
        vu0_q pos;

        __asm__("qmtc2.ni %1, %0" : "=j"(pos) : "r"(dir));
        *slot = pos;
        __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(pos), "j"(obj->f10));
        *slot = pos;
        slot++;
    }
}
