#include "common.h"

/* Returns the byte at the pointer with its low bit flipped. */
s32 func_004CE088(u8 *arg0) {
    return *arg0 ^ 1;
}
