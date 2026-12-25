/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_004A90A0();
s32 func_004AF168();

/* Calls func_004A90A0 and then func_004AF168. */
void func_00496EE8(void) {
    func_004A90A0();
    func_004AF168();
}
