/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern u8 D_L00_00247C80[];
s32 D_0021DE98 = -1;

s32 func_L00_005DCC30(u8 *arg0) {
    union { vu0_q q; f32 x; } slot0;
    s32 value1;
    u8 *ptr2;
    s32 value3;
    u8 *ptr4;
    vu0_q vec5;

    ptr2 = ((*(s32 *)(arg0 + 0x2F10) * 0x110) + D_L00_00247C80);
    if (*(s16 *)(arg0 + 0x430) == 12) {
        return 0;
    }
    value3 = D_0021DE98;
    if (*(s32 *)(arg0 + 0x2F0) == 0) {
        goto block27;
    }
    if (value3 == 1) {
        goto block20;
    }
    if (value3 != 21) {
        goto block29;
    }
block20: ;
    ptr4 = *(u8 **)(arg0 + 0x2EC);
    if (ptr4 == 0) {
        goto block29;
    }
    if (*(s16 *)(ptr4 + 0xBC) != 0x20F0) {
        goto block29;
    }
block27: ;
    return 0;
block29: ;
    value1 = *(s32 *)(ptr2 + 0x104);
    if (value1 <= 0) {
        goto block48;
    }
    vec5 = vu0_sub_xyz(*(vu0_q *)(arg0 + 0xA0), *(vu0_q *)((u8 *)((s32)((u32)(*(s32 *)(ptr2 + 0x100)) << 5) + (u32)ptr2)));
    slot0.q = vu0_sum_xy(vu0_mul(vec5, vec5));
    if ((vec_x(slot0.q) < 16.0f) != 0) {
        return 0;
    }
block48: ;
    return 1;
}
