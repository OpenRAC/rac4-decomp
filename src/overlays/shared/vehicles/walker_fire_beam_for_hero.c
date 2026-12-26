#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
extern void walker_fire_beam(s32, u128, u8, s32, s32);
extern u8 message_records_short[];

/* Sets the two counters in `message_records_short` to 3 and, when the record has an object at +0x2EF4, passes
   its data to `walker_fire_beam`. */
void walker_fire_beam_for_hero(void *arg0, s32 arg1, s32 arg2) {
    u8 *record;
    u8 *temp_v1;
    void *object;

    record = *(u8 **)((u8 *)arg0 + 0x18);
    temp_v1 = message_records_short;
    *(s16 *)(temp_v1 + 0x1E60) = 3;
    *(s16 *)(temp_v1 + 0x531C) = 3;
    object = *(void **)(record + 0x2EF4);
    if (object != NULL) {
        walker_fire_beam(*(s32 *)((u8 *)object + 0x2B0), *(u128 *)((u8 *)arg0 + 0x40), *((u8 *)arg0 + 0x7), arg2, *(s32 *)((u8 *)arg0 + 0x30));
    }
}
