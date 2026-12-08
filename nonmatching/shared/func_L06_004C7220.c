/* cflags: -mno-split-addresses -mvu0-use-vf0-vf4 */
/* SIZE ours 200 / disc 220. The horizontal scale differs in the reciprocal-square-root schedule, spills, and zero handling path.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L06_004C7220 nonmatching/shared/func_L06_004C7220.c --diff
 */
#include "vu0.h"

extern u8 *D_00222614[];
extern u8 *D_002940C0[];

vu0_q func_L06_004C7220(u8 *object)
{
    u8 *p = *(u8 **)(object + 0xAC);
    u8 state = object[0x20];
    union {
        f32 value;
        u32 bits;
    } magnitude, length_squared;
    vu0_q scale;
    vu0_q from, to;
    vu0_q delta, squares;

    if (state == 6 || state == 7) {
        return 0;
    }
    magnitude.value = *(f32 *)(p + 0x14);
    if (magnitude.value <= 0.0f) {
        return 0;
    }
    from = *(vu0_q *)(D_00222614[0] + *(s32 *)(p + 4) * 0x100 + 0x10);
    to = *(vu0_q *)(D_002940C0[*(s32 *)p] + *(s32 *)(p + 0x20) * 0x10 + 0x10);
    delta = to;
    __asm__("vsub.xyz %0, %0, %1\n\tvsub.z %0, $vf0, $vf0"
            : "+j"(delta) : "j"(from));
    __asm__("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y"
            : "=&j"(squares) : "j"(delta));
    length_squared.value = vec_x(squares);
    if (length_squared.bits == 0) {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(delta));
    } else {
        __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(magnitude.bits));
        __asm__("vrsqrt Q, %2x, %1x\n\tvwaitq\n\tvmulq.xy %0, %0, Q"
                : "+&j"(delta) : "j"(squares), "j"(scale));
    }
    return delta;
}
