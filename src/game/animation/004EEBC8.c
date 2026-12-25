/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_004EE6E8(u8 *, s32);

/* Destructor that only runs the base destructor. */
void func_004EEBC8(u8 *self, s32 flags) {
    func_004EE6E8(self, flags);
}
