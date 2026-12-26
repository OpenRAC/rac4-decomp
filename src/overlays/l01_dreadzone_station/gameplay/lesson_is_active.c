#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;
extern s32 current_mission;
extern u8 *moby_array_l01;
extern s32 moby_array_end_l01;

/* In game modes 1 and 21 of level type 8, finds the class 0x2120 object whose record id is arg0 and
 * says whether it is active (record flag set and state below 14). */
s64 lesson_is_active(s32 arg0) {
    s32 value0;
    u8 *ptr1;
    u8 *ptr2;
    s32 value3;
    s64 active;

    value0 = current_level;
    if (value0 == 1) {
        goto block7;
    }
    if (value0 != 21) {
        goto block37;
    }
block7: ;
    ptr1 = moby_array_l01;
    if (current_mission != 8) {
        goto block37;
    }
    for (; (u32)ptr1 < (u32)moby_array_end_l01; ptr1 += 0x100) {
        if (*(s16 *)(ptr1 + 0xBC) != 0x2120) continue;
        ptr2 = *(u8 **)(ptr1 + 0xAC);
        if (*(s32 *)(ptr2) != arg0) continue;
        active = 0;
        if (*(s32 *)(ptr2 + 0x48)) {
            value3 = ((u32)(*(u8 *)(ptr1 + 0x20)) < (u32)(14));
            active = value3;
        }
        return active;
    }
block37: ;
    return 0;
}
