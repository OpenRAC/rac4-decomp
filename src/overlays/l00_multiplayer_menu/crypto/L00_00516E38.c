#include "common.h"

/* Returns the word at +0x18 of a stream object, its retry reason. */
s32 func_L00_00516E38(void *bio) {
    return *(s32 *)((u8 *)bio + 24);
}
