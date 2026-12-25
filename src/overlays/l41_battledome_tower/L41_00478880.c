/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_004E1FE0();
s32 func_0058D608();
s32 func_0058F918(s32, s32, s32);

/* Calls func_0058F918 with 14, then func_0058D608 twice and func_004E1FE0. */
void func_L41_00478880(void) {
    func_0058F918(0xE, 0, 0);
    func_0058D608();
    func_0058D608();
    func_004E1FE0();
}
