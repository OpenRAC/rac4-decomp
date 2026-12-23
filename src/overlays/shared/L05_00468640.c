/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type1 {
    u8 pad0[0x230];
    s32 f230[12];
} Type1;

extern s32 D_0021E694;
extern s32 D_002237D0;
extern f32 func_00472690(void);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void func_L00_005F1778(s32, void *, s32);

// Offsets *pos (xyz) by func_004FE850(&D_002237D0, 0.5, a, b), then hands the first non-zero of the first 12 (6 if D_0021E694 == 1) f230 slots to func_L00_005F1778, clears that slot and returns it; returns 0 if none.
s32 func_L05_00468640(void *arg0, Type1 *obj, vu0_q *pos)
{
    f32 a = func_00472690();
    f32 b = func_00472690();
    vu0_q dir = func_004FE850(&D_002237D0, 0.5f, a, b);
    vu0_q p;
    s32 n;
    s32 i;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(p) : "0"(*pos), "j"(dir));
    *pos = p;
    n = 12;
    if (D_0021E694 == 1) {
        n = 6;
    }
    for (i = 0; i < n; i++) {
        s32 e = obj->f230[i];
        if (e != 0) {
            func_L00_005F1778(e, pos, 0);
            obj->f230[i] = 0;
            return e;
        }
    }
    return 0;
}
