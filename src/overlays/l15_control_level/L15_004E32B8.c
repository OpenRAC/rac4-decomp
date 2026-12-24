#include "common.h"
#include "vu0.h"

extern s32 func_L13_004DC518(u8 *);
extern void func_00474580(u8 *, u8 *, s32, f32, vu0_q, vu0_q);
extern s32 D_002236A0[2];
extern s32 D_00222694;
extern s32 D_002226E0;
extern s16 *D_00288B20[];

static __inline__ s32 higher(f32 a, f32 b) {
    s32 r = a > b;
    return (u8)r;
}

/* Counts the live entries of the moby's list, and calls func_00474580 on those that have fallen below the floor height. */
s32 func_L15_004E32B8(u8 *obj) {
    u8 *state;
    s16 *cursor;
    s32 count;
    s32 index;
    u8 *entry;

    state = *(u8 **)(obj + 0xAC);
    cursor = D_00288B20[*(s32 *)(state + 0x270)];
    count = 0;
    for (;;) {
        index = *(s32 *)(state + 0x270);
        if ((index & 0xFF) == 0xFF)
            break;
        if (D_002226E0 < index)
            break;
        if (cursor == 0)
            break;
        if (cursor[-1] < 0 && cursor != D_00288B20[index])
            break;
        entry = (u8 *)(((u32)D_00222694) + ((((u32)(*(u16 *)cursor)) & 0x7FFF) << 8));
        if (entry == 0)
            break;
        if (func_L13_004DC518(entry) == 0) {
            if (higher(vu0_lane_z(*(vu0_q *)D_002236A0) - 10.0f, vu0_lane_z(*(vu0_q *)(entry + 0x10)))) {
                vu0_q low = vu0_pair_const_q(0, 0);
                vu0_q high = vu0_pair_const_q(0, 0x3F800000);
                func_00474580(entry, obj, 0x800, 1000.0f, *(vu0_q *)(obj + 0x10), vu0_join(low, high));
            }
            count += 1;
        }
        cursor += 1;
    }
    return count;
}
