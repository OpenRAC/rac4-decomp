/* cflags: @ee29 -O2 -G8 */
#include "common.h"

s32 D_00221F90;
extern u8 D_003AB160[];
s32 D_00221F98;

/* Returns the selected table and writes its size. */
void *func_L01_004C5E68(void *obj, s32 id, s32 *size)
{
    switch (id) {
    case 13:
        *size = 4;
        return &D_00221F90;
    case 14:
        *size = 28;
        return D_003AB160;
    case 15:
        *size = 16;
        return &D_00221F98;
    default:
        return 0;
    }
}
