#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s16 message_records_short[];

/* Clears the shared counters in `message_records_short` and sets the object's state to 1 when its first flag is clear. */
s32 lesson_init(u8 *arg0) {
    u8 *p;

    if (arg0[0x20] != 0) {
        return 0;
    }
    arg0[0x30] = 0xFF;
    *(u8 *)(*(u8 **)(arg0 + 0xAC) + 0x3E) = 1;
    p = (u8 *)message_records_short;
    *(s16 *)(p + 0x1CD4) = 0;
    *(s16 *)(p + 0x1D1C) = 0;
    *(s16 *)(p + 0x49F8) = 0;
    *(s16 *)(p + 0x1D34) = 0;
    *(s16 *)(p + 0x4F5C) = 0;
    *(s16 *)(p + 0x4C50) = 0;
    *(s16 *)(p + 0x1D4C) = 0;
    *(s16 *)(p + 0x1D64) = 0;
    *(s16 *)(p + 0x4CE0) = 0;
    *(s16 *)(p + 0x1D70) = 0;
    moby_set_state_level(arg0, 1, 0);
    return 1;
}
