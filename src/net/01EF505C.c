/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

struct S136 {
    u8 raw[0x88];
};

extern struct S136 D_0016E4D0;
extern s32 D_0021D9B4;

void func_01EF505C(struct S136 *a0) {
    D_0016E4D0 = *a0;
    D_0021D9B4 = 1;
}
