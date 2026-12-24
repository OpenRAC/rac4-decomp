/* cflags: @ee29 -O2 -G8 */
#include "common.h"

s32 D_00220F50;
s32 D_00220F58;
extern u8 D_0039BBE0[];

void *func_L01_004571E8(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return D_0039BBE0;
    case 13: *size = 4; return &D_00220F50;
    case 15: *size = 16; return &D_00220F58;
    default: return 0;
    }
}
