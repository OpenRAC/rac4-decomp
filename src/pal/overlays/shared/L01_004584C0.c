/* cflags: @ee29 -O2 -G8 */
#include "common.h"
s32 D_00221840;
s32 D_00221848;
extern u8 D_003A6C40[];
/* Returns the table for callback kind 13, 14 or 15 and writes its size in bytes through size;
   returns 0 for any other kind. */
void *func_L01_004584C0(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return D_003A6C40;
    case 13: *size = 4; return &D_00221840;
    case 15: *size = 16; return &D_00221848;
    default: return 0;
    }
}
