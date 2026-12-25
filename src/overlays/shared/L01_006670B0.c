#include "common.h"

/* Returns the word at offset 0x90 of the object. */
s32 func_L01_006670B0(void *object) {
    return *(s32 *)((u8 *)object + 144);
}
