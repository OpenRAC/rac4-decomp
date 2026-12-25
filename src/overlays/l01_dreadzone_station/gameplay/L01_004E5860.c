#include "common.h"
/* Returns 1.0 when the byte at +5 of the moby's variables is set, else 0.0; probably the active
   flag of the hero size effect. */
f32 func_L01_004E5860(void *moby) {
    f32 value;

    value = 0.0f;
    if ((*(u8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 5)) != 0) {
        value = 1.0f;
    }
    return value;
}
