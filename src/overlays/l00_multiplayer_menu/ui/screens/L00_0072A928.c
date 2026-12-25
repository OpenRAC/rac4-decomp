#include "common.h"

/* Returns the word at offset 0x260 of the given object. */
s32 func_L00_0072A928(void *object) {
    return *(s32 *)((u8 *)object + 608);
}
