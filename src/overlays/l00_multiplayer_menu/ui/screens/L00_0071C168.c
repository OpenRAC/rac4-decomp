#include "common.h"

/* Returns the word at +0xA0. */
s32 func_L00_0071C168(void *screen) {
    return *(s32 *)((u8 *)screen + 160);
}
