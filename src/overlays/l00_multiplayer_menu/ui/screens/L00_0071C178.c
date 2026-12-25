#include "common.h"

/* Returns the word at +0xA4. */
s32 func_L00_0071C178(void *screen) {
    return *(s32 *)((u8 *)screen + 164);
}
