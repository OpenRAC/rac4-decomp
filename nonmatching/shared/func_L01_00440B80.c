/* cflags: -mvu0-use-vf0-vf5 */
/* NTSC-U: SIZE ours 216 / disc 200.
 * The transform and endpoint VU expressions allocate different registers and schedule their loads differently.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00440B80 nonmatching/shared/func_L01_00440B80.c --diff
 */
#include "vu0.h"

extern vu0_q *D_00221550;
extern void *func_00510BE8(s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

/* Builds two offset endpoints in object space and tests the resulting segment. */
s32 func_L01_00440B80(u8 *obj, vu0_q input)
{
    vu0_q start;
    vu0_q end;
    vu0_q local;
    vu0_q pos;
    vu0_q scale;
    vu0_q length;
    vu0_q depth;
    vu0_q out;
    vu0_q *basis = (vu0_q *)(obj + 0xC0);
    u32 invScale = 0x3A800000; /* 1.0f / 1024.0f */
    u32 offsetScale = 0x3DCCCCCD; /* 0.1f */
    u32 startScale = 0x40A00000; /* 5.0f */

    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(invScale));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(local) : "0"(input), "j"(scale));
    __asm__("vmulax.xyzw ACC, %1, %4x\n\t"
            "vmadday.xyzw ACC, %2, %4y\n\t"
            "vmaddaz.xyzw ACC, %3, %4z\n\t"
            "vmaddw.xyzw %0, vf0, %4w"
            : "=j"(pos) : "j"(basis[0]), "j"(basis[1]), "j"(basis[2]), "j"(local));
    __asm__("vadd.xyz %0, %1, %2"
            : "=j"(pos) : "0"(pos), "j"(*(vu0_q *)(obj + 0x10)));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(offsetScale));
    __asm__("qmtc2 %1, %0" : "=j"(length) : "r"(startScale));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(depth) : "0"(basis[2]), "j"(scale));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(out) : "0"(pos), "j"(*D_00221550));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(local) : "0"(depth), "j"(length));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(start) : "0"(out), "j"(local));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(pos) : "0"(pos), "j"(*D_00221550));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(end) : "0"(pos), "j"(depth));
    return func_00441088(&start, &end, 2, func_00510BE8(0), 0) == 0;
}
