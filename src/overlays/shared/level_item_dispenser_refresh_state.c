#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *func_00516F88(void);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_change_state_level(u8 *object, s32 new_state, s32 param);
extern s32 current_mission;
extern s32 current_level;
extern u8 level_progress_short[];
extern s16 D_001DFC4A[];

/* Puts the moby given by func_00516F88 into state 2 when its pvar byte 0xA or bit 2 of the
   current level's record is set; otherwise clears D_001DFC4A and puts it in state 1. */
void level_item_dispenser_refresh_state(void) {
    s32 flags;

    if (func_00516F88() != NULL) {
        if (*(u8 *)(*(u8 **)(func_00516F88() + 0xAC) + 0xA) != 0
            || ((flags = level_progress_short[current_mission * 0xC + ((current_level - 1) % 20) * 0x304 + 8]) >> 2 & 1) != 0) {
            moby_change_state_level(func_00516F88(), 2, -1);
        } else {
            D_001DFC4A[0] = 0;
            moby_set_state_level(func_00516F88(), 1, -1);
        }
    }
}
