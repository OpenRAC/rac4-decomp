#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 current_mission;
extern s32 current_level;
extern u8 level_progress[];
extern u8 D_0021EC70;
u8 D_00220C10 = 0;
u8 D_00220C11 = 0;

/* Sets the flags D_00220C10, D_00220C11 and D_0021EC70 from the value in `current_mission` (8 or more)
   and a byte of the current level's record. */
void station_screen_update_mission_flags(void) {
    if (current_mission < 8) {
        D_00220C10 = 0;
        goto end;
    }
    if (level_progress[(current_level - 1) % 20 * 0x304 + 0x69] != 0) {
        goto set;
    }
    D_00220C10 = 0;
end:
    D_00220C11 = 0;
    D_0021EC70 = 0;
    return;
set:
    D_0021EC70 = 0;
    D_00220C10 = 1;
    D_00220C11 = 1;
}
