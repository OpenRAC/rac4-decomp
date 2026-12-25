/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01EA74A0();
s32 func_01EA7538();

/* Calls func_01EA7538 and then func_01EA74A0. */
void func_01EEFE94(void) {
    func_01EA7538();
    func_01EA74A0();
}
