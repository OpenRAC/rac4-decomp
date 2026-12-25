#include "common.h"

/* Returns the word at offset 0x14 of the object pointed to at offset 4. */
s32 func_L00_00508600(u8 *object) {
    return *(s32 *)(*(u8 **)(object + 4) + 0x14);
}
