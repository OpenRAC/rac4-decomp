#include "common.h"

/* Sets the word at +0x128 to 1. */
void func_L00_007156C8(void *row) {
    *(s32*)((u8*)row + 0x128) = 0x1;
}
