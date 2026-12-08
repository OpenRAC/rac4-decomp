/* cflags: -mvu0-use-vf0-vf2 */
/* SIZE ours 276 / disc 396. The force accumulator has fewer caller-save spills and different nested-loop address calculations.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L08_004D0BC8 nonmatching/shared/func_L08_004D0BC8.c --diff
 */
#include "vu0.h"

extern const vu0_q D_002220E0[];
extern void func_L08_004D0AD8(vu0_q *, const vu0_q *, const vu0_q *, f32, f32);

void func_L08_004D0BC8(u8 *object)
{
    u8 *p = *(u8 **)(object + 0xAC);
    s32 chain;

    for (chain = 0; chain < 3; chain++) {
        u8 *group = p + chain * 0x1E0;
        s32 i;

        for (i = 0; i < *(s32 *)(group + 0x1F0); i++) {
            u8 *link = group + i * 0x50;
            vu0_q force = D_002220E0[0];
            s32 j;

            for (j = 0; j < *(s32 *)(link + 0x60); j++) {
                vu0_q step;

                func_L08_004D0AD8(&step, (const vu0_q *)(link + 0x20),
                                 ((const vu0_q **)(link + 0x50))[j],
                                 *(f32 *)(group + 0x1F8), ((f32 *)(link + 0x58))[j]);
                __asm__("vadd.xyz %0, %0, %1" : "+j"(force) : "j"(step));
            }
            *(vu0_q *)(link + 0x40) = force;
        }
    }
}
