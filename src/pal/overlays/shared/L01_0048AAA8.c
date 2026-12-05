/* cflags: @ee29-01 -O1 -G8 -Wa,-G8 -fschedule-insns -fschedule-insns2 -mno-split-addresses */
#include "common.h"

extern u8 D_L01_00221C10[8];
extern u8 D_L01_00223D90[16];

/* Return one of the requested data blocks and its size. */
u8 *func_L01_0048AAA8(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
        case 3: {
            u8 *data = D_L01_00221C10;

            *size = 8;
            return data;
        }
        case 15: {
            u8 *data = D_L01_00223D90;

            *size = 16;
            return data;
        }
        default:
            break;
    }
    return NULL;
}
