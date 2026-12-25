#include "common.h"

/* Returns the word at offset 0x28 of the object. */
s32 func_L00_006F67D0(void *object) {
    return *(s32 *)((u8 *)object + 40);
}
