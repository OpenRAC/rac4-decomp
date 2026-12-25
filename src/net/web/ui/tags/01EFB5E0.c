#include "common.h"

/* Returns the word at +0xB8, the size of the text area's text buffer. */
s32 func_01EFB5E0(void *tag) {
    return *(s32 *)((u8 *)tag + 184);
}
