/* cflags: -mvu0-use-vf0-vf4 */
/* NTSC-U: SIZE ours 264 / disc 276.
 * The transform loop has a different stack layout and VU load/store sequence.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00434A20 nonmatching/shared/func_L01_00434A20.c --diff
 */
#include "vu0.h"

extern f32 D_003ACBD0[];
extern f32 D_003ACC00[];
extern vu0_q D_00221410[];
extern u8 D_00222B28[];
extern void func_00452698(void *, void *, s32, vu0_q *);

/* Updates eleven transformed offsets, scaled relative to the object position. */
void func_L01_00434A20(u8 *obj, f32 scale)
{
    vu0_q offset;
    vu0_q origin;
    vu0_q local;
    vu0_q coord;
    vu0_q x;
    vu0_q y;
    vu0_q *basis = (vu0_q *)(obj + 0xC0);
    u8 *state = *(u8 **)(obj + 0xAC);
    s32 i;

    origin = *(vu0_q *)state;
    for (i = 0; i < 11; ++i) {
        union { f32 f; u32 u; } xb, yb;
        xb.f = scale * D_003ACBD0[i];
        yb.f = scale * D_003ACC00[i];
        __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(xb.u));
        __asm__("qmtc2 %1, %0" : "=j"(y) : "r"(yb.u));
        __asm__("vaddx.x %0, vf0, %2x\n\t"
                "vaddx.y %0, vf0, %3x"
                : "=j"(local) : "0"(D_00221410[0]), "j"(x), "j"(y));
        __asm__("vmulax.xyzw ACC, %1, %4x\n\t"
                "vmadday.xyzw ACC, %2, %4y\n\t"
                "vmaddaz.xyzw ACC, %3, %4z\n\t"
                "vmaddw.xyzw %0, vf0, %4w"
                : "=j"(coord)
                : "j"(basis[0]), "j"(basis[1]), "j"(basis[2]), "j"(local));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(offset) : "0"(coord), "j"(origin));
        func_00452698(D_00222B28, state + 0x50, i, &offset);
    }
}
