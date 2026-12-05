/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/123838.c (func_00123B10). */
typedef struct { u8 pad[0x24]; s32 f24; } Q_123B10;
extern Q_123B10 D_001A9340;
extern s32 D_0016473C;
s32 func_0012C1B8(void) {
    extern s32 func_0012A538(Q_123B10 *, s32, s32);
    s32 i;

    while (1) {
        if (func_0012A538(&D_001A9340, 0x80000003, 0) < 0) {
            return -1;
        }
        if (D_001A9340.f24 != 0) {
            D_0016473C = 0;
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    return 0;
}
