/* cflags: @ee29 -O2 -G8 */
#include "common.h"
s32 D_00221960;
s32 D_00221968;
extern u8 D_003A9750[];
/* Returns the data block for id 13, 14 or 15 and writes its size in bytes (4, 28 or 16) through
   a2; returns 0 for any other id. */
void *func_L01_00468850(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return D_003A9750;
    case 13: *size = 4; return &D_00221960;
    case 15: *size = 16; return &D_00221968;
    default: return 0;
    }
}
