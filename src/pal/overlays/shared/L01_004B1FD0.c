/* cflags: @ee29-01 -O1 -G16 -Wa,-G16 -fschedule-insns -fschedule-insns2 */
#include "common.h"

extern u8 D_L01_00221EC0[4];
extern u8 D_L01_00221EC8[12];

/* Return one of the requested data blocks and its size. */
u8 *func_L01_004B1FD0(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
        case 4: {
            u8 *data = D_L01_00221EC0;

            *size = kind;
            return data;
        }
        case 19: {
            u8 *data = D_L01_00221EC8;

            *size = 12;
            return data;
        }
        default:
            break;
    }
    return NULL;
}
