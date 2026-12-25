/* cflags: @ee29 -O2 -G8 */
#include "common.h"
extern s32 D_00221B00;
extern u8 D_003A4830[];
/* Interface lookup: returns the block and its size in bytes for id 0 or 6 (6 is the vehicle
   tuning table), and 0 for other ids. */
void *func_L04_004978D8(s32 unused, s32 interface_id, u32 *size) {
    switch (interface_id) {
    case 0:
        *size = 8;
        return &D_00221B00;
    case 6:
        *size = 0xD0;
        return D_003A4830;
    default:
        return 0;
    }
}
