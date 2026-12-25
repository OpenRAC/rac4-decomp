/* cflags: @ee29 -O2 -G8 */
#include "common.h"
s32 D_L01_00221BF8;
s32 D_00221C00;
extern u8 D_003A9E28[];
/* Returns the address of one of three data blocks selected by kind 13 to 15 and writes its size
   in bytes; returns 0 for other kinds. */
void *func_L01_00487300(void *unused, s32 kind, s32 *size) {
    switch (kind) {
    case 13: *size = 4; return &D_L01_00221BF8;
    case 14: *size = 28; return D_003A9E28;
    case 15: *size = 16; return &D_00221C00;
    default: return 0;
    }
}
