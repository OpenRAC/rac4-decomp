#include "common.h"

/* Returns a cipher's default key length, the word at +8. */
s32 func_L00_0051A6F8(void *cipher) {
    return *(s32 *)((u8 *)cipher + 8);
}
