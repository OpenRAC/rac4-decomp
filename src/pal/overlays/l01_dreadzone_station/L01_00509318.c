/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern u8 D_L01_003AC048[28];
extern s32 D_L01_002227F0;
extern u8 D_L01_00223EC8[16];
extern u8 D_L01_002227F8[8];

void *func_L01_00509318(void *object, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = sizeof(D_L01_003AC048);
        return &D_L01_003AC048;
    case 13:
        *size = sizeof(D_L01_002227F0);
        return &D_L01_002227F0;
    case 15:
        *size = sizeof(D_L01_00223EC8);
        return &D_L01_00223EC8;
    case 20:
        *size = sizeof(D_L01_002227F8);
        return &D_L01_002227F8;
    default:
        return NULL;
    }
}
