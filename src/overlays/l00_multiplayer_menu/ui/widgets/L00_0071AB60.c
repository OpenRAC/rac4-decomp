#include "common.h"

/* Returns the text entry screen's result at +0x27C. */
s32 func_L00_0071AB60(void *screen) {
    return *(s32 *)((u8 *)screen + 636);
}
