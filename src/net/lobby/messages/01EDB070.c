#include "common.h"

/* Returns the word at +0xC of the object the pointer refers to. */
s32 func_01EDB070(u8 **a0) {
    return *(s32 *)(*a0 + 0xC);
}
