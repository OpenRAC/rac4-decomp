#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern void tactical_cell_free(u16, s32);
extern u16 tactical_used_cells;
extern s32 game_frame_count;
extern u8 tactical_cells[];

// Walks the list of 0x30-byte entries from `tactical_used_cells` (end 0x801) and calls `tactical_cell_free` on
// each one whose +0x24 value plus 150 is below `game_frame_count`; returns 1.
s32 tactical_free_expired_cells(void) {
    u16 i = tactical_used_cells;

    while (i != 0x801) {
        u8 *e = tactical_cells + i * 0x30;
        s32 now = game_frame_count;
        u16 next = *(u16 *)(e + 0x28);
        if (now >= 0x97 && *(u16 *)(e + 0x24) + 0x96 < now) {
            tactical_cell_free(i, now);
        }
        i = next;
    }
    return 1;
}
