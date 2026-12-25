#include "common.h"

/* Returns the word at +0x18, which in a type-7 guber is its moby. */
s32 func_00540AA8(void *guber) {
    return *(s32 *)((u8 *)guber + 24);
}
