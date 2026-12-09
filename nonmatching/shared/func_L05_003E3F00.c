/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
/* SIZE ours 196 / disc 204. The pair of object updates has different vector transfer and loop scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_003E3F00 nonmatching/shared/func_L05_003E3F00.c --diff
 */
#include "vu0.h"

extern u8 *D_00222BA0[];
extern u8 *D_00222B14[];
extern f32 func_00453BA0(f32);
extern void func_004706F0(u8 *);

void func_L05_003E3F00(u8 *object)
{
    u8 *p = *(u8 **)(object + 0xAC);
    s32 *indices = (s32 *)(p + 0xA8);
    f32 difference = func_00453BA0(*(f32 *)(object + 0x18)
        - *(f32 *)(D_00222BA0[0] + *(s32 *)(p + 0xA4) * 0x80 + 0x38));
    s32 remaining = 1;

    do {
        s32 index = *indices++;
        if (index != -1) {
            union {
                f32 value;
                s32 bits;
            } height;
            u8 *other = D_00222B14[0] + index * 0x100;
            vu0_q position = *(vu0_q *)(other + 0x10);
            vu0_q scalar;

            height.value = *(f32 *)(object + 0x18);
            __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(height.bits));
            *(f32 *)(other + 0xF0) = difference;
            __asm__("vaddx.z %0, $vf0, %1x" : "+j"(position) : "j"(scalar));
            *(vu0_q *)(other + 0x10) = position;
            func_004706F0(other);
        }
    } while (--remaining >= 0);
}
