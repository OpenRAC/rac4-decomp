#include "common.h"

/* Sets the word at +0x238 to 1. */
void func_L00_00717908(void *field) {
    *(s32*)((u8*)field + 0x238) = 0x1;
}
