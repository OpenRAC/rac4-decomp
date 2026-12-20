/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

#include "vu0.h"

extern u8 D_23F600[];
s32 D_0021E388 = 0;
s32 D_0021E384 = 0;
vu0_q *D_0021E360 = NULL;
vu0_q *D_0021E380 = NULL;

/* Update the object's scale and position when the state changes. */
void func_L01_0052FF98(void)
{
    u8 *state = D_23F600;
    s32 value = *(s32 *)(state + 0x74);

    if (value != D_0021E388) {
        u8 *object;
        vu0_q *offset;

        D_0021E388 = value;
        object = *(u8 **)(state + 0x1F8);
        *(f32 *)(object + 0x70) = *(f32 *)(*(u8 **)(object + 0x24) + 0x24) * 5.0f;
        if (*(s32 *)(state + 0x74) < D_0021E384)
            offset = D_0021E360;
        else
            offset = D_0021E380;

        __asm__(
            "lqc2 $vf1, %0\n\t"
            "lqc2 $vf2, %1\n\t"
            "vadd.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0"
            : "+m"(*(vu0_q *)(object + 0x10))
            : "m"(*offset)
            : "vf1", "vf2");
    }
}
