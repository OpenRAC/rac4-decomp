#include "common.h"

/* Sets the word at +0x108. */
void func_01F07680(void *arg0, s32 value) {
    *(s32 *)((u8 *)arg0 + 264) = value;
}
