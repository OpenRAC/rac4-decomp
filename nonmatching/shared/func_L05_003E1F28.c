/* cflags: -mvu0-use-vf0-vf2 */
/* BYTES 8/92 (7 words differ).
 * The VU0 lanes now agree. The FPU temporaries for base and amplitude and the
 * EE register feeding qmtc2 still differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_003E1F28 nonmatching/shared/func_L05_003E1F28.c --diff
 */
#include "vu0.h"

typedef struct {
    f32 amplitude;
    f32 phase;
    f32 base;
} HeightParams;

extern f32 func_00473C78(f32);

void func_L05_003E1F28(u8 *object)
{
    HeightParams *p = *(HeightParams **)(object + 0xAC);
    union {
        f32 value;
        s32 bits;
    } height;
    f32 wave = func_00473C78(p->phase);
    f32 base = p->base;
    f32 amplitude = p->amplitude;
    vu0_q position;
    s64 bits;

    height.value = base + wave * amplitude;
    bits = height.bits;
    position = *(vu0_q *)(object + 0x10);
    __asm__("qmtc2 %1, $vf2\n\tvaddx.z %0, $vf0, $vf2x" : "+j"(position) : "r"(bits) : "vf2");
    *(vu0_q *)(object + 0x10) = position;
}
