#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern char cannon_boss_interface[];
s32 cannon_boss_message_interface = 0;
s32 cannon_boss_progress_interface[2] = {0};
extern char cannon_boss_interface_block[8];

/* Return the data and its byte count for a supported selector. */
void *cannon_boss_get_interface(void *arg0, s32 selector, s32 *size_out)
{
    switch (selector) {
    case 14:
        *size_out = 28;
        return cannon_boss_interface;
    case 13:
        *size_out = 4;
        return &cannon_boss_message_interface;
    case 15:
        *size_out = 16;
        return cannon_boss_interface_block;
    case 20:
        *size_out = 8;
        return cannon_boss_progress_interface;
    default:
        return 0;
    }
}
