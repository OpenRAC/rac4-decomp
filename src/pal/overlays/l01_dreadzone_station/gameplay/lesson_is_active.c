#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 current_level;
extern s32 current_mission_l01;
extern u8 *D_L01_00222E14;
extern s32 D_L01_00222E2C;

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
    ptr1 = D_L01_00222E14;
    if (current_mission_l01 != 8) {
        goto block37;
    }
    for (; (u32)ptr1 < (u32)D_L01_00222E2C; ptr1 += 0x100) {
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
