/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 shield_boss_interface[28];
extern s32 shield_boss_message_interface;
extern u8 shield_boss_interface_block[16];
extern u8 shield_boss_progress_interface[8];

void *shield_boss_get_interface(void *object, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = sizeof(shield_boss_interface);
        return &shield_boss_interface;
    case 13:
        *size = sizeof(shield_boss_message_interface);
        return &shield_boss_message_interface;
    case 15:
        *size = sizeof(shield_boss_interface_block);
        return &shield_boss_interface_block;
    case 20:
        *size = sizeof(shield_boss_progress_interface);
        return &shield_boss_progress_interface;
    default:
        return NULL;
    }
}
