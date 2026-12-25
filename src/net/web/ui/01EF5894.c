#include "common.h"

/* Returns the object's word at offset 0x78. */
s32 func_01EF5894(void *object) {
    return *(s32 *)((u8 *)object + 120);
}
