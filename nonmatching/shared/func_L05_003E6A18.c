/* cflags: -mno-split-addresses -mvu0-use-vf0-vf3 */
/* SIZE ours 368 / disc 424. Horizontal range checks differ in square-root spill, comparison materialization and loop scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_003E6A18 nonmatching/shared/func_L05_003E6A18.c --diff
 */
#include "vu0.h"

extern u8 *D_L05_00363038[];
extern s32 D_0021E694;
extern s32 D_0021E698;
extern u8 *func_0047D4E8(void);

static __inline__ f32 horizontal_distance(const vu0_q *a, const vu0_q *b)
{
    vu0_q delta = *a;
    vu0_q point = *b;
    vu0_q length;

    __asm__("vsub.xyz %0, %0, %1\n\t"
            "vmul.xyzw %0, %0, %0\n\t"
            "vaddy.x %0, %0, %0y\n\t"
            "vsqrt Q, %0x\n\t"
            "vwaitq\n\t"
            "vaddq.x %2, $vf0, Q"
            : "+&j"(delta), "+j"(point), "=j"(length));
    return vec_x(length);
}

s32 func_L05_003E6A18(u8 *object)
{
    u8 *p = *(u8 **)(object + 0xAC);
    const vu0_q *position = (const vu0_q *)(object + 0x10);
    s32 i;

    for (i = 0; i < 10; i++) {
        u8 *player = D_L05_00363038[i];
        if (player != NULL) {
            f32 distance = horizontal_distance(position, (const vu0_q *)(player + 0xA0));
            f32 radius = *(f32 *)(p + (object[0x20] == 1 ? 0x114 : 0x118));
            if (distance < radius) {
                return 1;
            }
        }
    }
    if (D_0021E694 == 0 && D_0021E698 == 1) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        u8 *other = ((u8 **)(func_0047D4E8() + 0x1D0))[i];
        if (other != NULL) {
            f32 distance = horizontal_distance(position, (const vu0_q *)(other + 0x10));
            f32 radius = *(f32 *)(p + (object[0x20] == 1 ? 0x114 : 0x118));
            if (distance < radius) {
                return 1;
            }
        }
    }
    return 0;
}
