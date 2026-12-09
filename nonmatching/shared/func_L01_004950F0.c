/* cflags: -mvu0-use-vf0-vf2 */
/* NTSC-U: BYTES 84/300 (28 words differ).
 * Separate loop indices recover the retail extent; operand-based VU operations
 * improve alignment. The distance block and selection-loop schedule still differ.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004950F0 nonmatching/shared/func_L01_004950F0.c --diff
 */
#include "vu0.h"

typedef struct {
    f32 minimum;
    f32 maximum;
} Range;

extern Range D_L01_003AA3B0[];
extern s32 func_L01_004952C0(void *);
extern vu0_q func_L01_00495378(void *);
extern s32 func_00472560(s32);
extern s32 func_004534D0(s32 *);

/* Choose one of the eligible distance ranges, falling back to a random range. */
s32 func_L01_004950F0(u8 *object)
{
    const Range *range;
    s32 i;
    s32 index;
    s32 count = 0;
    u32 choices = 0;
    s32 pick;
    vu0_q reference;
    vu0_q diff, target;
    vu0_q sum;
    vu0_q scratch;
    f32 distance;

    if (func_L01_004952C0(object))
        return func_00472560(4) == 0 ? 2 : 1;

    reference = func_L01_00495378(object);
    __asm__("lqc2 %0, %1" : "=j"(diff) : "m"(*(vu0_q *)(object + 0x10)));
    __asm__("qmtc2 %1, %0" : "=j"(target) : "r"(reference));
    __asm__("vsub.xyz %0, %0, %1" : "+j"(diff) : "j"(target));
    __asm__("vmul.xyzw %0, %0, %0" : "+j"(diff));
    __asm__("vaddy.x %0, %0, %0y" : "+j"(diff));
    __asm__("sqc2 %1, %0" : "=m"(scratch) : "j"(diff));
    __asm__("qmfc2 %0, %1" : "=r"(sum) : "j"(diff));
    distance = vec_x(sum);

    range = D_L01_003AA3B0;
    for (i = 0; i < 3; i++, range++) {
        if (range->minimum * range->minimum <= distance &&
            distance <= range->maximum * range->maximum) {
            count++;
            choices |= 1U << i;
        }
    }

    pick = func_00472560(count + 1);
    for (index = 0; index < 3; index++) {
        if ((choices & (1U << index)) && func_004534D0(&pick))
            return index;
    }
    return func_00472560(3);
}
