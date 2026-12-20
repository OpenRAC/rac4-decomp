/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern s32 D_L01_00221FA8;
extern u8 D_L01_003AB180[28];
extern u8 D_L01_00223D00[16];

void *func_L01_004C66F8(void *arg0, s32 kind, s32 *size)
{
    switch (kind) {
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
