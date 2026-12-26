/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_L01_00221F80;
extern u8 D_L01_003AB120[28];
extern u8 exploder_interface[16];

/* Returns one of three level data blocks by kind (13, 14 or 15) and stores its size; 0 for any
   other kind. */
void *exploder_get_interface(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
    case 13:
        *size = sizeof(D_L01_00221F80);
        return &D_L01_00221F80;
    case 14:
        *size = sizeof(D_L01_003AB120);
        return &D_L01_003AB120;
    case 15:
        *size = sizeof(exploder_interface);
        return &exploder_interface;
    default:
        return NULL;
    }
}
