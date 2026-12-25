#include "common.h"

/* Returns the object's word at offset 0x98. */
s32 func_01EF58A4(void *object) {
    return *(s32 *)((u8 *)object + 152);
}
