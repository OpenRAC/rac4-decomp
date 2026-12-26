#include "common.h"
#include "names/game.h"

/* Returns 1 when the value lies between 500 and 540 inclusive. */
s32 moby_class_is_crate(s32 value) {
    return (u32) (value - 0x1F4) < 0x29U;
}
