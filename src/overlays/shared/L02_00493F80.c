/* cflags: -mno-split-addresses */
#include "common.h"

void func_L00_006EA9C0();
s32 func_00544188(s32, s32, s32);

/* Calls func_L00_006EA9C0, then func_00544188 with the argument, 1 and -1. */
void func_L02_00493F80(s32 arg0) {
    func_L00_006EA9C0();
    func_00544188(arg0, 1, -1);
}
