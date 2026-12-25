#include "common.h"
#include "names/game.h"

extern void *local_hero_get(s32 arg0);

// Copies a 64-bit field of the sub-object at 0x2EF0 of the object returned by `local_hero_get`(0) into dest.
void func_00476C38(void *dest) {
    void *hero = local_hero_get(0);
    if (hero != 0) {
        s32 temp_v0_2 = *(s32 *)((u8 *)hero + 0x2EF0);
        if (temp_v0_2 != 0) {
            *(s64 *)((u8 *)dest + 0x38) = *(s64 *)((u8 *)temp_v0_2 + 0x38);
        }
    }
}
