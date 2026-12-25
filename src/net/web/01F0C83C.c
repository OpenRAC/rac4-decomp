#include "common.h"

/* Returns the kind word at 0x10 of a download buffer. */
s32 func_01F0C83C(u8 *sink) {
    return *(s32 *)(sink + 0x10);
}
