/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 *func_01EEE45C(void);

void func_01F094CC__pal(u8 *arg0) {
    u8 scratch[0x1C] __attribute__((aligned(16)));
    u8 *ptr1;

    *(u8 **)(scratch) = (arg0 + 0x4);
    *(u8 **)(scratch + 0x4) = (arg0 + 0x8BD4);
    *(s32 *)(scratch + 0x10) = 2;
    *(u8 **)(scratch + 0x18) = *(u8 **)(arg0 + 0x8B8C);
    *(u8 **)(scratch + 0x14) = *(u8 **)(arg0 + 0x8B88);
    *(s32 *)(scratch + 0x8) = 0;
    *(s32 *)(scratch + 0xC) = 0;
    ptr1 = func_01EEE45C();
    ((void (*)(u8 *, u8 *))*(s32 *)(*(u8 **)(ptr1 + 0x10) + 0x30))(ptr1, scratch);
}
