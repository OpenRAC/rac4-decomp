/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 cannon_boss_interface[28];
extern s32 cannon_boss_message_interface;
extern u8 cannon_boss_interface_block[16];
extern u8 D_L01_00222468[8];

void *cannon_boss_get_interface(void *object, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = sizeof(cannon_boss_interface);
        return &cannon_boss_interface;
    case 13:
        *size = sizeof(cannon_boss_message_interface);
        return &cannon_boss_message_interface;
    case 15:
        *size = sizeof(cannon_boss_interface_block);
        return &cannon_boss_interface_block;
    case 20:
        *size = sizeof(D_L01_00222468);
        return &D_L01_00222468;
    default:
        return NULL;
    }
}
