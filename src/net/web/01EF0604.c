/* cflags: -O2 -G8 -mno-split-addresses -Wuninitialized */
#include "common.h"

/* Clears the word at offset 0x10410 of the object. */
void func_01EF0604(void *object) {
    *(s32 *)((u8 *)object + 0x10410) = 0;
}
