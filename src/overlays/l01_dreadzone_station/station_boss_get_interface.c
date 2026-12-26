#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 station_boss_interface[];
u32 station_boss_message_interface = 0;
extern u32 station_boss_interface_block;
u64 station_boss_progress_interface = 0;

/* Return the data and size associated with a selector. */
void *station_boss_get_interface(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 14:
        *size = 28;
        return station_boss_interface;
    case 13:
        *size = 4;
        return &station_boss_message_interface;
    case 15:
        *size = 16;
        return &station_boss_interface_block;
    case 20:
        *size = 8;
        return &station_boss_progress_interface;
    default:
        return 0;
    }
}
