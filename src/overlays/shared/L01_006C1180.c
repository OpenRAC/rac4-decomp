#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern u8 *func_006C1020();
extern s32 func_L00_00702698();
extern s32 func_L00_007027E8();
extern s32 current_mission;
extern s32 current_level;
extern u32 tip_seen_bits_short[];

// Check whether the current entry is eligible and matches the slot and value in the current cycle.
s32 func_L01_006C1180(void) {
    u8 *record;
    s32 id;
    s32 a;
    s32 r;
    s32 st;

    record = func_006C1020();
    id = *(s32 *)record;
    if (id == -1 || (*(u32 *)((u32)tip_seen_bits_short + (((u32)id >> 5) << 2)) & (1 << (id & 0x1F))) || func_L00_007027E8(record + 0xC) == 0) {
fail:
        return 0;
    }
    st = current_level;
    if (*(s32 *)(record + 8) != 0 && st != 1 && st != 0x15) {
        goto fail;
    }
    if (*(s32 *)(record + 0x1C) == 0) {
        return 1;
    }
    r = func_L00_00702698(*(s32 *)(record + 0x1C), &a);
    if ((a - 1) % 20 != (current_level - 1) % 20) {
        goto fail;
    }
    if (current_mission != r) {
        goto fail;
    }
    return 1;
}
