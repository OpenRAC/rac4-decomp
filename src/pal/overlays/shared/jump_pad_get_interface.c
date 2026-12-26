/* cflags: @ee29-01 -O1 -G16 -Wa,-G16 -fschedule-insns -fschedule-insns2 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 D_L01_00221EC0[4];
extern u8 jump_pad_activation_interface[12];

/* Return one of the requested data blocks and its size. */
u8 *jump_pad_get_interface(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
        case 4: {
            u8 *data = D_L01_00221EC0;

            *size = kind;
            return data;
        }
        case 19: {
            u8 *data = jump_pad_activation_interface;

            *size = 12;
            return data;
        }
        default:
            break;
    }
    return NULL;
}
