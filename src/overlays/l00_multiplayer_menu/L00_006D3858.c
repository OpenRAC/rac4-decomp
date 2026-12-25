#include "common.h"

/* Returns the word at offset 0x2F14 of the object. */
s32 func_L00_006D3858(void *object) {
    return *(s32 *)((u8 *)object + 12052);
}
