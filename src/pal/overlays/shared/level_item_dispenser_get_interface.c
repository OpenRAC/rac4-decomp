#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

u8 level_item_dispenser_activation_interface[8] = { 0 };
u8 level_item_dispenser_progress_interface[8] = { 0 };
extern u8 level_item_dispenser_interface[];

/* Returns the buffer for this id (0, 0x13 or 0x14) and stores its length in *len; 0 for any other id. */
u8 *level_item_dispenser_get_interface(s32 unused, s32 id, s32 *len)
{
    switch (id) {
    case 0:
        *len = 0x14;
        return level_item_dispenser_interface;
    case 0x13:
        *len = 0xC;
        return level_item_dispenser_activation_interface;
    case 0x14:
        *len = 8;
        return level_item_dispenser_progress_interface;
    }
    return 0;
}
