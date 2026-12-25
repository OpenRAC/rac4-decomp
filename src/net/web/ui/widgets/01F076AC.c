#include "common.h"

/* Sets the word at +0x110. */
void func_01F076AC(void *arg0, s32 value) {
    *(s32 *)((u8 *)arg0 + 272) = value;
}
