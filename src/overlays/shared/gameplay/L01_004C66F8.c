/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern s32 D_L01_00221FA8;
extern u8 D_L01_003AB180[28];
extern u8 D_L01_00223D00[16];

/* Returns one of three data blocks by interface number (13, 14 or 15) and stores its size; NULL
   for any other number. */
void *func_L01_004C66F8(void *moby, s32 interface_id, s32 *size)
{
    switch (interface_id) {
    case 14:
        *size = sizeof(D_L01_003AB180);
        return &D_L01_003AB180;
    case 13:
        *size = sizeof(D_L01_00221FA8);
        return &D_L01_00221FA8;
    case 15:
        *size = sizeof(D_L01_00223D00);
        return &D_L01_00223D00;
    default:
        return NULL;
    }
}
