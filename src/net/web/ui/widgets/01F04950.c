#include "common.h"

/* Returns the word at +0xB8. */
s32 func_01F04950(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 184);
}
