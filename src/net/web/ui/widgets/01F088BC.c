/* cflags: -O2 -G8 -mno-split-addresses -Wuninitialized */
#include "common.h"

/* Stores a value at +0x8B7C. */
void func_01F088BC(void *arg0, s32 value) {
    *(s32 *)((u8 *)arg0 + 0x8B7C) = value;
}
