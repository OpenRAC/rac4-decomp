/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_004D0038(void *, s32);

/* Option handler of the cheat menu: forwards to func_004D0038, which steps the value. */
void func_004D0850(void *object, s32 reverse) {
    func_004D0038(object, reverse);
}
