#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 moby_free_slot_count;
extern u8 *moby_pool_end;
extern u8 *moby_array_last;
extern u32 game_frame_count;

// Count the 0x100-byte records that are free or expired, and all those after the first 0xFF one.
void level_count_active_records(void) {
    u8 *p;
    s32 found = 0;

    moby_free_slot_count = 0;
    for (p = moby_pool_end; p < moby_array_last; p += 0x100) {
        if ((p[0x20] >= 0xFE && game_frame_count >= *(u32 *)(p + 0xA0)) || found) {
            moby_free_slot_count++;
            if (p[0x20] == 0xFF) {
                found = 1;
            }
        }
    }
}
