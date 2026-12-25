#include "common.h"

/* Stores `arg1` at +0xA0. */
void func_L00_0071C160(void *screen, s32 arg1) {
    *(s32 *)((u8 *)screen + 160) = arg1;
}
