#include "common.h"

/* Calls func_0054F548 with the object, its unsigned byte at offset 0x20, and type 1. */
extern void func_0054F548(void *o, u8 state, s32 type);

/* Re-enters the moby's current state with type 1. */
void func_L14_003E9880(void *moby) {
    func_0054F548(moby, *(u8 *)((u8 *)moby + 0x20), 1);
}
