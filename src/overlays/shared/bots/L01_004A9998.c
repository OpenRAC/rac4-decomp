#include "common.h"
typedef int s128 __attribute__((mode(TI)));

/* Returns the quadword at offset 0x10, probably the position, of the object at offset 0x6C0 of
   the moby's pvars. */
s128 func_L01_004A9998(void *moby) {
    return (*(s128 *)((u8 *)((*(void **)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x6C0))) + 0x10));
}
