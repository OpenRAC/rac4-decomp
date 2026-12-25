/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_0051AE80();
s32 func_005D51A0();
s32 func_005D74B0(s32, s32, s32);

/* Calls func_005D74B0 with (0xE, 0, 0), then func_005D51A0 twice and func_0051AE80. */
void func_L04_004C5828(void) {
    func_005D74B0(0xE, 0, 0);
    func_005D51A0();
    func_005D51A0();
    func_0051AE80();
}
