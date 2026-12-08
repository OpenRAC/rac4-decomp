/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00505B70(s32, s32);
extern void func_00506B70(u32);

void func_004AF9F0(void) {
    func_00506B70(0xF0000);
    func_00505B70(0x17, 0xF0000);
}
