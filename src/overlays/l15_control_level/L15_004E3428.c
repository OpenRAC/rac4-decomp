#include "common.h"

extern s32 func_L06_004C7210(u8 *);
extern s32 D_00222694;
extern s32 D_002226E0;
extern s16 *D_00288B20[];

/* Counts the entries of the moby's list that are not yet finished. */
s32 func_L15_004E3428(u8 *obj) {
    u8 *state;
    s16 *cursor;
    s32 count;
    s32 index;
    u32 entry;

    state = *(u8 **)(obj + 0xAC);
    cursor = D_00288B20[*(s32 *)(state + 0x274)];
    count = 0;
    for (;;) {
        index = *(s32 *)(state + 0x274);
        if ((index & 0xFF) == 0xFF)
            break;
        if (D_002226E0 < index)
            break;
        if (cursor == 0)
            break;
        if (cursor[-1] < 0 && cursor != D_00288B20[index])
            break;
        entry = ((u32)D_00222694) + ((((u32)(*(u16 *)cursor)) & 0x7FFF) << 8);
        if (entry == 0)
            break;
        cursor += 1;
        if (func_L06_004C7210((u8 *)entry) == 0)
            count += 1;
    }
    return count;
}
