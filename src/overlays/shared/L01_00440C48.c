#include "common.h"
/* In the moby's private data, sets the floats at 0x4C and 0x58 to 1 and clears the byte at 0x40
   plus the index. */
void func_L01_00440C48(void *moby, s32 index) {
    void *pvars;

    pvars = (*(void **)((u8 *)(moby) + 0xAC));
    (*(f32 *)((u8 *)(pvars) + 0x58)) = 1.0f;
    (*(f32 *)((u8 *)(pvars) + 0x4C)) = 1.0f;
    (*(s8 *)((u8 *)((pvars + index)) + 0x40)) = 0;
}
