#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void mounted_gun_steer_apart(void *);
extern s32 area_contains_point(vu0_q, s32);

/* Return the movement vector unless the state or destination test rejects it. */
vu0_q mounted_gun_get_move_vector(u8 *object)
{
    u8 *state;
    s32 index;
    s32 valid;
    vu0_q target;

    if (object[0x69] != 3 && (object[0x69] != 2 || object[0x20] != 4))
        return 0;
    state = *(u8 **)(object + 0xAC);
    mounted_gun_steer_apart(object);
    index = *(s32 *)(state + 0x1D4);
    valid = 1;
    if (index != -1) {
        __asm__(
            "lqc2 $vf1, %1\n\t"
            "qmtc2 %3, $vf2\n\t"
            "vmulx.xyz $vf1, $vf1, $vf2x\n\t"
            "lqc2 $vf2, %2\n\t"
            "vadd.xyz $vf2, $vf2, $vf1\n\t"
            "qmfc2 %0, $vf2"
            : "=&r"(target)
            : "m"(*(vu0_q *)(state + 0x160)), "m"(*(vu0_q *)(object + 0x10)),
              "r"(0x40000000) /* 2.0f */
            : "vf1", "vf2");
        if (area_contains_point(target, index) == 0) {
            (*(u16 *)(state + 0x1F8))++;
            valid = 0;
        }
    }
    if (!valid)
        return 0;
    *(u16 *)(state + 0x1F8) = 0;
    return *(vu0_q *)(state + 0x160);
}
