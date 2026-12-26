/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 drone_message_interface;
extern u8 D_L01_003AB180[28];
extern u8 drone_interface_block[16];

/* Returns one of three data blocks by interface number (13, 14 or 15) and stores its size; NULL
   for any other number. */
void *drone_get_interface(void *moby, s32 interface_id, s32 *size)
{
    switch (interface_id) {
    case 14:
        *size = sizeof(D_L01_003AB180);
        return &D_L01_003AB180;
    case 13:
        *size = sizeof(drone_message_interface);
        return &drone_message_interface;
    case 15:
        *size = sizeof(drone_interface_block);
        return &drone_interface_block;
    default:
        return NULL;
    }
}
