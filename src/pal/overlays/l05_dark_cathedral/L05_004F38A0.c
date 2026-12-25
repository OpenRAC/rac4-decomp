/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern s32 D_L05_00222678;
extern u8 D_L05_003A72F0[28];
extern u8 D_L05_00223C28[16];

/* Returns the address of the level's table for kind 13, 14 or 15 and writes its size in bytes;
   returns NULL for any other kind. */
void *func_L05_004F38A0(void *moby, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = sizeof(D_L05_003A72F0);
        return &D_L05_003A72F0;
    case 13:
        *size = sizeof(D_L05_00222678);
        return &D_L05_00222678;
    case 15:
        *size = sizeof(D_L05_00223C28);
        return &D_L05_00223C28;
    default:
        return NULL;
    }
}
