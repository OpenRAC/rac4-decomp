/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns */
/* NTSC-U: BYTES 8/60 (2 words differ).
 * At +0x0C and +0x10 the old-position quadword load and the scale transfer to
 * VU0 are exchanged.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004483F8 nonmatching/shared/func_L01_004483F8.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x70];
    vu0_q f70;
    vu0_q f80;
    vu0_q f90;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type1 *fAC;
} Type2;

/* Moves the object by its updated vector and saves its old position. */
void func_L01_004483F8(Type2 *obj)
{
    Type1 *state = obj->fAC;
    vu0_q scale;
    vu0_q step;
    vu0_q movement;
    vu0_q origin;
    u32 factor = 0x3B360B61; /* 1.0f / 360.0f */

    origin = obj->f10;
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(factor));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(step) : "0"(state->f80), "j"(scale));
    state->f90 = origin;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(movement) : "0"(state->f70), "j"(step));
    state->f70 = movement;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(obj->f10) : "0"(obj->f10), "j"(movement));
}
