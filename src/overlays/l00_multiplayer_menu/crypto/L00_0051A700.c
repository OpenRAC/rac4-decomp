#include "common.h"

/* Returns a cipher's IV length, the word at +0xC. */
s32 func_L00_0051A700(void *cipher) {
    return *(s32 *)((u8 *)cipher + 12);
}
