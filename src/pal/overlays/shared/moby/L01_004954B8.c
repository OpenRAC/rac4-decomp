/* cflags: @ee29 -O2 -G8 */
#include "common.h"
s32 D_00221D38;
s32 D_00221D40;
extern u8 D_003AA3C8[];
/* Returns one of this class's data blocks and writes its size: selector 14 gives 28 bytes, 13
   gives 4, 15 gives 16, anything else returns 0. */
void *func_L01_004954B8__pal(void *arg0, s32 selector, s32 *size) {
    switch (selector) {
    case 14: *size = 28; return D_003AA3C8;
    case 13: *size = 4; return &D_00221D38;
    case 15: *size = 16; return &D_00221D40;
    default: return 0;
    }
}
