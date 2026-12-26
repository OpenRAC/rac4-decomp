/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 home_wanderer_message_interface;
extern u8 home_wanderer_vtable[28];
extern u8 home_wanderer_interface[16];

/* Returns one of three level data blocks by kind (13, 14 or 15) and stores its size; 0 for any
   other kind. */
void *home_wanderer_get_interface(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
    case 13:
        *size = sizeof(home_wanderer_message_interface);
        return &home_wanderer_message_interface;
    case 14:
        *size = sizeof(home_wanderer_vtable);
        return &home_wanderer_vtable;
    case 15:
        *size = sizeof(home_wanderer_interface);
        return &home_wanderer_interface;
    default:
        return NULL;
    }
}
