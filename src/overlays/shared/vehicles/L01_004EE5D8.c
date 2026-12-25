#include "common.h"

/* Returns 3.5 minus the float at +0x18 of the legs data, the ride height offset. */
f32 func_L01_004EE5D8(void *unused, void *legs) {
    return 3.5f - *(f32*)((u8*)legs + 0x18);
}
