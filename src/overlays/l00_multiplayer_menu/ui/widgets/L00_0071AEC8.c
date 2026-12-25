#include "common.h"

/* Sets the word at +0x27C to 0x80. */
void func_L00_0071AEC8(void *object) {
    *(s32*)((u8*)object + 0x27c) = 0x80;
}
