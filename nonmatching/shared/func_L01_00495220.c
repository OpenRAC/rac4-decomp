/* cflags: -mvu0-use-vf0-vf2 */
/*
 * SIZE ours 164 / disc 156. The return branches and the scheduling of the squared vector stack store differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00495220 nonmatching/shared/func_L01_00495220.c --diff
 */
#include "vu0.h"

typedef struct {
    f32 minimum;
    f32 maximum;
} Range;

extern Range D_L01_003AA3B0[];
extern vu0_q func_L01_00495378(void *);

/* Test whether the squared horizontal distance lies in the selected range. */
s32 func_L01_00495220(u8 *object, s32 range)
{
    vu0_q reference = func_L01_00495378(object);
    vu0_q delta = *(vu0_q *)(object + 0x10);
    vu0_q origin;
    vu0_q scratch;
    vu0_q squared;
    f32 distance;
    f32 minimum;

    __asm__("qmtc2 %1, %0" : "=j"(origin) : "r"(reference));
    minimum = D_L01_003AA3B0[range].minimum;
    __asm__("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(origin));
    __asm__("vmul.xyzw %0, %0, %0" : "+j"(delta));
    minimum *= minimum;
    __asm__("vaddy.x %0, %0, %0y" : "+j"(delta));
    __asm__("qmfc2 %0, %1" : "=r"(squared) : "j"(delta));
    distance = vec_x(squared);
    __asm__("sqc2 %1, %0" : "=m"(scratch) : "j"(delta));

    if (distance >= minimum) {
        f32 maximum = D_L01_003AA3B0[range].maximum;
        return distance <= maximum * maximum;
    }
    return 0;
}
