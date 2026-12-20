/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern s32 D_L01_00221F80;
extern u8 D_L01_003AB120[28];
extern u8 D_L01_00223CE0[16];

void *func_L01_004C27A0(void *arg0, s32 kind, s32 *size)
{
    switch (kind) {
    case 13:
        *size = sizeof(D_L01_00221F80);
        return &D_L01_00221F80;
    case 14:
        *size = sizeof(D_L01_003AB120);
        return &D_L01_003AB120;
    case 15:
        *size = sizeof(D_L01_00223CE0);
        return &D_L01_00223CE0;
    default:
        return NULL;
    }
}
