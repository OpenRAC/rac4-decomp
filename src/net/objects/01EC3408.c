/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01EC3288();

/* Installs the entry point table twice and returns 0. */
s32 func_01EC3408(void) {
    func_01EC3288();
    func_01EC3288();
    return 0;
}
