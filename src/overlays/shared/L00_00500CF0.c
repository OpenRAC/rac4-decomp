#include "common.h"

/* Returns the word at offset 0x18 of the structure. */
s32 func_L00_00500CF0(void *object) {
    return *(s32 *)((u8 *)object + 24);
}
