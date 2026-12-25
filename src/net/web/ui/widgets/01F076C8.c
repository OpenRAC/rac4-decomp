#include "common.h"

/* Sets the word at +0x120. */
void func_01F076C8(void *arg0, s32 value) {
    *(s32 *)((u8 *)arg0 + 288) = value;
}
