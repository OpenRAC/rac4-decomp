/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_004885AC[];
extern u8 D_00498CB0[];

// Copy a 16-byte block into arg0 if D_004885AC is set, keeping arg0's word at offset 0xC.
s32 func_L00_004EFD28(u8 *arg0) {
    s32 saved = *(s32 *)(arg0 + 0xC);
    u8 *src;
    u32 i;

    if (arg0 == 0) {
        return -0xB;
    }
    if (D_004885AC[0] == 0) {
        return -8;
    }
    src = D_00498CB0;
    for (i = 0; i < 0x10; i++) {
        arg0[i] = src[i];
    }
    *(s32 *)(arg0 + 0xC) = saved;
    return 0;
}
