#include "common.h"

/* Returns the address of the entry under the cursor. */
u32 func_L00_007142D0(u32 list) {
    u32 base=list+0x10000;
    u32 idx=*(u32*)(base+0xA60);
    return list+0x860+(idx<<8);
}
