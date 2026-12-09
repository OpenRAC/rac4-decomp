/* cflags: -mvu0-use-vf0-vf2 */
/*
 * SIZE ours 128 / disc 144. The VU sequence lacks the two stack-vector stores; the angle calls also schedule differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_005C1C90 nonmatching/shared/func_L00_005C1C90.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[0x1C];
    f32 f60;
    u8 pad64[0x7C];
    u16 flags;
    u8 padE2[0xE];
    union {
        vu0_q vector;
        f32 component[4];
    } fF0;
} Type1;

extern f32 func_004539F0(f32, f32);

/* Cache the two angles derived from the direction vector. */
void func_L00_005C1C90(Type1 *object) {
    vu0_q direction;
    f32 length;

    if (object->flags & 2) {
        return;
    }
    object->flags |= 2;
    __asm__(
        "vmul.xyzw %1, %1, %1\n\t"
        "vaddy.x %1, %1, %1y\n\t"
        "vsqrt Q, %1x\n\t"
        "vwaitq\n\t"
        "vaddq.x %1, $vf0, Q\n\t"
        "qmfc2.ni %0, %1"
        : "=r"(length), "=j"(direction)
        : "1"(object->fF0.vector));
    object->f60 = -func_004539F0(length, object->fF0.component[2]);
    direction = object->fF0.vector;
    object->f40 = func_004539F0(vec_x(direction), vec_y(direction));
}

