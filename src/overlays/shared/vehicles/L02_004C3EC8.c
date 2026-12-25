/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_02.h"
extern s32 D_002221B8;
extern u8 hoverbike_tuning[];
/* Returns one of the hoverbike's data blocks and writes its size: index 0 is 4 bytes at
   D_002221B8, index 6 the 0xD0-byte tuning at `hoverbike_tuning`. */
void *func_L02_004C3EC8(s32 arg0, s32 index, u32 *size) {
    switch (index) {
    case 0:
        *size = 4;
        return &D_002221B8;
    case 6:
        *size = 0xD0;
        return hoverbike_tuning;
    default:
        return 0;
    }
}
