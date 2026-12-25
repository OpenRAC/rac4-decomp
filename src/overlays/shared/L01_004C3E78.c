/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern s32 D_L01_00221F88;
extern u8 D_L01_003AB140[28];
extern u8 D_L01_00223CF0[16];

/* Returns one of three level data blocks by kind (13, 14 or 15) and stores its size; 0 for any
   other kind. */
void *func_L01_004C3E78(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
    case 13:
        *size = sizeof(D_L01_00221F88);
        return &D_L01_00221F88;
    case 14:
        *size = sizeof(D_L01_003AB140);
        return &D_L01_003AB140;
    case 15:
        *size = sizeof(D_L01_00223CF0);
        return &D_L01_00223CF0;
    default:
        return NULL;
    }
}
