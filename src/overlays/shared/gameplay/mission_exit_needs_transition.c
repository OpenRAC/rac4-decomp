/* cflags: -O1 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;
s32 current_mission = 0;

/* Modes 1 and 0x15 allow only four states. Modes 0xF and 0x23 always reject. */
s32 mission_exit_needs_transition(void)
{
    s32 mode = current_level;
    s32 state;

    if (mode == 1 || mode == 0x15) {
        state = current_mission;
        if (state == 0xD || state == 0x11 || state == 0x15 || state == 0x1C)
            return 1;
        return 0;
    }
    if (mode == 0xF || mode == 0x23)
        return 0;
    return 1;
}
