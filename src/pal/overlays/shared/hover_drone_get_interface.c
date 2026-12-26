/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 hover_drone_progress_interface[8];
extern u8 hover_drone_interface[28];
extern u8 hover_drone_message_interface[4];
extern u8 D_L01_00221F60[16];

/* Return the selected dispatch table and its byte size. */
void *hover_drone_get_interface(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 0x14:
        *size = sizeof(hover_drone_progress_interface);
        return hover_drone_progress_interface;
    case 0xE:
        *size = sizeof(hover_drone_interface);
        return hover_drone_interface;
    case 0xD:
        *size = sizeof(hover_drone_message_interface);
        return hover_drone_message_interface;
    case 0xF:
        *size = sizeof(D_L01_00221F60);
        return D_L01_00221F60;
    default:
        return NULL;
    }
}
